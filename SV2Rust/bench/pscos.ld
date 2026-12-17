INCLUDE memory.ld
ENTRY(_start)
PHDRS {
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}
SECTIONS {
    . = __user_base;
    .text : { KEEP(*(.text.start)) *(.text .text.*) *(.rodata .rodata.*) } :text
    . = ALIGN(4096);
    .data : { *(.data .data.* .sdata .sdata.*) } :data
    .bss (NOLOAD) : { *(.bss .bss.* .sbss .sbss.*) } :data
    ASSERT(. <= __user_base + 65536, "PSC-OS ELF exceeds 16 load pages")
    /DISCARD/ : { *(.eh_frame*) *(.comment) }
}
