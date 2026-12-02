@echo off
setlocal
 title potatoOS Builder

where nasm >nul 2>nul || (echo ERROR: NASM not found in PATH.& exit /b 1)
where i686-elf-gcc >nul 2>nul || (echo ERROR: i686-elf-gcc not found in PATH.& exit /b 1)
where i686-elf-ld >nul 2>nul || (echo ERROR: i686-elf-ld not found in PATH.& exit /b 1)
where grub-mkrescue >nul 2>nul || (echo ERROR: grub-mkrescue not found in PATH.& exit /b 1)
where xorriso >nul 2>nul || (echo ERROR: xorriso not found in PATH.& exit /b 1)

if not exist build mkdir build
if not exist iso\boot\grub mkdir iso\boot\grub

nasm -f elf32 kernel\boot.asm -o build\boot.o || exit /b 1
i686-elf-gcc -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra -O2 -c kernel\kernel.c -o build\kernel.o || exit /b 1
i686-elf-gcc -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra -O2 -c kernel\keyboard.c -o build\keyboard.o || exit /b 1

i686-elf-ld -m elf_i386 -T kernel\linker.ld -nostdlib build\boot.o build\kernel.o build\keyboard.o -o build\kernel.elf || exit /b 1

where grub-file >nul 2>nul
if not errorlevel 1 (
    grub-file --is-x86-multiboot build\kernel.elf
    if errorlevel 1 (echo ERROR: GRUB did not recognize the Multiboot header.& exit /b 1)
)

copy /Y build\kernel.elf iso\boot\kernel.elf >nul || exit /b 1
grub-mkrescue -o build\potatoOS.iso iso || exit /b 1

echo.
echo SUCCESS: build\potatoOS.iso
echo.
endlocal
