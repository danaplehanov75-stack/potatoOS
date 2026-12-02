
; =====================================
; potatoOS - Bootloader Entry
; GRUB Multiboot 1
; Architecture: x86 (32-bit)
; =====================================

BITS 32

; Multiboot header must be within first 8192 bytes
section .multiboot
align 4

    dd 0x1BADB002
    dd 0x00000003
    dd -(0x1BADB002 + 0x00000003)

; =====================================
; Kernel stack
; =====================================

section .bss
align 16

stack_bottom:
    resb 16384
stack_top:

; =====================================
; Kernel entry point
; =====================================

section .text
global _start
extern kernel_main

_start:

    ; Set up stack
    mov esp, stack_top

    ; Clear direction flag
    cld

    ; Pass control to C kernel
    call kernel_main

; =====================================
; Halt if kernel returns
; =====================================

.hang:
    cli
    hlt
    jmp .hang
