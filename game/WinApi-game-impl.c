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

/* Real behaviour for the Take No Prisoners Win32 imports that the copied
 * Septerra shim does not provide.  A definition here takes the place of the
 * SDK's stub of the same import (WinApi-stubs.c: it only returns 0).  Functions are
 * added as runtime testing demands.
 *
 * Guest pointers: the recompiled code stores 32-bit addresses (host value
 * minus pointer_offset).  Arguments arrive as raw uint32_t, so convert with
 * GUEST_PTR / GUEST_VAL. */

#include "WinApi-game.h"
#include "WinApi.h"
#include "Game_memory.h"
#include "CLIB.h"
#include "Game_runtime.h"
#include "WinApi-registry.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __cplusplus
}
#endif

void Game_WinStart(void)
{
    fprintf(stderr, "Game_RuntimeInit complete, data_root='%s'\n", Game_DataRoot());

    /* the only key the game reads is its DirectPlay application key: PakDirs, the
     * space-separated directories searched for game files (the installed directory);
     * the game also auto-registers TNP.VPK and maps.vpk.  GAME_PAKDIRS overrides. */
    const char *pakdirs = getenv("GAME_PAKDIRS");
    Winapi_RegistrySetString("HKLM\\SOFTWARE\\Microsoft\\DirectPlay\\Applications\\Take No Prisoners", "PakDirs",
                             (pakdirs != NULL) ? pakdirs : "tnp tnp.vpk");
}

#include "llasm_cpu.h"

#ifdef __cplusplus
extern "C" {
#endif

/* of Game_vars.h, which cannot be included next to WinApi-config.h */
extern uint32_t Game_AdditionalResolutions;

/* "Choose Mode" lists only the modes of DirectDraw's list 320 or 640 wide (800
 * with bit 2 of their flags, 16 bits) and 200, 400 or 480 high (600 with bit 2):
 * the comparisons at 0x444021...0x44405D. The helper takes their place: eax the
 * width, edx the height ([esp+0x1C]), cl the flags; cl 2 if the mode is listed,
 * 0 drops it (test cl, 2 at 0x44405F). With Display_Additional_Resolutions the
 * modes above 800x600 pass too */
void CCALL tnp_mode_listed(_cpu *cpu)
{
    uint32_t width = cpu->_eax, height = cpu->_edx, sixteen = cpu->_ecx & 2;
    int listed_width, listed_height;

    listed_width = (width == 320) || (width == 640) || ((width == 800) && sixteen);
    listed_height = (height == 200) || (height == 400) || (height == 480) || ((height == 600) && sixteen);
    if (Game_AdditionalResolutions && (width > 800) && (height > 600)) listed_width = listed_height = 1;
    cpu->_ecx = (cpu->_ecx & ~0xFFu) | ((listed_width && listed_height) ? 2 : 0);
}

#ifdef __cplusplus
}
#endif
