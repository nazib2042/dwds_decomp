#include "engine/window/dialogue_window.h"
#include "engine/data.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/window/choice_dialog.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "nitro/g2.h"

/* The text box task of func_020a7bac: creates its window and the sprite
 * that marks it, waits, then hides the window and ends. */
void func_020a78a4(void) {
    struct TextBox *box;
    struct Window *window;
    struct WindowParams params;
    struct Rect rect;
    s16 screenY;
    s16 x;
    s16 centerY;
    s16 y;
    s16 anim;

    box = (struct TextBox *) getCurrentTask();
    switch (box->state) {
        case 0:
            box->gfxSlot = func_020aa220(0xB, -1, 0xC);
            box->state++;
            break;
        case 1:
            func_020a77d0(&rect, box->unk2E, box->unk26);
            screenY         = rect.y;
            x               = rect.width;
            centerY         = rect.height;
            params.flags    = 2;
            params.x        = rect.x;
            params.y        = rect.y;
            params.gfxSlot  = box->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x17;
            params.height   = 8;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            box->window     = func_020a91c4(&params);
            rect.x          = 0;
            rect.y          = (box->unk28 % 10) * 4;
            rect.width      = 0xD;
            rect.height     = 4;
            func_020a89f4(box->window, 1, rect, 5, 2);
            window = getWindow(box->window);
            if (centerY < (s16) (screenY * 8)) {
                anim = 0;
                y    = window->y * 8;
                if (x < 0x40) {
                    x = window->x * 8 + 0x40;
                } else if (x > 0x77) {
                    x = window->x * 8 + 0x77;
                }
            } else {
                anim = 1;
                y    = window->y * 8 + 0x30;
                if (x < 0x40) {
                    x = window->x * 8 + 0x31;
                } else if (x > 0x77) {
                    x = window->x * 8 + 0x77;
                } else {
                    /* match depends on the cast: it keeps the compiler from
                     * predicating the assignment above. */
                    x = (s16) x;
                }
            }
            window->sprites[2] = createMainSprite(0x21D, x, y, 0xB, 0);
            setMainSpriteAnim(window->sprites[2], anim, -1);
            box->unk20 = 0x5A;
            box->state++;
            break;
        case 2:
            box->unk20--;
            if (box->unk20 > 0) {
                break;
            }
            closeWindow(box->window);
            box->state = 0x2710;
            break;
        case 0x2710:
            releaseGfxSlot(box->gfxSlot);
            endTask(box);
            data_021e33e0 = 0;
            break;
    }
}

/* The same as func_020a76fc, for a sprite of the sub screen. */
void func_020a77d0(struct Rect *out, u16 sprite, s32 mode) {
    struct Rect rect;
    s32 index;

    if (sprite > 0xfff0) {
        index       = -1 - (s16) sprite;
        rect.x      = data_021270dc[index][0];
        rect.y      = data_021270de[index][0];
        rect.width  = 0x80;
        rect.height = 0x60;
    } else {
        func_020b1888(&rect, sprite);
        func_020a7554(&rect, rect, mode);
    }
    *out = rect;
}

/* Gets the rectangle of a sprite of the main screen, or a preset one of
 * the special ids from 0xfff1 to 0xffff. */
void func_020a76fc(struct Rect *out, u16 sprite, s32 mode) {
    struct Rect rect;
    s32 index;

    if (sprite > 0xfff0) {
        index       = -1 - (s16) sprite;
        rect.x      = data_021270dc[index][0];
        rect.y      = data_021270de[index][0];
        rect.width  = 0x80;
        rect.height = 0x60;
    } else {
        func_020b17b4(&rect, sprite);
        func_020a7554(&rect, rect, mode);
    }
    *out = rect;
}

/* Converts a rectangle to the window position and center point that
 * func_020a76fc and func_020a77d0 return. */
void func_020a7554(struct Rect *out, struct Rect rect, s32 mode) {
    s16 x;
    s16 y;

    switch (mode) {
        case 1:
            if (rect.y > 0x60) {
                y = rect.y / 8 - 11;
            } else {
                y = (rect.y + rect.height) / 8 + 3;
            }
            break;
        case 2:
            if (rect.y + rect.height < 0x68) {
                y = (rect.y + rect.height) / 8 + 3;
            } else {
                y = rect.y / 8 - 11;
            }
            break;
        case 0:
        case 3:
        default:
            if (rect.y + rect.height / 2 > 0x60) {
                y = rect.y / 8 - 11;
            } else {
                y = (rect.y + rect.height) / 8 + 3;
            }
            break;
    }
    x = (rect.x + rect.width / 2) / 8 - 11;
    if (y > 16) {
        y = 16;
    }
    if (y < 1) {
        y = 1;
    }
    if (x > 7) {
        x = 7;
    }
    if (x < 0) {
        x = 0;
    }
    rect.width  = rect.x + rect.width / 2;
    rect.height = rect.y + rect.height / 2;
    rect.x      = x;
    rect.y      = y;
    *out        = rect;
}

/* Returns whether the text box of func_020a7bac is open. */
BOOL func_020a7538(void) {
    if (data_021e33e0 != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Opens the text box of func_020a725c. */
void func_020a74ec(u16 unk2E, u16 unk26) {
    struct TextBox *box;

    box           = createTask(&func_020a725c, 0x104);
    box->state    = 0;
    box->unk20    = 0;
    box->unk26    = unk26;
    box->unk2E    = unk2E;
    data_021e33d8 = getTaskId(box);
}

/* Opens the text box of func_020a6f10. */
void func_020a74a0(u16 unk2E, u16 unk26) {
    struct TextBox *box;

    box           = createTask(&func_020a6f10, 0x104);
    box->state    = 0;
    box->unk20    = 0;
    box->unk26    = unk26;
    box->unk2E    = unk2E;
    data_021e33dc = getTaskId(box);
}

/* The text box task of func_020a74ec: creates its window, waits, then
 * frees its sprites, text and window and ends. */
void func_020a725c(void) {
    struct TextBox *box;
    struct WindowParams params;
    struct Rect rect;

    box = (struct TextBox *) getCurrentTask();
    switch (box->state) {
        case 0:
            setMainBgPriorities(1, 0, 3, 2);
            REG_BLDCNT   = 0;
            box->gfxSlot = func_020aa220(0xB, -1, 0xE);
            func_020a9c40(1, -1, 0xF);
            func_020a9c40(2, -1, 0xF);
            box->state++;
            break;
        case 1:
            func_020a77d0(&rect, box->unk2E, box->unk26);
            params.flags    = 2;
            params.x        = rect.x;
            params.y        = rect.y;
            params.gfxSlot  = box->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x17;
            params.height   = 8;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            box->window     = func_020a91c4(&params);
            box->sprites[0] = 0xFFFF;
            box->sprites[1] = 0xFFFF;
            box->sprites[2] = 0xFFFF;
            box->spriteText = 0;
            data_021d8cb8 &= ~4;
            box->state = 0x12C;
            break;
        case 0x12C:
            break;
        case 0x2710:
            if (box->sprites[2] != 0xFFFF) {
                freeMainSprite(box->sprites[2]);
            }
            if (box->sprites[1] != 0xFFFF) {
                freeMainSprite(box->sprites[1]);
            }
            if (box->sprites[0] != 0xFFFF) {
                freeMainSprite(box->sprites[0]);
            }
            if (box->spriteText != 0) {
                func_0209d954(box->spriteText);
            }
            closeWindow(box->window);
            releaseGfxSlot(box->gfxSlot);
            func_020a98a8(1);
            func_020a98a8(2);
            freeTextBank();
            setMainBgPriorities(0, 1, 3, 2);
            endTask(box);
            data_021d8cb8 &= ~5;
            data_021e33d8 = 0;
            break;
    }
}
