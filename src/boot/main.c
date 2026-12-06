// src/boot/main.c

#include <Uefi.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/SimpleFileSystem.h>
#include <Protocol/GraphicsOutput.h>
#include <Guid/FileInfo.h>

// Information the kernel will recieve
typedef struct {
    EFI_MEMORY_DESCRIPTOR *MemoryMap;
    UINTN MemoryMapSize;
    UINTN DescriptorSize;
    UINT32 DescriptorVersion;

    // Framebuffer
    EFI_PHYSICAL_ADDRESS FrameBufferBase;
    UINTN FrameBufferSize;
    UINT32 HorizontalResolution;
    UINT32 VerticalResolution;
    UINT32 PixelsPerScanLine;
    EFI_GRAPHICS_PIXEL_FORMAT PixelFormat;
} BOOT_INFO;

typedef void (__attribute__((sysv_abi)) *KernelEntry)(BOOT_INFO*);

EFI_GUID gEfiLoadedImageProtocolGuid = {
    0x5B1B31A1, 0x9562, 0x11D2,
    {0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B}
};

EFI_GUID gEfiSimpleFileSystemProtocolGuid = {
    0x964E5B22, 0x6459, 0x11D2,
    {0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B}
};

EFI_GUID gEfiGraphicsOutputProtocolGuid = {
    0x9042A9DE, 0x23DC, 0x4A38,
    {0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A}
};

EFI_GUID gEfiFileInfoGuid = {
    0x09576E92, 0x6D3F, 0x11D2,
    {0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B}
};

EFI_STATUS EFIAPI efi_main(
        EFI_HANDLE ImageHandle,
        EFI_SYSTEM_TABLE *SystemTable) {
    EFI_STATUS Status;

    SystemTable->ConOut->EnableCursor(SystemTable->ConOut, TRUE);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, L"Hello, world!\r\n");

    // gets the LoadedImage protocol
    EFI_LOADED_IMAGE_PROTOCOL* LoadedImage;
    Status = SystemTable->BootServices->HandleProtocol(
        ImageHandle, 
        &gEfiLoadedImageProtocolGuid, 
        (VOID**)&LoadedImage
    );
    
    if(EFI_ERROR(Status)) {
        return Status;
    }

    // gets the SimpleFileSystem protocol
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL* FileSystem;
    Status = SystemTable->BootServices->HandleProtocol(
        LoadedImage->DeviceHandle,
        &gEfiSimpleFileSystemProtocolGuid,
        (VOID**)&FileSystem
    );

    if(EFI_ERROR(Status)) {
        return Status;
    }

    // opens the disk (aka.: root directory)
    EFI_FILE_PROTOCOL* Root;
    Status = FileSystem->OpenVolume(FileSystem, &Root);
    if(EFI_ERROR(Status)) {
        return Status;
    }

    // opens the kernel file
    EFI_FILE_PROTOCOL* KernelFile;
    Status = Root->Open(Root, &KernelFile, L"EFI\\KERNEL.BIN", EFI_FILE_MODE_READ, 0);
    if(EFI_ERROR(Status)) {
        return Status;
    }

    // gets the size of the kernel
    UINTN FileInfoSize = 0;

    Status = KernelFile->GetInfo(
        KernelFile,
        &gEfiFileInfoGuid,
        &FileInfoSize,
        NULL
    );

    if(Status != EFI_BUFFER_TOO_SMALL) {
        return Status;
    }

    EFI_FILE_INFO *FileInfo;
    Status = SystemTable->BootServices->AllocatePool(
        EfiLoaderData,
        FileInfoSize,
        (VOID**)&FileInfo
    );

    if(EFI_ERROR(Status)) {
        return Status;
    }

    Status = KernelFile->GetInfo(
        KernelFile,
        &gEfiFileInfoGuid,
        &FileInfoSize,
        FileInfo
    );

    if(EFI_ERROR(Status)) {
        return Status;
    }
    UINTN KernelSize = FileInfo->FileSize;

    // AllocatePages requires a EFI_PHYSICAL_ADDRESS variable
    EFI_PHYSICAL_ADDRESS KernelAddress = 0x100000;

    // allocates the space needed for the kernel
    Status = SystemTable->BootServices->AllocatePages(AllocateAddress, EfiLoaderCode, EFI_SIZE_TO_PAGES(KernelSize), &KernelAddress);
    if(EFI_ERROR(Status)) {
        return Status;
    }

    // Read returns the amount of bytes read on BufferSize
    UINTN ReadSize = KernelSize;

    // reads the kernel
    Status = KernelFile->Read(KernelFile, &ReadSize, (VOID*)(UINTN)KernelAddress);
    if(EFI_ERROR(Status)) {
        return Status;
    }

    // checks if the size read was not equal to the size of the kernel
    if (ReadSize != KernelSize) {
        return EFI_LOAD_ERROR;
    }

    // allocates the struct the kernel expects
    BOOT_INFO* BootInfo;
    Status = SystemTable->BootServices->AllocatePool(
        EfiLoaderData,
        sizeof(BOOT_INFO),
        (VOID**)&BootInfo
    );

    if(EFI_ERROR(Status)) {
        return Status;
    }

    // Try the active console output handle first (best for iGPU + dGPU setups)
    EFI_GRAPHICS_OUTPUT_PROTOCOL* GOP = NULL;
    Status = SystemTable->BootServices->HandleProtocol(
        SystemTable->ConsoleOutHandle,
        &gEfiGraphicsOutputProtocolGuid,
        (VOID**)&GOP
    );

    // Fallback to LocateProtocol if ConsoleOutHandle doesn't expose GOP directly
    if (EFI_ERROR(Status) || GOP == NULL) {
        Status = SystemTable->BootServices->LocateProtocol(
            &gEfiGraphicsOutputProtocolGuid,
            NULL,
            (VOID**)&GOP
        );
    }

    if (EFI_ERROR(Status) || GOP == NULL) {
        return Status;
    }

    BootInfo->FrameBufferBase = GOP->Mode->FrameBufferBase;
    BootInfo->FrameBufferSize = GOP->Mode->FrameBufferSize;
    BootInfo->HorizontalResolution = GOP->Mode->Info->HorizontalResolution;
    BootInfo->VerticalResolution = GOP->Mode->Info->VerticalResolution;
    BootInfo->PixelsPerScanLine = GOP->Mode->Info->PixelsPerScanLine;
    BootInfo->PixelFormat = GOP->Mode->Info->PixelFormat;

    // gets memory map (kernel argument and needed to exit the UEFI environment)
    UINTN MemoryMapSize = 0;
    EFI_MEMORY_DESCRIPTOR* MemoryMap;
    UINTN MapKey;
    UINTN DescriptorSize;
    UINT32 DescriptorVersion;

    // gets the size of buffer
    Status = SystemTable->BootServices->GetMemoryMap(
        &MemoryMapSize, 
        NULL, 
        &MapKey,
        &DescriptorSize,
        &DescriptorVersion
    );

    if(Status != EFI_BUFFER_TOO_SMALL) {
        return Status;
    }

    // allocates space for the memory map
    UINTN BufferSize = MemoryMapSize + 8 * DescriptorSize;
    Status = SystemTable->BootServices->AllocatePool(
        EfiLoaderData,
        BufferSize,
        (VOID**)&MemoryMap
    );

    if(EFI_ERROR(Status)) {
        return Status;
    }

    while (TRUE) {
        MemoryMapSize = BufferSize;

        // actually gets the memory map
        Status = SystemTable->BootServices->GetMemoryMap(
            &MemoryMapSize,
            MemoryMap,
            &MapKey,
            &DescriptorSize,
            &DescriptorVersion
        );

        if(EFI_ERROR(Status)) {
            return Status;
        }

        // populates the struct the kernel expects
        BootInfo->MemoryMap = MemoryMap;
        BootInfo->MemoryMapSize = MemoryMapSize;
        BootInfo->DescriptorSize = DescriptorSize;
        BootInfo->DescriptorVersion = DescriptorVersion;

        // Exits the UEFI environment
        Status = SystemTable->BootServices->ExitBootServices(
            ImageHandle,
            MapKey
        );

        if (!EFI_ERROR(Status)) {
            break; // Successfully exited!
        }

        if (Status != EFI_INVALID_PARAMETER) {
            return Status; // Unexpected error
        }

        // If EFI_INVALID_PARAMETER it'll just continue into the loop
    }

    // jumps to the kernel (exciting part!!!!!!)
    KernelEntry Kernel = (KernelEntry)(UINTN)KernelAddress;

    Kernel(BootInfo);

    for(;;);

    return EFI_SUCCESS;
}
