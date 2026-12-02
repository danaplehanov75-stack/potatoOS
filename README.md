# potatoOS 🥔

A tiny experimental hobby operating system for learning low-level development.

## Current prototype

- 32-bit x86 kernel
- GRUB Multiboot 1 entry point
- VGA text output
- Basic polling PS/2 keyboard input
- Tiny shell: `help`, `clear`, `about`, `version`

## Important limitations

This is an early source-code prototype, not a finished operating system. It targets legacy BIOS/GRUB boot on 32-bit x86. It does not currently support UEFI, USB keyboards, multitasking, filesystems, networking, or a graphical desktop. Keyboard input is a minimal PS/2 polling implementation and may not work in every virtual machine or on every computer.

## Build requirements

You need these tools installed and available in `PATH`:

- NASM
- `i686-elf-gcc` cross-compiler
- `i686-elf-ld`
- GRUB utilities including `grub-mkrescue` (with BIOS support)
- `xorriso`
- QEMU (`qemu-system-i386`) to run the ISO

On Windows, setting up the cross-compiler and GRUB tools is the difficult part. The included batch files are starter scripts and have not been tested on every Windows toolchain.

## Build and run

1. Run `build.bat` from the project root.
2. If the build succeeds, it creates `build\potatoOS.iso`.
3. Run `run.bat` to launch the ISO in QEMU.

## Project layout

```text
potatoOS/
├── kernel/
│   ├── boot.asm
│   ├── kernel.c
│   ├── keyboard.c
│   ├── keyboard.h
│   └── linker.ld
├── iso/boot/grub/grub.cfg
├── build.bat
├── run.bat
└── README.md
```

## License

No license has been selected for this starter archive yet. Choose one before publishing or accepting contributions.
