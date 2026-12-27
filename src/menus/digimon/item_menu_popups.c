#include "menus/digimon/item_menu_popups.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/item_menu_icons.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/widgets/icon_display.h"
#include "menus/widgets/item_menu_panel.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/unit_panel_slots.h"
#include "nitro/g2.h"

/* The bits at 0x14 of an item record (func_020a1410) that pick its icons. */
struct ItemRecord {
    u8 unk0[0x14];
    u32 unk14_0 : 24;
    u32 flag0 : 1;
    u32 flag1 : 1;
    u32 flag2 : 1;
    u32 flag3 : 1;
    u32 flag4 : 1;
    u32 unk14_1 : 3;
};

/* The work of the popup menu's button group (func_ov006_0227d820). */
struct ItemPopupWork {
    /* 0x0 */ void *item; /* the record of func_020a1410 */
    /* 0x4 */ struct ItemSlot *slot;
    /* 0x8 */ u8 flags;
    /* 0x9 */ u8 step;
    /* 0xA */ s16 unkA;
};

/* Opens the menu of three options beside the row of list0's cursor. */
void func_ov006_0227ec68(struct ItemMenu *menu) {
    s32 i;

    menu->popupSprite = createMainSprite(0x3CE, 0x30, (s16) ((menu->list0->cursor * 2 + 5) * 8), 0xA, 0);
    func_0203e878(menu->popupSprite, 0x3F);
    menu->popup->cursor = menu->popup->prevCursor = 0;
    menu->popupButtons                            = createButtonGroup(0x10, 0, func_ov006_0227eac4);
    for (i = 0; i < 3; i++) {
        addRectButton((s16) (data_ov006_0229efb8[i * 4] + 0x30),
                      (s16) (data_ov006_0229efb8[i * 4 + 1] + (menu->list0->cursor * 2 + 5) * 8 + 0x10),
                      data_ov006_0229efb8[i * 4 + 2], data_ov006_0229efb8[i * 4 + 3], 0, menu->popupButtons);
    }
}

/* Closes the menu of three options. */
void func_ov006_0227ec34(struct ItemMenu *menu) {
    freeMainSprite(menu->popupSprite);
    menu->popupSprite = -1;
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The menu of three options' callback: a touch moves the cursor, and A or a
 * touch released on a button goes on to the choice, the menu's state 0x41A,
 * 0x802 or 0x235A. */
void func_ov006_0227eac4(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 id;
    struct ItemMenu *menu = ITEM_MENU;

    changed = 0;
    id      = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (button) {
        case 0:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
        case 1:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
        case 2:
            if (menu->popup->cursor != button) {
                menu->popup->prevCursor = menu->popup->cursor;
                changed                 = 1;
                menu->popup->cursor     = button;
            }
            break;
    }
    if (changed == 1) {
        setMainSpriteAnim(menu->popupSprite, menu->popup->cursor, -1);
    }
    if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
        return;
    }
    switch (menu->popup->cursor) {
        case 0: {
            struct ItemRecord *item = (struct ItemRecord *) func_020a1410((u16) menu->itemId);

            if (item == NULL) {
                return;
            }
            if (*(s16 *) ((u8 *) item + 0xA) == 2) {
                return;
            }
            playSound(1);
            menu->state = 0x41A;
            break;
        }
        case 1:
            playSound(1);
            menu->state = 0x802;
            break;
        case 2:
            menu->state = 0x235A;
            break;
    }
}

/* Opens a dialog of two choices, answered through func_ov006_0227e804. */
void func_ov006_0227e9dc(struct ItemMenu *menu) {
    s32 i;
    struct ButtonGroup *group;

    menu->dialogSprite = createMainSprite(0x3DE, 0, 0, 0xA, 0);
    func_0203e878(menu->dialogSprite, 0x3F);
    menu->popup->cursor = menu->popup->prevCursor = 0;
    menu->popupButtons                            = createButtonGroup(0x10, 0, func_ov006_0227e804);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229ef78[i * 4], data_ov006_0229ef78[i * 4 + 1], data_ov006_0229ef78[i * 4 + 2],
                      data_ov006_0229ef78[i * 4 + 3], 0, menu->popupButtons);
    }
    group = findTask(menu->popupButtons);
    /* func_ov006_0227e804 keeps its step in the first byte of the work. */
    *(u8 *) group->work = 0;
}

/* Closes the dialog of two choices. */
void func_ov006_0227e9a8(struct ItemMenu *menu) {
    freeMainSprite(menu->dialogSprite);
    menu->dialogSprite = -1;
    if (menu->popupButtons != -1) {
        closeButtonGroup(menu->popupButtons);
        menu->popupButtons = -1;
    }
}

/* The dialog of two choices' callback: moves the cursor, shows it on the
 * dialog sprite, and on A or a tap answers through the choices' step in the
 * group's work: 0xFD2 for the first, 0xA after taking the item for the second,
 * then 0x13BA once the second step is confirmed. */
void func_ov006_0227e804(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 changed;
    s32 id;
    u8 *work              = (u8 *) group->work;
    struct ItemMenu *menu = ITEM_MENU;

    changed = 0;
    id      = getTaskId(group);
    getTouchX();
    getTouchY();
    switch (*(u8 *) group->work) {
        case 0:
            switch (button) {
                case 0:
                    if (menu->popup->cursor != button) {
                        menu->popup->prevCursor = menu->popup->cursor;
                        changed                 = 1;
                        menu->popup->cursor     = button;
                    }
                    break;
                case 1:
                    if (menu->popup->cursor != button) {
                        menu->popup->prevCursor = menu->popup->cursor;
                        changed                 = 1;
                        menu->popup->cursor     = button;
                    }
                    break;
            }
            if (changed == 1) {
                setMainSpriteAnim(menu->dialogSprite, menu->popup->cursor, -1);
            }
            if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
                return;
            }
            playSound(1);
            switch (menu->popup->cursor) {
                case 0:
                    menu->state = 0xFD2;
                    return;
                case 1:
                    func_0205c728((u16) menu->itemId, -99);
                    closeBackButton();
                    *work = 0xA;
                    return;
            }
            return;
        case 0xA:
            setMainSpriteAnim(menu->dialogSprite, 2, -1);
            (*work)++;
            return;
        case 0xB:
            if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
                return;
            }
            playSound(1);
            menu->state = 0x13BA;
            return;
    }
}

/* Opens the menu of eight options by the item's icons (func_ov006_0227d780),
 * sets the sub screen's blending and the item's icons, and sets up the three
 * item panels from the unit panel slots picked by the item's flags. */
void func_ov006_0227e5c4(struct ItemMenu *menu) {
    struct Params0204e910 params;
    struct ButtonGroup *group;
    struct ItemPopupWork *work;
    u32 panels[3];
    s32 i;

    func_ov006_0227d780();
    menu->unk38->prevCursor = 2;
    menu->unk38->cursor     = menu->unk38->prevCursor;
    menu->unk50             = createButtonGroup(0x30, menu->unk38->cursor, func_ov006_0227d820);
    for (i = 0; i < 8; i++) {
        addRectButton(data_ov006_0229f050[i * 4], data_ov006_0229f050[i * 4 + 1], data_ov006_0229f050[i * 4 + 2],
                      data_ov006_0229f050[i * 4 + 3], 0, menu->unk50);
    }
    group       = findTask(menu->unk50);
    work        = (struct ItemPopupWork *) group->work;
    work->step  = 0;
    work->unkA  = 0;
    work->item  = func_020a1410((u16) menu->itemId);
    work->slot  = getItemSlot(menu->itemId);
    work->flags = (((struct ItemRecord *) work->item)->flag4 << 4) | (((struct ItemRecord *) work->item)->flag3 << 3) |
                  (((struct ItemRecord *) work->item)->flag2 << 2) | (((struct ItemRecord *) work->item)->flag1 << 1) |
                  ((struct ItemRecord *) work->item)->flag0;
    G2_SetBlendAlpha(1, 0x1E, 0xA, 0xC);
    func_ov006_0227d600(work->flags & 0x10, work->flags & 0x8, work->flags & 0x4, work->flags & 0x2, work->flags & 0x1, 0);
    params.window      = menu->windows[3];
    params.y           = 1;
    params.unkC        = 1;
    params.screenFlags = 1;
    params.unk12       = 2;
    params.unkE        = 2;
    params.unk10       = 7;
    func_0204c818(panels, work->flags, 0);
    params.digimon = getDigimon(panels[0]);
    params.x       = 1;
    params.unk14   = 0x50;
    func_0204e910(0, &params);
    params.digimon = getDigimon(panels[1]);
    params.x       = 0xB;
    params.unk14   = 0x7C;
    func_0204e910(1, &params);
    params.digimon = getDigimon(panels[2]);
    params.x       = 0x15;
    params.unk14   = 0xA8;
    func_0204e910(2, &params);
}

/* Clears the icons of both sets, closes the three displays of ITEM_MENU_PANELS
 * and the one of ICON_DISPLAY (closeIconDisplay), and removes the unk50
 * buttons. */
void func_ov006_0227e520(struct ItemMenu *menu) {
    func_ov006_0227d600(0, 0, 0, 0, 0, 0);
    func_ov006_0227d600(0, 0, 0, 0, 0, 1);
    freeItemMenuPanelSprites(0);
    freeItemMenuPanelSprites(1);
    freeItemMenuPanelSprites(2);
    closeItemMenuPanel(0);
    closeItemMenuPanel(1);
    closeItemMenuPanel(2);
    closeIconDisplay();
    if (menu->unk50 != -1) {
        closeButtonGroup(menu->unk50);
        menu->unk50 = -1;
    }
}
