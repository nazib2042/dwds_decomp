#include "eggs/egg_list.h"
#include "eggs/egg_breeding.h"
#include "eggs/egg_panel.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "nitro/pad.h"

#define UI_FLAG_EGG_LIST 0xD
#define RESULT_CANCEL -4
#define SPRITE_UP 0
#define SPRITE_DOWN 1
#define SPRITE_CANCEL 2
#define PAGE 2

/* The DigiEgg list's task: sets up its windows, row sprites and the eggs of
 * the list, then opens the egg panel and closes both on the result. */
void runEggList(void) {
    struct EggList *list;
    struct Window *window;
    struct WindowParams params;
    s32 i;
    s32 j;

    list = (struct EggList *) getCurrentTask();
    if (list->wait != 0) {
        list->wait--;
        return;
    }
    switch (list->state) {
        case 0:
            list->top     = 0;
            list->cursor  = 0;
            list->result  = 0;
            list->gfxSlot = loadSubFontFileSlot(0x76, -1, list->palette);
            loadSubFontEntry(6, -1, 0xE);
            for (i = 0; i < EGG_LIST_ROWS; i++) {
                for (j = 0; j < 3; j++) {
                    list->rowSprites[i][j] = -1;
                }
            }
            params.flags       = 1;
            params.x           = 4;
            params.y           = 0;
            params.gfxSlot     = list->gfxSlot;
            params.unk8        = 4;
            params.unkA        = 0x18;
            params.width       = 0x19;
            params.height      = 3;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            list->window       = createWindow(&params);
            window             = getWindow(list->window);
            window->sprites[0] = createLoopingMainSprite(0x1DB, 0x78, 0x3FF, (u16) (list->unk28 + 2), 0, 0, 0, 0);
            window->sprites[1] = createLoopingMainSprite(0x1DB, 0x78, 0x477, (u16) (list->unk28 + 2), 0, 0, 0, 1);
            window->sprites[2] = createLoopingMainSprite(0x40C, 0, 0xC0, (u16) (list->unk28 + 3), 0, 0, 0, 0);
            for (i = 0; i < EGG_LIST_ROWS; i++) {
                params.flags        = 1;
                params.x            = 0;
                params.y            = (s16) ((i * 0x28 + 0x20) / 8);
                params.gfxSlot      = list->gfxSlot;
                params.unk8         = 0;
                params.unkA         = 0x21;
                params.width        = 0x20;
                params.height       = 5;
                params.unk10        = 0;
                params.unk12        = 0;
                params.unk14        = 0x10;
                params.unk16        = 0xFFFF;
                params.unk18        = 0xFFFF;
                params.callback     = NULL;
                list->rowWindows[i] = createWindow(&params);
                window              = getWindow(list->rowWindows[i]);
                window->sprites[0]  = createLoopingMainSprite(0x3B7, 0x3E7, 0x3E7, list->unk28, 0, 0, 0, 0);
                window->sprites[1]  = createLoopingMainSprite(0x157, 0x3E7, 0x3E7, (u16) (list->unk28 + 1), 0, 0, 0, 0);
                window->sprites[2]  = createLoopingMainSprite(0x157, 0x3E7, 0x3E7, (u16) (list->unk28 + 1), 0, 0, 0, 0);
            }
            fillEggList(list->eggs);
            layoutEggRows(list->top, list->window, list->rowWindows, list->eggs, (s32 *) list->rowSprites);
            setupEggRowWindows(list->cursor, list->rowWindows, list->gfxSlot);
            list->unk62 = startSubPaletteFlash((s16) (((u8) list->palette << 4) + 9), 4, 8, 1, 10000);
            list->state++;
            break;
        case 1:
            list->buttons = createButtonGroup(0x30, 0, updateEggListCursor);
            addRectButton(0, 0x20, 0x100, 0x28, 0, list->buttons);
            addRectButton(0, 0x48, 0x100, 0x28, 0, list->buttons);
            addRectButton(0, 0x70, 0x100, 0x28, 0, list->buttons);
            openEggPanel(list->eggs[0], 5, 0, 0);
            list->state = 500;
            break;
        case 500:
            if (list->result == -4) {
                list->state = 10000;
            }
            break;
        case 10000:
            closeEggPanel();
            closeEggList();
            break;
        default:
            break;
    }
}

/* Moves the list's cursor by the keys and the window's sprites, or to row
 * when it is not -1; B or the cancel sprite cancels the list. */
void updateEggListCursor(s8 row) {
    u16 held;
    u16 pressed;
    struct EggList *list;
    struct Window *window;
    s8 oldTop;
    s8 oldCursor;

    held    = getPadPressed();
    pressed = getPadRepeat();
    getPadHeld();
    list      = findTask(data_021da404);
    window    = getWindow(list->window);
    oldTop    = list->top;
    oldCursor = list->cursor;
    if ((held & PAD_BUTTON_B) || isSpriteTapped(window->sprites[SPRITE_CANCEL]) != 0) {
        list->result = RESULT_CANCEL;
        return;
    }
    if (pressed & PAD_KEY_UP) {
        list->cursor--;
        if (list->cursor < 0) {
            list->cursor = 0;
            list->top--;
            if (list->top < 0) {
                list->top = 0;
            }
        }
    } else if (pressed & PAD_KEY_LEFT) {
        list->top -= PAGE;
        if (list->top < 0) {
            list->top = 0;
        }
    } else if (pressed & PAD_KEY_DOWN) {
        list->cursor++;
        if (list->cursor > EGG_LIST_ROWS - 1) {
            list->cursor = EGG_LIST_ROWS - 1;
            list->top++;
            if (list->top > EGG_LIST_MAX_TOP) {
                list->top = EGG_LIST_MAX_TOP;
            }
        }
    } else if (pressed & PAD_KEY_RIGHT) {
        list->top += PAGE;
        if (list->top > EGG_LIST_MAX_TOP) {
            list->top = EGG_LIST_MAX_TOP;
        }
    } else if (isSpriteTapped(window->sprites[SPRITE_UP]) != 0) {
        list->top--;
        if (list->top < 0) {
            list->top = 0;
        }
    } else if (isSpriteTapped(window->sprites[SPRITE_DOWN]) != 0) {
        list->top++;
        if (list->top > EGG_LIST_MAX_TOP) {
            list->top = EGG_LIST_MAX_TOP;
        }
    } else if (row != -1) {
        list->cursor = row;
    }
    if (list->top != oldTop) {
        layoutEggRows(list->top, list->window, list->rowWindows, list->eggs, (s32 *) list->rowSprites);
    }
    if (list->cursor != oldCursor) {
        setupEggRowWindows(list->cursor, list->rowWindows, list->gfxSlot);
    }
    if (list->top != oldTop || list->cursor != oldCursor) {
        showEggOnPanel(list->eggs[list->top + list->cursor]);
    }
}

/* An entry of the temporary list fillEggList sorts: the egg kind and its
 * best size in the gallery (0 when there are none). */
struct EggListSortEntry {
    s16 kind;
    s16 score;
};

/* Fills eggs with the ten egg kinds at most, the ones with records first,
 * sorted by their best sizes from biggest to smallest; -1 for the rest.
 * Match depends on the local gallery pointer and on the sorting loops using
 * j outside and i inside. */
void fillEggList(s8 *eggs) {
    struct EggListSortEntry entries[48];
    s16 temp;
    s32 i;
    s32 j;
    struct EggRecord *gal;

    gal = EGG_GALLERY;
    for (i = 0; i < 48; i++) {
        entries[i].kind = i;
        if (gal[i].count != 0) {
            entries[i].score = gal[i].bestSize;
        } else {
            entries[i].score = 0;
        }
    }
    for (j = 0; j < 0x2E; j++) {
        for (i = 0x2F; i > j; i--) {
            if (entries[i].score > entries[i - 1].score) {
                temp                 = entries[i - 1].kind;
                entries[i - 1].kind  = entries[i].kind;
                entries[i].kind      = temp;
                temp                 = entries[i - 1].score;
                entries[i - 1].score = entries[i].score;
                entries[i].score     = temp;
            }
        }
    }
    for (i = 0; i < 10; i++) {
        if (entries[i].score != 0) {
            eggs[i] = entries[i].kind;
        } else {
            eggs[i] = -1;
        }
    }
}

/* Lays out the three row windows and their sprites: the egg cards of the
 * eggs from top on, the selected one shown in the panel, with the arrows and
 * numbers; the pages with no egg use fixed placeholder sprites. Match depends
 * on incrementing top before i in the for update and adding each offset to the
 * row position before the map origin. */
void layoutEggRows(s32 top, u8 windowId, u8 *rowWindows, s8 *eggs, s32 *rowSprites) {
    struct EggRecord *record;
    struct Window *window;
    struct Actor *actor;
    union Fixed16 mapX;
    union Fixed16 mapY;
    u16 text[0x10];
    s32 i;
    s32 j;

    fillWindowMap24(rowWindows[0], -1, -1, -1, -1, 0xFFFF);
    fillWindowMap24(rowWindows[1], -1, -1, -1, -1, 0xFFFF);
    fillWindowMap24(rowWindows[2], -1, -1, -1, -1, 0xFFFF);
    window = getWindow(windowId);
    getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
    if (top < 1) {
        setSubSpritePos(window->sprites[0], 0x78, 0x3FF);
    } else {
        setSubSpritePos(window->sprites[0], 0x78, 0x18);
    }
    if (top > 6) {
        setSubSpritePos(window->sprites[1], 0x78, 0x477);
    } else {
        setSubSpritePos(window->sprites[1], 0x78, 0x90);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (rowSprites[i * 3 + j] != -1) {
                endSubActor(rowSprites[i * 3 + j]);
                rowSprites[i * 3 + j] = -1;
            }
        }
    }
    for (i = 0; i < 3; top++, i++) {
        window = getWindow(rowWindows[i]);
        record = &EGG_GALLERY[eggs[top]];
        setSubSpritePos(window->sprites[0], (u16) (window->x * 8 + 8), (u16) (window->y * 8));
        setSubSpriteAnim(window->sprites[0], (s16) (top + 1), -1);
        if (record->count != 0) {
            rowSprites[i * 3] =
                createSubActorInFreeSlot((u16) (eggs[top] + 0x135), (s16) (window->x * 8 + 0x30 + mapX.part.whole),
                                         (s16) (window->y * 8 + 0x20 + mapY.part.whole), (u16) (0x10 + i * 3));
            actor        = (struct Actor *) getSubActor(rowSprites[i * 3]);
            actor->unk82 = 0x41;
            actor->unk80 = 1;
            rowSprites[i * 3 + 1] =
                createSubActorInFreeSlot((u16) getSpeciesKey(record->parentA), (s16) (window->x * 8 + 0xB8 + mapX.part.whole),
                                         (s16) (window->y * 8 + 0x24 + mapY.part.whole), (u16) (0x11 + i * 3));
            actor        = (struct Actor *) getSubActor(rowSprites[i * 3 + 1]);
            actor->unk82 = 0x41;
            actor->unk80 = 1;
            setSubSpritePos(window->sprites[1], (u16) (window->x * 8 + 0xA0), (u16) (window->y * 8 + 0x24));
            setSubSpriteAnim(window->sprites[1], (s16) getSpeciesRecordByte3(record->parentA), -1);
            rowSprites[i * 3 + 2] =
                createSubActorInFreeSlot((u16) getSpeciesKey(record->parentB), (s16) (window->x * 8 + 0xE8 + mapX.part.whole),
                                         (s16) (window->y * 8 + 0x24 + mapY.part.whole), (u16) (0x12 + i * 3));
            actor        = (struct Actor *) getSubActor(rowSprites[i * 3 + 2]);
            actor->unk82 = 0x41;
            actor->unk80 = 1;
            setSubSpritePos(window->sprites[2], (u16) (window->x * 8 + 0xD0), (u16) (window->y * 8 + 0x24));
            setSubSpriteAnim(window->sprites[2], (s16) getSpeciesRecordByte3(record->parentB), -1);
            formatNumber(record->bestSize, 4, text, 0);
            drawWindowText(rowWindows[i], 8, 1, 8, 2, text, 0, 6, 2);
        } else {
            rowSprites[i * 3]     = createSubActorInFreeSlot(0x25, 0x3E7, 0x3E7, (u16) (0x10 + i * 3));
            rowSprites[i * 3 + 1] = createSubActorInFreeSlot(0x31, 0x3E7, 0x3E7, (u16) (0x11 + i * 3));
            rowSprites[i * 3 + 2] = createSubActorInFreeSlot(0x65, 0x3E7, 0x3E7, (u16) (0x12 + i * 3));
            drawWindowText(rowWindows[i], 8, 1, 8, 2, getTableString(data_0211738c, 7), 0, 6, 0);
            setSubSpritePos(window->sprites[1], 0x3E7, 0x3E7);
            setSubSpritePos(window->sprites[2], 0x3E7, 0x3E7);
        }
    }
}

/* Sets up and redraws the three row windows: the selected row is 0x1C tall
 * at y 0, the others 0x21? (their backgrounds); each row 0x20 by 5. */
void setupEggRowWindows(s32 selected, u8 *rowWindows, s8 gfxSlot) {
    struct Rect rect;
    s32 i;

    for (i = 0; i < EGG_LIST_ROWS; i++) {
        getWindow(rowWindows[i]);
        if (selected == i) {
            rect.y = 0x1C;
        } else {
            rect.y = 0x21;
        }
        rect.x      = 0;
        rect.width  = 0x20;
        rect.height = 5;
        drawWindowFrame20(rowWindows[i], gfxSlot, rect, 0, 0);
        redrawWindow(rowWindows[i]);
    }
}

/* Returns whether the list of DigiEggs is open. */
BOOL isEggListOpen(void) {
    if (getUiFlag(UI_FLAG_EGG_LIST) != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Closes the list of DigiEggs. */
void closeEggList(void) {
    struct EggList *list;
    s32 i;
    s32 j;

    if (getUiFlag(UI_FLAG_EGG_LIST) == 0) {
        return;
    }
    list = findTask(data_021da404);
    closeButtonGroup(list->buttons);
    for (i = 0; i < EGG_LIST_ROWS; i++) {
        for (j = 0; j < 3; j++) {
            if (list->rowSprites[i][j] != -1) {
                endSubActor(list->rowSprites[i][j]);
            }
        }
    }
    closeWindow(list->window);
    closeWindow(list->rowWindows[0]);
    closeWindow(list->rowWindows[1]);
    closeWindow(list->rowWindows[2]);
    releaseGfxSlot(list->gfxSlot);
    releaseSubGfxSlotsWithFile(6);
    stopSubPaletteEffects(list->unk62);
    endTask(list);
    data_021da404 = 0;
    clearUiFlag(UI_FLAG_EGG_LIST);
}
