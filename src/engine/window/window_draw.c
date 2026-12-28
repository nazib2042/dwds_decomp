#include "engine/window/window_draw.h"
#include "engine/data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/window.h"

void runChoiceDialogTask(void);
void copyBgTilesRect(struct Rect rect, s16 tileWidth, void *data, s16 x, s16 y, s16 width, void *map, s32 size, u16 attr);
void drawWindowFrame(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y, void *map);

/* The task openChoiceDialog starts, runChoiceDialogTask's. */
struct ChoiceDialogTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ s16 kind;
    /* 0x26 */ u8 unk26[0xA];
    /* 0x30 */ void *text;
    /* 0x34 */ void *text2;
};

/* The same as setWindowRedrawRect, at (x, y) from the window's own place. */
void setWindowRelativeRedrawRect(u32 index, s32 x, s32 y) {
    struct Window *window;

    window        = getWindow(index);
    window->unk16 = window->x + x;
    window->unk18 = window->y + y;
    window->unk1A = 0;
    window->unk1C = 0;
    window->flags |= 0xC200;
}

/* Copies a rectangle from tiles into the window's unk20 map. */
void copyTilesToWindowMap20(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles) {
    struct Window *win;
    s32 row;
    s32 col;

    win = getWindow(window);
    if (win->unk20 == NULL) {
        return;
    }
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            win->unk20[x + col + (y + row) * win->width] = ((u16 *) tiles)[row * width + col];
        }
    }
}

/* Copies a rectangle from tiles into the window's unk24 map. */
void copyTilesToWindowMap24(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles) {
    struct Window *win;
    s32 row;
    s32 col;

    win = getWindow(window);
    if (win->unk24 == NULL) {
        return;
    }
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            win->unk24[x + col + (y + row) * win->width] = ((u16 *) tiles)[row * width + col];
        }
    }
}

/* Fills a rectangle of the window's unk20 map. */
void fillWindowMap20(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color) {
    struct Window *win;
    s32 row;
    s32 col;

    win = getWindow(window);
    if (win->unk20 == NULL) {
        return;
    }
    if (x == -1) {
        x = 0;
    }
    if (y == -1) {
        y = 0;
    }
    if (width == -1) {
        width = win->width;
    }
    if (height == -1) {
        height = win->height;
    }
    if (color == 0xFFFF) {
        color = win->unk6;
    }
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            win->unk20[x + col + (y + row) * win->width] = color;
        }
    }
}

/* Fills a rectangle of the window's unk24 map. */
void fillWindowMap24(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color) {
    struct Window *win;
    s32 row;
    s32 col;

    win = getWindow(window);
    if (win->unk24 == NULL) {
        return;
    }
    if (x == -1) {
        x = 0;
    }
    if (y == -1) {
        y = 0;
    }
    if (width == -1) {
        width = win->width;
    }
    if (height == -1) {
        height = win->height;
    }
    if (color == 0xFFFF) {
        color = win->unk4;
    }
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            win->unk24[x + col + (y + row) * win->width] = color;
        }
    }
}

/* Redraws an open window (flags 0xC000). */
void redrawWindow(u32 index) {
    struct Window *window;
    u16 flags;

    window = getWindow(index);
    flags  = window->flags;
    if (flags != 0) {
        window->flags = flags | 0xC000;
    }
}

/* Draws a rectangle of the window's unk20 map from a frame. */
void drawWindowFrame20(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y) {
    struct Window *win;

    win = getWindow(window);
    drawWindowFrame(window, gfxSlot, rect, x, y, win->unk20);
}

/* Draws a rectangle of the window's unk24 map from a frame. */
void drawWindowFrame24(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y) {
    struct Window *win;

    win = getWindow(window);
    drawWindowFrame(window, gfxSlot, rect, x, y, win->unk24);
}

/* Draws a window's graphics frame into one of its maps. */
void drawWindowFrame(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y, void *map) {
    struct Window *win;
    struct GfxSlot *slot;
    struct GfxSlotFrame *frame;
    s16 size;

    win = getWindow(window);
    if (gfxSlot == -1) {
        gfxSlot = win->gfxSlot;
    }
    slot  = getGfxSlot(gfxSlot);
    frame = slot->unk28;
    size  = 0;
    if (frame->unk0 > 0x100) {
        size += 1;
    }
    if (frame->unk2 > 0x100) {
        size += 2;
    }
    copyBgTilesRect(rect, (s16) (frame->unk0 >> 3), frame->data, x, y, win->width, map, size,
                    (u16) ((s16) slot->unk6 | (slot->palette << 12)));
}

/* Creates a sprite of a window's screen in one of its slots, or the first
 * free slot when slot is -1; returns the slot. */
s32 createWindowSprite(s32 kind, s32 x, s32 y, s32 palette, u16 arg, s32 unk1D, u16 priority, s16 anim, u8 window, s32 slot) {
    struct Window *win;
    u8 *spriteSlot;
    s32 i;
    s32 sprite;

    win = getWindow(window);
    if (slot == -1) {
        for (i = 0; i < 20; i++) {
            if (win->sprites[i] == 0xFF) {
                break;
            }
        }
        slot = (s8) i;
    }
    spriteSlot = &win->sprites[slot];
    if (*spriteSlot != 0xFF) {
        if (win->flags & 1) {
            freeSubSprite(*spriteSlot);
        } else {
            freeMainSprite(*spriteSlot);
        }
    }
    if (unk1D < 0) {
        unk1D = 0;
    }
    if (win->flags & 1) {
        sprite = createSubSprite(kind, x, y, palette, arg);
        setSubSpriteBgPriority(sprite, priority);
        setSubSpriteUnk1D(sprite, (u16) unk1D);
        setSubSpriteAnim(sprite, anim, -1);
    } else {
        sprite = createMainSprite(kind, x, y, palette, arg);
        setMainSpriteBgPriority(sprite, priority);
        setMainSpriteUnk1D(sprite, (u16) unk1D);
        setMainSpriteAnim(sprite, anim, -1);
    }
    *spriteSlot = sprite;
    return slot;
}

/* Frees one of a window's sprites, on the screen of the window. */
void freeWindowSprite(u32 index, s32 slot) {
    struct Window *window;
    u8 sprite;

    window = getWindow(index);
    sprite = window->sprites[slot];
    if (sprite == 0xFF) {
        return;
    }
    if (window->flags & 1) {
        freeSubSprite(sprite);
        return;
    }
    freeMainSprite(sprite);
}

/* Places one of a window's sprites at (x, y). */
void setWindowSpritePosition(u32 index, s32 slot, s32 x, s32 y) {
    struct Window *window;
    u8 sprite;

    window = getWindow(index);
    sprite = window->sprites[slot];
    if (sprite == 0xFF) {
        return;
    }
    if (window->flags & 1) {
        setSubSpritePos(sprite, x, y);
        return;
    }
    setMainSpritePos(sprite, x, y);
}

/* Sets the animation of one of a window's sprites. */
void setWindowSpriteAnim(u32 index, s32 slot, s16 anim) {
    struct Window *window;
    u8 sprite;

    window = getWindow(index);
    sprite = window->sprites[slot];
    if (sprite == 0xFF) {
        return;
    }
    if (window->flags & 1) {
        setSubSpriteAnim(sprite, anim, -1);
        return;
    }
    setMainSpriteAnim(sprite, anim, -1);
}

/* Returns data_021e33d0 - 1, or -1 while data_021e33d8 is set. */
s32 getChoiceDialogResult(void) {
    if (data_021e33d8 != 0) {
        return -1;
    }
    return data_021e33d0 - 1;
}

/* Opens the choice dialog of runChoiceDialogTask. */
s32 openChoiceDialog(u16 kind, void *text, void *text2) {
    struct ChoiceDialogTask *task;
    s32 id;

    task          = createTask(&runChoiceDialogTask, 0x11D);
    task->state   = 0;
    task->wait    = 0;
    task->kind    = kind;
    task->text    = text;
    task->text2   = text2;
    data_021e33d0 = 0;
    id            = getTaskId(task);
    data_021e33d8 = id;
    return getTaskId(task);
}
