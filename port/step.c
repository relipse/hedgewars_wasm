// One picture of the game per call from the page, in place of the engine's own endless loop (replaced at link time).
// Follows hwengine.pas (MainLoop) and DaveLearn's WebStep. GPL-2.0, like the engine.
#include "fpcrtl.h"
#include "hwengine.h"
#include <emscripten.h>

extern boolean hwengine_DoTimer(LongInt Lag);
extern int hwengine_RunEngine(int argc, char **argv);
extern boolean cMobileDevice;
static LongWord prevTime;
static boolean started, terminated;
static TGameState previousGameState;
static const string255 sQuit = STRINIT("quit"), sFull = STRINIT("fullscr ");

void __wrap_hwengine_MainLoop(void) { previousGameState = gsStart; terminated = false; started = true; prevTime = 0; }
int main(int argc, char **argv) { return hwengine_RunEngine(argc - 1, argv + 1); }

EMSCRIPTEN_KEEPALIVE void WebMouse(int x, int y) { uinputhandler_ProcessMouseMotion(x, y); }
EMSCRIPTEN_KEEPALIVE void WebTouch(int on) { cMobileDevice = on; }
EMSCRIPTEN_KEEPALIVE int WebState(void) { return started ? (int)GameState : -1; }
EMSCRIPTEN_KEEPALIVE void WebResize(int w, int h) {
    cNewScreenWidth = uutils_Max(w & ~1, cMinScreenWidth);
    cNewScreenHeight = uutils_Max(h & ~1, cMinScreenHeight);
    cScreenResizeDelay = RealTicks + 100;
}

EMSCRIPTEN_KEEPALIVE int WebStep(unsigned now) {
    TSDL_Event e;
    if (!started || terminated || !allOK) return 0;
    if (!prevTime) prevTime = now;
    SDL_PumpEvents();
    while (SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_FIRSTEVENT, SDL_LASTEVENT) > 0) switch (e.type_) {
        case SDL_KEYDOWN: if (isInChatMode) uchat_KeyPressChat(e.key.keysym); else if (GameState >= gsGame) uinputhandler_ProcessKey_1(e.key); break;
        case SDL_KEYUP: if (!isInChatMode && GameState >= gsGame) uinputhandler_ProcessKey_1(e.key); break;
        case SDL_TEXTINPUT: if (isInChatMode) uchat_TextInput(&e.text); break;
        case SDL_WINDOWEVENT:
            if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED || e.window.event == SDL_WINDOWEVENT_FOCUS_LOST) {
                cHasFocus = e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED; uworld_onFocusStateChanged(); }
            break;
        // fingers and the mouse come from the page (below), not from SDL as well
        case SDL_QUITEV: terminated = true; break;
        default: break;
    }
    uinputhandler_ResetMouseWheel();
    if (CursorMovementX || CursorMovementY) ucursor_handlePositionUpdate(CursorMovementX, CursorMovementY);
    if (cScreenResizeDelay && cScreenResizeDelay < RealTicks && (cNewScreenWidth != cScreenWidth || cNewScreenHeight != cScreenHeight)) {
        cScreenResizeDelay = 0;
        cScreenWidth = cWindowedWidth = cNewScreenWidth;
        cScreenHeight = cWindowedHeight = cNewScreenHeight;
        ucommands_ParseCommand_2(_strconcat(sFull, uutils_IntToStr((LongInt)cFullScreen)), true);
        uscript_ScriptOnScreenResize();
        uworld_InitCameraBorders();
        uworld_InitTouchInterface();
        ustore_InitZoom(ZoomValue);
    }
    if (prevTime < now) { LongInt lag = now - prevTime; prevTime = now; terminated = hwengine_DoTimer(lag > 250 ? 250 : lag); }
    uio_IPCCheckSock();
    return !terminated && allOK;
}

// What the page's buttons, fingers and controllers do
static const string255 sPut = STRINIT("put"), sMenu = STRINIT("ammomenu"), sIn = STRINIT("zoomin"), sOut = STRINIT("zoomout");
#define PLAYING (started && !terminated && GameState >= gsGame)
EMSCRIPTEN_KEEPALIVE int WebMenuOpen(void) { return PLAYING && bShowAmmoMenu; }
EMSCRIPTEN_KEEPALIVE int WebChoosing(void) { return PLAYING && isCursorVisible && CurrentTeam && !CurrentTeam->ExtDriven; }
EMSCRIPTEN_KEEPALIVE void WebWeapons(void) { if (PLAYING) ucommands_ParseCommand_2(sMenu, true); }
EMSCRIPTEN_KEEPALIVE void WebPut(void) { if (PLAYING) ucommands_ParseCommand_2(sPut, true); }
EMSCRIPTEN_KEEPALIVE void WebZoom(int in) { if (PLAYING) ucommands_ParseCommand_2(in > 0 ? sIn : sOut, true); }
EMSCRIPTEN_KEEPALIVE void WebPan(int x, int y) { if (PLAYING) uinputhandler_ProcessMouseMotion(x, y); }
EMSCRIPTEN_KEEPALIVE void WebCursor(int x, int y) {         // dots from the top left corner of the picture
    if (!PLAYING) return;
    float k = bShowAmmoMenu ? 1 : 2 / cScaleFactor;
    CursorPoint.x = (x - cScreenWidth / 2) * k;
    CursorPoint.y = cScreenHeight / 2 - (y - cScreenHeight / 2) * k;
}
EMSCRIPTEN_KEEPALIVE int WebTurn(void) { return PLAYING && CurrentHedgehog ? CurrentHedgehog->BotLevel : -1; }   // 0: a person's turn
