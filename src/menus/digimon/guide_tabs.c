#include "menus/digimon/guide_tabs.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide.h"
#include "menus/digimon/guide_list.h"
#include "menus/digimon/guide_open.h"
#include "menus/digimon/guide_orders.h"
#include "menus/digimon/guide_slides.h"
#include "menus/digimon/guide_windows.h"
#include "menus/widgets/menu_displays.h"
#include "nitro/pad.h"

/* The rows' callback: chooses the row with A or a tap, leaves with B or the
 * back button, scrolls with Up and Down from the first and last rows, moves
 * the cursor to a touched row and brightens the row of the cursor. */
void func_ov006_0229a6d4(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 i;
    s32 moved;
    s32 selected;
    s32 taskId;
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    taskId   = getTaskId(group);
    moved    = 0;
    selected = 0;
    if ((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) {
        if (data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFE &&
            data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFF) {
            guide->state++;
            selected = 1;
            closeBackButton();
            func_ov006_0229ac6c(guide);
        }
    } else if (isButtonGroupTapped(taskId) != 0) {
        if (data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFE &&
            data_ov006_0229f548[guide->scroll + guide->cursor] != 0xFFFF) {
            guide->state++;
            selected = 1;
            closeBackButton();
            func_ov006_0229ac6c(guide);
        }
    } else if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        guide->state = 0x384;
        func_ov006_0229ac6c(guide);
    }
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (func_ov006_02299b64(data_ov006_0229f3ac, 8) == 0) {
        if (getTouchPressed() != 0) {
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
    if (guide->scroll <= 0) {
        addMainSpriteFlags(3, 0x10);
    } else {
        clearMainSpriteFlags(3, 0x10);
    }
    if (guide->scroll >= guide->maxScroll) {
        addMainSpriteFlags(4, 0x10);
    } else {
        clearMainSpriteFlags(4, 0x10);
    }
    switch (guide->cursor) {
        case 0:
            if (guide->scroll > 0 && (getPadRepeat() & PAD_KEY_UP) != 0 && func_ov006_02299b64(data_ov006_0229f3ac, 8) != 1) {
                guide->scroll--;
                setScrollBarPos(guide->scrollBar, guide->scroll);
                func_ov006_0229ccc0();
                playSound(0);
                moved = 1;
            }
            break;
        case 7:
            if (guide->scroll < guide->maxScroll && (getPadRepeat() & PAD_KEY_DOWN) != 0 &&
                func_ov006_02299b64(data_ov006_0229f3ac, 8) != 1) {
                guide->scroll++;
                setScrollBarPos(guide->scrollBar, guide->scroll);
                func_ov006_0229ccc0();
                playSound(0);
                moved = 1;
            }
            break;
    }
    if (selected != 1) {
        switch (touched) {
            case 0:
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 1:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 2:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 3:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 4:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 5:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 6:
                group->work[0] = 0x20;
                group->work[1] = 0x20;
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
            case 7:
                if (guide->cursor != touched) {
                    guide->cursor = touched;
                    func_ov006_0229ccc0();
                    moved = 1;
                }
                break;
        }
    }
    if (selected == 1) {
        for (i = 0; i < 8; i++) {
            func_020846bc((s16) (i + 0x31), 1, 0);
        }
        markMainPalettesDirty();
        playSound(1);
        return;
    }
    if (moved == 1) {
        group->work[5] = 0x40;
        group->work[6] = -4;
        for (i = 0; i < 8; i++) {
            if (guide->cursor == i) {
                func_020846bc((s16) (i + 0x31), 1, 8);
            } else {
                func_020846bc((s16) (i + 0x31), 1, 0);
            }
        }
        markMainPalettesDirty();
        return;
    }
    group->work[5] += group->work[6];
    if (group->work[5] < 0) {
        group->work[5] = 0;
        group->work[6] *= -1;
    } else if (group->work[5] > 0x40) {
        group->work[5] = 0x40;
        group->work[6] *= -1;
    }
    func_020846bc((s16) (guide->cursor + 0x31), 1, group->work[5] / 8);
    markMainPalettesDirty();
}

/* Makes the four tab buttons, over the sprites of data_ov006_0229f31c, with
 * tab 0 picked (its sprite plays animation 1). */
void func_ov006_0229a600(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;

    guide->tabButtons = createButtonGroup(0x32, 0, func_ov006_0229a3b0);
    for (i = 0; i < 4; i++) {
        addRectButton(data_ov006_0229f34c[i * 4], data_ov006_0229f34c[i * 4 + 1], data_ov006_0229f34c[i * 4 + 2],
                      data_ov006_0229f34c[i * 4 + 3], 0, guide->tabButtons);
    }
    guide->prevTab = guide->tab = 0;
    group                       = findTask(guide->tabButtons);
    group->work[7]              = 0;
    setMainSpriteAnim(data_ov006_0229f31c[guide->tab], 1, -1);
}

/* Closes the tab buttons. */
void func_ov006_0229a5d8(struct DigimonGuide *guide) {
    if (guide->tabButtons == -1) {
        return;
    }
    closeButtonGroup(guide->tabButtons);
    guide->tabButtons = -1;
}

/* The tab buttons' callback: picks the tab touched, plays its sprite's
 * animation 1 and the others' 0, and switches the panels with A or a tap. */
void func_ov006_0229a3b0(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    s32 changed;
    s32 i;
    struct DigimonGuide *guide = DIGIMON_GUIDE;

    taskId  = getTaskId(group);
    changed = 0;
    if (getTouchHeld() != 0 || getTouchReleased() != 0) {
        getTouchX();
        getTouchY();
        if (getTouchReleased() != 0) {
            group->work[7] = 0;
        }
    }
    if (func_ov006_02299b64(data_ov006_0229f34c, 4) == 0) {
        if (getTouchPressed() != 0) {
            group->work[7] = 1;
        }
    }
    if (group->work[7] == 1) {
        return;
    }
    switch (touched) {
        case 0:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 1:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 2:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
        case 3:
            if (guide->tab != touched) {
                guide->tab = touched;
                changed    = 1;
            }
            break;
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            if (guide->tab == i) {
                setMainSpriteAnim(data_ov006_0229f31c[guide->tab], 1, -1);
            } else {
                setMainSpriteAnim(data_ov006_0229f31c[i], 0, -1);
            }
        }
    }
    if (((getPadPressed() & PAD_BUTTON_A) != 0 && getTouchHeld() == 0) || isButtonGroupTapped(taskId) != 0) {
        func_ov006_02298298();
        playSound(1);
        switch (guide->tab) {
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
                guide->state                   = 0x7EE;
                *(u16 *) &guide->work->unk747C = 0;
                closeBackButton();
                break;
            case 3:
                closeBackButton();
                guide->state = 0x406;
                break;
        }
        guide->prevTab = guide->tab;
    }
}

/* Makes two buttons, with main screen sprites 12 and 13 (0x3BA and 0x3B9),
 * which work[0] and work[1] time the holding of; both start disabled. */
void func_ov006_0229a260(struct DigimonGuide *guide) {
    s32 i;
    struct ButtonGroup *group;
    s32 id;

    guide->unk40 = createButtonGroup(0x34, 0, func_ov006_02299d3c);
    createMainSpriteAt(0x3BA, 0, 0x4E, 9, 0, 12);
    setMainSpriteBgPriority(12, 2);
    createMainSpriteAt(0x3B9, 0x72, 0x5C, 9, 0, 13);
    setMainSpriteBgPriority(12, 2);
    addMainSpriteFlags(12, SPRITE_HIDDEN);
    addMainSpriteFlags(13, SPRITE_HIDDEN);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f30c[i * 4], data_ov006_0229f30c[i * 4 + 1], data_ov006_0229f30c[i * 4 + 2],
                      data_ov006_0229f30c[i * 4 + 3], 0, guide->unk40);
    }
    group          = findTask(guide->unk40);
    group->work[0] = 32;
    group->work[1] = 32;
    group->work[7] = 0;
    id             = getTaskId(group);
    disableButton(0, id);
    disableButton(1, id);
}

/* Closes the buttons of sprites 12 and 13 and frees the sprites. */
void func_ov006_0229a228(struct DigimonGuide *guide) {
    if (guide->unk40 != -1) {
        closeButtonGroup(guide->unk40);
        guide->unk40 = -1;
    }
    freeMainSprite(12);
    freeMainSprite(13);
}
