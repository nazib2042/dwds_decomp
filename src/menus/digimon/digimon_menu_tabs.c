#include "menus/digimon/digimon_menu_tabs.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "items/inventory.h"
#include "m2c_macros.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_pages.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/menu_displays.h"
#include "nitro/pad.h"

/* Pauses the buttons of the equipment's rows. */
void pauseEquipSlotRows(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->equipSlotButtons);
}

/* Resumes the buttons of the equipment's rows. */
void resumeEquipSlotRows(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->equipSlotButtons);
}

/* The equipment's rows' callback: moves the cursor to a touched row and
 * shows its item, leaves with A, and returns to the previous state with B. */
void func_ov006_02284d28(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct EquipSlot *slot;
    s32 changed;
    s32 taskId;
    struct DigimonMenu *menu;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 1:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 2:
            if (menu->equipSlots->cursor != button) {
                menu->equipSlots->cursor = button;
                changed                  = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        func_020846bc(0x37, 4, 0);
        func_020846bc((s16) (menu->equipSlots->cursor + 0x37), 1, 8);
        switch (menu->equipSlots->cursor) {
            case 0:
                slot = findEquippedWeapon(menu->work->digimon->id);
                if (slot != NULL) {
                    func_02052a98(0, slot->item);
                } else {
                    func_02052a98(0, 0xFFFF);
                }
                break;
            case 1:
                slot = findEquippedArmor(menu->work->digimon->id);
                if (slot != NULL) {
                    func_02052a98(0, slot->item);
                } else {
                    func_02052a98(0, 0xFFFF);
                }
                break;
            case 2:
                slot = findEquippedAccessory(menu->work->digimon->id);
                if (slot != NULL) {
                    func_02052a98(0, slot->item);
                } else {
                    func_02052a98(0, 0xFFFF);
                }
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        playSound(1);
        menu->state = 0x4DD;
        closeBackButton();
        pauseEquipSlotRows(menu);
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x2418;
    }
}

/* Opens the menu of three by the equipment's row of the cursor, with the
 * cursor on its first choice. */
void openEquipSlotPopup(struct DigimonMenu *menu) {
    s32 i;
    struct Sprite *sprite;

    menu->work->popupSprite = createMainSprite(0x3CF, data_ov006_0229f0c0[menu->equipSlots->cursor * 4],
                                               data_ov006_0229f0c0[menu->equipSlots->cursor * 4 + 1], 7, 0);
    sprite                  = getMainSprite(menu->work->popupSprite);
    menu->popup->prevCursor = 0;
    menu->popup->cursor     = menu->popup->prevCursor;
    menu->popupButtons      = createButtonGroup(0x30, menu->popup->cursor, func_ov006_0228498c);
    for (i = 0; i < 3; i++) {
        addRectButton(sprite->x, (s16) (sprite->y + i * 16 + 0x18), 0x50, 0x10, 0, menu->popupButtons);
    }
}

/* Closes the menu of three by a row. */
void closeEquipSlotPopup(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->popupSprite);
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The menu of three by an equipment row's callback: equips or unequips the
 * item of the kind chosen, leaves with A, and returns with B. */
void func_ov006_0228498c(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct EquipSlot *slot;
    s32 taskId;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->popup->cursor != button) {
        menu->popup->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->popupSprite, menu->popup->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        switch (menu->popup->cursor) {
            case 0:
                playSound(1);
                closeBackButton();
                menu->work->unk36C = menu->equipSlots->cursor;
                menu->tab->cursor  = menu->equipSlots->cursor;
                switch (menu->equipSlots->cursor) {
                    case 0:
                        slot                                = findEquippedWeapon(menu->work->digimon->id);
                        M2C_FIELD(menu->work, s32 *, 0x370) = (s32) slot;
                        break;
                    case 1:
                        slot                                = findEquippedArmor(menu->work->digimon->id);
                        M2C_FIELD(menu->work, s32 *, 0x370) = (s32) slot;
                        break;
                    case 2:
                        slot                                = findEquippedAccessory(menu->work->digimon->id);
                        M2C_FIELD(menu->work, s32 *, 0x370) = (s32) slot;
                        break;
                }
                menu->state = 0x8C5;
                return;
            case 1:
                playSound(1);
                closeBackButton();
                switch (menu->equipSlots->cursor) {
                    case 0:
                        unequipWeapon(menu->work->digimon->id);
                        break;
                    case 1:
                        unequipArmor(menu->work->digimon->id);
                        break;
                    case 2:
                        unequipAccessory(menu->work->digimon->id);
                        break;
                }
                func_ov006_02287710(menu);
                func_ov006_022876f8(menu);
                func_02052a98(0, 0xFFFF);
                menu->state = 0x1095;
                return;
            case 2:
                playSound(3);
                closeBackButton();
                menu->state = 0x1095;
                return;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x1095;
    }
}

/* Shows the three tabs with the cursor on the one picked, and makes their
 * touch buttons. */
void openDigimonMenuTabs(struct DigimonMenu *menu) {
    s32 i;

    menu->work->tabSprite = createMainSprite(0x3D9, 0, 0, 8, 0);
    menu->tabButtons      = createButtonGroup(0x30, menu->tab->cursor, func_ov006_02284744);
    for (i = 0; i < 3; i++) {
        addRectButton(data_ov006_0229f090[i * 4], data_ov006_0229f090[i * 4 + 1], data_ov006_0229f090[i * 4 + 2],
                      data_ov006_0229f090[i * 4 + 3], 0, menu->tabButtons);
    }
    setMainSpriteAnim(menu->work->tabSprite, menu->tab->cursor, -1);
}

/* Removes the three tabs and their touch buttons. */
void closeDigimonMenuTabs(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->tabSprite);
    if (menu->tabButtons != -1) {
        closeButtonGroup(menu->tabButtons);
        menu->tabButtons = -1;
    }
}

/* Pauses the touch buttons of the three tabs. */
void pauseDigimonMenuTabs(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->tabButtons);
}

/* The three tabs' callback: moves the cursor to a touched tab, shows its
 * sprite, and with A or a tap leaves for the tab's state. */
void func_ov006_02284744(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 taskId;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->tab->cursor != button) {
        menu->tab->cursor = button;
        changed           = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->tabSprite, menu->tab->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        playSound(1);
        switch (menu->tab->cursor) {
            case 0:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0x51E;
                return;
            case 1:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0x906;
                return;
            case 2:
                pauseDigimonMenuTabs(menu);
                closeBackButton();
                menu->state = 0xCEE;
                return;
        }
    }
}
