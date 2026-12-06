; src/kernel/entry.asm

bits 64
org 0x100000

_start:
    cli

    call clear_white

.halt:
    hlt
    jmp .halt

clear_white:
    mov rcx, [rdi + 40]     ; FrameBufferSize
    mov rdi, [rdi + 32]     ; FrameBufferBase

    shr rcx, 2              ; Convert bytes to 32-bit pixels
    mov eax, 0x00FFFFFF     ; White pixel

    cld                     ; Increment RDI after each write
    rep stosd               ; Fill the entire framebuffer

    ret