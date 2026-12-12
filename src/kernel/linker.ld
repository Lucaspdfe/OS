/* src/kernel/linker.ld */

ENTRY(_start)
OUTPUT_FORMAT("binary")
phys = 0x00100000;

SECTIONS
{
    . = phys;

    __start = .;

    .entry  : { __entry_start = .; *(.entry) }

    .text   : { __text_start = .; *(.text*) }

    .rodata : { __rodata_start = .; *(.rodata*) }

    .data   : {
        __data_start = .;
        *(.data*)
        __data_end = .;
    }

    .bss    : {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    }

    .stack ALIGN(4096) (NOLOAD) : {
        __stack_start = .;
        *(.stack)
        *(.stack.*)
    }

    __end = .;
}
