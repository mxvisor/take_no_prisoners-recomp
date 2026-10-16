/**
 *
 *  Copyright (C) 2016-2026 Roman Pauer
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

#include <string.h>
#include "Game_defs.h"
#include "Game_vars.h"
#include "input.h"
#include "touchgamepad.h"
#include "VKfont2.h"

#if defined(__ANDROID__)

/* The keys the layout sends by default (it was made for a tank game):
 *   K_UP/DOWN/LEFT/RIGHT  arrows   drive
 *   K_T_LEFT / K_T_RIGHT  Z / C    turn the turret
 *   K_FIRE                X        fire
 *   K_WT_LEFT / K_WT_RIGHT Ctrl/Alt cycle the weapons
 * The buttons are arranged for two thumbs: drive left/right and the turret on
 * the left, forward/back/fire and the weapons on the right, Tab/Enter/Esc on
 * top. */

enum {
    GP_DRIVE_L,   /*  0 */
    GP_DRIVE_R,   /*  1 */
    GP_TURRET_L,  /*  2 */
    GP_TURRET_R,  /*  3 */
    GP_FWD,       /*  4 */
    GP_BACK,      /*  5 */
    GP_FIRE,      /*  6 */
    GP_WPN_L,     /*  7 */
    GP_WPN_R,     /*  8 */
    GP_TAB,       /*  9 */
    GP_ENTER,     /* 10 */
    GP_ESC,       /* 11 */
    GP_NBUTTONS
};

typedef struct {
    int x, y, w, h;
    SDL_Keycode key;
    int arrow;          /* 0 none, 1 up, 2 down, 3 left, 4 right */
    const char *label;  /* text on non-arrow buttons */
    int tint;           /* 0 neutral, 1 turret, 2 fire, 3 menu */
    Sint64 finger;      /* the SDL_FingerID holding it, -1 = free */
} GPButton;

static GPButton gp_buttons[GP_NBUTTONS] = {
    /* drive */
    {0,0,0,0, SDLK_LEFT,    3, NULL,   0, -1},
    {0,0,0,0, SDLK_RIGHT,   4, NULL,   0, -1},
    /* turret */
    {0,0,0,0, SDLK_z,       3, NULL,   1, -1},
    {0,0,0,0, SDLK_c,       4, NULL,   1, -1},
    /* forward / back / fire */
    {0,0,0,0, SDLK_UP,      1, NULL,   0, -1},
    {0,0,0,0, SDLK_DOWN,    2, NULL,   0, -1},
    {0,0,0,0, SDLK_x,       0, "FIRE", 2, -1},
    /* weapons */
    {0,0,0,0, SDLK_LCTRL,   0, "<",    0, -1},
    {0,0,0,0, SDLK_LALT,    0, ">",    0, -1},
    /* top */
    {0,0,0,0, SDLK_TAB,     0, "TAB",  3, -1},
    {0,0,0,0, SDLK_RETURN,  0, "\r",   3, -1},
    {0,0,0,0, SDLK_ESCAPE,  0, "ESC",  3, -1},
};

static int gp_W, gp_H;
static SDL_Texture *gp_glyph[128];

static void gp_layout(int W, int H)
{
    int S = (W < H ? W : H) / 5;
    int gap, m, padx, pady;

    if (S < 44) S = 44;
    gap = S / 5;
    if (gap < 8) gap = 8;
    m = S / 3;

    /* top row: Tab, Enter, Esc, centred */
    {
        int total = 3 * S + 2 * gap;
        int x0 = (W - total) / 2;
        gp_buttons[GP_TAB].w = gp_buttons[GP_TAB].h = S;
        gp_buttons[GP_TAB].x = x0;
        gp_buttons[GP_TAB].y = m;
        gp_buttons[GP_ENTER].w = gp_buttons[GP_ENTER].h = S;
        gp_buttons[GP_ENTER].x = x0 + S + gap;
        gp_buttons[GP_ENTER].y = m;
        gp_buttons[GP_ESC].w = gp_buttons[GP_ESC].h = S;
        gp_buttons[GP_ESC].x = x0 + 2 * (S + gap);
        gp_buttons[GP_ESC].y = m;
    }

    /* left: turret row above the drive row */
    padx = m;
    pady = H - m - (2 * S + gap);
    gp_buttons[GP_TURRET_L].w = gp_buttons[GP_TURRET_L].h = S;
    gp_buttons[GP_TURRET_L].x = padx;
    gp_buttons[GP_TURRET_L].y = pady;
    gp_buttons[GP_TURRET_R].w = gp_buttons[GP_TURRET_R].h = S;
    gp_buttons[GP_TURRET_R].x = padx + S + gap;
    gp_buttons[GP_TURRET_R].y = pady;
    gp_buttons[GP_DRIVE_L].w = gp_buttons[GP_DRIVE_L].h = S;
    gp_buttons[GP_DRIVE_L].x = padx;
    gp_buttons[GP_DRIVE_L].y = pady + S + gap;
    gp_buttons[GP_DRIVE_R].w = gp_buttons[GP_DRIVE_R].h = S;
    gp_buttons[GP_DRIVE_R].x = padx + S + gap;
    gp_buttons[GP_DRIVE_R].y = pady + S + gap;

    /* right: weapons above, then forward/back with fire tall to their right */
    padx = W - m - (2 * S + gap);
    pady = H - m - (3 * S + 2 * gap);
    gp_buttons[GP_WPN_L].w = gp_buttons[GP_WPN_L].h = S;
    gp_buttons[GP_WPN_L].x = padx;
    gp_buttons[GP_WPN_L].y = pady;
    gp_buttons[GP_WPN_R].w = gp_buttons[GP_WPN_R].h = S;
    gp_buttons[GP_WPN_R].x = padx + S + gap;
    gp_buttons[GP_WPN_R].y = pady;
    gp_buttons[GP_FWD].w = gp_buttons[GP_FWD].h = S;
    gp_buttons[GP_FWD].x = padx;
    gp_buttons[GP_FWD].y = pady + S + gap;
    gp_buttons[GP_BACK].w = gp_buttons[GP_BACK].h = S;
    gp_buttons[GP_BACK].x = padx;
    gp_buttons[GP_BACK].y = pady + 2 * (S + gap);
    gp_buttons[GP_FIRE].w = S;
    gp_buttons[GP_FIRE].h = 2 * S + gap;
    gp_buttons[GP_FIRE].x = padx + S + gap;
    gp_buttons[GP_FIRE].y = pady + S + gap;

    gp_W = W;
    gp_H = H;
}

static void gp_ensure_layout(void)
{
    int W, H;

    if (Game_Renderer == NULL) return;
    if (SDL_GetRendererOutputSize(Game_Renderer, &W, &H) != 0) return;
    if (W == gp_W && H == gp_H) return;
    gp_layout(W, H);
}

static SDL_Texture *gp_glyph_texture(int chr)
{
    SDL_Surface *surf;
    SDL_Texture *tex;
    const uint8_t *src;
    uint8_t *dst;
    int idx, x, y, byte, bit;

    if (chr < 0 || chr >= 128) return NULL;
    if (gp_glyph[chr] != NULL) return gp_glyph[chr];

    idx = vkfont_chr_index[chr];
    if (idx < 0 || Game_Renderer == NULL) return NULL;

    surf = SDL_CreateRGBSurface(0, vkfont_chr_width_pixels, vkfont_chr_height,
                                32, 0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);
    if (surf == NULL) return NULL;

    src = vkfont_chr_data + vkfont_chr_size * idx;
    for (y = 0; y < vkfont_chr_height; y++)
    {
        dst = (uint8_t *)surf->pixels + y * surf->pitch;
        for (byte = 0; byte < vkfont_chr_width_bytes; byte++)
        {
            for (bit = 0; bit < 8; bit++)
            {
                x = byte * 8 + bit;
                if (x >= vkfont_chr_width_pixels) break;
                if (src[byte] & (0x80 >> bit))
                {
                    ((uint32_t *)dst)[x] = 0xFFFFFFFF;
                }
                else
                {
                    ((uint32_t *)dst)[x] = 0x00000000;
                }
            }
        }
        src += vkfont_chr_width_bytes;
    }

    tex = SDL_CreateTextureFromSurface(Game_Renderer, surf);
    SDL_FreeSurface(surf);
    if (tex != NULL) SDL_SetTextureBlendMode(tex, SDL_BLENDMODE_BLEND);
    gp_glyph[chr] = tex;
    return tex;
}

static void gp_draw_text(const char *str, int cx, int cy, int maxw, int maxh)
{
    float scale, gw, gh, total, cw, chh, x0, y0;
    int i, n;

    n = (int)strlen(str);
    if (n <= 0) return;

    gw = (float)vkfont_chr_width_pixels;
    gh = (float)vkfont_chr_height;
    scale = (float)maxh / gh;
    if (gw * scale * n > (float)maxw) scale = ((float)maxw / gw) / (float)n;
    if (scale <= 0.0f) return;

    cw = gw * scale;
    chh = gh * scale;
    total = cw * n;
    x0 = (float)cx - total * 0.5f;
    y0 = (float)cy - chh * 0.5f;

    for (i = 0; i < n; i++)
    {
        SDL_Texture *tex = gp_glyph_texture((unsigned char)str[i]);
        SDL_Rect dst;

        if (tex == NULL) continue;
        dst.x = (int)(x0 + cw * i);
        dst.y = (int)y0;
        dst.w = (int)(cw + 0.5f);
        dst.h = (int)(chh + 0.5f);
        SDL_RenderCopy(Game_Renderer, tex, NULL, &dst);
    }
}

static void gp_fill_triangle(int x0, int y0, int x1, int y1, int x2, int y2)
{
    int tmp, y;

    /* sort the three vertices by y */
    if (y0 > y1) { tmp = x0; x0 = x1; x1 = tmp; tmp = y0; y0 = y1; y1 = tmp; }
    if (y1 > y2) { tmp = x1; x1 = x2; x2 = tmp; tmp = y1; y1 = y2; y2 = tmp; }
    if (y0 > y1) { tmp = x0; x0 = x1; x1 = tmp; tmp = y0; y0 = y1; y1 = tmp; }

    for (y = y0; y <= y2; y++)
    {
        float t = (y2 == y0) ? 0.0f : (float)(y - y0) / (float)(y2 - y0);
        float xa = x0 + (x2 - x0) * t;
        float xb;
        int xleft, xright;

        if (y < y1)
        {
            float s = (y1 == y0) ? 0.0f : (float)(y - y0) / (float)(y1 - y0);
            xb = x0 + (x1 - x0) * s;
        }
        else
        {
            float s = (y2 == y1) ? 0.0f : (float)(y - y1) / (float)(y2 - y1);
            xb = x1 + (x2 - x1) * s;
        }

        xleft = (int)(xa < xb ? xa : xb);
        xright = (int)(xa < xb ? xb : xa);
        SDL_RenderDrawLine(Game_Renderer, xleft, y, xright, y);
    }
}

static void gp_draw_arrow(int dir, int x, int y, int w, int h)
{
    int pad = w / 5;
    int cx = x + w / 2, cy = y + h / 2;

    if (dir == 1)      gp_fill_triangle(cx,        y + pad,     x + pad,     y + h - pad, x + w - pad, y + h - pad);
    else if (dir == 2) gp_fill_triangle(cx,        y + h - pad, x + pad,     y + pad,     x + w - pad, y + pad);
    else if (dir == 3) gp_fill_triangle(x + pad,   cy,          x + w - pad, y + pad,     x + w - pad, y + h - pad);
    else if (dir == 4) gp_fill_triangle(x + w - pad, cy,        x + pad,     y + pad,     x + pad,     y + h - pad);
}

static void gp_draw_button(GPButton *btn)
{
    int active = (btn->finger >= 0);
    Uint8 r, g, b, a;
    SDL_Rect rect;

    switch (btn->tint)
    {
        case 1:  r = 190; g = 130; b = 60;  break;  /* turret */
        case 2:  r = 200; g = 70;  b = 70;  break;  /* fire */
        case 3:  r = 80;  g = 120; b = 200; break;  /* menu */
        default: r = 150; g = 150; b = 160; break;  /* neutral */
    }
    a = active ? 170 : 100;

    rect.x = btn->x;
    rect.y = btn->y;
    rect.w = btn->w;
    rect.h = btn->h;

    SDL_SetRenderDrawBlendMode(Game_Renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(Game_Renderer, r, g, b, a);
    SDL_RenderFillRect(Game_Renderer, &rect);

    SDL_SetRenderDrawColor(Game_Renderer, 255, 255, 255, active ? 230 : 140);
    SDL_RenderDrawRect(Game_Renderer, &rect);

    if (btn->arrow)
    {
        SDL_SetRenderDrawColor(Game_Renderer, 255, 255, 255, active ? 255 : 200);
        gp_draw_arrow(btn->arrow, btn->x, btn->y, btn->w, btn->h);
    }
    else if (btn->label != NULL)
    {
        SDL_SetRenderDrawColor(Game_Renderer, 255, 255, 255, 255);
        gp_draw_text(btn->label, btn->x + btn->w / 2, btn->y + btn->h / 2,
                     btn->w * 4 / 5, btn->h * 3 / 4);
    }
}

void TouchGamepad_Draw(void)
{
    int i;

    gp_ensure_layout();
    if (Game_Renderer == NULL) return;

    for (i = 0; i < GP_NBUTTONS; i++)
    {
        gp_draw_button(&gp_buttons[i]);
    }
}

static int gp_button_at(int x, int y)
{
    int i;

    for (i = 0; i < GP_NBUTTONS; i++)
    {
        if (x >= gp_buttons[i].x && x < gp_buttons[i].x + gp_buttons[i].w &&
            y >= gp_buttons[i].y && y < gp_buttons[i].y + gp_buttons[i].h)
        {
            return i;
        }
    }
    return -1;
}

static int gp_button_with_finger(Sint64 finger)
{
    int i;

    for (i = 0; i < GP_NBUTTONS; i++)
    {
        if (gp_buttons[i].finger == finger) return i;
    }
    return -1;
}

static void gp_press(int idx, Sint64 finger)
{
    gp_buttons[idx].finger = finger;
    EmulateKey(SDL_KEYDOWN, gp_buttons[idx].key);
}

static void gp_release(int idx)
{
    gp_buttons[idx].finger = -1;
    EmulateKey(SDL_KEYUP, gp_buttons[idx].key);
}

int TouchGamepad_Event(SDL_Event *event)
{
    int x, y, idx, cur;
    Sint64 finger;

    gp_ensure_layout();

    switch (event->type)
    {
        case SDL_FINGERDOWN:
        case SDL_FINGERUP:
        case SDL_FINGERMOTION:
            break;
        default:
            return 0;
    }

    x = (int)(event->tfinger.x * gp_W);
    y = (int)(event->tfinger.y * gp_H);
    finger = event->tfinger.fingerId;

    if (event->type == SDL_FINGERDOWN)
    {
        idx = gp_button_at(x, y);
        if (idx >= 0 && gp_buttons[idx].finger < 0) gp_press(idx, finger);
    }
    else if (event->type == SDL_FINGERUP)
    {
        cur = gp_button_with_finger(finger);
        if (cur >= 0) gp_release(cur);
    }
    else /* SDL_FINGERMOTION */
    {
        cur = gp_button_with_finger(finger);
        if (cur >= 0)
        {
            if (!(x >= gp_buttons[cur].x && x < gp_buttons[cur].x + gp_buttons[cur].w &&
                  y >= gp_buttons[cur].y && y < gp_buttons[cur].y + gp_buttons[cur].h))
            {
                gp_release(cur);
                cur = -1;
            }
        }
        if (cur < 0)
        {
            idx = gp_button_at(x, y);
            if (idx >= 0 && gp_buttons[idx].finger < 0) gp_press(idx, finger);
        }
    }

    return 1;
}

#else /* !__ANDROID__ */

void TouchGamepad_Draw(void)
{
}

int TouchGamepad_Event(SDL_Event *event)
{
    (void)event;
    return 0;
}

#endif /* __ANDROID__ */
