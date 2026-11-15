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

/* This game's on-screen gamepad (see SR-SDK runtime/core/touchgamepad.c).  The
 * keys are the game's defaults (its Remap Controls screen): the arrows turn and
 * walk forward and back and walk the menus, Ctrl fires, Space uses (doors,
 * switches, terminals), / jumps, , and . strafe, Caps Lock toggles running, C
 * crouches and D stands, Q and A change the weapon, W and S the item, G and H
 * drop them, Enter uses the item and picks in the menus, Backspace takes a
 * medkit, PgUp, Home and Ins raise, centre and lower the camera, PgDn, End and
 * Del the aim, Z shows the scores, F6 and F8 save and load quickly; Esc goes back, Y and N answer its questions ("Are you sure you
 * want to quit? (y/n)").  ` opens and closes the PDD, the personal data device
 * (a terminal opens it too, and only ` closes it); in it Tab goes to the next
 * section (weapon, armor, items, enemy, map, link, notes, talk) and Left and
 * Right page through one; out of it Tab changes the camera.
 *
 * The buttons sit in the black bars beside the 4:3 picture.  The left thumb
 * walks: the arrows as a D-pad at the bottom left, the strafes above it, apart
 * from it.  The right thumb fights: FIRE in the bottom right corner, USE beside
 * it, JUMP and RUN above them, the weapons above those.  What a fight seldom
 * needs is farther: the items and the medkit high on the right (the very corner
 * is left to the frame rate), crouching, the quick save and load and the aim under
 * them, the menus' Esc and Enter and the answers in a row in the top left corner, the PDD,
 * Tab, the scores and the camera under them.  What is seldom used is lower and
 * three to a row. */

enum {
    GP_UP, GP_DOWN, GP_LEFT, GP_RIGHT,
    GP_STRAFE_L, GP_STRAFE_R,
    GP_FIRE, GP_USE, GP_JUMP, GP_RUN,
    GP_WPN_PREV, GP_WPN_NEXT,
    GP_ITEM_PREV, GP_ITEM_NEXT, GP_ITEM_USE, GP_MEDKIT,
    GP_ESC, GP_ENTER, GP_YES, GP_NO,
    GP_PDD, GP_TAB,
    GP_CROUCH, GP_STAND, GP_SAVE, GP_LOAD,
    GP_DROP_WPN, GP_DROP_ITEM, GP_SCORES,
    GP_CAM_UP, GP_CAM_MID, GP_CAM_DOWN,
    GP_AIM_UP, GP_AIM_MID, GP_AIM_DOWN,
    GP_NBUTTONS
};

static GPButton gp_buttons[GP_NBUTTONS] = {
    {0,0,0,0, SDLK_UP,        1, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_DOWN,      2, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_LEFT,      3, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_RIGHT,     4, NULL,    GP_LIGHT,  -1},
    {0,0,0,0, SDLK_COMMA,     3, NULL,    GP_ORANGE, -1},
    {0,0,0,0, SDLK_PERIOD,    4, NULL,    GP_ORANGE, -1},
    {0,0,0,0, SDLK_LCTRL,     0, "FIRE",  GP_RED,    -1},
    {0,0,0,0, SDLK_SPACE,     0, "USE",   GP_ORANGE, -1},
    {0,0,0,0, SDLK_SLASH,     0, "JUMP",  GP_LIGHT,  -1},
    {0,0,0,0, SDLK_CAPSLOCK,  0, "RUN",   GP_LIGHT,  -1},
    {0,0,0,0, SDLK_q,         0, "<WPN",  GP_GREY,   -1},
    {0,0,0,0, SDLK_a,         0, "WPN>",  GP_GREY,   -1},
    {0,0,0,0, SDLK_w,         0, "<ITEM", GP_BLUE,   -1},
    {0,0,0,0, SDLK_s,         0, "ITEM>", GP_BLUE,   -1},
    {0,0,0,0, SDLK_RETURN,    0, "ITEM",  GP_BLUE,   -1},
    {0,0,0,0, SDLK_BACKSPACE, 0, "MED",   GP_RED,    -1},
    {0,0,0,0, SDLK_ESCAPE,    0, "ESC",   GP_RED,    -1},
    {0,0,0,0, SDLK_RETURN,    0, "ENTER", GP_GREY,   -1},
    {0,0,0,0, SDLK_y,         0, "Y",     GP_GREY,   -1},
    {0,0,0,0, SDLK_n,         0, "N",     GP_GREY,   -1},
    {0,0,0,0, SDLK_BACKQUOTE, 0, "PDD",   GP_BLUE,   -1},
    {0,0,0,0, SDLK_TAB,       0, "TAB",   GP_BLUE,   -1},
    {0,0,0,0, SDLK_c,         0, "CROUCH", GP_LIGHT, -1},
    {0,0,0,0, SDLK_d,         0, "STAND", GP_LIGHT,  -1},
    {0,0,0,0, SDLK_F6,        0, "SAVE",  GP_GREY,   -1},
    {0,0,0,0, SDLK_F8,        0, "LOAD",  GP_GREY,   -1},
    {0,0,0,0, SDLK_g,         0, "DROP",  GP_GREY,   -1},
    {0,0,0,0, SDLK_h,         0, "DROP",  GP_BLUE,   -1},
    {0,0,0,0, SDLK_z,         0, "SCORE", GP_BLUE,   -1},
    {0,0,0,0, SDLK_PAGEUP,    0, "CAM UP", GP_GREY,  -1},
    {0,0,0,0, SDLK_HOME,      0, "CAM",   GP_GREY,   -1},
    {0,0,0,0, SDLK_INSERT,    0, "CAM DN", GP_GREY,  -1},
    {0,0,0,0, SDLK_PAGEDOWN,  0, "AIM UP", GP_GREY,  -1},
    {0,0,0,0, SDLK_END,       0, "AIM",   GP_GREY,   -1},
    {0,0,0,0, SDLK_DELETE,    0, "AIM DN", GP_GREY,  -1},
};

static void gp_place(int index, int x, int y, int w, int h)
{
    gp_buttons[index].x = x;
    gp_buttons[index].y = y;
    gp_buttons[index].w = w;
    gp_buttons[index].h = h;
}

static void gp_layout(int W, int H)
{
    int bar = (W > H * 4 / 3) ? (W - H * 4 / 3) / 2 : 0;
    int S = bar * 4 / 15;
    int gap, m, small, tiny, pw, bw, tw, qw, x, y;

    /* the D-pad with its margins (3.75 cells) fits the bar; a screen without
     * bars (4:3 or narrower) gets the buttons over the picture */
    if (bar == 0) S = H / 7;
    if (S < H / 10) S = H / 10;
    if (S > H * 2 / 13) S = H * 2 / 13;
    gap = S / 8;
    m = S / 4;
    small = S * 2 / 3;
    tiny = S / 2;
    pw = 3 * S + 2 * gap;
    bw = (pw - gap) / 2;
    tw = (pw - 2 * gap) / 3;

    /* the left thumb: the D-pad at the bottom left, the strafes above its left
     * and right arrows, half a cell away so a thumb on the D-pad does not touch
     * them */
    x = m;
    y = H - m - pw;
    gp_place(GP_UP, x + S + gap, y, S, S);
    gp_place(GP_DOWN, x + S + gap, y + 2 * (S + gap), S, S);
    gp_place(GP_LEFT, x, y + S + gap, S, S);
    gp_place(GP_RIGHT, x + 2 * (S + gap), y + S + gap, S, S);
    y -= S / 2 + S;
    gp_place(GP_STRAFE_L, x, y, S, S);
    gp_place(GP_STRAFE_R, x + 2 * (S + gap), y, S, S);

    /* the right thumb: FIRE in the corner, USE beside it, JUMP and RUN above,
     * the weapons above those */
    x = W - m - pw;
    y = H - m - S * 3 / 2;
    gp_place(GP_USE, x, y, bw, S * 3 / 2);
    gp_place(GP_FIRE, x + bw + gap, y, bw, S * 3 / 2);
    y -= gap + S;
    gp_place(GP_JUMP, x, y, bw, S);
    gp_place(GP_RUN, x + bw + gap, y, bw, S);
    y -= gap + small;
    gp_place(GP_WPN_PREV, x, y, tw, small);
    gp_place(GP_DROP_WPN, x + tw + gap, y, tw, small);
    gp_place(GP_WPN_NEXT, x + 2 * (tw + gap), y, tw, small);

    /* high on the right, under the frame rate's corner: the items, the medkit and
     * dropping the item */
    y = m + small;
    gp_place(GP_ITEM_PREV, x, y, bw, small);
    gp_place(GP_ITEM_NEXT, x + bw + gap, y, bw, small);
    y += small + gap;
    gp_place(GP_ITEM_USE, x, y, tw, small);
    gp_place(GP_MEDKIT, x + tw + gap, y, tw, small);
    gp_place(GP_DROP_ITEM, x + 2 * (tw + gap), y, tw, small);

    /* under them, apart: crouching, then, lower, the quick save and load and the
     * aim */
    y += small + 2 * gap;
    gp_place(GP_CROUCH, x, y, bw, small);
    gp_place(GP_STAND, x + bw + gap, y, bw, small);
    y += small + gap;
    gp_place(GP_SAVE, x, y, bw, tiny);
    gp_place(GP_LOAD, x + bw + gap, y, bw, tiny);
    y += tiny + gap;
    gp_place(GP_AIM_UP, x, y, tw, tiny);
    gp_place(GP_AIM_MID, x + tw + gap, y, tw, tiny);
    gp_place(GP_AIM_DOWN, x + 2 * (tw + gap), y, tw, tiny);

    /* the top left corner: the menus' Esc and Enter and the answers, four to a
     * row */
    x = m;
    qw = (pw - 3 * gap) / 4;
    gp_place(GP_ESC, x, m, qw, small);
    gp_place(GP_ENTER, x + qw + gap, m, qw, small);
    gp_place(GP_YES, x + 2 * (qw + gap), m, qw, small);
    gp_place(GP_NO, x + 3 * (qw + gap), m, qw, small);

    /* under them, apart: the PDD, its sections (Tab) and the scores, then the
     * camera */
    y = m + small + 2 * gap;
    gp_place(GP_PDD, x, y, tw, small);
    gp_place(GP_TAB, x + tw + gap, y, tw, small);
    gp_place(GP_SCORES, x + 2 * (tw + gap), y, tw, small);
    y += small + gap;
    gp_place(GP_CAM_UP, x, y, tw, tiny);
    gp_place(GP_CAM_MID, x + tw + gap, y, tw, tiny);
    gp_place(GP_CAM_DOWN, x + 2 * (tw + gap), y, tw, tiny);
}
