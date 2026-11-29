ENTRY(_start)
SECTIONS
{
    . = 0x10000;
    .text : { *(.text) }
    .rodata : { *(.rodata*) }
    .data : { *(.data) }
    .bss : { *(.bss) *(COMMON) }

    /* Command registry section: each command drops a struct here */
    .commands : {
        *(.commands)
    }

    __commands_start = ADDR(.commands);
    __commands_end = ADDR(.commands) + SIZEOF(.commands);
}
