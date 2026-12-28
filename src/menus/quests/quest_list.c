#include "menus/quests/quest_list.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/card_backup.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "link/wifi_matching.h"

/* The quest list's task: starts the windows and sprites, handles the open
 * list's buttons, and closes it. */
void runQuestList(void) {
    struct QuestList *list;
    struct Window *window;
    struct WindowParams params;
    u16 text[0x10];
    s32 i;

    list = (struct QuestList *) getCurrentTask();
    if (list->unk1E != 0) {
        list->unk1E--;
        return;
    }
    switch (list->state) {
        case 0:
            list->unk28 = 0;
            list->unk2A = 0;
            list->unk2C = 0;
            list->unk2E = 0;
            list->unk20 = 0;
            buildQuestOrder(list->quests, (s8) list->unk2E);
            list->fonts[0] = loadSubFontFileSlot(0xC, -1, list->unk21);
            list->fonts[1] = loadSubFontFileSlot(0x61, -1, (s8) (list->unk21 + 1));
            list->state++;
            break;
        case 1:
            params.flags     = 0x2001;
            params.x         = 0;
            params.y         = 0;
            params.gfxSlot   = list->windows[1];
            params.unk8      = 0;
            params.unkA      = 0;
            params.width     = 0x20;
            params.height    = 4;
            params.unk10     = 0;
            params.unk12     = 0;
            params.unk14     = 8;
            params.unk16     = 0xFFFF;
            params.unk18     = 0xFFFF;
            params.callback  = NULL;
            list->windows[2] = createWindow(&params);
            formatNumber(countSetFlags1C9() * 100 / 60, 3, text, 2);
            drawWindowText(list->windows[2], 0x19, 1, 4, 2, text, 0, 2, 0x88);

            params.flags       = 1;
            params.x           = 0;
            params.y           = 0x14;
            params.gfxSlot     = list->fonts[0];
            params.unk8        = 0;
            params.unkA        = 0x14;
            params.width       = 0x20;
            params.height      = 4;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            list->windows[1]   = createWindow(&params);
            window             = getWindow((u8) list->windows[1]);
            window->sprites[0] = createLoopingMainSprite(0x1F7, (s16) (window->x * 8 + 0x14), (s16) (window->y * 8 + 8),
                                                         (u16) (list->unk22 + 1), 0, 0, 0, 0);
            window->sprites[1] = createLoopingMainSprite(0x228, (s16) (window->x * 8 + 0xA4), (s16) (window->y * 8 + 0x10),
                                                         (u16) (list->unk22 + 1), 0, 0, 0, 0);

            /* match depends on assigning these fields in this order. */
            params.flags     = 1;
            params.x         = 1;
            params.y         = 4;
            params.gfxSlot   = list->fonts[1];
            params.unkA      = 0x18;
            params.width     = 0x1E;
            params.height    = 0xE;
            params.unk14     = 0xD8;
            params.unk8      = 0;
            params.unk10     = 0;
            params.unk12     = 0;
            params.callback  = NULL;
            params.unk16     = 0xFFFF;
            params.unk18     = 0xFFFF;
            list->windows[0] = createWindow(&params);
            window           = getWindow((u8) list->windows[0]);
            for (i = 0; i < 6; i++) {
                window->sprites[i] = createLoopingMainSprite(0x3E1, 0x3E7, 0x3E7, (u16) list->unk22, 0, 0, 0, 0);
            }
            window->sprites[6] = createLoopingMainSprite(0x3E6, (s16) (window->x * 8), (s16) (window->y * 8 + 0x70),
                                                         (u16) (list->unk22 + 1), 0, 0x40, 1, 0);
            window->sprites[7] = createLoopingMainSprite(0x3C3, (s16) (window->x * 8 + 0x5C), (s16) (window->y * 8 + 0x70),
                                                         (u16) (list->unk22 + 1), 0, 0x40, 1, 0);
            window->sprites[8] = createLoopingMainSprite(0x3E4, (s16) (window->x * 8), (s16) (window->y * 8 - 0x20),
                                                         (u16) (list->unk22 + 2), 0, 0x40, 1, 0);
            window->sprites[9] = createLoopingMainSprite(0x3A1, (s16) ((window->x + window->width - 2) * 8 - 1),
                                                         (s16) (window->y * 8), (u16) (list->unk22 + 3), 0, 0x40, 1, 0);
            list->unk6E        = window->y * 8;
            openQuestWindow(list->quests[list->unk2A + list->unk2C], 2, 0);
            drawQuestListRows(list->windows[0], list->unk2A, list->quests);
            list->state = 500;
            break;
        case 500:
            break;
        case 600:
            if (isSubPaletteEffectRunning(-1) == 1) {
                return;
            }
            window        = getWindow((u8) list->windows[0]);
            list->buttons = createButtonGroup(1, 0, handleQuestListButtons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 8), 0xD0, 0x10, 0, list->buttons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 0x18), 0xD0, 0x10, 0, list->buttons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 0x28), 0xD0, 0x10, 0, list->buttons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 0x38), 0xD0, 0x10, 0, list->buttons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 0x48), 0xD0, 0x10, 0, list->buttons);
            addRectButton((s16) (window->x * 8 + 8), (s16) (window->y * 8 + 0x58), 0xD0, 0x10, 0, list->buttons);
            list->unk30 =
                startSubPaletteBlink((s16) (list->unk2C + ((list->unk21 + 2) * 16 + 1)), 1, 0x7FFF, 0x50, 1, 2, 10000);
            list->state = 700;
            break;
        case 700:
            break;
        case 10000:
            closeQuestList();
            break;
    }
}

/* The quest list's button group callback: moves its cursor, scroll and
 * selected quest by pad, buttons and touch. */
void handleQuestListButtons(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct QuestList *list;
    struct Window *questWindow;
    u16 repeat;
    u16 pressed;
    s16 oldUnk28;
    s16 oldUnk2A;
    s16 oldUnk2C;
    struct Window *window;
    s16 oldUnk2E;
    s32 touchX;
    s32 touchY;

    list = findTask(QUEST_LIST_TASK_ID);
    if (list->unk20 != 0) {
        return;
    }
    window      = getWindow((u8) list->windows[0]);
    questWindow = getWindow((u8) list->windows[1]);
    repeat      = getPadRepeat();
    pressed     = getPadPressed();
    oldUnk28    = list->unk28;
    oldUnk2A    = list->unk2A;
    oldUnk2C    = list->unk2C;
    oldUnk2E    = list->unk2E;
    if ((pressed & 0x2) != 0 || isSpriteTapped(questWindow->sprites[0]) != 0) {
        playSound(3);
        restoreSubPalette((s16) ((list->unk21 + 2) * 16), 0x10);
        stopSubPaletteEffects(list->unk30);
        list->unk30 = 0xFF;
        list->unk20 = 1;
    } else if ((pressed & 0x4) != 0 || isSpriteTapped(window->sprites[7]) != 0) {
        list->unk28++;
        if (list->unk28 > 1) {
            list->unk28 = 0;
        }
        playSound(0xD);
    } else if ((pressed & 0x400) != 0 || isSpriteTapped(window->sprites[6]) != 0) {
        list->unk2E++;
        if (list->unk2E > 1) {
            list->unk2E = 0;
        }
        setSubSpriteAnim(window->sprites[6], list->unk2E, -1);
        buildQuestOrder(list->quests, (s8) list->unk2E);
        playSound(0xE);
    } else if ((repeat & 0x40) != 0) {
        list->unk2C--;
        if (list->unk2C < 0) {
            list->unk2C = 0;
            list->unk2A--;
            if (list->unk2A < 0) {
                list->unk2A = 0;
            }
        }
    } else if ((repeat & 0x80) != 0) {
        list->unk2C++;
        if (list->unk2C > 5) {
            list->unk2C = 5;
            list->unk2A++;
            if (list->unk2A > 0x36) {
                list->unk2A = 0x36;
            }
        }
    } else if ((repeat & 0x20) != 0) {
        list->unk2A -= 5;
        if (list->unk2A < 0) {
            list->unk2C = 0;
            list->unk2A = 0;
        }
    } else if ((repeat & 0x10) != 0) {
        list->unk2A += 5;
        if (list->unk2A > 0x36) {
            list->unk2C = 5;
            list->unk2A = 0x36;
        }
    } else if (getTouchHeld() != 0) {
        touchX = getTouchX();
        touchY = getTouchY() - 8;
        if (touchX > (window->x + window->width - 3) * 8 && touchX < (window->x + window->width) * 8 &&
            touchY > window->y * 8 && touchY < window->y * 8 + 0x60) {
            list->unk6E = touchY;
            list->unk2A = 0x36 * ((touchY - window->y * 8 + 1) * 100 / 0x60) / 100;
        } else {
            list->unk2C = cursor;
        }
    }
    if (oldUnk2A != list->unk2A) {
        playSound(0);
    }
    if (oldUnk2C != list->unk2C) {
        restoreSubPalette((s16) ((list->unk21 + 2) * 16), 0x10);
        stopSubPaletteEffects(list->unk30);
        list->unk30 = startSubPaletteBlink((s16) (list->unk2C + ((list->unk21 + 2) * 16 + 1)), 1, 0x7FFF, 0x50, 1, 2, 10000);
    }
    if (oldUnk2E != list->unk2E || oldUnk28 != list->unk28 || oldUnk2A != list->unk2A || oldUnk2C != list->unk2C) {
        /* match depends on the u16 second parameter type: the shared header declares
         * showQuestWindowQuest's second parameter as s16. */
        ((void (*)(s32, u16)) showQuestWindowQuest)(list->quests[list->unk2A + list->unk2C], list->unk28);
        drawQuestListRows(list->windows[0], list->unk2A, list->quests);
        list->unk6E = window->y * 8 + (list->unk2A + list->unk2C) * 0x60 / 0x36;
    }
    if (list->unk6E < window->y * 8) {
        list->unk6E = window->y * 8;
    }
    if (list->unk6E > window->y * 8 + 0x60) {
        list->unk6E = window->y * 8 + 0x60;
    }
    setSubSpritePos(window->sprites[9], (u16) ((window->x + window->width - 2) * 8 - 1), (u16) list->unk6E);
}

/* An entry of the temporary quest list buildQuestOrder sorts: the quest id and
 * the key it sorts by. */
struct QuestSortEntry {
    u16 id;
    s32 order;
};

/* Builds the quest list's order: 0 to 59, or by status. */
void buildQuestOrder(s8 *order, s8 mode) {
    struct QuestSortEntry entries[60];
    s32 i;

    switch (mode == 0 ? 500 : 600) {
        case 500:
            for (i = 0; i < 60; i++) {
                entries[i].id    = i;
                entries[i].order = i;
            }
            break;
        case 600:
            /* match depends on the s16 parameter type: the shared header declares
             * getFlag1C9 and getFlag2BC as taking s32, but the game passes a
             * sign-extended s16 index. */
            for (i = 0; i < 60; i++) {
                entries[i].id = i;
                if (getFirstSetQuestIndex() == i) {
                    entries[i].order = i;
                } else if (((s16(*)(s16)) getFlag1C9)((s16) i) != 0) {
                    entries[i].order = i + 3000;
                } else if (((s32(*)(s16)) getFlag2BC)((s16) i) != 0) {
                    entries[i].order = i + 1000;
                } else {
                    entries[i].order = i + 2000;
                }
            }
            sortDigimonListByKey(entries, 60, 0);
            break;
    }
    for (i = 0; i < 60; i++) {
        order[i] = entries[i].id;
    }
}

/* Draws the six rows of the quest list in its window. */
void drawQuestListRows(u8 windowId, s16 index, s8 *quests) {
    s32 i;
    struct Window *window;
    u16 text[0x10];

    loadTextBank(0x54);
    window = getWindow(windowId);
    for (i = 0; i < 6; i++) {
        formatNumber(quests[index + i] + 1, 2, text, 1);
        text[2] = 0x12;
        text[3] = 0xFFFF;
        drawWindowText(windowId, 5, (s16) (1 + i * 2), 3, 2, text, (u16) (i * 6), 2, 0x82);
        drawWindowText(windowId, 8, (s16) (1 + i * 2), 0xE, 2,
                       getFlag2BC(quests[index + i]) != 0 ? getTextBankText(quests[index + i] * 3)
                                                          : getTableString(data_0211738c, 0xF),
                       (u16) (0x24 + i * 0x1C), 2, 0x80);
        if (quests[index + i] == getFirstSetQuestIndex()) {
            setSubSpritePos(window->sprites[i], (u16) (window->x * 8 + 0xC), (u16) (window->y * 8 + 8 + i * 0x10));
            setSubSpriteAnim(window->sprites[i], 0, -1);
        } else if (getFlag1C9(quests[index + i]) != 0) {
            setSubSpritePos(window->sprites[i], (u16) (window->x * 8 + 0xC), (u16) (window->y * 8 + 8 + i * 0x10));
            setSubSpriteAnim(window->sprites[i], 1, -1);
        } else {
            setSubSpritePos(window->sprites[i], 0x3E7, 0x3E7);
        }
    }
}

/* Puts the quest list, if it is open, in its state 600. */
void resumeQuestList(void) {
    if (getUiFlag(UI_FLAG_QUEST_LIST) == 0) {
        return;
    }
    ((struct QuestList *) findTask(QUEST_LIST_TASK_ID))->state = 600;
}

/* Whether the quest list's unk20 is 0; 0 with no list. */
s32 isQuestListInteractive(void) {
    if (getUiFlag(UI_FLAG_QUEST_LIST) == 0) {
        return 0;
    }
    return ((struct QuestList *) findTask(QUEST_LIST_TASK_ID))->unk20 == 0;
}

/* Closes the quest list, if it is open, and the quest window. */
void closeQuestList(void) {
    struct QuestList *list;

    if (getUiFlag(UI_FLAG_QUEST_LIST) == 0) {
        return;
    }
    list = findTask(QUEST_LIST_TASK_ID);
    closeButtonGroup(list->buttons);
    if (list->unk30 != 0xFF) {
        stopSubPaletteEffects(list->unk30);
    }
    closeWindow(list->windows[0]);
    closeWindow(list->windows[1]);
    closeWindow(list->windows[2]);
    releaseGfxSlot(list->fonts[1]);
    releaseGfxSlot(list->fonts[0]);
    endTask(list);
    QUEST_LIST_TASK_ID = 0;
    clearUiFlag(UI_FLAG_QUEST_LIST);
    closeQuestWindow();
}

/* Opens the quest window on a quest, or shows the quest in it if it is
 * open. */
void openQuestWindow(s16 quest, u8 unk20, u8 unk21) {
    struct QuestWindow *window;

    if (getUiFlag(UI_FLAG_QUEST_WINDOW) != 0) {
        showQuestWindowQuest(quest, 0);
        return;
    }
    window               = createTask(runQuestWindow, 0x115);
    QUEST_WINDOW_TASK_ID = getTaskId(window);
    window->state        = 0;
    window->unk1E        = 0;
    window->quest        = quest;
    window->unk20        = unk20;
    window->unk21        = unk21;
    window->unk24        = 0;
    setUiFlag(UI_FLAG_QUEST_WINDOW);
}
