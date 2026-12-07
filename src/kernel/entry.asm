; src/kernel/entry.asm

section .entry

global _start

extern __bss_start
extern __bss_end

extern main

_start:
    cli
    cld

    ; setup stack
    lea rsp, [rel stack_top]
    xor rbp, rbp

    ; save BOOT_INFO pointer
    mov r12, rdi

    ; clear bss
    mov rdi, __bss_start        ; rdi = __bss_start
    mov rcx, __bss_end
    sub rcx, rdi                ; rcx = __bss_end - __bss_start
    xor eax, eax                ; al = 0
    cld
    rep stosb

    ; restore BOOT_INFO pointer
    mov rdi, r12

    ; jump to C kernel
    call main

.halt:
    hlt
    jmp .halt

section .stack nobits alloc noexec write align=16

stack_bottom:
    resb 16 * 1024
stack_top:
