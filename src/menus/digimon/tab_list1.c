#include "menus/digimon/tab_list1.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/equipment.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digimon_menu_open.h"
#include "menus/digimon/digimon_menu_popups.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/scroll_bar.h"
#include "menus/widgets/text_list.h"
#include "nitro/pad.h"

s16 func_0205c3b4(struct EquipSlot **list, struct EquipSlot *slots);
s16 func_0205c410(u16 *list, struct EquipSlot *slots);

extern s16 data_ov006_0229f0a8[];

/* Opens the first tab's list of weapons: fills its equipment and name lists,
 * puts the cursor on the equipped piece, and makes its scroll bar, text list,
 * buttons, row sprites and item display. */
void func_ov006_022842a8(struct DigimonMenu *menu) {
    struct TextListParams params;
    struct {
        s16 value;
        s16 rows;
        s16 count;
        s16 x;
        s16 y;
        s16 width;
        s16 height;
        u32 sprite;
        s16 spriteX;
        s16 spriteY;
    } scrollParams;
    struct ScrollList *list;
    struct Window *window;
    struct EquipSlot *slot;
    void **names;
    s32 i;

    list = menu->list0;
    func_0205c3b4(menu->work->equipment, WEAPON_STOCK);
    list->cursor = 0;
    list->scroll = 0;
    if ((*(struct EquipSlot **) (menu->work->unk36E + 2)) != NULL) {
        for (i = 0; i < 0x32; i++) {
            if (menu->work->equipment[i] == (*(struct EquipSlot **) (menu->work->unk36E + 2))) {
                if (i >= 6) {
                    list->cursor = 5;
                    list->scroll = i - 5;
                } else {
                    list->cursor = i;
                    list->scroll = 0;
                }
            }
        }
    }
    func_0205c410((u16 *) (menu->work->unk36E + 6), WEAPON_STOCK);
    for (i = 0; i < 0x89; i++) {
        ((void **) (menu->work->unk36E + 0xAA))[i] = func_0209d5f4((s16) (i + 0x32));
    }
    names           = (void **) (menu->work->unk36E + 0xAA);
    list->count     = countWeapons();
    list->rows      = list->count;
    list->maxScroll = 0;
    if (list->count > 6) {
        menu->work->scrollBarSprite = createMainSprite(0x3A1, 0, 0, 9, 0);
        list->rows                  = 6;
        list->maxScroll             = list->count - 6;
        scrollParams.value          = list->scroll;
        scrollParams.rows           = 6;
        scrollParams.count          = list->count;
        scrollParams.x              = 0xF0;
        scrollParams.y              = 0x28;
        scrollParams.width          = 0x10;
        scrollParams.height         = 0x60;
        scrollParams.sprite         = menu->work->scrollBarSprite;
        scrollParams.spriteX        = 0;
        scrollParams.spriteY        = -8;
        menu->scrollBar             = createScrollBar(0, &scrollParams);
    }
    if (list->cursor >= list->count) {
        list->cursor = list->count - 1;
    }
    if (list->scroll > list->maxScroll) {
        list->scroll = list->maxScroll;
    }
    params.unk0  = names;
    params.unk4  = menu->work->unk36E + 6;
    params.unk8  = 2;
    params.unk9  = 9;
    params.unkA  = 0xB9;
    params.unkC  = 2;
    params.unkE  = -1;
    params.unk10 = list->rows;
    params.unk12 = list->count;
    params.unk14 = data_ov006_0229f0a8;
    params.unk18 = 0;
    params.unk1A = 1;
    params.unk1C = list->scroll;
    params.unk20 = menu->work->unk234;
    params.unk24 = menu->windows[4];
    for (i = 0; i < 8; i++) {
        params.unk25[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        slot = menu->work->equipment[i + menu->list0->scroll];
        if (slot != NULL) {
            if (canEquip(menu->work->digimon->id, slot->id)) {
                params.unk25[i] = 0;
            } else {
                params.unk25[i] = 1;
            }
        }
    }
    menu->unk70        = createTextList(&params);
    menu->list0Buttons = createButtonGroup(0x30, list->cursor, func_ov006_02283cf4);
    window             = getWindow(menu->windows[4]);
    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] == -1) {
            menu->work->rowSprites[i] =
                createMainSprite(0x3D1, (s16) (window->x * 8 + 6), (s16) (window->y * 8 + i * 16 + 8), 0xB, 0);
        }
        setMainSpriteAnim(menu->work->rowSprites[i], 0, -1);
        if (((s16 *) (menu->work->unk36E + 6))[list->scroll + i] == -1) {
            addMainSpriteFlags(menu->work->rowSprites[i], 0x10);
        }
    }
    for (i = 0; i < list->rows; i++) {
        addRectButton(data_ov006_0229f148[i * 4], data_ov006_0229f148[i * 4 + 1], data_ov006_0229f148[i * 4 + 2],
                      data_ov006_0229f148[i * 4 + 3], 0, menu->list0Buttons);
    }
    func_020846bc((s16) (menu->list0->cursor + 0x31), 1, 8);
    slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
    if (slot != NULL) {
        func_02052a98(0, slot->item);
    } else {
        func_02052a98(0, 0xFFFF);
    }
}

/* Closes the list of the first tab: its rows' sprites, the scroll bar, the
 * buttons, and clears its window. */
void closeFirstTabList(struct DigimonMenu *menu) {
    s32 i;
    struct Window *window;

    for (i = 0; i < 6; i++) {
        if (menu->work->rowSprites[i] != -1) {
            freeMainSprite(menu->work->rowSprites[i]);
            menu->work->rowSprites[i] = -1;
        }
    }
    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->work->scrollBarSprite);
        menu->work->scrollBarSprite = -1;
    }
    closeTextList(menu->unk70);
    menu->unk70 = -1;
    if (menu->list0Buttons != -1) {
        closeButtonGroup(menu->list0Buttons);
        menu->list0Buttons = -1;
    }
    func_020846bc(0x31, 6, 0);
    window = getWindow(menu->windows[4]);
    func_020a8a98(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
}

/* Pauses the buttons of the first tab's list. */
void pauseFirstTabList(struct DigimonMenu *menu) {
    pauseButtonGroup(menu->list0Buttons);
}

/* Resumes the buttons of the first tab's list. */
void resumeFirstTabList(struct DigimonMenu *menu) {
    resumeButtonGroup(menu->list0Buttons);
}

/* The callback of the first tab's list: scrolls it with the d-pad, the scroll
 * bar and the row buttons, follows its cursor, shows the cursor's weapon and
 * its row sprites, leaves with A, and returns with B. */
void func_ov006_02283cf4(s16 button, s16 cursor, struct ButtonGroup *group) {
    /* match depends on: the row loop's own row and slot variables, and this
     * declaration order, give its registers. */
    s32 taskId;
    s32 changed;
    struct DigimonMenu *menu;
    struct EquipSlot *slot;
    struct Sprite *sprite;
    s32 row;
    struct Window *window;
    s32 i;
    struct EquipSlot *s;

    menu    = findTask(DIGIMON_MENU_TASK_ID);
    changed = FALSE;
    taskId  = getTaskId(group);
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list0->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list0->cursor) {
            case 0:
                if (menu->list0->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    func_0204d8fc(data_ov006_0229f148, menu->list0->rows) != 1) {
                    playSound(changed);
                    menu->list0->scroll--;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = TRUE;
                }
                break;
            case 5:
                if (menu->list0->scroll < menu->list0->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    func_0204d8fc(data_ov006_0229f148, menu->list0->rows) != 1) {
                    playSound(changed);
                    menu->list0->scroll++;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = TRUE;
                }
                break;
        }
        if (getPadRepeat() & 0x20) {
            if (menu->list0->scroll > 0) {
                menu->list0->scroll -= 5;
                if (menu->list0->scroll <= 0) {
                    menu->list0->scroll = 0;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = TRUE;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list0->scroll < menu->list0->maxScroll) {
                menu->list0->scroll += 5;
                if (menu->list0->scroll >= menu->list0->maxScroll) {
                    menu->list0->scroll = menu->list0->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = TRUE;
            }
        }
    }
    if (button != -1 && menu->list0->cursor != button) {
        menu->list0->cursor = button;
        changed             = TRUE;
    }
    if (menu->list0->prevScroll != menu->list0->scroll) {
        for (i = 0; i < 6; i++) {
            slot = menu->work->equipment[i + menu->list0->scroll];
            if (slot != NULL) {
                if (canEquip(menu->work->digimon->id, slot->id)) {
                    func_0204bff8(menu->unk70, (s16) i, 0);
                } else {
                    func_0204bff8(menu->unk70, (s16) i, 1);
                }
            }
        }
        setTextListPos(menu->unk70, menu->list0->scroll);
        redrawTextList(menu->unk70);
        changed                 = TRUE;
        menu->list0->prevScroll = menu->list0->scroll;
    }
    if (changed == 1) {
        slot = menu->work->equipment[menu->list0->cursor + menu->list0->scroll];
        if (slot != NULL) {
            func_02052a98(0, slot->item);
        } else {
            func_02052a98(0, 0xFFFF);
        }
        func_020846bc(0x31, 6, 0);
        func_020846bc((s16) (menu->list0->cursor + 0x31), 1, 8);
    }
    window = getWindow(menu->windows[4]);
    for (row = 0; row < 6; row++) {
        if (menu->work->rowSprites[row] != -1) {
            sprite    = getMainSprite(menu->work->rowSprites[row]);
            s         = menu->work->equipment[row + menu->list0->scroll];
            sprite->x = (s16) (window->x * 8 + 6);
            sprite->y = (s16) (window->y * 8 + row * 16 + 8);
            setMainSpriteAnim(menu->work->rowSprites[row], 0, -1);
            if (s != NULL && s->owner != 0 && s->owner != -1) {
                setMainSpriteAnim(menu->work->rowSprites[row], 3, -1);
            }
        }
    }
    if (menu->list0->count != 0) {
        if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
            playSound(1);
            pauseFirstTabList(menu);
            closeBackButton();
            menu->state = 0x140;
            return;
        }
    }
    if ((getPadPressed() & PAD_BUTTON_B) != 0 || func_020419c0(0x10, 0xA8, 0x30, 0x10) != 0) {
        playSound(3);
        menu->state = 0x527;
    }
}
