#include "menus/digimon/equip_rows.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "items/inventory.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/digimon_menu_pages.h"
#include "menus/digimon/digimon_menu_tabs.h"
#include "menus/digimon/status_screen_techniques.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/skill_displays.h"
#include "nitro/pad.h"

/* The callback of the techniques' six rows: a touch moves the cursor and
 * shows the row's technique, the level it needs of the species (for the first
 * four) or whether the Digimon has it. B or the rect at (16, 168) shows the
 * abilities, and A or the rect at (160, 132) goes to state 0x23F0. */
void func_ov006_02285424(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: this declaration order gives the menu pointer r4 and
     * the changed flag r5. */
    s32 changed;
    struct DigimonMenu *menu;
    struct SpeciesData *species;

    menu = findTask(DIGIMON_MENU_TASK_ID);
    getTaskId(group);
    changed = FALSE;
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 1:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 2:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 3:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 4:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
        case 5:
            if (menu->techniques->cursor != button) {
                menu->techniques->cursor = button;
                changed                  = TRUE;
            }
            break;
    }
    if (changed == TRUE) {
        func_020846bc(0x31, 6, 0);
        func_020846bc((s16) (menu->techniques->cursor + 0x31), 1, 8);
        switch (menu->techniques->cursor) {
            case 0:
                if (menu->work->digimon->unk62[0] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk34) {
                        func_02056788(0, menu->work->digimon->skills[0]);
                    } else {
                        func_02056788(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[0] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[0]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 1:
                if (menu->work->digimon->unk62[1] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[0]) {
                        func_02056788(0, menu->work->digimon->skills[1]);
                    } else {
                        func_02056788(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[1] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[1]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 2:
                if (menu->work->digimon->unk62[2] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[1]) {
                        func_02056788(0, menu->work->digimon->skills[2]);
                    } else {
                        func_02056788(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[2] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[2]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 3:
                if (menu->work->digimon->unk62[3] == 0xFFFF) {
                    species = loadSpeciesData(menu->work->digimon->species);
                    if (menu->work->digimon->level >= species->unk35[2]) {
                        func_02056788(0, menu->work->digimon->skills[3]);
                    } else {
                        func_02056788(0, 0xFFFF);
                    }
                } else if (menu->work->digimon->skills[3] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[3]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 4:
                if (menu->work->digimon->skills[4] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[4]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
            case 5:
                if (menu->work->digimon->skills[5] != 0xFFFF) {
                    func_02056788(0, menu->work->digimon->skills[5]);
                } else {
                    func_02056788(0, 0xFFFF);
                }
                break;
        }
    }
    if ((getPadPressed() & 0x4) || isRectTappedInclusive(0xA0, 0x84, 0x4C, 0x10) != 0) {
        playSound(1);
        func_02054808(0, menu->work->digimon);
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x23F0;
    }
}

/* Makes the touch buttons of the traits' five rows with the cursor on the
 * first, lights the row of the cursor and shows the sprite 0x3C8. */
void openTraitRows(struct DigimonMenu *menu) {
    s32 i;

    menu->traits->cursor = 0;
    menu->rowButtons     = createButtonGroup(0x30, menu->traits->cursor, func_ov006_02285154);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f120[i * 4], data_ov006_0229f120[i * 4 + 1], data_ov006_0229f120[i * 4 + 2],
                      data_ov006_0229f120[i * 4 + 3], 0, menu->rowButtons);
    }
    findTask(menu->rowButtons);
    func_020846bc((s16) (menu->traits->cursor + 0x37), 1, 8);
    menu->work->unk368 = createMainSprite(0x3C8, 0xC8, 0x70, 4, 0);
    setMainSpriteAnim(menu->work->unk368, 2, -1);
}

/* Removes the traits' rows: their light, their buttons and the sprite. */
void closeTraitRows(struct DigimonMenu *menu) {
    func_020846bc(0x37, 5, 0);
    if (menu->rowButtons != -1) {
        closeButtonGroup(menu->rowButtons);
        menu->rowButtons = -1;
    }
    freeMainSprite(menu->work->unk368);
}

/* The callback of the traits' rows: a touch moves the cursor and shows the
 * row's trait, one of the four the Digimon has learned (abilities) or, last, its
 * species' (unk28). B or a touch of the rect at (16, 168) leaves for state
 * 0x23FA. */
void func_ov006_02285154(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct DigimonMenu *menu;
    struct Digimon *digimon;
    struct SpeciesData *species;
    s32 changed;

    menu = findTask(DIGIMON_MENU_TASK_ID);
    getTaskId(group);
    changed = FALSE;
    getTouchX();
    getTouchY();
    if (button != -1 && menu->traits->cursor != button) {
        menu->traits->cursor = button;
        changed              = TRUE;
    }
    if (changed == TRUE) {
        func_020846bc(0x37, 5, 0);
        func_020846bc((s16) (menu->traits->cursor + 0x37), 1, 8);
        switch (menu->traits->cursor) {
            case 0:
                digimon = menu->work->digimon;
                func_02053868(0, digimon->abilities[0], digimon->unk2C[0]);
                break;
            case 1:
                digimon = menu->work->digimon;
                func_02053868(0, digimon->abilities[1], digimon->unk2C[1]);
                break;
            case 2:
                digimon = menu->work->digimon;
                func_02053868(0, digimon->abilities[2], digimon->unk2C[2]);
                break;
            case 3:
                digimon = menu->work->digimon;
                func_02053868(0, digimon->abilities[3], digimon->unk2C[3]);
                break;
            case 4:
                species = loadSpeciesData(menu->work->digimon->species);
                func_02053868(0, species->unk28, -1);
                break;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x23FA;
    }
}

/* Makes the touch buttons of the equipment's three rows with the cursor on
 * the first, lights the row of the cursor, shows the equipped piece's name and
 * updates the menu's pages. */
void openEquipSlotRows(struct DigimonMenu *menu) {
    struct EquipSlot *slot;
    s32 i;

    menu->equipSlots->prevCursor = 0;
    menu->equipSlots->cursor     = menu->equipSlots->prevCursor;
    menu->equipSlotButtons       = createButtonGroup(0x30, menu->equipSlots->cursor, func_ov006_02284d28);
    for (i = 0; i < 3; i++) {
        addRectButton(data_ov006_0229f0c0[i * 4], data_ov006_0229f0c0[i * 4 + 1], data_ov006_0229f0c0[i * 4 + 2],
                      data_ov006_0229f0c0[i * 4 + 3], 0, menu->equipSlotButtons);
    }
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
    func_ov006_022876f8(menu);
}

/* Removes the equipment's rows: their light and their buttons. */
void closeEquipSlotRows(struct DigimonMenu *menu) {
    func_020846bc(0x37, 4, 0);
    if (menu->equipSlotButtons != -1) {
        closeButtonGroup(menu->equipSlotButtons);
        menu->equipSlotButtons = -1;
    }
}
