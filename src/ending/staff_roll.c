#include "ending/staff_roll.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "nitro/pad.h"

/* Starts the staff roll: its two picture tasks and its text task. */
void startStaffRoll(void) {
    startStaffRollPictures();
    startStaffRollText();
}

/* Returns whether the staff roll has ended: none of its tasks is left. */
s32 isStaffRollDone(void) {
    if (data_021f5c80 != 0 || data_021f5c7c != 0) {
        return FALSE;
    }
    return TRUE;
}

/* Starts the staff roll's two picture tasks, func_020c94e4 and func_020c9738,
 * the first of which ends the second. */
s32 startStaffRollPictures(void) {
    s32 id;
    struct StaffRollPictures *first;
    struct StaffRollPictures *second;

    first          = createTask(&func_020c94e4, 0x113);
    first->state   = 0;
    first->wait    = 0;
    second         = createTask(&func_020c9738, 0x113);
    second->state  = 0;
    second->wait   = 0;
    first->otherId = getTaskId(second);
    id             = getTaskId(first);
    data_021f5c80  = id;
    return id;
}

/* Asks the staff roll's picture task id to end. */
void func_020c9954(s32 id) {
    struct StaffRollPictures *pictures;

    pictures        = findTask(id);
    pictures->state = STAFF_ROLL_END;
}

/* The staff roll's second picture task: makes its four scrolling sprites,
 * moves them a frame and frees them when the roll ends. match depends on
 * calling func_0203f840 without a prototype: its two union Fixed16 offsets
 * are passed by value, as its callers do. */
void func_020c9738(void) {
    struct StaffRollPictures *pictures;
    struct Sprite *sprite;
    union Fixed16 dx;
    union Fixed16 dy;
    s32 i;

    pictures = (struct StaffRollPictures *) getCurrentTask();
    switch (pictures->state) {
        case 0:
            pictures->sprites[0] = createLoopingSubSprite(0x437, 0x60, 0x38, 0, 0, 0xC0, 3, 0);
            pictures->sprites[1] = createLoopingSubSprite(0x437, 0x18, 0x18, 0, 0, 0xC0, 3, 1);
            pictures->sprites[2] = createLoopingSubSprite(0x437, 0x80, 0x8, 0, 0, 0xC0, 3, 1);
            pictures->sprites[3] = createLoopingSubSprite(0x437, 0xCE, 0x50, 0, 0, 0xC0, 3, 2);
            pictures->state      = 500;
            break;
        case 500:
            dx.value = -0x2000;
            dy.value = 0;
            func_0203f840(pictures->sprites[0], dx, dy);
            dx.value = -0x4000;
            func_0203f840(pictures->sprites[1], dx, dy);
            dx.value = -0x1000;
            func_0203f840(pictures->sprites[2], dx, dy);
            dx.value = -0xC00;
            func_0203f840(pictures->sprites[3], dx, dy);
            for (i = 0; i < 4; i++) {
                sprite = getMainSprite(pictures->sprites[i]);
                if (sprite->x < -0x40) {
                    sprite->x = 0x140;
                }
            }
            break;
        case 10000:
            freeMainSprite(pictures->sprites[0]);
            freeMainSprite(pictures->sprites[1]);
            freeMainSprite(pictures->sprites[2]);
            freeMainSprite(pictures->sprites[3]);
            endTask(pictures);
            break;
    }
}

/* The staff roll's first picture task: loads the backgrounds and their
 * palette effect, fades them in, waits for the text and closes. */
void func_020c94e4(void) {
    struct StaffRollPictures *pictures;
    struct BgGraphics gfx;

    pictures = (struct StaffRollPictures *) getCurrentTask();
    if (pictures->wait != 0) {
        pictures->wait--;
        return;
    }
    switch (pictures->state) {
        case 0:
            lockMainPalettes();
            func_020ac1f8();
            func_020a3454(4);
            func_02086df4(0xA9, (s32 *) &gfx);
            pictures->unk28 = func_02085f34(&gfx, 3, 0xFFFF, 0, 0, 0, 0x20, 0x18, 0, 0);
            func_02086df4(0xAB, (s32 *) &gfx);
            pictures->unk24 = func_02085f34(&gfx, 1, 0xFFFF, 1, 0, 0, 0x20, 0x18, 0, 0);
            pictures->state++;
            break;
        case 1:
            unlockMainPalettes();
            func_02086df4(0xAA, (s32 *) &gfx);
            pictures->unk26 = func_02085f34(&gfx, 2, 0xFFFF, 1, 0, 0, 0x20, 0x18, 0, 0);
            pictures->unk2A = func_02083ea8(2, 0xE, 6, 1, 10000);
            fadeInMainPalette(0, 0x100, 0, 0, 1);
            fadeInMainPalette(0x900, 0x100, 0, 0, 1);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 1);
            pictures->state++;
            break;
        case 2:
            if (isMainPaletteEffectRunning(-1) == 0) {
                pictures->state = 500;
            }
            break;
        case 500:
            if (isStaffRollTextRunning() == 0) {
                pictures->state = 10000;
            }
            break;
        case 10000:
            func_020c9494();
            break;
    }
}

/* Ends the staff roll's picture task: ends the second task, stops its palette
 * effect, frees its background and its task. */
void func_020c9494(void) {
    struct StaffRollPictures *pictures;

    pictures = findTask(data_021f5c80);
    func_020c9954(pictures->otherId);
    stopMainPaletteEffectsButFades(pictures->unk2A);
    func_0208577c(2, pictures->unk26);
    func_020ac1f8();
    endTask(pictures);
    data_021f5c80 = 0;
}

/* Starts the staff roll's text task, func_020c8e7c, which shows
 * /dat/msg/staff.sdb. */
s32 startStaffRollText(void) {
    s32 id;
    struct StaffRoll *roll;

    roll          = createTask(&func_020c8e7c, 0x113);
    roll->state   = 0;
    roll->wait    = 0;
    id            = getTaskId(roll);
    data_021f5c7c = id;
    return id;
}

/* The staff roll's text task: sets up the window, background and palette
 * effect, then shows each line of the roll and fades the palettes out. */
void func_020c8e7c(void) {
    struct StaffRoll *roll;
    struct StaffRollLine *line;
    struct WindowParams params;
    struct BgGraphics gfx;
    u16 pressed;
    u16 textFlags;
    u16 font;

    roll    = (struct StaffRoll *) getCurrentTask();
    pressed = getPadPressed();
    getPadHeld();
    if (roll->wait != 0) {
        roll->wait--;
        return;
    }
    switch (roll->state) {
        case 0:
            playBgm(0x1D);
            roll->unk22 = 0;
            roll->unk24 = 0x2E;
            lockSubPalettes();
            func_020ac1cc();
            func_020a3454(0xC);
            func_020aa308(0, 1);
            func_020a9ae0(1, -1, 0xC);
            func_020a9ae0(0, -1, 0xE);
            func_020a9ae0(6, -1, 0xD);
            func_020a9ae0(2, -1, 0xF);
            roll->unk28 = func_020aa1a4(0xAC, -1, 0);
            func_02086df4(0xF, (s32 *) &gfx);
            roll->unk2A     = func_02085eac(&gfx, 3, 0xFFFF, 7, 0, 0, 0x20, 0x18, 0, 0);
            roll->unk2C     = func_02083e78(0x72, 0xE, 6, 1, 10000);
            params.flags    = 1;
            params.x        = 0;
            params.y        = 0;
            params.gfxSlot  = roll->unk28;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x20;
            params.height   = 0x18;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0x150;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            roll->window    = func_020a91c4(&params);
            loadTextBank(0x58);
            roll->state++;
            break;
        case 1:
            unlockSubPalettes();
            fadeInSubPalette(0, 0x100, 0, 1, 1);
            fadeInSubPalette(0x900, 0x100, 0, 1, 1);
            fadeInSubPalette(0xA00, 0x300, 0, 1, 1);
            roll->state++;
            break;
        case 2:
            if (isSubPaletteEffectRunning(-1) == 0) {
                roll->state = 500;
            }
            break;
        case 500:
            roll->unk26 = 0;
            line        = &data_021282c0[roll->unk22];
            textFlags   = 0x82;
            font        = 2;
            if (line->flags & 0x20) {
                textFlags &= ~2;
            }
            if (line->flags & 2) {
                textFlags |= 4;
            }
            if (line->flags & 4) {
                font = 0;
            }
            if (line->flags & 8) {
                font = 6;
            }
            if (line->text != -1) {
                func_020a6990(roll->window, 3, 8, 0x1C, 0xC, func_0209d6f8(line->text), 0, font, textFlags);
            } else {
                func_020a8a98(roll->window, -1, -1, -1, -1, 0xFFFF);
            }
            func_020aa7bc(1, roll->unk26);
            roll->state++;
            break;
        case 501:
            roll->unk26++;
            line = &data_021282c0[roll->unk22];
            if (roll->unk26 > 100) {
                roll->unk26 = 100;
                roll->wait  = line->frames;
                if (line->flags & 0x10) {
                    roll->state += 2;
                } else {
                    roll->state++;
                }
            }
            func_020aa7bc(1, roll->unk26);
            break;
        case 502:
            roll->unk26--;
            if (roll->unk26 < 0) {
                roll->unk26 = 0;
                roll->wait  = 0x3C;
                roll->state++;
            }
            func_020aa7bc(1, roll->unk26);
            break;
        case 503:
            roll->unk22++;
            if (roll->unk22 < roll->unk24) {
                roll->state = 500;
            } else {
                roll->state = 600;
            }
            break;
        case 600:
            if (pressed & PAD_BUTTON_A) {
                fadeOutMainPalette(0, 0x100, 0, 1, 1);
                fadeOutMainPalette(0x900, 0x100, 0, 1, 1);
                fadeOutMainPalette(0xA00, 0x800, 0, 1, 1);
                fadeOutSubPalette(0, 0x100, 0, 1, 1);
                fadeOutSubPalette(0x900, 0x100, 0, 1, 1);
                fadeOutSubPalette(0xA00, 0x800, 0, 1, 1);
                roll->state++;
            }
            break;
        case 601:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            roll->state = 10000;
            break;
        case 10000:
            endStaffRollText();
            setGameFlag(0x404);
            setGameFlag(0x405);
            setGameFlag(0x406);
            setGameFlag(0x3ED);
            break;
    }
}

/* Returns whether the staff roll's text task is running. */
s32 isStaffRollTextRunning(void) {
    if (data_021f5c7c != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Ends the staff roll's text task: frees its window and what it took, and
 * the text. */
void endStaffRollText(void) {
    struct StaffRoll *roll;

    roll = findTask(data_021f5c7c);
    closeWindow(roll->window);
    stopSubPaletteEffectsButFades(roll->unk2C);
    func_02085710(3, roll->unk2A);
    func_020a9610(roll->unk28);
    func_020a9844(2);
    func_020a9844(0);
    func_020a9844(6);
    func_020a9844(1);
    freeTextBank();
    func_020ac1cc();
    endTask(roll);
    data_021f5c7c = 0;
}
