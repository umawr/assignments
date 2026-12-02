@echo off
gcc -Iengine -Irpn main/main.c engine/*.c rpn/*.c -o final.exe
if %errorlevel% equ 0 (
    final.exe
) else (
    echo Compilation Failed!
)