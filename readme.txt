==============================================================================
 DARK CONTROLLERS OF THE EARTH
 Full gamepad support for Call of Cthulhu: Dark Corners of the Earth
==============================================================================

Dark Controllers of the Earth is a mod that adds full gamepad support to
Call of Cthulhu: Dark Corners of the Earth. The game was originally an Xbox
title before being ported to PC, so the goal was to recreate an experience as
close to the original console version as possible.

The PC version has no native controller support, so the mod emulates keyboard
and mouse input through DirectInput8 using an SDL2 compatibility layer. It works
with both the Steam and GOG releases of the game. Most modern controllers are
supported: Xbox 360, Xbox One, Xbox Series X|S, DualShock 4, DualSense,
Nintendo Switch Pro Controller, and 8BitDo.


------------------------------------------------------------------------------
 QUICK START
------------------------------------------------------------------------------

1. Extract SDL2.dll, dinput8.dll and gamepad.ini into the game's "Engine"
   folder (the one containing CoCMainWin32.exe).

2. If you use ThirteenAG's Widescreen Fix, rename dinput8.dll to
   dinput8Hooked.dll before copying it into Engine. The widescreen fix's
   loader will chain to it automatically.

3. Disable Steam Input for the game - it interferes with the mod.

4. Launch the game. Controller support should now be active.

5. In-game, restore the control settings to Defaults. The mod is built around
   the default key layout.


------------------------------------------------------------------------------
 CONFIGURATION (gamepad.ini)
------------------------------------------------------------------------------

Edit gamepad.ini next to the DLL and relaunch - no rebuild needed.
Pick the active layout under [General] with Profile=1, 2 or 3:

  Preset 1 - XboxOriginal : faithful to Xbox (A = Use, X = Jump, Y = Reload)
  Preset 2 - Modern       : modern layout   (A = Jump, X = Reload, Y = Use)
  Preset 3 - Custom       : fully editable, remap to taste

[Settings]:
  LookSensX / LookSensY  - right-stick look speed (horizontal / vertical)
  AimSensScale           - look multiplier while aiming. Default 0.35
                           (aim = 35% of normal). Set 1.0 to disable.
  InvertY                - 1 to invert vertical look
  DeadzoneL / DeadzoneR  - analog stick dead zones, raw 0..32767
  WalkThreshold          - stick tilt needed to "press" a movement key (0..1)
  TriggerThreshold       - trigger pull needed to fire its binding (0..1)

Bindings accept one or more comma-separated targets: keyboard keys,
mouse1/mouse2/mouse3, wheelup/wheeldown (one notch per press), or none.
Listing several fires all of them (e.g. A=s, enter does the action AND
confirms menus).


------------------------------------------------------------------------------
 CONTROLLER LAYOUT (Preset 1 - XboxOriginal)
------------------------------------------------------------------------------

STICKS
  Left Stick ............... Movement / Menu Navigation
  Left Stick Click (LS) .... None
  Right Stick .............. Camera
  Right Stick Click (RS) ... Sneak

TRIGGERS & BUMPERS
  LT ....................... Aim (Mouse2)
  RT ....................... Fire (Mouse1)
  LB ....................... Quick Heal
  RB ....................... Inventory

FACE BUTTONS
  A ........................ Action / Use (+ confirm in menus)
  B ........................ Crouch
  X ........................ Jump
  Y ........................ Reload

D-PAD
  D-pad Up ................. Next weapon (wheel up) (+ menu up)
  D-pad Down ............... Ready / holster weapon (+ menu down)
  D-pad Left ............... Lean Left (+ menu left)
  D-pad Right .............. Lean Right (+ menu right)

SYSTEM
  Start .................... Pause / (+ back in menu / inventory)
  Back ..................... Skip Scene (Backspace)


------------------------------------------------------------------------------
 CONTROLLER-SPECIFIC DIFFERENCES
------------------------------------------------------------------------------

SNEAK
  On Xbox, clicking the right stick puts Jack into a special stance where he
  can't move - only lean, crouch lower and peek from cover. On PC, Sneak just
  makes him walk slowly, and leaning is the separate Q/E keys. Here, Lean
  Left/Right are on the D-pad.

WEAPON SWITCHING
  Xbox cycles weapons with D-pad left/right; PC hardcodes weapon switching to
  the mouse wheel. To keep it natural, D-pad Up cycles to the next weapon and
  D-pad Down draws/holsters the current one.

MENUS
  Both the left stick and the D-pad navigate menus, inventory and the journal.
  Unlike Xbox (contextual A = Confirm / B = Back), the PC version uses A only
  for confirm; going back is on the Start button.


------------------------------------------------------------------------------
 NOTES & QUIRKS
------------------------------------------------------------------------------

- OPTIONS SLIDERS: D-pad Up is mapped to Mouse Wheel Up, so on a setting with
  an adjustable value (Brightness, Controller Sensitivity, Sound Volume) it
  will raise the value as if you scrolled the wheel. Use the left stick to
  navigate those screens.

- DEATH / LOAD SCREENS: Right Trigger acts as the left mouse button and the
  Right Stick moves the cursor in menus. In a few spots (e.g. after the
  character dies) pressing A on Continue or Load Game won't register - move
  the cursor onto the option with the right stick and press the Right Trigger.

- AIM SENSITIVITY needs the in-game aim mode set to HOLD, not Toggle.


------------------------------------------------------------------------------
 AIM SENSITIVITY
------------------------------------------------------------------------------

The Xbox version had two separate look-sensitivity settings - one for normal
camera movement and one for aiming down the sights. The PC version has only a
single global mouse sensitivity. The mod adds an aim-sensitivity multiplier
that automatically lowers look speed while aiming (holding Left Trigger).
Default 0.35 (aim = 35% of normal). Change or disable it (1.0) via
AimSensScale in gamepad.ini. Requires the in-game aim mode set to Hold.


------------------------------------------------------------------------------
 KNOWN LIMITATIONS
------------------------------------------------------------------------------

- Movement is digital (on/off), so no analog walk speed from the left stick.
- No in-game controller glyphs - prompts stay in mouse/keyboard wording,
  because the game's glyph system depends on its own controller detection,
  which the mod bypasses.


------------------------------------------------------------------------------
 STABILITY TIP
------------------------------------------------------------------------------

The mod only adds input. For a smooth run, cap the game to 60 FPS (it is
unstable above that), use the GOG release or the modern-OS shader fix, and
consider the unofficial DCoTEPatch. Graphics wrappers (DXVK / dgVoodoo2) live
in d3d9.dll and don't interfere with this mod.


------------------------------------------------------------------------------
 CREDITS
------------------------------------------------------------------------------

Built by mrnecromancer247.
Uses SDL2 (https://www.libsdl.org/) - zlib license.
Designed to chain cleanly with ThirteenAG's Widescreen Fixes Pack.

License: MIT.
==============================================================================
