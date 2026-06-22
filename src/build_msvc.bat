@echo off
REM =====================================================================
REM  Build dinput8.dll (CoC gamepad hook, SDL edition) with MSVC.
REM
REM  IMPORTANT: run this from the "x86 Native Tools Command Prompt for VS"
REM  (the x86 one -- the game is 32-bit), from the folder with the .cpp/.def.
REM
REM  One-time setup:
REM   - Install "Build Tools for Visual Studio" (Desktop C++ workload).
REM   - Download SDL2-devel-2.x.x-VC.zip from libsdl.org, extract it,
REM     and point SDL2 below at that folder (it has include\ and lib\x86\).
REM =====================================================================

set "SDL2=D:\Dev\SDL2-2.32.10"

cl /nologo /LD /O2 /MD /EHsc dinput8_proxy_sdl.cpp /I "%SDL2%\include" ^
   /link /DEF:dinput8.def "%SDL2%\lib\x86\SDL2.lib" dxguid.lib user32.lib ^
   /MACHINE:X86 /OUT:dinput8.dll
if errorlevel 1 goto :end

echo.
echo === checking export (must show DirectInput8Create) ===
dumpbin /exports dinput8.dll | findstr DirectInput8Create

echo.
echo Done. Now copy dinput8.dll AND "%SDL2%\lib\x86\SDL2.dll" next to
echo CoCMainWin32.exe (the ...\Engine\ folder).
:end
