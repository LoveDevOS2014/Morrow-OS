OUTPUT_FORMAT(elf64-x86-64)
OUTPUT_ARCH(i386:x86-64)
ENTRY(_start)

KERNEL_BASE = 0xffffffff80000000;

PHDRS
{
    text PT_LOAD FLAGS(5);
    rodata PT_LOAD FLAGS(4);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = KERNEL_BASE;

    .text : AT(ADDR(.text) - KERNEL_BASE) ALIGN(0x1000)
    {
        KEEP(*(.text.boot))
        *(.text .text.*)
    } :text

    .rodata : AT(ADDR(.rodata) - KERNEL_BASE) ALIGN(0x1000)
    {
        *(.rodata .rodata.*)
    } :rodata

    .limine_requests : AT(ADDR(.limine_requests) - KERNEL_BASE) ALIGN(8)
    {
        KEEP(*(.limine_requests))
    } :rodata

    .data : AT(ADDR(.data) - KERNEL_BASE) ALIGN(0x1000)
    {
        *(.data .data.*)
    } :data

    .bss : AT(ADDR(.bss) - KERNEL_BASE) ALIGN(0x1000)
    {
        *(COMMON)
        *(.bss .bss.*)
    } :data

    /DISCARD/ :
    {
        *(.eh_frame .eh_frame.*)
        *(.note .note.*)
    }
}
