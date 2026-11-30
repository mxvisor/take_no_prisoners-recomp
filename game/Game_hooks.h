/**
 *
 *  Copyright (C) 2026 mxvisor
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy of
 *  this software and associated documentation files (the "Software"), to deal in
 *  the Software without restriction, including without limitation the rights to
 *  use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
 *  of the Software, and to permit persons to whom the Software is furnished to do
 *  so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in all
 *  copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 *
 */

/* What SR-SDK's runtime asks of this game. */

#ifndef _GAME_HOOKS_H_INCLUDED_
#define _GAME_HOOKS_H_INCLUDED_

/* argv[0] of the guest's main: the original's file name */
#define GAME_MAIN_FILENAME "tnp.exe"


/* the game offers its Direct3D modes (IDirect3D from IDirectDraw), drawn with OpenGL (d3d_gl=yes in game.cfg) */
#define GAME_DIRECT3D 1
/* the game picks its display mode from DirectDraw's list in its menu: the panel's
 * item of Display_Additional_Resolutions (modes above 800x600, a mod), which
 * "Choose Mode" then keeps too (tnp_mode_listed, game/WinApi-game-impl.c) */
#define GAME_WINAPI_ADDITIONAL_RESOLUTIONS 1
/* the mod "Widescreen": with Display_Widescreen=on the 16:9 and 16:10 modes in the list (and in "Choose Mode") */
#define GAME_WINAPI_WIDESCREEN 1

/* the game's name in the port's messages */
#define GAME_NAME "Take No Prisoners"
/* the port's environment variables: GAME_ENV("DATA_DIR") is $GAME_DATA_DIR
 * (main.c and TNP-*.c still read the TNP_ names of the runtime this port
 * started from; they are renamed in one step) */
#define GAME_ENV(name) "TNP_" name

/* a directory that tells the distrib copy of the disc (build/dist/distrib: the
 * installed layout and AUDIO/ with the cue sheet of the tracks) */
#define GAME_CD_MARKER "AUDIO"
/* the volume of the disc: its label (for the copy in a directory) and serial number */
#define GAME_CD_VOLUME_LABEL "TNP"
#define GAME_CD_VOLUME_SERIAL 0x07B20100u

/* files that tell the game directory */
#define GAME_DATA_MARKERS "TNP.VPK", "tnp.cfg"

/* the on-screen gamepad of the Android build (game/Game_touchlayout.h) */
#define GAME_WINAPI_TOUCH_GAMEPAD 1
/* a tap between the buttons is no click: the mouse's button would fire */
#define GAME_WINAPI_TOUCHPAD_TAP 0

/* the Win32 layer (SR-SDK runtime/win32/winapi): the game reads its keys through
 * DirectInput, all but Ctrl and Pause (its table of DirectInput's keys has none for
 * them): those come from its window's WM_KEYDOWN and WM_KEYUP (VK_CONTROL is its
 * key CTRL, Fire), so the message pump delivers the keys (GAME_WINAPI_KEY_MESSAGES,
 * default 1); its current directory starts on the CD; the "movies not found" check
 * is answered Yes, so that a run without the movies goes on */
#include <string.h>
#define GAME_WINAPI_START_DIRECTORY "D:\\"
#define GAME_WINAPI_MESSAGEBOX_ANSWER(text, caption) \
    (((text) != NULL && strstr((text), "movies were not found") != NULL) ? 6 /* IDYES */ : \
     ((text) != NULL && strstr((text), "DEFAULT") != NULL) ? 1 /* IDOK */ : 0)

/* Game_eventloop.c: while DirectInput is active the game reads keys by itself */
#include "WinApi-dinput.h"
#define GAME_KEYBOARD_BLOCKED() winapi_is_dinput_active()

/* Game_winmain.c: after the winapi layer is up (WinApi-game-impl.c) */
void Game_WinStart(void);
#define GAME_WIN_START() Game_WinStart()

/* the display mode the game asks for: its window's rectangle for GetClientRect and GetWindowRect */
#define GAME_WINDOW_WIDTH 640
#define GAME_WINDOW_HEIGHT 480

#endif /* _GAME_HOOKS_H_INCLUDED_ */
