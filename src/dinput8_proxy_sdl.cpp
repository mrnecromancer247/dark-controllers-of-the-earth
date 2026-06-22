// =============================================================================
//  Call of Cthulhu: Dark Corners of the Earth  ---  gamepad hook (SDL edition)
//  dinput8.dll proxy wrapper (32-bit / x86)  +  SDL2 GameController input source
//
//  All settings live in "gamepad.ini" next to this DLL (auto-created on first
//  launch). It holds three switchable button profiles -- XboxOriginal, Modern,
//  Custom -- selected via [General] Profile=1/2/3. Edit + relaunch, no rebuild.
//
//  No game files are modified. Pure input injection for controller support.
// =============================================================================

#define WIN32_LEAN_AND_MEAN
#define DIRECTINPUT_VERSION 0x0800
#define SDL_MAIN_HANDLED
#include <windows.h>
#include <dinput.h>
#include <SDL.h>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <cstdlib>

// ============================ configuration ==================================

enum BindKind { B_NONE, B_KEY, B_MOUSE, B_WHEEL };
struct Target { BindKind kind; int code; };   // code: DIK scancode / mouse btn 0..3 / wheel +-120
struct Bind   { int n; Target t[4]; };         // up to 4 keys per pad input (comma list)

struct Config {
    float lookX, lookY, dzL, dzR, walkTh, trigTh, aimScale;
    int   invertY;
    Bind  fwd, back, sl, sr;          // left stick: forward/back/strafe L/R
    Bind  a, b, x, y;                 // face buttons
    Bind  lb, rb, l3, r3;             // bumpers / stick clicks
    Bind  du, dd, dl, dr;             // d-pad up/down/left/right
    Bind  start, sel;                 // Start / Back buttons
    Bind  lt, rt;                     // triggers
};
static Config g;

static const char* DEFAULT_INI =
R"INI(; ============================================================================
; Call of Cthulhu: Dark Corners of the Earth -- gamepad hook config
; Edit values and relaunch the game. No recompile needed.
;
; Key names: a-z, 0-9, space, enter, escape, tab, backspace,
;   shift, ctrl, alt, up, down, left, right, f1-f12,
;   comma, period, minus, equals, lbracket, rbracket, semicolon,
;   slash, backslash, grave, apostrophe, capslock, numpad0-numpad9.
; Mouse:  mouse1 (left / Fire), mouse2 (right / Aim), mouse3 (middle).
; Wheel:  wheelup (next weapon), wheeldown (previous weapon) -- one notch per press.
; Use 'none' to disable a binding.
; You can list SEVERAL keys separated by commas -- the button fires all of them.
;   e.g.  A=x, enter   makes A do the game action AND confirm in menus.
;   Both the LEFT STICK and the D-PAD navigate menus (they send the arrow keys)
;   and A sends Enter to confirm. Use whichever you like. One catch: on the
;   slider/options screen the d-pad Up also nudges the value (it carries the
;   weapon-cycle wheel), so on that screen nudge Up with the stick instead.
; ============================================================================

[General]
; Active button profile: 1 = XboxOriginal, 2 = Modern, 3 = Custom
Profile=1

[Settings]
LookSensX=10.0          ; right-stick horizontal look speed
LookSensY=6.0           ; right-stick vertical look speed
InvertY=0               ; 1 = invert vertical look
DeadzoneL=5000          ; left  stick deadzone (raw 0..32767)
DeadzoneR=2500          ; right stick deadzone
WalkThreshold=0.40      ; left-stick tilt needed to "press" a movement key (0..1)
TriggerThreshold=0.20   ; trigger pull needed to fire the binding (0..1)
AimSensScale=0.35       ; look-speed multiplier while Aim (LT) is held; 1.0 = same as normal

; ---- Profile 1: faithful to the Xbox manual (A=Use, X=Jump, Y=Reload) ----
[XboxOriginal]
Forward=w, up           ; move / menu up
Backward=x, down        ; move / menu down
StrafeLeft=a, left      ; move / menu left
StrafeRight=d, right    ; move / menu right
A=s, enter              ; Action / Use   (+ confirm in menus)
B=c                     ; Crouch
X=space                 ; Jump
Y=r                     ; Reload
LB=h                    ; Quick Heal
RB=i                    ; Inventory
L3=none                 ; free -- set to 'wheeldown' to enable previous-weapon cycle
R3=shift                ; Sneak
DPadUp=wheelup, up      ; next weapon (wheel up)   (+ menu up)
DPadDown=z, down        ; ready / holster weapon   (+ menu down)
DPadLeft=q, left        ; Lean Left   (+ menu left)
DPadRight=e, right      ; Lean Right  (+ menu right)
Start=escape            ; Pause / In-Game Menu / back
Back=backspace          ; Skip Scene
LT=mouse2               ; Aim
RT=mouse1               ; Fire

; ---- Profile 2: modern shooter layout (A=Jump, X=Reload, Y=Use) ----
[Modern]
Forward=w, up           ; move / menu up
Backward=x, down        ; move / menu down
StrafeLeft=a, left      ; move / menu left
StrafeRight=d, right    ; move / menu right
A=space, enter          ; Jump   (+ confirm in menus)
B=c                     ; Crouch
X=r                     ; Reload
Y=s                     ; Action / Use
LB=h                    ; Quick Heal
RB=i                    ; Inventory
L3=shift                ; Sneak
R3=none                 ; free -- set to 'wheeldown' to enable previous-weapon cycle
DPadUp=wheelup, up      ; next weapon (wheel up)   (+ menu up)
DPadDown=z, down        ; ready / holster weapon   (+ menu down)
DPadLeft=q, left        ; Lean Left   (+ menu left)
DPadRight=e, right      ; Lean Right  (+ menu right)
Start=escape            ; Pause / In-Game Menu / back
Back=backspace          ; Skip Scene
LT=mouse2               ; Aim
RT=mouse1               ; Fire

; ---- Profile 3: your own layout. Copy of XboxOriginal -- change anything, ----
; ---- then set Profile=3 above. Every pad input is free to remap.     ----
[Custom]
Forward=w, up           ; move / menu up
Backward=x, down        ; move / menu down
StrafeLeft=a, left      ; move / menu left
StrafeRight=d, right    ; move / menu right
A=s, enter
B=c
X=space
Y=r
LB=h
RB=i
L3=none                 ; free -- set to 'wheeldown' to enable previous-weapon cycle
R3=shift
DPadUp=wheelup, up
DPadDown=z, down
DPadLeft=q, left
DPadRight=e, right
Start=escape
Back=backspace
LT=mouse2
RT=mouse1
)INI";

// ----------------------------- key name table -------------------------------
struct KN { const char* name; int dik; };
static const KN kKeys[] = {
    {"a",DIK_A},{"b",DIK_B},{"c",DIK_C},{"d",DIK_D},{"e",DIK_E},{"f",DIK_F},
    {"g",DIK_G},{"h",DIK_H},{"i",DIK_I},{"j",DIK_J},{"k",DIK_K},{"l",DIK_L},
    {"m",DIK_M},{"n",DIK_N},{"o",DIK_O},{"p",DIK_P},{"q",DIK_Q},{"r",DIK_R},
    {"s",DIK_S},{"t",DIK_T},{"u",DIK_U},{"v",DIK_V},{"w",DIK_W},{"x",DIK_X},
    {"y",DIK_Y},{"z",DIK_Z},
    {"0",DIK_0},{"1",DIK_1},{"2",DIK_2},{"3",DIK_3},{"4",DIK_4},
    {"5",DIK_5},{"6",DIK_6},{"7",DIK_7},{"8",DIK_8},{"9",DIK_9},
    {"space",DIK_SPACE},{"enter",DIK_RETURN},{"return",DIK_RETURN},
    {"escape",DIK_ESCAPE},{"esc",DIK_ESCAPE},{"tab",DIK_TAB},
    {"backspace",DIK_BACK},{"back",DIK_BACK},
    {"shift",DIK_LSHIFT},{"lshift",DIK_LSHIFT},{"rshift",DIK_RSHIFT},
    {"ctrl",DIK_LCONTROL},{"lctrl",DIK_LCONTROL},{"lcontrol",DIK_LCONTROL},
    {"rctrl",DIK_RCONTROL},{"rcontrol",DIK_RCONTROL},
    {"alt",DIK_LMENU},{"lalt",DIK_LMENU},{"ralt",DIK_RMENU},
    {"up",DIK_UP},{"down",DIK_DOWN},{"left",DIK_LEFT},{"right",DIK_RIGHT},
    {"f1",DIK_F1},{"f2",DIK_F2},{"f3",DIK_F3},{"f4",DIK_F4},{"f5",DIK_F5},
    {"f6",DIK_F6},{"f7",DIK_F7},{"f8",DIK_F8},{"f9",DIK_F9},{"f10",DIK_F10},
    {"f11",DIK_F11},{"f12",DIK_F12},
    {"comma",DIK_COMMA},{"period",DIK_PERIOD},{"minus",DIK_MINUS},
    {"equals",DIK_EQUALS},{"lbracket",DIK_LBRACKET},{"rbracket",DIK_RBRACKET},
    {"semicolon",DIK_SEMICOLON},{"slash",DIK_SLASH},{"backslash",DIK_BACKSLASH},
    {"grave",DIK_GRAVE},{"apostrophe",DIK_APOSTROPHE},{"capslock",DIK_CAPITAL},
    {"numpad0",DIK_NUMPAD0},{"numpad1",DIK_NUMPAD1},{"numpad2",DIK_NUMPAD2},
    {"numpad3",DIK_NUMPAD3},{"numpad4",DIK_NUMPAD4},{"numpad5",DIK_NUMPAD5},
    {"numpad6",DIK_NUMPAD6},{"numpad7",DIK_NUMPAD7},{"numpad8",DIK_NUMPAD8},
    {"numpad9",DIK_NUMPAD9},
};

static int KeyNameToDIK(const char* s)
{
    for (const KN& k : kKeys)
        if (!strcmp(s, k.name)) return k.dik;
    return -1;
}

static Target ParseOne(const char* in)
{
    char t[64]; int n = 0;
    for (; in[n] && n < 63; ++n) t[n] = (char)tolower((unsigned char)in[n]);
    t[n] = 0;
    char* p = t;                              // trim
    while (*p == ' ' || *p == '\t') ++p;
    int e = (int)strlen(p);
    while (e > 0 && (p[e-1] == ' ' || p[e-1] == '\t' || p[e-1] == '\r')) p[--e] = 0;

    Target none = { B_NONE, 0 };
    if (!*p || !strcmp(p, "none")) return none;
    if (!strcmp(p,"mouse1") || !strcmp(p,"lmb") || !strcmp(p,"fire")) { Target r={B_MOUSE,0}; return r; }
    if (!strcmp(p,"mouse2") || !strcmp(p,"rmb") || !strcmp(p,"aim"))  { Target r={B_MOUSE,1}; return r; }
    if (!strcmp(p,"mouse3") || !strcmp(p,"mmb"))                      { Target r={B_MOUSE,2}; return r; }
    if (!strcmp(p,"wheelup")   || !strcmp(p,"mwheelup")   || !strcmp(p,"wheel+")) { Target r={B_WHEEL, 120}; return r; }
    if (!strcmp(p,"wheeldown") || !strcmp(p,"mwheeldown") || !strcmp(p,"wheel-")) { Target r={B_WHEEL,-120}; return r; }
    int dik = KeyNameToDIK(p);
    if (dik >= 0) { Target r = { B_KEY, dik }; return r; }
    return none;
}

// Parse a comma-separated list, e.g. "x, enter" -> two targets.
static Bind ParseBind(const char* in)
{
    Bind b; b.n = 0;
    char raw[128]; int r = 0;                 // GetPrivateProfileString keeps any
    for (; in[r] && in[r] != ';' && r < 127; ++r) raw[r] = in[r];  // inline ';' comment
    raw[r] = 0;                               // -> cut it off before parsing
    const char* s = raw; char tok[64];
    while (*s && b.n < 4) {
        int k = 0;
        while (*s && *s != ',' && k < 63) tok[k++] = *s++;
        tok[k] = 0;
        if (*s == ',') ++s;
        Target t = ParseOne(tok);
        if (t.kind != B_NONE) b.t[b.n++] = t;
    }
    return b;
}

// ----------------------------- ini loading ----------------------------------
static HMODULE gSelf      = nullptr;
static bool    gCfgLoaded = false;
static char    gIni[MAX_PATH];

static float IniF(const char* sec, const char* key, float def)
{
    char dbuf[32], buf[64];
    snprintf(dbuf, sizeof(dbuf), "%g", def);
    GetPrivateProfileStringA(sec, key, dbuf, buf, sizeof(buf), gIni);
    return (float)atof(buf);
}
static Bind IniBind(const char* sec, const char* key, const char* def)
{
    char buf[64];
    GetPrivateProfileStringA(sec, key, def, buf, sizeof(buf), gIni);
    return ParseBind(buf);
}

static void ResolveProfile(char* out, int outsz)
{
    char buf[32], t[32];
    GetPrivateProfileStringA("General", "Profile", "1", buf, sizeof(buf), gIni);
    int n = 0; for (; buf[n] && n < 31; ++n) t[n] = (char)tolower((unsigned char)buf[n]);
    t[n] = 0;
    char* p = t; while (*p == ' ' || *p == '\t') ++p;
    const char* sec = "XboxOriginal";
    if      (!strcmp(p,"2") || !strcmp(p,"modern")) sec = "Modern";
    else if (!strcmp(p,"3") || !strcmp(p,"custom")) sec = "Custom";
    strncpy(out, sec, outsz); out[outsz-1] = 0;
}

static void EnsureConfig()
{
    if (gCfgLoaded) return;
    gCfgLoaded = true;

    GetModuleFileNameA(gSelf, gIni, MAX_PATH);          // path of THIS dll
    char* sl = strrchr(gIni, '\\');
    if (sl) sl[1] = 0; else gIni[0] = 0;
    strcat(gIni, "gamepad.ini");

    if (GetFileAttributesA(gIni) == INVALID_FILE_ATTRIBUTES) {   // create default
        FILE* f = fopen(gIni, "w");
        if (f) { fputs(DEFAULT_INI, f); fclose(f); }
    }

    g.lookX  = IniF("Settings", "LookSensX", 10.0f);
    g.lookY  = IniF("Settings", "LookSensY", 6.0f);
    g.invertY= GetPrivateProfileIntA("Settings", "InvertY", 0, gIni);
    g.dzL    = IniF("Settings", "DeadzoneL", 5000.0f);
    g.dzR    = IniF("Settings", "DeadzoneR", 2500.0f);
    g.walkTh = IniF("Settings", "WalkThreshold", 0.40f);
    g.trigTh = IniF("Settings", "TriggerThreshold", 0.20f);
    g.aimScale = IniF("Settings", "AimSensScale", 0.35f);

    char S[32]; ResolveProfile(S, sizeof(S));           // active profile section

    g.fwd = IniBind(S,"Forward","w, up");    g.back= IniBind(S,"Backward","x, down");
    g.sl  = IniBind(S,"StrafeLeft","a, left"); g.sr  = IniBind(S,"StrafeRight","d, right");
    g.a   = IniBind(S,"A","s");          g.b   = IniBind(S,"B","c");
    g.x   = IniBind(S,"X","space");      g.y   = IniBind(S,"Y","r");
    g.lb  = IniBind(S,"LB","h");         g.rb  = IniBind(S,"RB","i");
    g.l3  = IniBind(S,"L3","none")  ;    g.r3  = IniBind(S,"R3","shift");
    g.du  = IniBind(S,"DPadUp","wheelup, up");    g.dd  = IniBind(S,"DPadDown","z, down");
    g.dl  = IniBind(S,"DPadLeft","q, left");      g.dr  = IniBind(S,"DPadRight","e, right");
    g.start=IniBind(S,"Start","escape"); g.sel = IniBind(S,"Back","backspace");
    g.lt  = IniBind(S,"LT","mouse2");    g.rt  = IniBind(S,"RT","mouse1");
}

// ============================ SDL input source ===============================
struct PadState {
    float lx, ly, rx, ry, lt, rt;
    bool  a, b, x, y, lb, rb, ls, rs, start, back, up, down, left, right, valid;
};

static SDL_GameController* gPad      = nullptr;
static int                 gSdlState = 0;   // 0 untried, 1 ready, -1 failed

static float Norm(float v, float dz)
{
    if (v >  dz) { float f = (v - dz) / (32767.0f - dz); return f > 1.0f ? 1.0f : f; }
    if (v < -dz) { float f = (v + dz) / (32767.0f - dz); return f < -1.0f ? -1.0f : f; }
    return 0.0f;
}

static void EnsureSDL()
{
    if (gSdlState) return;
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) != 0) { gSdlState = -1; return; }
    for (int i = 0; i < SDL_NumJoysticks(); ++i)
        if (SDL_IsGameController(i)) { gPad = SDL_GameControllerOpen(i); if (gPad) break; }
    gSdlState = 1;
}

static void PumpSDL()
{
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_CONTROLLERDEVICEADDED) {
            if (!gPad) gPad = SDL_GameControllerOpen(e.cdevice.which);
        } else if (e.type == SDL_CONTROLLERDEVICEREMOVED) {
            if (gPad) {
                SDL_Joystick* js = SDL_GameControllerGetJoystick(gPad);
                if (js && SDL_JoystickInstanceID(js) == e.cdevice.which) {
                    SDL_GameControllerClose(gPad); gPad = nullptr;
                }
            }
        }
    }
}

static bool GetPad(PadState& p)
{
    EnsureConfig();
    p = PadState{};
    EnsureSDL();
    if (gSdlState != 1) return false;
    PumpSDL();
    if (!gPad) return false;

    auto ax = [&](SDL_GameControllerAxis a){ return (float)SDL_GameControllerGetAxis(gPad, a); };
    auto bt = [&](SDL_GameControllerButton b){ return SDL_GameControllerGetButton(gPad, b) != 0; };

    p.lx =  Norm( ax(SDL_CONTROLLER_AXIS_LEFTX),  g.dzL);
    p.ly =  Norm(-ax(SDL_CONTROLLER_AXIS_LEFTY),  g.dzL);   // SDL Y is +down
    p.rx =  Norm( ax(SDL_CONTROLLER_AXIS_RIGHTX), g.dzR);
    p.ry =  Norm(-ax(SDL_CONTROLLER_AXIS_RIGHTY), g.dzR);
    p.lt =  ax(SDL_CONTROLLER_AXIS_TRIGGERLEFT)  / 32767.0f;
    p.rt =  ax(SDL_CONTROLLER_AXIS_TRIGGERRIGHT) / 32767.0f;

    p.a = bt(SDL_CONTROLLER_BUTTON_A);  p.b = bt(SDL_CONTROLLER_BUTTON_B);
    p.x = bt(SDL_CONTROLLER_BUTTON_X);  p.y = bt(SDL_CONTROLLER_BUTTON_Y);
    p.lb = bt(SDL_CONTROLLER_BUTTON_LEFTSHOULDER);
    p.rb = bt(SDL_CONTROLLER_BUTTON_RIGHTSHOULDER);
    p.ls = bt(SDL_CONTROLLER_BUTTON_LEFTSTICK);
    p.rs = bt(SDL_CONTROLLER_BUTTON_RIGHTSTICK);
    p.start = bt(SDL_CONTROLLER_BUTTON_START);
    p.back  = bt(SDL_CONTROLLER_BUTTON_BACK);
    p.up    = bt(SDL_CONTROLLER_BUTTON_DPAD_UP);
    p.down  = bt(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
    p.left  = bt(SDL_CONTROLLER_BUTTON_DPAD_LEFT);
    p.right = bt(SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
    p.valid = true;
    return true;
}

// ----------------------------- injection -------------------------------------
static void ApplyKey(BYTE* keys, const Bind& b, bool on)
{
    if (!on) return;
    for (int i = 0; i < b.n; ++i)
        if (b.t[i].kind == B_KEY) keys[b.t[i].code] = 0x80;
}
static void ApplyMouseBtn(DIMOUSESTATE* m, const Bind& b, bool on)
{
    if (!on) return;
    for (int i = 0; i < b.n; ++i)
        if (b.t[i].kind == B_MOUSE && b.t[i].code >= 0 && b.t[i].code < 4)
            m->rgbButtons[b.t[i].code] = 0x80;
}
// Wheel is EDGE-triggered: one notch per press (so weapon cycling steps once).
static void ApplyWheel(DIMOUSESTATE* m, const Bind& b, bool now, bool prev)
{
    if (!(now && !prev)) return;
    for (int i = 0; i < b.n; ++i)
        if (b.t[i].kind == B_WHEEL) m->lZ += b.t[i].code;   // code = +120 / -120
}

// One table of every pad control with its current + previous pressed state,
// shared by keyboard / mouse-button / wheel passes.
struct CtrlState { const Bind* b; bool now, prev; };

static int BuildCtrls(const PadState& p, const PadState& q, CtrlState* c)
{
    int n = 0;
    auto add = [&](const Bind& bind, bool now, bool prev) { c[n].b = &bind; c[n].now = now; c[n].prev = prev; ++n; };
    add(g.fwd,  p.ly >  g.walkTh, q.ly >  g.walkTh);
    add(g.back, p.ly < -g.walkTh, q.ly < -g.walkTh);
    add(g.sl,   p.lx < -g.walkTh, q.lx < -g.walkTh);
    add(g.sr,   p.lx >  g.walkTh, q.lx >  g.walkTh);
    add(g.a, p.a, q.a);   add(g.b, p.b, q.b);   add(g.x, p.x, q.x);   add(g.y, p.y, q.y);
    add(g.lb, p.lb, q.lb); add(g.rb, p.rb, q.rb);
    add(g.l3, p.ls, q.ls); add(g.r3, p.rs, q.rs);
    add(g.du, p.up, q.up); add(g.dd, p.down, q.down);
    add(g.dl, p.left, q.left); add(g.dr, p.right, q.right);
    add(g.start, p.start, q.start); add(g.sel, p.back, q.back);
    add(g.lt, p.lt > g.trigTh, q.lt > g.trigTh);
    add(g.rt, p.rt > g.trigTh, q.rt > g.trigTh);
    return n;
}

static void InjectKeyboard(BYTE* keys)
{
    PadState p; if (!GetPad(p)) return;
    CtrlState c[24]; int n = BuildCtrls(p, p, c);          // prev unused for keys
    for (int i = 0; i < n; ++i) ApplyKey(keys, *c[i].b, c[i].now);
}

static PadState gPrev;                                     // last poll, for wheel edges

static void InjectMouse(DIMOUSESTATE* m)
{
    PadState p; if (!GetPad(p)) return;

    CtrlState c[24]; int n = BuildCtrls(p, gPrev, c);

    // "Aiming" = a held control is bound to RMB (the Aim action). Since the mod
    // is the one that presses Aim, it always knows the aim state -> we can give
    // aiming its own look speed, like the Xbox Look/Aim split.
    bool aiming = false;
    for (int i = 0; i < n && !aiming; ++i)
        if (c[i].now)
            for (int j = 0; j < c[i].b->n; ++j)
                if (c[i].b->t[j].kind == B_MOUSE && c[i].b->t[j].code == 1) { aiming = true; break; }
    float s = aiming ? g.aimScale : 1.0f;

    m->lX += (LONG)(p.rx * g.lookX * s);
    m->lY += (LONG)((g.invertY ? p.ry : -p.ry) * g.lookY * s);

    for (int i = 0; i < n; ++i) {
        ApplyMouseBtn(m, *c[i].b, c[i].now);
        ApplyWheel(m, *c[i].b, c[i].now, c[i].prev);
    }
    gPrev = p;
}

// ============== dinput8 proxy + vtable hooks (unchanged) =====================
typedef HRESULT (WINAPI *DI8Create_t)(HINSTANCE, DWORD, REFIID, LPVOID*, LPUNKNOWN);
static DI8Create_t pRealDI8Create = nullptr;
static HMODULE     gRealDInput    = nullptr;   // the system dinput8.dll

static void LoadRealDInput()
{
    if (gRealDInput) return;
    wchar_t path[MAX_PATH];
    GetSystemDirectoryW(path, MAX_PATH);
    lstrcatW(path, L"\\dinput8.dll");
    gRealDInput = LoadLibraryW(path);
    if (gRealDInput)
        pRealDI8Create = (DI8Create_t)GetProcAddress(gRealDInput, "DirectInput8Create");
}

static void HookVtable(void* iface, int idx, void* hook, void** orig)
{
    void** vt = *(void***)iface;
    DWORD oldProt;
    VirtualProtect(&vt[idx], sizeof(void*), PAGE_READWRITE, &oldProt);
    *orig   = vt[idx];
    vt[idx] = hook;
    VirtualProtect(&vt[idx], sizeof(void*), oldProt, &oldProt);
}

typedef HRESULT (STDMETHODCALLTYPE *GetDeviceState_t)(IDirectInputDevice8W*, DWORD, LPVOID);
static GetDeviceState_t oGetDeviceState = nullptr;
static volatile LONG    gDevHooked      = 0;

static HRESULT STDMETHODCALLTYPE Hooked_GetDeviceState(IDirectInputDevice8W* self,
                                                       DWORD cb, LPVOID data)
{
    HRESULT hr = oGetDeviceState(self, cb, data);
    if (SUCCEEDED(hr) && data) {
        if (cb == 256) InjectKeyboard((BYTE*)data);
        else if (cb == sizeof(DIMOUSESTATE) || cb == sizeof(DIMOUSESTATE2))
            InjectMouse((DIMOUSESTATE*)data);
    }
    return hr;
}

typedef HRESULT (STDMETHODCALLTYPE *CreateDevice_t)(IDirectInput8W*, REFGUID,
                                                    LPDIRECTINPUTDEVICE8W*, LPUNKNOWN);
static CreateDevice_t oCreateDevice = nullptr;

static HRESULT STDMETHODCALLTYPE Hooked_CreateDevice(IDirectInput8W* self, REFGUID rguid,
                                                     LPDIRECTINPUTDEVICE8W* ppDev,
                                                     LPUNKNOWN pUnk)
{
    HRESULT hr = oCreateDevice(self, rguid, ppDev, pUnk);
    if (SUCCEEDED(hr) && ppDev && *ppDev) {
        bool wanted = IsEqualGUID(rguid, GUID_SysKeyboard) ||
                      IsEqualGUID(rguid, GUID_SysMouse);
        if (wanted && InterlockedCompareExchange(&gDevHooked, 1, 0) == 0)
            HookVtable(*ppDev, 9, (void*)&Hooked_GetDeviceState, (void**)&oGetDeviceState);
    }
    return hr;
}

extern "C" HRESULT WINAPI DirectInput8Create(HINSTANCE hinst, DWORD ver, REFIID riid,
                                             LPVOID* ppvOut, LPUNKNOWN pUnk)
{
    if (!pRealDI8Create) LoadRealDInput();
    if (!pRealDI8Create) return E_FAIL;
    HRESULT hr = pRealDI8Create(hinst, ver, riid, ppvOut, pUnk);
    if (SUCCEEDED(hr) && ppvOut && *ppvOut && !oCreateDevice)
        HookVtable(*ppvOut, 3, (void*)&Hooked_CreateDevice, (void**)&oCreateDevice);
    return hr;
}

// --- remaining dinput8 exports, forwarded verbatim to the system dinput8 -----
// These make us a COMPLETE dinput8 proxy, so the Ultimate ASI Loader can chain
// to us as "dinput8Hooked.dll" (coexists with ThirteenAG's loader on dinput8).
static FARPROC RealProc(const char* name)
{
    if (!gRealDInput) LoadRealDInput();
    return gRealDInput ? GetProcAddress(gRealDInput, name) : nullptr;
}
extern "C" HRESULT WINAPI DllCanUnloadNow()
{
    typedef HRESULT (WINAPI *fn)(); fn p = (fn)RealProc("DllCanUnloadNow");
    return p ? p() : S_FALSE;
}
extern "C" HRESULT WINAPI DllGetClassObject(REFCLSID r, REFIID i, LPVOID* o)
{
    typedef HRESULT (WINAPI *fn)(REFCLSID, REFIID, LPVOID*); fn p = (fn)RealProc("DllGetClassObject");
    return p ? p(r, i, o) : E_FAIL;
}
extern "C" HRESULT WINAPI DllRegisterServer()
{
    typedef HRESULT (WINAPI *fn)(); fn p = (fn)RealProc("DllRegisterServer");
    return p ? p() : E_FAIL;
}
extern "C" HRESULT WINAPI DllUnregisterServer()
{
    typedef HRESULT (WINAPI *fn)(); fn p = (fn)RealProc("DllUnregisterServer");
    return p ? p() : E_FAIL;
}

BOOL APIENTRY DllMain(HMODULE h, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH) { gSelf = h; DisableThreadLibraryCalls(h); }
    return TRUE;
}
