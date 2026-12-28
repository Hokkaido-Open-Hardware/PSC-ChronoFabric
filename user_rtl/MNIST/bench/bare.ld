ENTRY(_start)
SECTIONS {
    . = 0;
    /DISCARD/ : { *(.eh_frame*) }
    .text : { KEEP(*(.text.start)) *(.text .text.*) }
    .rodata : { *(.rodata .rodata.*) }
    .data : { *(.data .data.* .sdata .sdata.*) }
    .bss : { *(.bss .bss.* .sbss .sbss.*) }
    ASSERT(. < 0xc0000, "firmware overlaps stack")
}
