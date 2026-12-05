// src/boot/main.c

#include <Uefi.h>

EFI_STATUS EFIAPI efi_main(
        EFI_HANDLE ImageHandle,
        EFI_SYSTEM_TABLE *SystemTable) {
    (void)ImageHandle;

    SystemTable->ConOut->EnableCursor(SystemTable->ConOut, TRUE);
    SystemTable->ConOut->OutputString(SystemTable->ConOut, L"Hello, world!");

    for(;;);

    return EFI_SUCCESS;
}
