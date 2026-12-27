#include "menus/digimon/digimon_menu_popups.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "items/equipment.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/widgets/menu_displays.h"
#include "nitro/g2d.h"
#include "nitro/pad.h"

/* Shows the menu of three by the row of the cursor in the list of the tab
 * picked, with the cursor on its first choice, and makes their touch buttons. */
void func_ov006_02282654(struct DigimonMenu *menu) {
    struct ScrollList *list;
    struct Sprite *sprite;
    s32 i;

    switch (menu->tab->cursor) {
        case 0:
            list = menu->list0;
            break;
        case 1:
            list = menu->list1;
            break;
        case 2:
            list = menu->list2;
            break;
    }
    if (list->cursor == 5) {
        menu->work->popupSprite = createMainSprite(0x3D7, data_ov006_0229f148[list->cursor * 4],
                                                   (s16) (data_ov006_0229f148[list->cursor * 4 + 1] + 0x10), 7, 0);
        sprite                  = getMainSprite(menu->work->popupSprite);
        setMainSpriteAnim(menu->work->popupSprite, 3, -1);
    } else {
        menu->work->popupSprite =
            createMainSprite(0x3D7, data_ov006_0229f148[list->cursor * 4], data_ov006_0229f148[list->cursor * 4 + 1], 7, 0);
        sprite = getMainSprite(menu->work->popupSprite);
    }
    menu->popup->prevCursor = 0;
    menu->popup->cursor     = menu->popup->prevCursor;
    menu->popupButtons      = createButtonGroup(0x30, menu->popup->cursor, func_ov006_0228221c);
    if (list->cursor == 5) {
        for (i = 0; i < 3; i++) {
            addRectButton(sprite->x, (s16) (sprite->y + i * 16 - 0x38), 0x50, 0x10, 0, menu->popupButtons);
        }
    } else {
        for (i = 0; i < 3; i++) {
            addRectButton(sprite->x, (s16) (sprite->y + i * 16 + 0x18), 0x50, 0x10, 0, menu->popupButtons);
        }
    }
}

/* Closes the menu of three by a row. */
void func_ov006_02282620(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->popupSprite);
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The callback of the menu of three by a row: a touch moves the cursor and
 * changes the sprite's animation; A or a tap acts on the row and B or the back
 * button returns. */
void func_ov006_0228221c(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: this declaration order gives the menu pointer r4, the
     * list r5, taskId r6 and the changed flag r7. */
    s32 changed;
    s32 taskId;
    struct ScrollList *list;
    struct EquipSlot *slot;
    struct DigimonMenu *menu;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    switch (menu->tab->cursor) {
        case 0:
            list = menu->list0;
            break;
        case 1:
            list = menu->list1;
            break;
        case 2:
            list = menu->list2;
            break;
    }
    taskId = getTaskId(group);
    getTouchX();
    getTouchY();
    if (button != -1 && menu->popup->cursor != button) {
        menu->popup->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        if (list->cursor == 5) {
            setMainSpriteAnim(menu->work->popupSprite, (s16) (menu->popup->cursor + 3), -1);
        } else {
            setMainSpriteAnim(menu->work->popupSprite, menu->popup->cursor, -1);
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(taskId) != 0) {
        switch (menu->popup->cursor) {
            case 0:
                switch (menu->equipSlots->cursor) {
                    case 0:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (func_0205bc40(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                    case 1:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (func_0205bc40(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                    case 2:
                        if (menu->tab->cursor != menu->work->unk36C) {
                            return;
                        }
                        slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (func_0205bc40(menu->work->digimon->id, slot->id) == 0) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x528;
                        return;
                }
                return;
            case 1:
                switch (menu->equipSlots->cursor) {
                    case 0:
                        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                    case 1:
                        slot = menu->work->equipment[menu->list1->cursor + menu->list1->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                    case 2:
                        slot = menu->work->equipment[menu->list2->cursor + menu->list2->scroll];
                        if (slot == NULL) {
                            return;
                        }
                        if (slot->owner != 0 && slot->owner != -1) {
                            return;
                        }
                        playSound(1);
                        closeBackButton();
                        menu->state = 0x910;
                        return;
                }
                return;
            case 2:
                playSound(3);
                closeBackButton();
                menu->state = 0xCF8;
                return;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x2468;
    }
}

/* Shows the two choices of unk50 with the cursor on the first, and makes
 * their touch buttons. */
void func_ov006_02282140(struct DigimonMenu *menu) {
    s32 i;

    menu->work->unk360 = createMainSprite(0x3DE, 0, 0, 0xA, 0);
    func_0203e878(menu->work->unk360, 0x3F);
    menu->unk50->cursor = 0;
    menu->unk6C         = createButtonGroup(0x30, menu->unk50->cursor, func_ov006_02282018);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229f400[i * 4], data_ov006_0229f400[i * 4 + 1], data_ov006_0229f400[i * 4 + 2],
                      data_ov006_0229f400[i * 4 + 3], 0, menu->unk6C);
    }
}

/* Closes the two choices of unk50. */
void func_ov006_0228210c(struct DigimonMenu *menu) {
    freeMainSprite(menu->work->unk360);
    if (menu->unk6C != -1) {
        closeButtonGroup(menu->unk6C);
        menu->unk6C = -1;
    }
}

/* The two choices' callback: a touch moves the cursor, and A or a tap goes on
 * to the next state for the first and the one after for the second. */
void func_ov006_02282018(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    struct DigimonMenu *menu;
    s32 changed;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    id      = getTaskId(group);
    if (button != -1 && menu->unk50->cursor != button) {
        menu->unk50->cursor = button;
        changed             = TRUE;
    }
    if (changed == TRUE) {
        setMainSpriteAnim(menu->work->unk360, menu->unk50->cursor, -1);
    }
    if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(id) != 0) {
        playSound(1);
        switch (menu->unk50->cursor) {
            case 0:
                func_ov006_0228210c(menu);
                menu->state += 1;
                break;
            case 1:
                func_ov006_0228210c(menu);
                menu->state += 2;
                break;
        }
    }
}

/* Queues the copy of background 3's characters to their VRAM, past 0x3000,
 * and loads its palette. */
void func_ov006_02281f70(void) {
    struct DigimonMenu *menu = findTask(DIGIMON_MENU_TASK_ID);
    struct VramCopy copy     = {0};
    struct CharacterData *chars;
    struct NNSG2dPaletteData *palette;

    chars     = menu->work->bg[3].chars;
    copy.src  = chars->data;
    copy.dest = (void *) (func_020db3f8() + 0x3000);
    copy.size = chars->size;
    if (copy.size >= 0x1000) {
        copy.size = 0x1000;
    }
    queueVramTransfer(&copy);
    palette = menu->work->bg[3].palette;
    loadMainPalette(0x60, (u16) (getPaletteSize((s32) menu->work->bg[3].paletteFile, palette) >> 1), (s32) palette->pRawData);
}
