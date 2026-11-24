MEMORY {
    FLASH (rx) : ORIGIN = 0x10000000, LENGTH = 4M
    RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 512K
}
SECTIONS {
    .text : { KEEP(*(.vectors)) *(.text*) *(.rodata*) . = ALIGN(4); } > FLASH
    .data : { *(.data*) . = ALIGN(4); } > RAM AT > FLASH
    .bss : { *(.bss*) *(COMMON) . = ALIGN(4); } > RAM
}
