## Dark Controllers of the Earth v1.0

Full gamepad support for **Call of Cthulhu: Dark Corners of the Earth**, recreating an
experience as close to the original Xbox version as possible. The PC port has no native
controller support, so the mod emulates keyboard + mouse input through DirectInput8 using
an SDL2 compatibility layer.

Most modern controllers are supported: Xbox 360 / One / Series X|S, DualShock 4, DualSense,
Nintendo Switch Pro Controller, and 8BitDo.

### Features
- Full controller mapping — sticks, triggers, bumpers, face buttons, d-pad.
- Separate **aim sensitivity** that slows the camera while aiming (like the Xbox version).
- Weapon cycling on the d-pad (next weapon / draw–holster).
- Menu navigation with both the left stick and the d-pad.
- Three layout presets (XboxOriginal / Modern / Custom) and a fully editable `gamepad.ini`.
- Coexists with ThirteenAG's Widescreen Fix.

### Installation
1. Extract `SDL2.dll`, `dinput8.dll`, and `gamepad.ini` into the game's **`Engine`** folder.
2. Using ThirteenAG's Widescreen Fix? Rename `dinput8.dll` to `dinput8Hooked.dll` first.
3. Disable **Steam Input** for the game.
4. Launch, then restore the in-game controls to **Defaults**.

Full instructions and the control layout are in `readme.txt`.

### Notes
- On the options/sliders screen, navigate with the left stick (d-pad Up carries the
  weapon-cycle wheel).
- Aim sensitivity requires the in-game aim mode set to **Hold**, not Toggle.
- This mod only adds input; for smooth performance cap the game to 60 FPS and use the GOG
  release or the modern-OS shader fix.
