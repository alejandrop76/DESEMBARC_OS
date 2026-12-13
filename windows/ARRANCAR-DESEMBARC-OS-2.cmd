@echo off
setlocal EnableExtensions
title DESEMBARC OS 2.0 - QEMU

echo ==========================================
echo       DESEMBARC OS 2.0 - PRUEBA SEGURA
echo ==========================================
echo.

set "QEMU="
set "QEMU_IMG="
if exist "%ProgramFiles%\qemu\qemu-system-x86_64.exe" set "QEMU=%ProgramFiles%\qemu\qemu-system-x86_64.exe"
if exist "%ProgramFiles%\qemu\qemu-img.exe" set "QEMU_IMG=%ProgramFiles%\qemu\qemu-img.exe"
if not defined QEMU if exist "C:\Program Files\qemu\qemu-system-x86_64.exe" set "QEMU=C:\Program Files\qemu\qemu-system-x86_64.exe"
if not defined QEMU_IMG if exist "C:\Program Files\qemu\qemu-img.exe" set "QEMU_IMG=C:\Program Files\qemu\qemu-img.exe"
if not defined QEMU (
  echo ERROR: No encuentro QEMU en C:\Program Files\qemu\
  echo Instala QEMU para Windows y vuelve a ejecutar este archivo.
  pause
  exit /b 1
)

set "ISO="
if exist "%~dp0DESEMBARC_OS-2.0-amd64.iso" set "ISO=%~dp0DESEMBARC_OS-2.0-amd64.iso"
if not defined ISO if exist "%USERPROFILE%\Documents\Nueva carpeta\DESEMBARC_OS-2.0-amd64.iso" set "ISO=%USERPROFILE%\Documents\Nueva carpeta\DESEMBARC_OS-2.0-amd64.iso"
if not defined ISO (
  for /r "%USERPROFILE%\Documents" %%F in (DESEMBARC_OS-2.0-amd64.iso) do if not defined ISO set "ISO=%%~fF"
)
if not defined ISO (
  echo ERROR: No encuentro DESEMBARC_OS-2.0-amd64.iso dentro de Documentos.
  echo Copia la ISO junto a este .cmd o a una carpeta de Documentos.
  pause
  exit /b 1
)

for %%Q in ("%QEMU%") do set "QEMU_DIR=%%~dpQ"
set "QEMU_PREFIX=%QEMU_DIR:~0,-1%"
set "DISK=%~dp0DESEMBARC-OS-2.0-disco.qcow2"

echo ISO: "%ISO%"
echo Disco virtual: "%DISK%"
echo.
echo Este disco virtual es independiente de Windows.
echo Si es la primera vez, se creara un disco virtual de 32 GB.
echo.

if not exist "%DISK%" (
  if not defined QEMU_IMG (
    echo ERROR: No encuentro qemu-img.exe junto a QEMU.
    pause
    exit /b 1
  )
  echo Creando disco virtual de 32 GB...
  "%QEMU_IMG%" create -f qcow2 "%DISK%" 32G
  if errorlevel 1 (
    echo ERROR: No se pudo crear el disco virtual.
    pause
    exit /b 1
  )
)

echo Arrancando DESEMBARC OS 2.0...
echo Para apagarlo, cierra la ventana de QEMU desde el menu de la maquina virtual.
echo.

"%QEMU%" -L "%QEMU_PREFIX%" -machine pc,accel=tcg -cpu max -m 4096 -smp 2 -drive "file=%DISK%,format=qcow2,if=ide" -cdrom "%ISO%" -boot order=d -vga std -nic user,model=e1000

echo.
echo DESEMBARC OS 2.0 ha terminado.
pause
