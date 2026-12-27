#define ENGINE_TEXT_TEXT_LABELS_SOURCE
#include "engine/text/text_labels.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "m2c_macros.h"
#include "nitro/gx.h"

/* match depends on the old-style declaration: it promotes the s16 limit to
 * int, giving the original's ldrsh load of it. */
s32 func_020a5338();
void func_0209dad0(void);
void func_0209e5e0(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_0209e66c(void);

/* The fields of a graphics slot that the sprite text labels read: the font
 * loaded into it (its header and frames), its palette file and the index of
 * its OAM template. */
struct LabelGfxSlot {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 file;
    /* 0x04 */ u8 unk4[2];
    /* 0x06 */ u16 unk6;
    /* 0x08 */ s16 users;
    /* 0x0A */ s16 palette;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 oam;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u32 *paletteFile;
    /* 0x18 */ u16 *charFile;
    /* 0x1C */ void *screenFile;
    /* 0x20 */ void *paletteData;
    /* 0x24 */ void *chars;
    /* 0x28 */ void *screen;
};

/* The task of func_0209e66c: a text printed one character at a time into a
 * canvas, with an optional confirmation sprite and touch buttons. Its tail
 * has the same layout as struct TextPictureTask, which func_0209d7cc frees. */
struct TextPrinterTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 counter;
    /* 0x24 */ s32 interval;
    /* 0x28 */ s32 wait;
    /* 0x2C */ u16 flags;
    /* 0x2E */ u16 index;
    /* 0x30 */ s16 limit;
    /* 0x32 */ s16 x;
    /* 0x34 */ s16 y;
    /* 0x36 */ u8 window;
    u8 unk37;
    /* 0x38 */ struct WindowImage image;
    /* 0x60 */ u16 sprite; /* 0xFFFF for none */
    u8 unk62[2];
    /* 0x64 */ u16 *text;
    /* 0x68 */ s32 buttons; /* a button group's task id */
    /* 0x6C */ u16 *buffer;
};

/* Starts a text printer task for text in window at (x, y), width by height
 * tiles, with font and flags, and returns its task id. */
s32 func_0209e9cc(void *text, u8 windowIndex, s32 x, s32 y, s16 width, s16 height, u16 font, u16 flags) {
    struct TextPrinterTask *task;
    struct ButtonGroup *group;
    struct Window *window;
    u16 *map;
    s32 row;
    s32 col;

    /* match depends on the display-select read before the window lookup: the
     * original reads POWCNT1 there, which gives its prologue loads and register
     * use. */
    (void) GX_GetDispSelect();
    window         = getWindow(windowIndex);
    task           = createTask(func_0209e66c, 0x11D);
    task->state    = 0;
    task->wait     = 0;
    task->counter  = 0;
    task->interval = 0xA;
    if (window->flags & 1) {
        task->flags = flags | 1;
    } else {
        task->flags = flags;
    }
    task->index   = 0;
    task->limit   = 1;
    task->x       = x;
    task->y       = y;
    task->buttons = 0;
    task->window  = windowIndex;
    task->sprite  = 0xFFFF;
    task->buffer  = heapAlloc(width * height * 2, 4);
    map           = (task->flags & 2) ? window->unk20 : window->unk24;
    for (row = 0; row < height; row++) {
        for (col = 0; col < width; col++) {
            /* match depends on the parenthesized index expression: it gives
             * the original's instruction order and register use. */
            task->buffer[row * width + col] = map[window->width * y + (col + x)];
        }
        y++;
    }
    if (task->flags & 2) {
        task->image.bg = window->unk3;
    } else {
        task->image.bg = window->unk2;
    }
    task->image.tiles  = 0xFFFF;
    task->image.file   = font;
    task->image.width  = width;
    task->image.height = height;
    task->image.pixels = NULL;
    task->image.map    = NULL;
    if (task->flags & 1) {
        task->image.flags = 1;
    } else {
        task->image.flags = 0;
    }
    func_020a6b10(&task->image);
    func_020a6118(&task->image, 3);
    func_020a6110(&task->image, 0xF);
    func_020a6a40(&task->image);
    func_0209d2d0(func_0209e344(text), (u16 *) &data_021da570);
    func_0209e238((u16 *) &data_021da570, &task->image, (s16) (task->image.width * 8));
    task->text = (u16 *) &data_021da570;
    if ((task->flags & 4) == 0) {
        task->buttons = createButtonGroup(0, 0, func_0209e5e0);
        addRectButton(0, 0, 0x100, 0xC0, 0, task->buttons);
        group          = findTask(task->buttons);
        group->work[0] = (s16) getTaskId(task);
    }
    return getTaskId(task);
}

/* Runs a text printer task: prints one character every interval frames, waits
 * for its confirmation button, then clears the canvas and ends the task. */
void func_0209e66c(void) {
    struct TextPrinterTask *task = (struct TextPrinterTask *) getCurrentTask();
    struct Window *window;
    struct WindowImage *image;

    window = getWindow(task->window);
    image  = &task->image;
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    if (getGameFlag(0x3F6) != 0 && getGameFlag(0x3F3) != 0) {
        task->state = 10000;
    }
    switch (task->state) {
        case 0:
            if (task->flags & 0x10) {
                task->counter = 0;
            }
            task->counter--;
            if (task->counter > 1) {
                return;
            }
            task->counter = task->interval;
            task->index   = (u16) func_020a5338(&task->image, task->text, (u16) (task->index & 0xFFF), (s16) task->limit);
            if (task->flags & 2) {
                func_020a5c6c(&task->image, task->x, task->y, task->window);
            } else {
                func_020a5bbc(&task->image, task->x, task->y, task->window);
            }
            if (task->index & 0xC000) {
                task->state = 500;
            }
            if (task->index == 0) {
                task->state = 10000;
            }
            if (task->state == 0) {
                return;
            }
            if ((task->flags & 4) == 0) {
                return;
            }
            task->wait = 0x46;
            if (task->state == 500) {
                task->state = 600;
            }
            return;
        case 500:
            if (task->flags & 1) {
                task->sprite =
                    (u16) createLoopingMainSprite(0x21A, (s16) ((window->x + task->x + task->image.width) * 8),
                                                  (s16) ((window->y + task->y + task->image.height - 1) * 8), 0xF, 0, 1, 0, 0);
            } else {
                task->sprite =
                    (u16) createLoopingSubSprite(0x21A, (s16) ((window->x + task->x + task->image.width) * 8),
                                                 (s16) ((window->y + task->y + task->image.height - 1) * 8), 0xF, 0, 1, 0, 0);
            }
            task->state++;
            return;
        case 501:
            if ((task->flags & 8) == 0) {
                return;
            }
            playSound(1);
            if (task->flags & 1) {
                freeSubSprite(task->sprite);
            } else {
                freeMainSprite(task->sprite);
            }
            task->sprite = 0xFFFF;
            /* fall through */
        case 600:
            func_020a6ae8(image->pixels, image->unk8, (s16) (image->width * image->height));
            image->unk16 = 0;
            image->unk18 = 0;
            if (task->index & 0x4000) {
                task->state = 10000;
            } else {
                task->state = 0;
            }
            return;
        case 10000:
            func_0209d7cc(getTaskId(task));
            return;
    }
}

/* The button callback of func_0209e9cc's printer: follows the pad and touch
 * in the printer's flags. */
void func_0209e5e0(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct TextPrinterTask *task;
    u16 held;

    task = findTask(group->work[0]);
    held = getPadHeld();
    if (task == NULL) {
        return;
    }
    task->flags &= ~0x18;
    if ((held & 3) != 0 || getTouchHeld() != 0) {
        task->flags |= 0x10;
    }
    if (takeButtonGroupTap(getTaskId(group)) != 1 && (getPadPressed() & 3) == 0) {
        return;
    }
    task->flags |= 8;
}

/* Expands a text: replaces the text arguments, the friend code, the player
 * name and the Digimon name with their characters. Returns the expanded text
 * in a new VRAM transfer buffer. */
void *func_0209e344(void *text) {
    /* match depends on the declaration order: count and i before out give the
     * original's register colors. */
    s32 count;
    s32 i;
    u16 *out;
    BOOL done;
    s32 argIndex;
    s32 nameIndex;
    s32 pendingIndex;
    s32 argCopyIndex;
    s32 digimonIndex;
    u16 *arg;
    struct Digimon *digimon;

    out          = (u16 *) allocVramTransferData(0x202);
    i            = 0;
    done         = FALSE;
    count        = 0;
    argIndex     = 0;
    nameIndex    = 0;
    pendingIndex = 0;
    argCopyIndex = 0;
    digimonIndex = 0;
    while (count < 0x100 && !done) {
        /* match depends on the descending case order: it places the handlers
         * as the original does. */
        switch (((u16 *) text)[i]) {
            case 0xFFF0:
            case 0xFFF1:
            case 0xFFF2:
            case 0xFFF3:
            case 0xFFF4:
            case 0xFFF5:
            case 0xFFF6:
            case 0xFFF7:
                arg      = getTextArg((s16) (((u16 *) text)[i] - 0xFFF0));
                argIndex = 0;
                while (arg[argIndex] != 0xFFFF && arg[argIndex] != 0xFFFE) {
                    out[count++] = arg[argIndex++];
                }
                i++;
                break;
            case 0xFFED:
                nameIndex = 0;
                while (((u16 *) &data_021db5f8 + 0xF2)[nameIndex] != 0xFFFF && nameIndex < 5) {
                    out[count++] = ((s16 *) &data_021db5f8 + 0xF2)[nameIndex++];
                }
                i++;
                break;
            case 0xFFEC:
                if (M2C_FIELD(&data_021df5f8, s32 *, 0x43C) == 0) {
                    arg          = getTextArg((s16) pendingIndex);
                    argCopyIndex = 0;
                    while (arg[argCopyIndex] != 0xFFFF && arg[argCopyIndex] != 0xFFFE) {
                        out[count++] = arg[argCopyIndex++];
                    }
                } else {
                    digimon = getDigimon(M2C_FIELD(&data_021df5f8, s32 *, 0x43C));
                    if (digimon != NULL) {
                        digimonIndex = 0;
                        while (((u16 *) digimon->name)[digimonIndex] != 0xFFFF && digimonIndex < 8) {
                            out[count++] = ((s16 *) digimon->name)[digimonIndex++];
                        }
                    }
                }
                i++;
                break;
            case 0xFFE7:
                out = func_0209d168(getFriendCode(), 0xC, out, 1);
                i++;
                break;
            case 0xFFFE:
            case 0xFFFF:
                out[count++] = ((u16 *) text)[i++];
                done         = TRUE;
                break;
            default:
                out[count++] = ((u16 *) text)[i++];
                break;
        }
    }
    return out;
}

/* Wraps a text to the width lineWidth: replaces the next space of a word that
 * makes the line too long with a line break (0xFFFD). */
void func_0209e238(u16 *text, struct WindowImage *picture, s16 lineWidth) {
    s32 i;
    s16 width;
    s16 startWidth;
    s16 nextWidth;
    u16 c;

    i          = 0;
    width      = 0;
    startWidth = 0;
    nextWidth  = 0;
    while (1) {
        width += func_0209caf0(text + i, picture, 0);
        if (width > lineWidth) {
            while ((c = text[i]) < 0xFFFB && c != 0) {
                i++;
            }
            if (c == 0) {
                text[i] = 0xFFFD;
                width   = startWidth;
                i++;
            }
        } else {
            if (text[i] == 0) {
                i++;
            }
            while ((c = text[i]) < 0xFFFB && c != 0) {
                i++;
            }
        }
        if (text[i] == 0xFFFD) {
            i++;
            width = nextWidth;
        }
        c = text[i];
        /* match depends on testing each terminator separately: the original
         * returns on each in its own branch. */
        if (c == 0xFFFF) {
            return;
        }
        if (c == 0xFFFE) {
            return;
        }
    }
}

/* Creates a main-screen sprite text task for text, the same as func_0209dbc8
 * on the main screen. */
s32 func_0209df00(void *text, s16 x, s16 y, s32 palette, u16 arg4, u16 arg5, s32 arg6, u16 arg7) {
    s32 count;
    s32 i;
    struct LabelGfxSlot *slot;
    s16 spriteSize;
    u16 *frame;
    u16 *chars;
    struct SpriteTextSprite *entry;
    struct SpriteText *task;
    s16 cursorX;
    u32 *paletteFile;

    slot        = (struct LabelGfxSlot *) func_020a97c8(arg6);
    paletteFile = slot->paletteFile;
    spriteSize  = (s16) (((u32) slot->charFile[2] >> 3) * ((u32) slot->charFile[3] >> 3));
    loadMainPalette((u16) ((palette << 4) + 0x900), (u32) (paletteFile[0] << 0xF) >> 0x10, (s32) (paletteFile + 1));
    task                         = createTask(func_0209dad0, 0x401);
    task->x.part.whole           = x;
    task->x.part.frac            = 0;
    task->y.part.whole           = y;
    task->y.part.frac            = 0;
    task->unk28                  = arg4;
    M2C_FIELD(task, u16 *, 0x2A) = arg5;
    M2C_FIELD(task, s16 *, 0x2C) = (s16) palette;
    chars                        = func_0209e344(text);
    task->count                  = 0;
    while (chars[task->count] != 0xFFFF) {
        task->count++;
    }
    task->sprites = heapAlloc(task->count * 0xC, 4);
    task->tiles   = func_02085670(4, (s16) (spriteSize * task->count));
    for (i = 0; i < task->count; i++) {
        task->sprites[i].attr.halfwords[3] = 0xFFFF;
    }
    cursorX = 0;
    count   = 0;
    i       = 0;
    if (chars[0] != 0xFFFF) {
        do {
            frame = func_020a5ecc(arg6, chars[i]);
            if (chars[i] != 0) {
                entry                    = &task->sprites[count];
                entry->attr.halfwords[0] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[0];
                entry->attr.halfwords[1] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[1];
                entry->attr.halfwords[2] = (u16) (((union OamAttr *) data_02117bb0)[slot->oam].halfwords[2] |
                                                  (task->tiles + count) | (arg5 << 10) | (palette << 12));
                entry->attr.halfwords[3] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[3];
                entry->x                 = cursorX;
                entry->y                 = 0;
                putMainBgChars(4, (s16) (task->tiles + count), spriteSize, (s32) (frame + 1));
                count++;
            }
            i++;
            if (arg7 & 2) {
                cursorX += 8;
            } else {
                cursorX += frame[0];
            }
        } while (chars[i] != 0xFFFF);
    }
    task->unk3C = cursorX;
    return getTaskId(task);
}

/* Creates a sub-screen sprite text task for text, after loading the palette
 * of its font slot, and returns its task id. */
s32 func_0209dbc8(void *text, s16 x, s16 y, s32 palette, u16 arg4, u16 arg5, s32 font, u16 mode) {
    s32 count;
    s32 i;
    struct LabelGfxSlot *slot;
    s16 spriteSize;
    u16 *frame;
    u16 *chars;
    struct SpriteTextSprite *entry;
    struct SpriteText *task;
    s16 cursorX;
    u32 *paletteFile;

    slot        = (struct LabelGfxSlot *) func_020a9764(font);
    paletteFile = slot->paletteFile;
    spriteSize  = (s16) (((u32) slot->charFile[2] >> 3) * ((u32) slot->charFile[3] >> 3));
    loadSubPalette((u16) ((palette << 4) + 0x900), (u32) (paletteFile[0] << 0xF) >> 0x10, (s32) (paletteFile + 1));
    task                         = createTask(func_0209d9d8, 0x401);
    task->x.part.whole           = x;
    task->x.part.frac            = 0;
    task->y.part.whole           = y;
    task->y.part.frac            = 0;
    task->unk28                  = arg4;
    M2C_FIELD(task, u16 *, 0x2A) = arg5;
    M2C_FIELD(task, s16 *, 0x2C) = (s16) palette;
    chars                        = func_0209e344(text);
    task->count                  = 0;
    while (chars[task->count] != 0xFFFF) {
        task->count++;
    }
    task->sprites = heapAlloc(task->count * 0xC, 4);
    task->tiles   = func_020855f8(4, (s16) (spriteSize * task->count));
    for (i = 0; i < task->count; i++) {
        task->sprites[i].attr.halfwords[3] = 0xFFFF;
    }
    cursorX = 0;
    count   = 0;
    i       = 0;
    if (chars[0] != 0xFFFF) {
        do {
            frame = func_020a5e88(font, chars[i]);
            if (chars[i] != 0) {
                entry                    = &task->sprites[count];
                entry->attr.halfwords[0] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[0];
                entry->attr.halfwords[1] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[1];
                entry->attr.halfwords[2] = (u16) (((union OamAttr *) data_02117bb0)[slot->oam].halfwords[2] |
                                                  (task->tiles + count) | (arg5 << 10) | (palette << 12));
                entry->attr.halfwords[3] = ((union OamAttr *) data_02117bb0)[slot->oam].halfwords[3];
                entry->x                 = cursorX;
                entry->y                 = 0;
                putSubBgChars(4, (s16) (task->tiles + count), spriteSize, (s32) (frame + 1));
                count++;
            }
            i++;
            if (mode & 2) {
                cursorX += 8;
            } else {
                cursorX += frame[0];
            }
        } while (chars[i] != 0xFFFF);
    }
    task->unk3C = cursorX;
    return getTaskId(task);
}

/* Draws the sprites of the current main-screen sprite text, positioning each
 * one from its text's fixed position and the screen bounds and adding its OAM
 * entry. */
void func_0209dad0(void) {
    s32 i;
    struct SpriteText *text = (struct SpriteText *) getCurrentTask();
    struct SpriteTextSprite *entry;
    s16 x;
    s16 y;
    union OamAttr *attr;

    for (i = 0; i < text->count; i++) {
        entry = &text->sprites[i];
        if ((u16) entry->attr.attr[3] == 0xFFFF) {
            continue;
        }
        x = text->x.part.whole + entry->x;
        y = text->y.part.whole + entry->y;
        if (x < -0x40) {
            x = -0x40;
        } else if (x > 0x100) {
            x = 0x100;
        }
        if (y < -0x40) {
            y = -0x40;
        } else if (y > 0xC0) {
            y = 0xC0;
        }
        attr             = &entry->attr;
        attr->words[0]   = (attr->words[0] & 0xFE00FFFF) | (((u32) x & 0x1FF) << 16);
        ((u8 *) attr)[0] = (u8) y;
        addMainOamEntry(attr, text->unk28);
    }
}
