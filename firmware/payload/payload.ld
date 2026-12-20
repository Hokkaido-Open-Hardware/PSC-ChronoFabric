OUTPUT_ARCH(riscv)
ENTRY(_start)
MEMORY { DDR (rwx) : ORIGIN = 0x00200000, LENGTH = 2M }
SECTIONS {
    .text : { KEEP(*(.text.entry)) *(.text .text.*) } > DDR
    .rodata : { *(.rodata .rodata.* .srodata .srodata.*) } > DDR
    .data : { *(.data .data.* .sdata .sdata.*) } > DDR
    .bss (NOLOAD) : { *(.bss .bss.* .sbss .sbss.* COMMON) } > DDR
    ASSERT(SIZEOF(.bss) == 0, "demo has no BSS startup")
    _stack_top = ORIGIN(DDR) + LENGTH(DDR);
    ASSERT(. + 16384 <= _stack_top, "payload overlaps its stack")
    ASSERT(_start == ORIGIN(DDR), "payload must start at the load address")
    /DISCARD/ : { *(.eh_frame*) *(.comment) }
}
