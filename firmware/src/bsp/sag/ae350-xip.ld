OUTPUT_ARCH(riscv)
ENTRY(_start)
MEMORY {
    FLASH (rx) : ORIGIN = 0x80000000, LENGTH = 2M
    /* Low DDR3, clear of the PLE reservation at 0x00120000 and KERNEL.MEM. */
    RAM (rw) : ORIGIN = 0x00010000, LENGTH = 64K
}
SECTIONS {
    .text : { KEEP(*(.text.reset)) *(.text .text.*) } > FLASH
    .rodata : { *(.rodata .rodata.* .srodata .srodata.*) } > FLASH
    .data : ALIGN(4) {
        __data_start = .;
        __global_pointer$ = . + 0x800;
        *(.data .data.* .sdata .sdata.*)
        . = ALIGN(4);
        __data_end = .;
    } > RAM AT> FLASH
    __data_load = LOADADDR(.data);
    .bss (NOLOAD) : ALIGN(4) {
        __bss_start = .;
        *(.bss .bss.* .sbss .sbss.* COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > RAM
    _stack_top = ORIGIN(RAM) + LENGTH(RAM);
    ASSERT(__bss_end + 16384 <= _stack_top, "less than 16 KiB boot stack")
    ASSERT(_start == ORIGIN(FLASH), "reset must be the first instruction")
    /DISCARD/ : { *(.eh_frame*) *(.comment) }
}
