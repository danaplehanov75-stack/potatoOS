
@echo off
title potatoOS Builder

echo.
echo ==================================
echo       potatoOS BUILD SYSTEM
echo ==================================
echo.

REM Check required tools
where nasm >nul 2>nul
if errorlevel 1 (
    echo [ERROR] NASM not found!
    goto error
)

where i686-elf-gcc >nul 2>nul
if errorlevel 1 (
    echo [ERROR] i686-elf-gcc not found!
    goto error
)

where i686-elf-ld >nul 2>nul
if errorlevel 1 (
    echo [ERROR] i686-elf-ld not found!
    goto error
)

where grub-mkrescue >nul 2>nul
if errorlevel 1 (
    echo [ERROR] grub-mkrescue not found!
    goto error
)

where xorriso >nul 2>nul
if errorlevel 1 (
    echo [ERROR] xorriso not found!
    goto error
)

REM Create build directories
if not exist build mkdir build
if not exist iso\boot\grub mkdir iso\boot\grub

echo [1/5] Assembling boot.asm...
nasm -f elf32 kernel\boot.asm -o build\boot.o
if errorlevel 1 goto error

echo [2/5] Compiling kernel.c...
i686-elf-gcc -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra -c kernel\kernel.c -o build\kernel.o
if errorlevel 1 goto error

echo [3/5] Compiling keyboard.c...
i686-elf-gcc -m32 -std=gnu11 -ffreestanding -fno-pie -fno-stack-protector -fno-builtin -Wall -Wextra -c kernel\keyboard.c -o build\keyboard.o
if errorlevel 1 goto error

echo [4/5] Linking kernel...
i686-elf-ld -m elf_i386 -T kernel\linker.ld -nostdlib build\boot.o build\kernel.o build\keyboard.o -o build\kernel.elf
if errorlevel 1 goto error

echo [5/5] Creating ISO...
copy /Y build\kernel.elf iso\boot\kernel.elf >nul

grub-mkrescue -o build\potatoOS.iso iso
if errorlevel 1 goto error

echo.
echo ==================================
echo BUILD SUCCESSFUL!
echo ISO: build\potatoOS.iso
echo ==================================
goto end

:error
echo.
echo [ERROR] Build failed!
echo Check the missing tools or compiler errors.
exit /b 1

:end
pause
