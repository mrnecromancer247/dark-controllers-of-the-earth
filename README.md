# Dark Controllers of the Earth

*Full gamepad support for Call of Cthulhu: Dark Corners of the Earth.*

**Dark Controllers of the Earth** is a mod that adds full gamepad support to **Call of
Cthulhu: Dark Corners of the Earth**. The game was originally released on the original Xbox
before being ported to PC, so the goal of this project was to recreate an experience as
close to the original console version as possible.

Unfortunately, the PC version has no native controller support. To work around this, the
mod emulates keyboard and mouse input through **DirectInput8**, using an **SDL2**
compatibility layer. It works with **both the Steam and GOG releases** of the game. Most
modern controllers are supported, including Xbox 360, Xbox One, Xbox Series X|S, DualShock
4, DualSense, Nintendo Switch Pro Controller, and 8BitDo pads (wired or wireless).

---

## Quick Start

1. Download the latest release from GitHub.
2. Extract **`SDL2.dll`**, **`dinput8.dll`**, and **`gamepad.ini`** into the game's
   **`Engine`** folder (the one containing `CoCMainWin32.exe`).
3. If you use **ThirteenAG's Widescreen Fix**, rename **`dinput8.dll`** to
   **`dinput8Hooked.dll`** before copying it into `Engine` (the widescreen fix's loader
   will chain to it automatically).
4. **Disable Steam Input** for *Call of Cthulhu: Dark Corners of the Earth* — it interferes
   with the mod.
5. Launch the game. Controller support should now be active.
6. In-game, restore the control settings to **Defaults** (the mod is built around the
   default key layout).

---

## Configuration

All settings live in **`gamepad.ini`** next to the DLL. Edit and relaunch — no rebuild
needed. Choose the active layout under `[General]` with `Profile=1/2/3`:

- **Preset 1 — `XboxOriginal`** — based on the original Xbox version (**A = Use**,
  **X = Jump**, **Y = Reload**).
- **Preset 2 — `Modern`** — modern shooter layout (**A = Jump**, **X = Reload**,
  **Y = Use**).
- **Preset 3 — `Custom`** — a fully customizable layout you can edit to taste.

Global settings under `[Settings]`:

| Key | Meaning |
|-----|---------|
| `LookSensX` / `LookSensY` | Right-stick look speed (horizontal / vertical). |
| `AimSensScale` | Look-speed multiplier while aiming. Default **0.35** (aim = 35% of normal). Set `1.0` to disable. |
| `InvertY` | `1` to invert vertical look. |
| `DeadzoneL` / `DeadzoneR` | Analog-stick dead zones, raw `0..32767`. |
| `WalkThreshold` | Stick tilt needed to "press" a movement key (`0..1`). |
| `TriggerThreshold` | Trigger pull needed to fire its binding (`0..1`). |

Each pad input can be bound to one or more comma-separated targets: keyboard keys,
`mouse1`/`mouse2`/`mouse3`, `wheelup`/`wheeldown` (one notch per press), or `none`.
Listing several makes the button fire all of them, e.g. `A=s, enter` does the in-game
action **and** confirms menus.

---

## Controller layout (Preset 1 — `XboxOriginal`)

![Controller layout](controller_layout.jpg)

**Sticks**

| Input | Action |
|-------|--------|
| Left Stick | Movement / Menu Navigation |
| Left Stick Click (LS) | None |
| Right Stick | Camera |
| Right Stick Click (RS) | Sneak |

**Triggers & bumpers**

| Input | Action |
|-------|--------|
| LT | Aim (Mouse2) |
| RT | Fire (Mouse1) |
| LB | Quick Heal |
| RB | Inventory |

**Face buttons**

| Input | Action |
|-------|--------|
| A | Action / Use (+ confirm in menus) |
| B | Crouch |
| X | Jump |
| Y | Reload |

**D-pad**

| Input | Action |
|-------|--------|
| D-pad Up | Next weapon (wheel up) (+ menu up) |
| D-pad Down | Ready / holster weapon (+ menu down) |
| D-pad Left | Lean Left (+ menu left) |
| D-pad Right | Lean Right (+ menu right) |

**System**

| Input | Action |
|-------|--------|
| Start | Pause / (+ back in menu / inventory) |
| Back | Skip Scene (Backspace) |

---

## Controller-specific differences

A few things work differently from the Xbox original, by necessity:

**Sneak.** On Xbox, clicking the right stick puts Jack into a special sneak stance where he
can't move normally — only lean left/right, crouch lower, and peek from cover. On PC, Sneak
just makes him walk slowly, and leaning is the separate **Q**/**E** keys. Here, **Lean
Left/Right** sit on the **D-pad** left/right.

**Weapon switching.** Xbox cycles weapons with D-pad left/right; the PC version hardcodes
weapon switching to the mouse wheel. To keep it natural on a pad, **D-pad Up** cycles to the
next weapon and **D-pad Down** draws/holsters the current one.

**Menus.** Both the left stick and the D-pad navigate menus, the inventory, and Jack's
journal. Unlike the Xbox version (which shows contextual **A = Confirm** / **B = Back**), the
PC version only uses **A** to confirm — going back is on the **Start** button.

---

## Notes & quirks

These come from the way controller support is injected:

- **Options sliders.** Because **D-pad Up** is mapped to **Mouse Wheel Up**, using it in the
  options menu on a setting with an adjustable value (Brightness, Controller Sensitivity,
  Sound Volume…) will increase that value as if you scrolled the wheel. Just use the **left
  stick** to navigate those screens.
- **Death / load screens.** The **Right Trigger** acts as the left mouse button and the
  **Right Stick** moves the cursor in menus. In a few spots — for example after the
  character dies — pressing **A** on **Continue** or **Load Game** won't register. There,
  move the cursor onto the option with the right stick and press the **Right Trigger**.
- **Aim sensitivity needs Hold, not Toggle.** The aim-sensitivity feature (below) only works
  if the game's aiming mode is set to **Hold** rather than **Toggle**.

---

## Aim sensitivity

The original Xbox version had two separate look-sensitivity settings — one for normal camera
movement and one for aiming down the iron sights. The PC version exposes only a single
global mouse sensitivity, which isn't ideal for a controller.

To fix this, the mod includes an **aim-sensitivity multiplier** that automatically lowers
look speed while you're aiming (holding the **Left Trigger**). It defaults to **0.35** (aim
= 35% of normal). Change it — or disable it with `1.0` — via `AimSensScale` in `gamepad.ini`.
This works because the mod presses the aim button itself, so it always knows when you're
aiming; it requires the in-game aim mode to be **Hold**.

---

## Building from source

You need MSVC (x86 toolset), the Windows SDK (`dinput.h`, `dxguid.lib`), and SDL2
**development** libraries for VC (x86). From the **x86 Native Tools Command Prompt for VS**:

```bat
cd /d <path-to-source>
set "SDL2=<path-to-SDL2>"
cl /nologo /LD /O2 /MD /EHsc dinput8_proxy_sdl.cpp ^
   /I "%SDL2%\include" ^
   /link /DEF:dinput8.def "%SDL2%\lib\x86\SDL2.lib" dxguid.lib user32.lib ^
   /MACHINE:X86 /OUT:dinput8.dll
```

(or run `build_msvc.bat` after setting the `SDL2` path inside it). This is a 32-bit game, so
build **x86** and ship `dinput8.dll` together with the x86 `SDL2.dll`.

---

## Known limitations

- **Movement is digital** — keyboard injection is on/off, so the left stick can't do analog
  walk speed.
- **No in-game controller glyphs** — the game's button prompts are gated behind its own
  native controller detection, which the mod bypasses, so prompts stay in mouse/keyboard
  wording.

These are inherent to the input-injection approach.

---

## Stability tip

The mod only adds input; it doesn't touch the game's well-known stability quirks. For a
smooth run, cap the game to **60 FPS** (it's unstable above that), use the GOG release or
the modern-OS shader fix, and consider the unofficial **DCoTEPatch**. Graphics wrappers
(DXVK / dgVoodoo2) live in `d3d9.dll` and don't interfere with this mod.

---

## Credits

- Built by **mrnecromancer247**.
- Uses **[SDL2](https://www.libsdl.org/)** (zlib license).
- Designed to chain cleanly with **ThirteenAG's Widescreen Fixes Pack**.

## License

MIT — see `LICENSE`.
