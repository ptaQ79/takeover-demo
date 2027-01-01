@echo off
rem Ustaw FASM na folder z rozpakowanym FASM (flatassembler.net)
if "%FASM%"=="" set FASM=C:\fasm
set INCLUDE=%FASM%\INCLUDE
"%FASM%\FASM.EXE" -m 262144 "%~dp0src\demo.asm" "%~dp0przejecie_v2.exe"
"%FASM%\FASM.EXE" -m 262144 -d LANG_EN=1 "%~dp0src\demo.asm" "%~dp0singularity.exe"
