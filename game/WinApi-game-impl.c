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

/* of WinApi-ddraw.h: the mod "Widescreen" is on (Display_Widescreen) */
int Winapi_DirectDrawWidescreen(void);

/* the game's DirectDraw callback (0x40C090) keeps the display modes of 4:3 and of 1.6
 * (16:10), each within 0.1; the second one is this value: with the mod "Widescreen"
 * (Display_Widescreen) the middle of 16:10 and 16:9 (1.689, both within 0.1), the game's
 * own 1.6 without it */
double tnp_wide_aspect = 1.6;

/* the scales of the 3D view's projection (0x484640, after vp_fov): x = width / vp_fov,
 * y = x * k, k = (height / width) * 4 / 3, 1 in a 4:3 mode; in a wider one the game keeps
 * x, and the picture of 4:3 is stretched.  With the mod x takes y: the pixels are square
 * and the view wider.  The frustum, which also clips the picture, has the tangents
 * c * x / largest (0x48583F, 0x4859CB; largest = the larger of x and y, 0x6B82B0):
 * for the same height and the wider view, largest * k there and largest * k * k for
 * the width (tnp_frustum_v, tnp_frustum_h, in place of 0x6B82B0 at 0x4859DD and 0x485861) */
extern float tnp_proj_x, tnp_proj_y, tnp_proj_max;
float tnp_frustum_h, tnp_frustum_v;

void CCALL tnp_wide_projection(void)
{
    float k = 1.0f;

    if (Winapi_DirectDrawWidescreen() && (tnp_proj_y < tnp_proj_x))
    {
        k = tnp_proj_y / tnp_proj_x;
        tnp_proj_x = tnp_proj_y;
    }
    tnp_frustum_v = tnp_proj_max * k;
    tnp_frustum_h = tnp_proj_max * k * k;
}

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

    if (Winapi_DirectDrawWidescreen()) tnp_wide_aspect = (16.0 / 9.0 + 1.6) / 2.0;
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
 * modes above 800x600 pass too, with Display_Widescreen the 16:9 and 16:10 ones */
void CCALL tnp_mode_listed(_cpu *cpu)
{
    uint32_t width = cpu->_eax, height = cpu->_edx, sixteen = cpu->_ecx & 2;
    int listed_width, listed_height;

    listed_width = (width == 320) || (width == 640) || ((width == 800) && sixteen);
    listed_height = (height == 200) || (height == 400) || (height == 480) || ((height == 600) && sixteen);
    if (Game_AdditionalResolutions && (width > 800) && (height > 600)) listed_width = listed_height = 1;
    if (Winapi_DirectDrawWidescreen() && (width * 9 == height * 16 || width * 10 == height * 16 || width == 854)) listed_width = listed_height = 1;
    cpu->_ecx = (cpu->_ecx & ~0xFFu) | ((listed_width && listed_height) ? 2 : 0);
}

/* The movies (0x40A5F7...0x40AC70: the frame of the AVI stretched into the locked back
 * buffer, a line at a time) are as wide as the screen ([esi+0xA70]), and as high as a
 * 4:3 screen of that height would show them (0x40A783...0x40A7AD: the frame's pixels 1.2
 * times as high as wide, 320 x 200 being 4:3): in a 16:9 mode they would be stretched.
 * With the mod "Widescreen" each keeps its aspect, as large as the screen takes it, in the
 * middle: 320 x 200 (TNP.AVI, REDORB.AVI) 4:3 as high as the screen, 320 x 168 (the
 * intros and the endings, about 1.59) wider.  tnp_movie_size (0x40A7B2) takes the height
 * the game found and gives the movie's own; the width it takes (movie_w) is the one of
 * each read of [esi+0xA70] there after it (tnp_movie_width), and after the Lock
 * (0x40A99D) the buffer is black and its pointer at the left of the movie (tnp_movie_lock) */
static uint32_t movie_w;

static int movie_wide(uint32_t width, uint32_t height)
{
    return Winapi_DirectDrawWidescreen() && ((uint64_t)width * 3 > (uint64_t)height * 4);
}

/* eax: the height of the game; sp: esp, the frame's width and height at esp+0x28, esp+0x34 */
uint32_t CCALL tnp_movie_size(uint32_t game_height, uint32_t sp, uint32_t width, uint32_t height)
{
    const uint32_t *stack = (const uint32_t *)GUEST_MEM(sp);
    uint32_t frame_w = stack[0x28 / 4], frame_h = stack[0x34 / 4];
    double aspect, h;

    movie_w = width;
    if (!movie_wide(width, height) || frame_w == 0 || frame_h == 0) return game_height;
    aspect = (double)frame_w / ((double)frame_h * 1.2);
    h = (double)width / aspect;
    if (h > (double)height) h = (double)height;
    movie_w = (uint32_t)(h * aspect + 0.5);
    if (movie_w > width) movie_w = width;
    return (uint32_t)(h + 0.5);
}

uint32_t CCALL tnp_movie_width(uint32_t width, uint32_t height)
{
    return (movie_wide(width, height) && movie_w != 0 && movie_w < width) ? movie_w : width;
}

/* sp: esp, the DDSURFACEDESC of the Lock at esp+0x50 (lPitch at +0x10, lpSurface at +0x24);
 * eight: the mode has 8 bits ([esi+0x2B]) */
void CCALL tnp_movie_lock(uint32_t sp, uint32_t width, uint32_t height, uint32_t eight)
{
    uint32_t *desc = (uint32_t *)GUEST_MEM(sp + 0x50);
    uint32_t pitch = desc[0x10 / 4], bytes = (eight & 0xFF) ? 1 : 2, y, w = tnp_movie_width(width, height);
    uint8_t *surface;

    if (w == width || desc[0x24 / 4] == 0) return;
    surface = (uint8_t *)GUEST_MEM(desc[0x24 / 4]);
    for (y = 0; y < height; y++) memset(surface + (size_t)y * pitch, 0, (size_t)width * bytes);
    desc[0x24 / 4] += ((width - w) / 2) * bytes;
}

#ifdef __cplusplus
}
#endif
