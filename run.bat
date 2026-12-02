@echo off
where qemu-system-i386 >nul 2>nul || (echo ERROR: qemu-system-i386 not found in PATH. Install QEMU first.& exit /b 1)
if not exist build\potatoOS.iso (echo ISO not found. Run build.bat first.& exit /b 1)
qemu-system-i386 -m 128M -cdrom build\potatoOS.iso
