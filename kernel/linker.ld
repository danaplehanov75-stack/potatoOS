
/* =================================
   potatoOS - Linker Script
   Architecture: x86 (32-bit)
   ================================= */

ENTRY(_start)

SECTIONS
{
    /* Load kernel at 1 MiB */
    . = 1M;

    /* Multiboot header */
    .multiboot ALIGN(4K) :
    {
        KEEP(*(.multiboot))
    }

    /* Kernel code */
    .text ALIGN(4K) :
    {
        *(.text*)
    }

    /* Read-only data */
    .rodata ALIGN(4K) :
    {
        *(.rodata*)
    }

    /* Initialized data */
    .data ALIGN(4K) :
    {
        *(.data*)
    }

    /* Uninitialized data and stack */
    .bss ALIGN(4K) :
    {
        *(COMMON)
        *(.bss*)
    }

    /* End of kernel */
    kernel_end = .;
}
