#!/usr/bin/env bash
# =====================================================================
#  Build dinput8.dll (CoC gamepad hook, SDL edition) with MinGW.
#
#  IMPORTANT: run this in the MSYS2 *MINGW32* shell (32-bit), NOT
#  MINGW64/UCRT64 -- the game is 32-bit.
#
#  One-time setup (in the MINGW32 shell):
#     pacman -S mingw-w64-i686-gcc mingw-w64-i686-SDL2 mingw-w64-i686-pkgconf
#
#  Then, from the folder containing the .cpp and .def:
#     ./build_mingw.sh
# =====================================================================
set -e

g++ -O2 -shared -o dinput8.dll \
    dinput8_proxy_sdl.cpp dinput8.def \
    $(pkg-config --cflags --libs sdl2) \
    -ldxguid -luser32 \
    -static-libgcc -static-libstdc++ \
    -Wl,--enable-stdcall-fixup

echo
echo "=== checking export (must show DirectInput8Create, undecorated) ==="
objdump -p dinput8.dll | grep -i DirectInput8Create \
    || echo "!! EXPORT MISSING -- the game won't load the DLL"

echo
echo "Done. Now copy dinput8.dll AND the 32-bit SDL2.dll next to"
echo "CoCMainWin32.exe (the ...\\Engine\\ folder)."
