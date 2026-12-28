#include "engine/window/message_box.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/farm_groups.h"
#include "title/title_menu.h"

/* The DS's memory and registers. */
#define HW_BG_PLTT 0x05000000
#define HW_DB_BG_PLTT 0x05000400 /* the sub screen's; "DB" as NitroSDK names it */
#define PALETTES_SIZE 0x400
#define HW_BG_VRAM 0x06000000
#define HW_DB_BG_VRAM 0x06200000
#define HW_OBJ_VRAM 0x06400000
#define HW_DB_OBJ_VRAM 0x06600000
#define HW_OAM 0x07000000
#define HW_DB_OAM 0x07000400
#define REG_BLDCNT 0x04000050
#define REG_DB_BLDCNT 0x04001050

#define UI_FLAG_MESSAGE 1
#define UI_FLAG_TITLE_MENU 3
#define FLAG_UNK400 0x400 /* clear while the title menu runs */
#define RESULT_NONE 9999

/* The button group's callback: records the touch and moves the cursor's
 * highlight; the callback of the message window's buttons. */
void messageWindowButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct Menu *menu;
    struct Rect rect;
    s32 choice;

    menu = findTask(MENU_TASK_ID);
    if (menu == NULL) {
        return;
    }
    getWindow(menu->window);
    choice = getChosenButton(group->task.id);
    if (choice >= 0) {
        menu->result = choice;
        playSound(1);
    }
    if (menu->cursor == cursor) {
        return;
    }
    menu->cursor = cursor;
    rect.x       = 1;
    rect.y       = menu->cursor * 5 + 0xB;
    rect.width   = 0x1A;
    rect.height  = 5;
    drawWindowFrame24(menu->window, (s8) menu->gfxSlot, rect, menu->unk50[0], menu->unk50[1]);
    redrawWindow(menu->window);
}

/* Closes the message window's task (closeMessageWindow), ending its palette
 * effects, button group, window and font slot. */
void closeMessageWindow(void) {
    struct Menu *menu;

    if (getUiFlag(UI_FLAG_MESSAGE) == 0) {
        return;
    }
    menu = findTask(MENU_TASK_ID);
    if (menu == NULL) {
        return;
    }
    if (menu->unk3E != -1) {
        if (menu->flags & 4) {
            stopMainPaletteEffects(menu->unk3E);
        } else {
            stopSubPaletteEffects(menu->unk3E);
        }
    }
    if (menu->buttons != 0xFFFF) {
        closeButtonGroup(menu->buttons);
    }
    closeWindowAndClear(&menu->window);
    releaseFontSlot((s8) menu->gfxSlot);
    endTask(menu);
    clearUiFlag(UI_FLAG_MESSAGE);
}

/* Returns the result of the message window (struct Menu), or 9999 when none
 * is open. */
s32 getMessageWindowResult(void) {
    struct Menu *menu;

    if (getUiFlag(UI_FLAG_MESSAGE) == 0) {
        return RESULT_NONE;
    }
    menu = findTask(MENU_TASK_ID);
    return menu->result;
}

/* Returns whether the message window's window has flag 0x200
 * (hasWindowFlag200). */
s32 isMessageWindowFlag200Set(void) {
    struct Menu *menu;

    if (getUiFlag(UI_FLAG_MESSAGE) == 0) {
        return FALSE;
    }
    menu = findTask(MENU_TASK_ID);
    return hasWindowFlag200(menu->window);
}

/* Shows one of getFarmText's texts in the message window (showMessageWindowText). */
void showFarmMessageWindowText(s32 index, s32 value, s32 value2) {
    showMessageWindowText(getFarmText(index), value, value2);
}

/* Shows text in the message window if it is open, or puts it in the window
 * with the cursor, palette, second color and flags. */
void showMessageWindowText(void *text, s32 cursor, s32 flags) {
    struct Menu *menu;
    struct Window *window;
    struct Rect rect;

    if (getUiFlag(UI_FLAG_MESSAGE) == 0) {
        return;
    }
    menu   = findTask(MENU_TASK_ID);
    window = getWindow(menu->window);
    menu->flags &= ~0xC2;
    menu->flags |= flags;
    menu->text   = text;
    menu->result = -1;
    if (cursor > -1) {
        menu->cursor = cursor;
    }
    if (menu->buttons != 0xFFFF) {
        if (menu->flags & 4) {
            stopMainPaletteEffects(menu->unk3E);
            restoreMainPalette((s16) ((menu->palette << 4) + 0xF), 1);
        } else {
            stopSubPaletteEffects(menu->unk3E);
            restoreSubPalette((s16) ((menu->palette << 4) + 0xF), 1);
        }
        closeButtonGroup(menu->buttons);
        menu->buttons = 0xFFFF;
        menu->unk3E   = -1;
        fillWindowMap24(menu->window, menu->unk50[0], menu->unk50[1], menu->unk50[2], menu->unk50[3], window->unk4);
    }
    drawWindowTextBg2(menu->window, menu->textX, menu->textY, menu->textWidth, menu->textHeight, menu->text, 0,
                      (u8) menu->palette, 3, 2, 0);
    setWindowSpritePosition(menu->window, 0, 0x3E7, 0x3E7);
    if ((flags & 2) == 0) {
        menu->count    = 2;
        menu->buttons  = createButtonGroup(7, menu->cursor, messageWindowButtonCallback);
        menu->unk40[0] = addRectButton((s16) ((window->x + menu->unk50[0]) * 8), (s16) ((window->y + menu->unk50[1]) * 8),
                                       0x60, 0x20, 0, menu->buttons);
        menu->unk40[1] = addRectButton((s16) ((window->x + menu->unk50[0]) * 8 + 0x70),
                                       (s16) ((window->y + menu->unk50[1]) * 8), 0x60, 0x20, 0, menu->buttons);
        rect.x         = 1;
        rect.y         = menu->cursor * 5 + 0xB;
        rect.width     = 0x1A;
        rect.height    = 5;
        drawWindowFrame24(menu->window, (s8) menu->gfxSlot, rect, menu->unk50[0], menu->unk50[1]);
        redrawWindow(menu->window);
        setWindowSpritePosition(menu->window, 0, (s16) ((window->x + 0x17) * 8 + 0x100), (s16) ((window->y + 7) * 8));
        menu->state = 0x1F4;
    } else {
        if (menu->flags & 0x40) {
            menu->state = 0x2BC;
            return;
        }
        setWindowSpritePosition(menu->window, 0, (s16) ((window->x + menu->unk58[0]) * 8),
                                (s16) ((window->y + menu->unk58[1]) * 8));
        menu->state = 0x258;
    }
}

/* Prints two texts into the message window: the first in its text rect, the
 * second at (4, 13), 0x78 pixels in, with the next palette. */
void printMessageWindowTexts(void *text0, void *text1) {
    struct Menu *menu;

    if (getUiFlag(UI_FLAG_MESSAGE) == 0) {
        return;
    }
    menu = findTask(MENU_TASK_ID);
    drawWindowTextBg2(menu->window, menu->textX, menu->textY, menu->textWidth, menu->textHeight, text0, 0, (u8) menu->palette,
                      3, 2, 0);
    drawWindowTextBg2(menu->window, 4, 0xD, 7, 2, text1, 0x78, (u8) (menu->palette + 1), 5, 2, 2);
}

/* Clears the main screen's palettes and graphics (clearMainScreenGraphics). */
void clearMainScreenPalettesAndGraphics(void) {
    MIi_CpuClearFast(0, HW_BG_PLTT, PALETTES_SIZE);
    clearMainPalettesDirty();
    clearMainScreenGraphics();
}

/* The same for the sub screen (clearSubScreenGraphics). */
void clearSubScreenPalettesAndGraphics(void) {
    MIi_CpuClearFast(0, HW_DB_BG_PLTT, PALETTES_SIZE);
    clearSubPalettesDirty();
    clearSubScreenGraphics();
}

/* Clears the main screen's background and object graphics and its OAM, and
 * resets its backgrounds and blending. */
void clearMainScreenGraphics(void) {
    MIi_CpuClearFast(0, HW_BG_VRAM, 0x80000);
    MIi_CpuClearFast(0, HW_OBJ_VRAM, 0x40000);
    MIi_CpuClearFast(0, HW_OAM, 0x400);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    *(s16 *) REG_BLDCNT = 0;
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setMainBgPriorities(0, 1, 2, 3);
}

/* The same for the sub screen. */
void clearSubScreenGraphics(void) {
    MIi_CpuClearFast(0, HW_DB_BG_VRAM, 0x20000);
    MIi_CpuClearFast(0, HW_DB_OBJ_VRAM, 0x20000);
    MIi_CpuClearFast(0, HW_DB_OAM, 0x400);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    *(s16 *) REG_DB_BLDCNT = 0;
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
    setSubBgPriorities(0, 1, 2, 3);
}

/* Opens the title menu. */
void openTitleMenu(void) {
    struct TitleMenu *menu;

    menu          = createTask(&runTitleMenu, 0x10A);
    data_021e5ae0 = getTaskId(menu);
    menu->state   = 0;
    menu->wait    = 0;
    clearGameFlag(FLAG_UNK400);
    setUiFlag(UI_FLAG_TITLE_MENU);
}
