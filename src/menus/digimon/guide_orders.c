#include "menus/digimon/guide_orders.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide.h"
#include "menus/digimon/guide_data.h"
#include "menus/digimon/guide_open.h"
#include "menus/digimon/guide_slides.h"
#include "menus/digimon/guide_windows.h"
#include "nitro/pad.h"

/* The callback of the buttons of sprites 12 and 13: moves the cursor up or
 * down a row, scrolling past the top or bottom and skipping entries that are
 * 0xFFFE or 0xFFFF, and enables the buttons for the entries each can reach. */
void func_ov006_02299d3c(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    struct DigimonGuide *guide = DIGIMON_GUIDE;
    u16 oldCursor;
    u16 oldScroll;
    s32 success;
    s32 index;
    s32 i;
    s32 valid;

    taskId  = getTaskId(group);
    changed = 0;
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (func_ov006_02299b64(data_ov006_0229f30c, 2) == 0) {
        if ((getPadHeld() & PAD_KEY_LEFT) != 0) {
            touched = 0;
        } else if ((getPadHeld() & PAD_KEY_RIGHT) != 0) {
            touched = 1;
        } else if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    if (touched == -1) {
        group->work[0] = 0x20;
        group->work[1] = 0x20;
    }
    switch (touched) {
        case 0:
            group->work[0]++;
            if (group->work[0] >= group->work[1]) {
                oldCursor = guide->cursor;
                oldScroll = guide->scroll;
                success   = 1;
                while (1) {
                    guide->cursor--;
                    if (guide->cursor < 0) {
                        guide->cursor = 0;
                        guide->scroll--;
                        if (guide->scroll < 0) {
                            guide->scroll = 0;
                            success       = 0;
                        }
                        if (guide->scroll != guide->prevScroll) {
                            guide->prevScroll = guide->scroll;
                        }
                    }
                    index = guide->scroll + guide->cursor;
                    if ((u16) (data_ov006_0229f548[index] + 2) > 1) {
                        break;
                    }
                    if (index <= 0) {
                        addMainSpriteFlags(12, 0x10);
                        guide->cursor = oldCursor;
                        guide->scroll = oldScroll;
                        success       = 0;
                        break;
                    }
                }
                if (success != 0) {
                    clearMainSpriteFlags(12, 0x10);
                    func_ov006_0229ccc0();
                    func_ov006_0229ca1c();
                }
                group->work[0] = 0;
                group->work[1] -= 8;
                if (group->work[1] < 4) {
                    group->work[1] = 4;
                }
                if (success != 0) {
                    changed = 1;
                }
            }
            break;
        case 1:
            group->work[0]++;
            if (group->work[0] >= group->work[1]) {
                oldCursor = guide->cursor;
                oldScroll = guide->scroll;
                success   = 1;
                while (1) {
                    guide->cursor++;
                    if (guide->cursor > guide->rows - 1) {
                        guide->cursor = guide->rows - 1;
                        guide->scroll++;
                        if (guide->scroll > guide->maxScroll) {
                            guide->scroll = guide->maxScroll;
                            success       = 0;
                        }
                        if (guide->scroll != guide->prevScroll) {
                            guide->prevScroll = guide->scroll;
                        }
                    }
                    index = guide->scroll + guide->cursor;
                    if ((u16) (data_ov006_0229f548[index] + 2) > 1) {
                        break;
                    }
                    if (index >= guide->maxScroll + guide->rows - 1) {
                        addMainSpriteFlags(13, 0x10);
                        guide->cursor = oldCursor;
                        guide->scroll = oldScroll;
                        success       = 0;
                        break;
                    }
                }
                if (success != 0) {
                    clearMainSpriteFlags(13, 0x10);
                    func_ov006_0229ccc0();
                    func_ov006_0229ca1c();
                }
                group->work[0] = 0;
                group->work[1] -= 8;
                if (group->work[1] < 4) {
                    group->work[1] = 4;
                }
                if (success != 0) {
                    changed = 1;
                }
            }
            break;
    }
    valid = 0;
    for (i = 0; i < guide->cursor + guide->scroll; i++) {
        if (data_ov006_0229f548[i] != 0xFFFE && data_ov006_0229f548[i] != 0xFFFF) {
            valid = 1;
            break;
        }
    }
    if (valid == 0) {
        addMainSpriteFlags(12, 0x10);
        disableButton(0, taskId);
    } else {
        clearMainSpriteFlags(12, 0x10);
        enableButton(0, taskId);
    }
    valid = 0;
    for (i = guide->cursor + guide->scroll + 1; i < guide->rows + guide->maxScroll; i++) {
        if (data_ov006_0229f548[i] != 0xFFFE && data_ov006_0229f548[i] != 0xFFFF) {
            valid = 1;
            break;
        }
    }
    if (valid == 0) {
        addMainSpriteFlags(13, 0x10);
        disableButton(1, taskId);
    } else {
        clearMainSpriteFlags(13, 0x10);
        enableButton(1, taskId);
    }
    if (changed != 1) {
        return;
    }
    func_ov006_022995a4(guide);
    func_ov006_022993c0(guide);
    func_ov006_02298298();
    switch (guide->prevTab) {
        case 0:
            func_ov006_0229be38();
            func_ov006_0229b884(guide);
            func_ov006_022991a8(guide);
            break;
        case 1:
            func_ov006_0229b884(guide);
            func_ov006_0229be94(guide);
            func_ov006_0229be64();
            func_ov006_02298180(guide);
            func_ov006_02298314();
            func_ov006_02298768(guide);
            break;
        case 2:
            func_ov006_0229be38();
            func_ov006_0229b884(guide);
            break;
    }
}

/* Makes the battle character's touch button, data_ov006_0229f2c8's
 * rectangle, run by func_ov006_02299c34. */
void func_ov006_02299cd0(struct DigimonGuide *guide) {
    struct ButtonGroup *group;

    guide->chrButton = createButtonGroup(0x34, 0, func_ov006_02299c34);
    addRectButton(data_ov006_0229f2c8.x, data_ov006_0229f2c8.y, data_ov006_0229f2c8.width, data_ov006_0229f2c8.height, 0,
                  guide->chrButton);
    group          = findTask(guide->chrButton);
    group->work[0] = 0;
    group->work[7] = 0;
}

/* Closes the battle character's button and loops its sequence 0 again. */
void func_ov006_02299c98(struct DigimonGuide *guide) {
    if (guide->chrButton != -1) {
        closeButtonGroup(guide->chrButton);
        guide->chrButton = -1;
    }
    playMainBattleChrSeq(0, 0, -1);
}

/* Plays sequence 1 of the guide's battle character once when its button is
 * tapped or Y pressed, and sequence 0 again once it has played. */
void func_ov006_02299c34(s16 touched, s16 cursor, struct ButtonGroup *group) {
    if (isButtonGroupTapped(getTaskId(group)) != 0 || (getPadPressed() & PAD_BUTTON_Y) != 0) {
        playMainBattleChrSeq(0, 1, 1);
    }
    if (isMainBattleChrSeqDone(0) == 0) {
        return;
    }
    playMainBattleChrSeq(0, 0, -1);
}

/* Whether the touch is inside one of the rectangles, each four halfwords of x,
 * y, width and height; FALSE while there is no touch. */
s32 func_ov006_02299b64(s16 *rects, s32 count) {
    s16 x = -1;
    s16 y = -1;
    s32 i;

    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        x = getTouchX();
        y = getTouchY();
    }
    for (i = 0; i < count; i++) {
        if (rects[i * 4] <= x && rects[i * 4] + rects[i * 4 + 2] >= x && rects[i * 4 + 1] <= y &&
            rects[i * 4 + 1] + rects[i * 4 + 3] >= y) {
            return 1;
        }
    }
    return 0;
}

/* How many species the guide lists. */
s16 func_ov006_02299b24(void) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (func_ov006_02299818(i)->listed != 0) {
            count++;
        }
    }
    return count;
}

/* The guide's species in id order, 0xFFFE for one whose game flags 0x640 (by
 * its kind, func_020a0f98) and 0x7D0 (func_020a0f0c) are both clear. */
void func_ov006_02299a90(u16 *list) {
    s32 i;
    s32 count;
    s32 flag640;
    s32 flag7D0;

    func_02030f18(list, -1, SPECIES_COUNT * sizeof(u16));
    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (func_ov006_02299818(i)->listed != 0) {
            flag640 = func_020a0f98(i);
            flag7D0 = func_020a0f0c(i);
            if (flag640 != 0 || flag7D0 != 0) {
                list[count] = i;
            } else {
                list[count] = 0xFFFE;
            }
            count++;
        }
    }
}

/* func_ov006_02299a90 in the order of func_020a1244's table. */
void func_ov006_022999f8(u16 *list) {
    s32 i;
    s32 count;
    s32 *order;
    s32 flag640;
    s32 flag7D0;

    func_02030f18(list, -1, SPECIES_COUNT * sizeof(u16));
    order = func_020a1244();
    count = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        if (func_ov006_02299818(order[i])->listed != 0) {
            flag640 = func_020a0f98(order[i]);
            flag7D0 = func_020a0f0c(order[i]);
            if (flag640 != 0 || flag7D0 != 0) {
                list[count] = order[i];
            } else {
                list[count] = 0xFFFE;
            }
            count++;
        }
    }
}
