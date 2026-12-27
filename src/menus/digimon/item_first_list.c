#include "menus/digimon/item_first_list.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/inventory_queries.h"
#include "menus/digimon/data.h"
#include "menus/digimon/item_menu_open.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/item_displays.h"
#include "menus/widgets/scroll_bar.h"

/* Fills list0 with the items (countItems), makes its scroll bar and its swipe
 * arrows when there are more than 6, and gives it a button for each row. */
void func_ov006_0227f604(struct ItemMenu *menu) {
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
    } params;
    s32 i;

    menu->list0->count     = countItems();
    menu->list0->rows      = menu->list0->count;
    menu->list0->maxScroll = 0;
    if (menu->list0->count > 6) {
        menu->list0->rows      = 6;
        menu->list0->maxScroll = menu->list0->count - 6;
        menu->scrollBarSprite  = createMainSprite(0x3A1, 0, 0, 0xC, 0);
        func_ov006_0227ef78(menu);
        params.value    = menu->list0->scroll;
        params.rows     = 6;
        params.count    = menu->list0->count;
        params.x        = 0xE8;
        params.y        = 0x28;
        params.width    = 0x10;
        params.height   = 0x60;
        params.sprite   = menu->scrollBarSprite;
        params.spriteX  = 0;
        params.spriteY  = -8;
        menu->scrollBar = createScrollBar(0, &params);
    }
    if (menu->list0->cursor >= menu->list0->count) {
        menu->list0->cursor = menu->list0->count - 1;
    }
    if (menu->list0->scroll > menu->list0->maxScroll) {
        menu->list0->scroll = menu->list0->maxScroll;
    }
    menu->list0Buttons = createButtonGroup(0x30, menu->list0->cursor, func_ov006_0227f098);
    for (i = 0; i < menu->list0->rows; i++) {
        addRectButton(data_ov006_0229f020[i * 4], data_ov006_0229f020[i * 4 + 1], data_ov006_0229f020[i * 4 + 2],
                      data_ov006_0229f020[i * 4 + 3], 0, menu->list0Buttons);
    }
    if (menu->list0->count <= 0) {
        return;
    }
    func_020846bc((s16) (menu->list0->cursor + 0x31), 1, 8);
}

/* Closes list0: its scroll bar and arrows, the light of its rows (colors 0x31
 * to 0x36), the text of window 2 and two parts of window 1, and its buttons. */
void func_ov006_0227f508(struct ItemMenu *menu) {
    struct Window *window;

    if (menu->scrollBar != -1) {
        closeScrollBar(menu->scrollBar);
        menu->scrollBar = -1;
        freeMainSprite(menu->scrollBarSprite);
        menu->scrollBarSprite = -1;
        func_ov006_0227ef34(menu);
    }
    func_020846bc(0x31, 6, 0);
    window = getWindow(menu->windows[2]);
    func_020a8a98(menu->windows[2], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[2]);
    func_020a8a98(menu->windows[1], 3, 1, 9, 2, 0);
    func_020a8a98(menu->windows[1], 1, 7, 13, 8, 0);
    redrawWindow(menu->windows[1]);
    if (menu->list0Buttons != -1) {
        closeButtonGroup(menu->list0Buttons);
        menu->list0Buttons = -1;
    }
}

/* Pauses list0's buttons, its scroll bar and its arrows. */
void func_ov006_0227f4d8(struct ItemMenu *menu) {
    pauseButtonGroup(menu->list0Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    pauseScrollBar(menu->scrollBar);
    pauseButtonGroup(menu->arrowButtons);
}

/* Resumes list0's buttons, its scroll bar and its arrows. */
void func_ov006_0227f4a8(struct ItemMenu *menu) {
    resumeButtonGroup(menu->list0Buttons);
    if (menu->scrollBar == -1) {
        return;
    }
    resumeScrollBar(menu->scrollBar);
    resumeButtonGroup(menu->arrowButtons);
}

/* The arrows' callback: scrolls list0 by the d-pad and the scroll bar, follows
 * its cursor and starts the item's use on a tap. */
void func_ov006_0227f098(s16 button, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    s32 changed;
    struct ItemMenu *menu = ITEM_MENU;

    id      = getTaskId(group);
    changed = 0;
    getTouchX();
    getTouchY();
    if (menu->scrollBar != -1) {
        menu->list0->scroll = getScrollBarPos(menu->scrollBar);
        switch (menu->list0->cursor) {
            case 0:
                if (menu->list0->scroll > 0 && (getPadRepeat() & 0x40) != 0 &&
                    func_0204d8fc(data_ov006_0229f020, menu->list0->rows) != 1) {
                    menu->list0->scroll--;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = 1;
                }
                break;
            case 5:
                if (menu->list0->scroll < menu->list0->maxScroll && (getPadRepeat() & 0x80) != 0 &&
                    func_0204d8fc(data_ov006_0229f020, menu->list0->rows) != 1) {
                    menu->list0->scroll++;
                    playSound(changed);
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    changed = 1;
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
                changed = 1;
            }
        } else if (getPadRepeat() & 0x10) {
            if (menu->list0->scroll < menu->list0->maxScroll) {
                menu->list0->scroll += 5;
                if (menu->list0->scroll >= menu->list0->maxScroll) {
                    menu->list0->scroll = menu->list0->maxScroll;
                }
                playSound(0);
                setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                changed = 1;
            }
        }
        if (menu->list0->scroll <= 0) {
            addMainSpriteFlags(menu->upArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->upArrow, 0x10);
        }
        if (menu->list0->scroll >= menu->list0->maxScroll) {
            addMainSpriteFlags(menu->downArrow, 0x10);
        } else {
            clearMainSpriteFlags(menu->downArrow, 0x10);
        }
    }
    switch (button) {
        case 0:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 1:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 2:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 3:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 4:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
        case 5:
            if (menu->list0->cursor != button) {
                menu->list0->prevCursor = menu->list0->cursor;
                changed                 = 1;
                menu->list0->cursor     = button;
            }
            break;
    }
    if (menu->list0->prevScroll != menu->list0->scroll) {
        func_02050218(0, 0, menu->list0->scroll);
        changed                 = 1;
        menu->list0->prevScroll = menu->list0->scroll;
    }
    if (changed == 1) {
        func_02050edc(0, menu->list0Items[menu->list0->scroll + menu->list0->cursor]);
        menu->itemId = menu->list0Items[menu->list0->scroll + menu->list0->cursor];
        func_020846bc(0x31, 6, 0);
        func_020846bc((s16) (menu->list0->cursor + 0x31), 1, 8);
    }
    if (!(getPadPressed() & 1) && takeButtonGroupTap(id) == 0) {
        return;
    }
    if (menu->list0->count <= 0) {
        return;
    }
    playSound(1);
    menu->state = 0x3FC;
}

/* Makes the arrows that scroll list0, and their touch buttons: hidden until
 * their callback shows them. */
void func_ov006_0227ef78(struct ItemMenu *menu) {
    s32 i;
    struct ButtonGroup *group;

    menu->upArrow = createMainSprite(0x3A7, 0x78, 0x20, 0xD, 0);
    addMainSpriteFlags(menu->upArrow, 0x10);
    func_0203e878(menu->upArrow, 0x3F);
    menu->downArrow = createMainSprite(0x3A8, 0x78, 0x88, 0xD, 0);
    addMainSpriteFlags(menu->downArrow, 0x10);
    func_0203e878(menu->downArrow, 0x3F);
    menu->arrowButtons = createButtonGroup(0x30, 0, func_ov006_0227ed84);
    for (i = 0; i < 2; i++) {
        addRectButton(data_ov006_0229efa8[i * 4], data_ov006_0229efa8[i * 4 + 1], data_ov006_0229efa8[i * 4 + 2],
                      data_ov006_0229efa8[i * 4 + 3], 0, menu->arrowButtons);
    }
    group          = findTask(menu->arrowButtons);
    group->work[0] = 32;
    group->work[1] = 32;
}

/* Removes list0's arrows and their buttons. */
void func_ov006_0227ef34(struct ItemMenu *menu) {
    freeMainSprite(menu->upArrow);
    menu->upArrow = -1;
    freeMainSprite(menu->downArrow);
    menu->downArrow = -1;
    if (menu->arrowButtons != -1) {
        closeButtonGroup(menu->arrowButtons);
        menu->arrowButtons = -1;
    }
}

/* The arrows' callback: while one is held, scrolls list0 by an entry after 32
 * frames, then 8 frames sooner each time, down to every 4 frames (the group's
 * work[0] counts the frames, work[1] is the wait). An arrow is hidden while the
 * list can't scroll its way. */
void func_ov006_0227ed84(s16 button, s16 cursor, struct ButtonGroup *group) {
    struct ItemMenu *menu = ITEM_MENU;

    if (func_0204d8fc(data_ov006_0229efa8, 2) == 0) {
        return;
    }
    getTaskId(group);
    getTouchX();
    getTouchY();
    if (button == -1) {
        group->work[0] = 32;
        group->work[1] = 32;
    }
    switch (button) {
        case 0:
            if (menu->list0->scroll > 0) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list0->scroll--;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
        case 1:
            if (menu->list0->scroll < menu->list0->maxScroll) {
                group->work[0]++;
                if (group->work[0] >= group->work[1]) {
                    menu->list0->scroll++;
                    setScrollBarPos(menu->scrollBar, menu->list0->scroll);
                    group->work[0] = 0;
                    group->work[1] -= 8;
                    if (group->work[1] < 4) {
                        group->work[1] = 4;
                    }
                }
            }
            break;
    }
    if (menu->list0->scroll <= 0) {
        addMainSpriteFlags(menu->upArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->upArrow, 0x10);
    }
    if (menu->list0->scroll >= menu->list0->maxScroll) {
        addMainSpriteFlags(menu->downArrow, 0x10);
    } else {
        clearMainSpriteFlags(menu->downArrow, 0x10);
    }
}
