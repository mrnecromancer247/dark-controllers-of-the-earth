@echo off
REM ============================================================================
REM  package_release.bat  -  build dinput8.dll (x86) and zip the release
REM  Run from the repo root in the "x86 Native Tools Command Prompt for VS".
REM  Adjust VER and SDL2 below if needed.
REM ============================================================================
setlocal
set "VER=1.0"
set "SDL2=D:\Dev\SDL2-2.32.10"
set "ROOT=%~dp0"
set "STAGE=%ROOT%release\DarkControllersOfTheEarth-v%VER%"
set "ZIP=%ROOT%release\DarkControllersOfTheEarth-v%VER%.zip"

echo.
echo [1/3] Building dinput8.dll (x86) ...
pushd "%ROOT%src" || (echo Cannot find src\ & exit /b 1)
call build_msvc.bat
popd
if not exist "%ROOT%src\dinput8.dll" (
  echo.
  echo  BUILD FAILED - dinput8.dll was not produced.
  echo  Make sure you are in the x86 Native Tools Command Prompt.
  exit /b 1
)

echo.
echo [2/3] Staging files ...
if exist "%STAGE%" rmdir /s /q "%STAGE%"
mkdir "%STAGE%"
copy /y "%ROOT%src\dinput8.dll"        "%STAGE%\" >nul || goto :fail
copy /y "%SDL2%\lib\x86\SDL2.dll"      "%STAGE%\" >nul || goto :fail
copy /y "%ROOT%gamepad.ini"            "%STAGE%\" >nul || goto :fail
copy /y "%ROOT%readme.txt"             "%STAGE%\" >nul || goto :fail
copy /y "%ROOT%controller_layout.jpg"  "%STAGE%\" >nul

echo.
echo [3/3] Zipping ...
if exist "%ZIP%" del /q "%ZIP%"
powershell -NoProfile -Command "Compress-Archive -Force -Path '%STAGE%\*' -DestinationPath '%ZIP%'"

echo.
echo  Done:  %ZIP%
echo  Contents:
dir /b "%STAGE%"
endlocal
exit /b 0

:fail
echo.
echo  Staging failed - check the SDL2 path (%SDL2%\lib\x86\SDL2.dll) and file names.
exit /b 1
