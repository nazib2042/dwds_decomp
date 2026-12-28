#include "link/wifi_friend_roster_data.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "link/wifi.h"
#include "link/wifi_friend_roster.h"
#include "menus/widgets/scroll_bar.h"

/* The friend roster's button callback: scrolls the rows, redraws them and
 * handles the selection keys. */
void onFriendRosterListButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 changedCursor;
    s32 changedScroll;
    s32 id;
    struct FriendRosterList *list;

    list          = (struct FriendRosterList *) findTask(FRIEND_ROSTER_LIST_TASK_ID);
    id            = getTaskId(group);
    list->result  = 0;
    changedScroll = 0;
    changedCursor = 0;
    list->cursor  = getScrollBarPos(list->unk48);
    if (touched != -1) {
        if (list->top != touched) {
            list->top     = touched;
            changedCursor = 1;
        }
    }
    if ((list->top == 0 && (getPadRepeat() & 0x40) != 0) || isSpriteFastRepeatTapped((u16) list->unk40) != 0) {
        list->cursor--;
    } else if ((list->top == 5 && (getPadRepeat() & 0x80) != 0) || isSpriteFastRepeatTapped((u16) list->unk44) != 0) {
        list->cursor++;
    }
    if (list->cursor < 0) {
        list->cursor = 0;
    } else if (list->cursor > 0xA) {
        list->cursor = 0xA;
    }
    setScrollBarPos(list->unk48, list->cursor);
    if (list->unk24 != list->cursor) {
        list->unk24   = list->cursor;
        changedScroll = 1;
    }
    clearMainSpriteFlags(list->unk40, 0x10);
    clearMainSpriteFlags(list->unk44, 0x10);
    if (list->cursor == 0) {
        addMainSpriteFlags(list->unk40, 0x10);
    }
    if (list->cursor == 0xA) {
        addMainSpriteFlags(list->unk44, 0x10);
    }
    if (changedScroll != 0) {
        drawFriendRosterRows(list);
    }
    if (changedCursor != 0) {
        if (list->unk74 != -1) {
            restoreMainPalette((s16) (list->unk78 << 4), 0x10);
            stopMainPaletteEffects(list->unk74);
            list->unk74 = -1;
        }
        /* match depends on the returning function pointer call: the game's
         * startMainPaletteBlink returns the effect index, though the prototype
         * in palette_buffers.h says void. */
        list->unk74 = ((s32(*)(s32, s32, s32, s32, s16, s16, s16)) startMainPaletteBlink)(
            (s16) (list->unk78 * 0x10 + 0xA + list->top), 1, 0x7FFF, 0x50, 1, 2, 10000);
    }
    if ((list->unk7C & 1) == 0) {
        if ((getPadPressed() & 1) != 0 || takeButtonGroupTap(id) != 0) {
            pauseButtonGroup(id);
            list->result = 1;
            return;
        }
    }
    if ((list->unk7C & 2) == 0) {
        if ((getPadPressed() & 2) != 0) {
            pauseButtonGroup(id);
            list->result = -1;
            return;
        }
    }
    if ((list->unk7C & 4) == 0) {
        if ((getPadPressed() & 0x400) != 0 || isSpriteTapped((u16) list->unk38) != 0) {
            pauseButtonGroup(id);
            list->result = -2;
            return;
        }
    }
}

/* What the friend roster's list has come to: 1 a friend picked, -1 still
 * open, -2 and -3 its other two ends, -10 no list. */
s32 getFriendRosterListResult(void) {
    s16 result;

    if (FRIEND_ROSTER_LIST == NULL) {
        return -10;
    }
    result = ((struct FriendRosterList *) findTask(FRIEND_ROSTER_LIST_TASK_ID))->result;
    if (result == 0) {
        return -1;
    }
    if (result == 1) {
        return 1;
    }
    if (result == -1) {
        return -2;
    }
    if (result == -2) {
        return -3;
    }
    return -10;
}

/* The friend roster list's top row. */
s16 getFriendRosterListTop(void) {
    if (FRIEND_ROSTER_LIST == NULL) {
        return -1;
    }
    return ((struct FriendRosterList *) findTask(FRIEND_ROSTER_LIST_TASK_ID))->top;
}

/* The friend roster list's cursor, from its top row. */
s16 getFriendRosterListCursor(void) {
    if (FRIEND_ROSTER_LIST == NULL) {
        return -1;
    }
    return ((struct FriendRosterList *) findTask(FRIEND_ROSTER_LIST_TASK_ID))->cursor;
}

/* The 64-bit key of the friend under the cursor, or 0. */
s64 getPickedFriendKey(void) {
    struct WifiData *wifi = (struct WifiData *) data_021db618;
    struct FriendRosterList *list;
    s64 key;
    void *friendData;

    if (FRIEND_ROSTER_LIST == NULL) {
        return 0;
    }
    list       = findTask(FRIEND_ROSTER_LIST_TASK_ID);
    key        = 0;
    friendData = wifi->friends[(s16) (list->top + list->cursor)];
    if (DWC_IsValidFriendData(friendData) != 0) {
        key = DWC_GetFriendKey(friendData);
    }
    return key;
}

/* The row of data_021db718 of the friend under the cursor, or NULL. */
void *getPickedFriendRow(void) {
    struct WifiData *wifi = (struct WifiData *) data_021db618;
    struct FriendRosterList *list;
    s32 offset;
    u8 *row;

    if (FRIEND_ROSTER_LIST == NULL) {
        return NULL;
    }
    list   = findTask(FRIEND_ROSTER_LIST_TASK_ID);
    offset = (s16) (list->top + list->cursor) * (s32) sizeof(wifi->friends[0]);
    row    = NULL;
    if (DWC_IsValidFriendData((u8 *) wifi->friends + offset) != 0) {
        row                  = (u8 *) data_021db718 + offset;
        *(u16 *) (row + 0xA) = 0xFFFF; /* the row's last halfword */
    }
    return row;
}

/* DWC_GetFriendDataType of the friend under the cursor. */
s32 getPickedFriendType(void) {
    struct WifiData *wifi = (struct WifiData *) data_021db618;
    struct FriendRosterList *list;

    if (FRIEND_ROSTER_LIST == NULL) {
        return 0;
    }
    list = findTask(FRIEND_ROSTER_LIST_TASK_ID);
    return DWC_GetFriendDataType(wifi->friends[(s16) (list->top + list->cursor)]);
}

/* Draws the 6 rows of the friend roster list that are visible from its
 * cursor on. */
void drawFriendRosterRows(struct FriendRosterList *list) {
    struct WifiData *wifi;
    s32 status;
    s32 tilesName;
    s32 y;
    s32 tilesValue;
    u8 *friend;
    u8 *row;
    u16 *text;
    s32 offset;
    s32 i;
    s64 key;

    wifi = (struct WifiData *) data_021db618;
    for (i = 0, y = 1, tilesName = 0, tilesValue = 0xC; i < 6; i++) {
        key    = 0;
        offset = (i + list->cursor) * 0xC;
        friend = (u8 *) wifi->friends + offset;
        status = DWC_GetFriendDataType(friend);
        if (DWC_IsValidFriendData(friend) != 0) {
            if (status == 1) {
                key = DWC_GetFriendKey(friend);
            } else if (status == 2) {
                key = DWC_GetFriendKey(friend);
            } else if (status == 3) {
                key = DWC_GetFriendKey(friend);
            }
        }
        if (status == 0) {
            text    = (u16 *) allocVramTransferData(0xC);
            text[0] = text[1] = text[2] = text[3] = text[4] = 0x18;
            text[5]                                         = 0xFFFF;
            drawWindowText(list->unk28, 3, (s16) y, 5, 2, text, (u16) tilesName, 2, 0);
            text    = (u16 *) allocVramTransferData(0x1A);
            text[0] = text[1] = text[2] = text[3] = text[4] = text[5] = text[6] = text[7] = text[8] = text[9] = text[10] =
                text[11]                                                                                      = 0x18;
            text[12]                                                                                          = 0xFFFF;
            drawWindowText(list->unk28, 0xD, (s16) y, 0xC, 2, text, (u16) tilesValue, 2, 0);
        } else {
            row = (u8 *) data_021db718 + offset;
            if (isFriendRosterRowEmpty((u16 *) row) == 0) {
                *(u16 *) (row + 0xA) = 0xFFFF;
                drawWindowText(list->unk28, 3, (s16) y, 5, 2, row, (u16) tilesName, 2, 0);
                text    = (u16 *) allocVramTransferData(0x1A);
                text[0] = text[1] = text[2] = text[3] = text[4] = text[5] = text[6] = text[7] = text[8] = text[9] = text[10] =
                    text[11]                                                                                      = 0;
                text[12]                                                                                          = 0xFFFF;
                drawWindowText(list->unk28, 0xD, (s16) y, 0xC, 2, text, (u16) tilesValue, 2, 0);
            } else {
                text    = (u16 *) allocVramTransferData(0xC);
                text[0] = text[1] = text[2] = text[3] = text[4] = 0x14;
                text[5]                                         = 0xFFFF;
                drawWindowText(list->unk28, 3, (s16) y, 5, 2, text, (u16) tilesName, 2, 0);
                if (key != 0) {
                    text = (u16 *) allocVramTransferData(0x1A);
                    formatNumber64(key, 0xC, text, 1);
                    drawWindowText(list->unk28, 0xD, (s16) y, 0xC, 2, text, (u16) tilesValue, 2, 0);
                } else {
                    text    = (u16 *) allocVramTransferData(0x1A);
                    text[0] = text[1] = text[2] = text[3] = text[4] = text[5] = text[6] = text[7] = text[8] = text[9] =
                        text[10] = text[11] = 0;
                    text[12]                = 0xFFFF;
                    drawWindowText(list->unk28, 0xD, (s16) y, 0xC, 2, text, (u16) tilesValue, 2, 0);
                }
            }
        }
        tilesName += 0x24;
        y += 2;
        tilesValue += 0x24;
    }
}

/* Whether the first of the first 6 halfwords of text that is not 0 is
 * 0xFFFF. */
s32 isFriendRosterRowEmpty(u16 *text) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (text[i] != 0) {
            return text[i] == 0xFFFF;
        }
    }
}
