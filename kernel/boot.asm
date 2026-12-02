; potatoOS - Multiboot 1 entry point (32-bit x86, legacy BIOS via GRUB)
BITS 32

section .multiboot progbits alloc noexec nowrite align=4
align 4
dd 0x1BADB002
dd 0x00000003
dd -(0x1BADB002 + 0x00000003)

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main
_start:
    mov esp, stack_top
    cld
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang
