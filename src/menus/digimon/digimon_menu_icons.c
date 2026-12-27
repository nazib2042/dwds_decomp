#include "menus/digimon/digimon_menu_icons.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/digimon_menu_status.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/digimon/technique_rows.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/unit_panel_slots.h"
#include "nitro/g2.h"
#include "nitro/pad.h"

/* The unk58 buttons' callback: moves their cursor around the eight buttons,
 * then updates the five icons and the Digimon shown when the cursor changes,
 * and handles starting and leaving the swap mode (unk7 0xA). */
void func_ov006_022869cc(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    struct Ov006Unk58Work *work;
    struct DigimonMenu *menu;
    struct Digimon *digimon;
    s32 i;
    s32 count;
    u32 panels[3];

    menu   = findTask(DIGIMON_MENU_TASK_ID);
    taskId = getTaskId(group);
    work   = (struct Ov006Unk58Work *) group->work;
    if (work->unk6 == 1) {
        button              = menu->unk28->cursor;
        menu->unk28->cursor = -1;
    }
    setUnitPanelValue(0, 1);
    setUnitPanelValue(1, 1);
    setUnitPanelValue(2, 1);
    setUnitPanelValue(3, 1);
    setUnitPanelValue(4, 1);
    setUnitPanelValue(5, 1);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                for (count = 0; count < 2; count++) {
                    if ((work->unk4 & 0x10) != 0) {
                        break;
                    }
                    work->unk4 <<= 1;
                }
                if (count == 2) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else if (count == 1) {
                    setButtonGroupCursor(1, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 1;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 1:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 0x10) == 0) {
                    work->unk4 <<= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 2:
            if (menu->unk28->cursor != button) {
                work->unk4              = 4;
                menu->unk28->prevCursor = menu->unk28->cursor;
                menu->unk28->cursor     = button;
                work->unk6              = 1;
            }
            break;
        case 3:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 1) == 0) {
                    work->unk4 >>= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 4:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                for (count = 0; count < 2; count++) {
                    if ((work->unk4 & 1) != 0) {
                        break;
                    }
                    work->unk4 >>= 1;
                }
                if (count == 2) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else if (count == 1) {
                    setButtonGroupCursor(3, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 3;
                } else {
                    setButtonGroupCursor(2, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 2;
                }
                work->unk6 = 1;
            }
            break;
        case 5:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 8) == 0) {
                    work->unk4 <<= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(6, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 6;
                }
                work->unk6 = 1;
            }
            break;
        case 6:
            if (menu->unk28->cursor != button) {
                work->unk4              = 4;
                menu->unk28->prevCursor = menu->unk28->cursor;
                menu->unk28->cursor     = button;
                work->unk6              = 1;
            }
            break;
        case 7:
            if (menu->unk28->cursor != button) {
                work->unk4 = 4;
                count      = 0;
                if ((work->unk4 & 2) == 0) {
                    work->unk4 >>= 1;
                    count++;
                }
                if (count == 1) {
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = button;
                } else {
                    setButtonGroupCursor(6, taskId);
                    menu->unk28->prevCursor = menu->unk28->cursor;
                    menu->unk28->cursor     = 6;
                }
                work->unk6 = 1;
            }
            break;
    }
    if (work->unk6 == 1) {
        work->unk6 = 0;
        G2_SetBlendAlpha(8, 0x17, 0xA, 0xC);
        if (menu->unk28->cursor < 5) {
            func_ov006_02281dd8(0, 0, 0, 0, 0, 1);
            func_ov006_02281dd8(work->unk4 & 0x10, work->unk4 & 0x8, work->unk4 & 0x4, work->unk4 & 0x2, work->unk4 & 0x1, 0);
            func_0204c818(panels, work->unk4, 0);
            for (i = 0; i < 3; i++) {
                digimon             = getDigimon(panels[i]);
                menu->work->digimon = digimon;
                if (digimon != NULL) {
                    break;
                }
            }
            redrawDigimonMenuStatus();
            func_ov006_02281c98();
        } else {
            func_ov006_02281dd8(0, 0, 0, 0, 0, 0);
            func_ov006_02281dd8(work->unk4 & 0x10, work->unk4 & 0x8, work->unk4 & 0x4, work->unk4 & 0x2, work->unk4 & 0x1, 1);
            func_0204c818(panels, work->unk4, 1);
            for (i = 0; i < 3; i++) {
                digimon             = getDigimon(panels[i]);
                menu->work->digimon = digimon;
                if (digimon != NULL) {
                    break;
                }
            }
            redrawDigimonMenuStatus();
            func_ov006_02281c98();
        }
        setMainSpriteAnim(menu->work->unk33C, menu->unk28->cursor, -1);
    }
    switch (work->unk7) {
        case 0:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                menu->state = 0x3F2;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_X) != 0 || isSpriteTapped((u16) menu->work->unk364) != 0) {
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                work->unk8 = (u8) menu->unk28->cursor;
                work->unk7 = 0xA;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                menu->state = 0x2332;
                return;
            }
            return;
        case 0xA:
            work->unk9 = work->unk9 + work->unkA;
            func_020846bc((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, work->unk9);
            if (work->unk9 >= 0x10 || work->unk9 <= 0) {
                work->unkA *= -1;
            }
            if ((getPadPressed() & PAD_BUTTON_X) != 0 || takeButtonGroupTap(taskId) != 0) {
                if (work->unk8 < 5) {
                    if (menu->unk28->cursor < 5) {
                        playSound(1);
                        func_020846bc((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                        swapUnitPanels(work->unk8, menu->unk28->cursor);
                        func_020a1070(work->unk8, menu->unk28->cursor);
                        work->unk7 = 0;
                        work->unk6 = 1;
                        work->unk9 = 0;
                        work->unkA = 1;
                        return;
                    }
                    if (menu->work->digimon == NULL) {
                        return;
                    }
                    playSound(1);
                    func_020846bc((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                    swapUnitPanels(work->unk8, menu->unk28->cursor);
                    func_020a1070(work->unk8, menu->unk28->cursor);
                    work->unk7 = 0;
                    work->unk6 = 1;
                    work->unk9 = 0;
                    work->unkA = 1;
                    return;
                }
                if (menu->unk28->cursor >= 5) {
                    return;
                }
                if (menu->work->digimon == NULL) {
                    return;
                }
                playSound(1);
                func_020846bc((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                swapUnitPanels(work->unk8, menu->unk28->cursor);
                func_020a1070(work->unk8, menu->unk28->cursor);
                work->unk7 = 0;
                work->unk6 = 1;
                work->unk9 = 0;
                work->unkA = 1;
                return;
            }
            if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
                playSound(3);
                func_020846bc((s16) (((getSlotUnitPanel(work->unk8) + 5) * 0x10) + 0x900), 0x10, 0);
                work->unk7 = 0;
                work->unk6 = 1;
                work->unk9 = 0;
                work->unkA = 1;
            }
            return;
    }
}

/* Creates the five unk340 sprites and the unk5C buttons: the button group's
 * work is the state func_ov006_022859a4 runs. */
struct Ov006Unk5CWork {
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 palettes[5];
    /* 0x6 */ u8 angle;
    /* 0x7 */ u8 radius;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
    /* 0xC */ u8 changed;
};

/* Creates the Digimon menu's five unk340 sprites and its unk5C button group and sets up their work. */
void func_ov006_02286704(struct DigimonMenu *menu) {
    struct Ov006Unk5CWork *work;
    struct ButtonGroup *group;
    s32 i;

    menu->work->unk340[0] = createMainSprite(0x3BF, 0xC4, 0x1C, 5, 0);
    menu->work->unk340[1] = createMainSprite(0x3BF, 0xE4, 0x32, 5, 0);
    menu->work->unk340[2] = createMainSprite(0x3BF, 0xD8, 0x54, 5, 0);
    menu->work->unk340[3] = createMainSprite(0x3BF, 0xB0, 0x54, 5, 0);
    menu->work->unk340[4] = createMainSprite(0x3BF, 0xA4, 0x32, 5, 0);
    for (i = 0; i < 5; i++) {
        addMainSpriteFlags(menu->work->unk340[i], 0x10);
        setMainSpriteBgPriority(menu->work->unk340[i], 0);
    }
    setMainSpriteAnim(menu->work->unk340[0], 0, -1);
    setMainSpriteAnim(menu->work->unk340[1], 6, -1);
    setMainSpriteAnim(menu->work->unk340[2], 0xC, -1);
    setMainSpriteAnim(menu->work->unk340[3], 9, -1);
    setMainSpriteAnim(menu->work->unk340[4], 3, -1);
    menu->unk5C = createButtonGroup(0x38, menu->unk2C->cursor, func_ov006_022859a4);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f0f8[i * 4], data_ov006_0229f0f8[i * 4 + 1], data_ov006_0229f0f8[i * 4 + 2],
                      data_ov006_0229f0f8[i * 4 + 3], 0, menu->unk5C);
    }
    group       = findTask(menu->unk5C);
    work        = (struct Ov006Unk5CWork *) group->work;
    work->state = 0;
    for (i = 0; i < 5; i++) {
        work->palettes[i] = i;
    }
    func_0203e878(menu->work->unk340[0], (u16) (work->palettes[0] + 0x40));
    func_0203e878(menu->work->unk340[1], (u16) (work->palettes[1] + 0x40));
    func_0203e878(menu->work->unk340[2], (u16) (work->palettes[2] + 0x40));
    func_0203e878(menu->work->unk340[3], (u16) (work->palettes[3] + 0x40));
    func_0203e878(menu->work->unk340[4], (u16) (work->palettes[4] + 0x40));
    work->angle   = 0;
    work->radius  = 0;
    work->unk8    = 0;
    work->unkA    = 0;
    work->changed = 1;
}

/* Calls func_0205b5b4(2, 0) and puts the callback of the unk5C buttons at
 * its step 20. */
void func_ov006_022866dc(struct DigimonMenu *menu) {
    struct ButtonGroup *group;

    func_0205b5b4(2, 0);
    group = findTask(menu->unk5C);
    /* Its callback, func_ov006_022859a4, keeps its state in work's first byte. */
    *(u8 *) group->work = 20;
}

/* Removes the five unk340 sprites and the unk5C buttons. */
void func_ov006_02286688(struct DigimonMenu *menu) {
    s32 i;

    for (i = 0; i < 5; i++) {
        freeMainSprite(menu->work->unk340[i]);
    }
    if (menu->unk5C != -1) {
        closeButtonGroup(menu->unk5C);
        menu->unk5C = -1;
    }
}

/* Whether the buttons of unk5C are gone. */
u8 func_ov006_0228666c(struct DigimonMenu *menu) {
    return menu->unk5C == -1;
}
