#include "engine/window/choice_dialog.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/system/system.h"
#include "engine/text/expand_text.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/window/dialogue_window.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The task func_020a85a0 starts, func_020a8004's. */
struct ChoiceDialogTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ u16 kind; /* bit 0: B doesn't cancel, bit 1: at y 0xD */
    /* 0x26 */ s16 value; /* 0 to 100, how far the dialog is shown */
    /* 0x28 */ s32 buttons; /* the button group's task id */
    /* 0x2C */ u8 unk2C[4];
    /* 0x30 */ void *text;
    /* 0x34 */ void *text2;
    /* 0x38 */ s16 result; /* the choice, or -1 for cancel */
    /* 0x3A */ u8 paletteEffect; /* from func_020839c8 */
    /* 0x3B */ s8 gfxSlot; /* from func_020a9da0 */
};

/* The choice dialog's task: sets up its window and graphics, shows the
 * dialog a tenth at a time, waits for the button group's choice, then hides
 * it again and closes. */
void func_020a8004(void) {
    struct ChoiceDialogTask *task;
    struct WindowParams params;
    struct Window *window;
    struct Rect rect;
    struct ButtonGroup *group;

    task = (struct ChoiceDialogTask *) getCurrentTask();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            func_020aa308(0, 1);
            task->gfxSlot = (s8) func_020a9da0(0x5D, -1, 0xE);
            func_020a9ae0(1, -1, 0xF);
            func_020a9ae0(2, -1, 0xF);
            /* match depends on assigning x in both arms and flags after
             * them: the stores come out in this order, conditional on kind. */
            if (task->kind & 2) {
                params.x = 2;
                params.y = 0xD;
            } else {
                params.x = 2;
                params.y = 0;
            }
            params.flags    = 0xD;
            params.gfxSlot  = task->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x1C;
            params.height   = 0xB;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xB0;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            data_021e33dc   = func_020a91c4(&params);
            window          = getWindow((u8) data_021e33dc);
            task->value     = 0;
            func_020a7c14(window->unk24, 0x1C, 0xB, window->unk6, task->value);
            task->paletteEffect = (u8) func_020839c8(0xEB, 1, 0x5BFF, 0x46, 0, 2, 0x2710);
            playSound(5);
            task->state++;
            return;
        case 1:
            window = getWindow((u8) data_021e33dc);
            task->value += 10;
            if (task->value > 100) {
                task->value   = 100;
                window->unk2C = 0xB;
                task->buttons = createButtonGroup(2, 0, func_020a7d94);
                addRectButton((s16) (window->x * 8), (s16) (window->y * 8), 0xE0, 0x2C, 0, task->buttons);
                addRectButton((s16) (window->x * 8), (s16) ((window->y + 6) * 8 - 4), 0xE0, 0x2C, 0, task->buttons);
                task->state++;
            }
            rect.x      = window->unk2A;
            rect.y      = window->unk2C;
            rect.width  = window->width;
            rect.height = window->height;
            func_020a8974((u8) data_021e33dc, task->gfxSlot, rect, 0, 0);
            func_020a7c14(window->unk24, 0x1C, 0xB, window->unk6, task->value);
            redrawWindow((u8) data_021e33dc);
            return;
        case 2:
            func_020a7f04((u8) data_021e33dc, task->text, task->text2);
            task->state = 0x1F4;
            return;
        case 0x1F4:
            group = findTask(task->buttons);
            if (group->work[0] == 0) {
                return;
            }
            task->result = group->work[0];
            closeButtonGroup(task->buttons);
            stopSubPaletteEffects(task->paletteEffect);
            restoreSubPalette(0xEB, 1);
            task->paletteEffect = (u8) func_020839c8(0xEB, 1, 0x5BFF, 0x46, 0, 8, 0x2710);
            task->wait          = 0x32;
            task->state++;
            return;
        case 0x1F5:
            getWindow((u8) data_021e33dc);
            task->state = 0x2710;
            task->value = 100;
            return;
        case 0x2710:
            window = getWindow((u8) data_021e33dc);
            task->value -= 10;
            if (task->value < 0) {
                task->state++;
            }
            rect.x      = window->unk2A;
            rect.y      = window->unk2C;
            rect.width  = window->width;
            rect.height = window->height;
            func_020a8974((u8) data_021e33dc, task->gfxSlot, rect, 0, 0);
            func_020a7c14(window->unk24, 0x1C, 0xB, window->unk6, task->value);
            redrawWindow((u8) data_021e33dc);
            return;
        case 0x2711:
            stopSubPaletteEffects(task->paletteEffect);
            closeWindow((u8) data_021e33dc);
            data_021e33dc = 0;
            releaseGfxSlot(task->gfxSlot);
            func_020a9844(1);
            func_020a9844(2);
            data_021e33d0 = task->result;
            endTask(task);
            data_021e33d8 = 0;
            return;
    }
}

/* Prints two texts side by side, at x 0 and 0x58, into the text box of
 * data_021e33dc, each moved up by its number of lines (func_0209d02c). */
void func_020a7f04(s32 index, void *text0, void *text1) {
    void *text;
    s32 lines;

    getWindow(index);
    text  = func_0209e344(text0);
    lines = func_0209d02c(text);
    func_020a68cc((u8) data_021e33dc, 3, (s16) (3 - lines), 0x16, (s16) (4 - (2 - lines)), text, 0, 0xE, 3, 2, 4);
    text  = func_0209e344(text1);
    lines = func_0209d02c(text);
    func_020a68cc((u8) data_021e33dc, 3, (s16) (8 - lines), 0x16, (s16) (4 - (2 - lines)), text, 0x58, 0xE, 3, 2, 4);
}

/* The choice dialog's button group callback: puts the choice in the group's
 * work[0] and redraws the highlight of the option touched. */
void func_020a7d94(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct ChoiceDialogTask *task;
    struct Window *window;
    struct Rect rect;
    u16 pressed;

    task    = findTask(data_021e33d8);
    pressed = getPadPressed();
    window  = getWindow((u8) data_021e33dc);
    if (group->work[0] != 0) {
        return;
    }
    if (takeButtonGroupTap(getTaskId(group)) == 1 || (pressed & PAD_BUTTON_A) != 0) {
        playSound(1);
        group->work[0] = cursor + 1;
    }
    if ((task->kind & 1) == 0 && (pressed & PAD_BUTTON_B) != 0) {
        playSound(3);
        group->work[0] = -1;
        return;
    }
    if (touched != cursor) {
        return;
    }
    window->unk2C = (cursor + 1) * 11;
    rect.x        = window->unk2A;
    rect.y        = window->unk2C;
    rect.width    = window->width;
    rect.height   = window->height;
    func_020a8974((u8) data_021e33dc, task->gfxSlot, rect, 0, 0);
    func_020a7f04((u8) data_021e33dc, task->text, task->text2);
    redrawWindow((u8) data_021e33dc);
}

/* Updates the reveal of a tile map at value percent: the middle columns take
 * the map's outer columns, and the rest is filled with color. */
void func_020a7c14(u16 *map, s32 width, s32 height, u16 color, s32 value) {
    /* match depends on the declaration order and on filled being s16: they
     * give the original's registers and the fill's 16-bit scaling. */
    s32 half;
    u16 center0;
    u16 center1;
    s32 i;
    s32 y;
    s16 filled;

    if (width % 2) {
        half    = width / 2;
        center1 = (u16) (half + 1);
        center0 = center1;
    } else {
        half    = width / 2;
        center0 = (u16) (half - 1);
        center1 = (u16) (center0 + 1);
    }
    if (value > 100) {
        value = 100;
    }
    if (value < 0) {
        value = 0;
    }
    filled = value * width / 100 / 2;
    for (i = 0; i < filled; i++) {
        for (y = 0; y < height; y++) {
            map[y * width + center0 - i] = map[y * width + center0 - i - (half - filled)];
            map[y * width + center1 + i] = map[y * width + center1 + i + (half - filled)];
        }
    }
    for (i = filled; i < half; i++) {
        for (y = 0; y < height; y++) {
            map[y * width + center0 - i] = color;
            map[y * width + center1 + i] = color;
        }
    }
}

/* Opens the text box of func_020a78a4; script commands open it. */
void func_020a7bac(u16 unk28, u16 unk2C, u16 unk2A, u16 unk2E, u16 unk26) {
    struct TextBox *box;

    box           = createTask(&func_020a78a4, 0x11D);
    box->state    = 0;
    box->unk20    = 0;
    box->unk28    = unk28;
    box->unk2C    = unk2C;
    box->unk2A    = unk2A;
    box->unk26    = unk26;
    box->unk2E    = unk2E;
    data_021e33e0 = getTaskId(box);
}
