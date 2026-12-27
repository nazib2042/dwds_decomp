#define GOODS_PANEL_SOURCE
#include "farm/goods_panel.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
/* createLoopingMainSprite's fourth argument is also a 16-bit value in the
 * original source; the shared header declares it as s32. */
#define createLoopingMainSprite createLoopingMainSprite_s32_unk3
#include "engine/ui/digimon_list.h"
#undef createLoopingMainSprite
s32 createLoopingMainSprite(s32 kind, s32 x, s32 y, u16 unk3, u16 unk4, s16 unk1D, u16 unk1C, s16 anim);
#include "engine/ui/gauge.h"
/* func_020a91c4's return type is an int in the callers' original source; the
 * shared header declares it as u8. */
#define func_020a91c4 func_020a91c4_u8_proto
#include "engine/window/window.h"
#undef func_020a91c4
s32 func_020a91c4(struct WindowParams *params);
/* These two window sprite helpers take a signed byte slot. The shared
 * header currently declares the slot as s32; spell the byte prototypes here
 * so the slot argument is narrowed at each call, as in the original. */
#define func_020a8638 func_020a8638_s32_slot
#define func_020a869c func_020a869c_s32_slot
#include "engine/window/window_draw.h"
#undef func_020a8638
#undef func_020a869c
void func_020a8638(u32 index, s8 slot, s16 anim);
void func_020a869c(u32 index, s8 slot, s32 x, s32 y);
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_placing.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_update.h"
#include "field/actors/actor_walk.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The shared farm header does not declare these yet. */
extern struct Rect data_ov005_022a1bb4;
extern s16 data_ov005_022a1bdc[][3];
extern u16 data_ov005_022a1bf4[];
extern s8 data_ov005_022a1d34[8];
extern s32 data_ov005_022a1d7c[8];
extern u16 data_ov005_022a1dbc[][2];
extern u16 data_ov005_022951bc[];

/* An entry of the goods list's sort buffers: the goods index and either its
 * numeric key or the text its key is compared by. */
struct GoodsSortEntry {
    /* 0x00 */ u16 id;
    /* 0x04 */ union {
        s32 key;
        u16 *text;
    } value;
};

/* The task of func_ov005_0228b19c: the goods a farm can place, its buttons,
 * and the goods panel it drives. Its first fields match struct FarmTask's. */
struct Task0228b19c {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u16 slot;
    /* 0x22 */ u8 unk22[0x16];
    /* 0x38 */ u16 sprite;
    /* 0x3A */ u8 unk3A[0x16];
    /* 0x50 */ u8 window;
    /* 0x51 */ u8 buttons[0x20];
    /* 0x72 */ s16 result;
    /* 0x74 */ s8 gfxSlot;
    /* 0x75 */ u8 unk75[3];
    /* 0x78 */ s32 shownGoods;
    /* 0x7C */ u16 marker;
};

/* The goods panel's task: opens its three windows and actors, then follows
 * the goods list's result, showing the goods or refreshing its texts. */
void func_ov005_0228d164(void) {
    struct GoodsPanel *panel;
    struct Task0228e23c *list;

    panel = (struct GoodsPanel *) getCurrentTask();
    if (panel->wait > 0) {
        panel->wait--;
        return;
    }
    switch (panel->state) {
        case 0: {
            struct WindowParams params;

            panel->gfxSlot     = func_020aa220(0x3A, -1, panel->palette);
            params.flags       = 0;
            params.x           = 0;
            params.y           = -0x18;
            params.gfxSlot     = panel->gfxSlot;
            params.unk8        = 0x20;
            params.unkA        = 0;
            params.width       = 0xD;
            params.height      = 0x18;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x14;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = func_ov005_0228c994;
            panel->actorWindow = func_020a91c4(&params);
            func_020a8b6c(panel->actorWindow, 0xB, 0, 2, 0x11, 0);
            params.flags      = 0;
            params.x          = 0x20;
            params.y          = 1;
            params.gfxSlot    = panel->gfxSlot;
            params.unk8       = 0x2B;
            params.unkA       = 1;
            params.width      = 0x15;
            params.height     = 0x10;
            params.unk10      = 0;
            params.unk12      = 0;
            params.unk14      = 0xAC;
            params.unk16      = 0xFFFF;
            params.unk18      = 0xFFFF;
            params.callback   = NULL;
            panel->infoWindow = func_020a91c4(&params);
            params.flags      = 0;
            params.x          = 0xD;
            params.y          = 0x18;
            params.gfxSlot    = panel->gfxSlot;
            params.unk8       = 0x2D;
            params.unkA       = 0x11;
            params.width      = 0x13;
            params.height     = 6;
            params.unk10      = 0;
            params.unk12      = 0;
            params.unk14      = 0x28;
            params.unk16      = 0xFFFF;
            params.unk18      = 0xFFFF;
            params.callback   = func_ov005_0228c950;
            panel->nameWindow = func_020a91c4(&params);
            func_ov005_0228cedc(panel, panel->goodsId, panel->actorWindow);
            if (panel->view == 0) {
                func_ov005_0228cd0c(panel->goodsId, panel->infoWindow);
            } else {
                func_ov005_0228cb98(panel->goodsId, panel->infoWindow);
            }
            func_ov005_0228ca20(panel->goodsId, panel->nameWindow);
            panel->state = 0x1F4;
            break;
        }
        case 0xC8:
            if (getPadHeld() != 0) {
                break;
            }
            if (getTouchHeld() != 0) {
                break;
            }
            panel->wait = 1;
            panel->state++;
            break;
        case 0xC9:
            panel->goodsId = panel->next;
            panel->next    = -1;
            func_ov005_0228cedc(panel, panel->goodsId, panel->actorWindow);
            if (panel->view == 0) {
                func_ov005_0228cd0c(panel->goodsId, panel->infoWindow);
            } else {
                func_ov005_0228cb98(panel->goodsId, panel->infoWindow);
            }
            func_ov005_0228ca20(panel->goodsId, panel->nameWindow);
            panel->state = 0x12C;
            break;
        case 0x12C:
            if (panel->next != -1) {
                panel->state = 0xC8;
            }
            break;
        case 0x1F4:
            func_020a8e04(panel->actorWindow, 0, 0, 4, 4);
            func_020a8e04(panel->nameWindow, 0xD, 0x11, 1, 1);
            panel->wait = 7;
            panel->state++;
            break;
        case 0x1F5:
            func_020a8e04(panel->infoWindow, 0xB, 1, 4, 4);
            panel->wait  = 6;
            panel->state = 0x12C;
            break;
        case 0x2BC:
            func_020a8e04(panel->infoWindow, 0x20, 1, 4, 4);
            panel->wait = 9;
            panel->state++;
            break;
        case 0x2BD:
            if (panel->view == 0) {
                func_ov005_0228cd0c(panel->goodsId, panel->infoWindow);
            } else {
                func_ov005_0228cb98(panel->goodsId, panel->infoWindow);
            }
            func_020a8e04(panel->infoWindow, 0xB, 1, 4, 4);
            panel->wait  = 6;
            panel->state = 0x12C;
            break;
        case 0x320:
            list = (struct Task0228e23c *) findTask(data_021e5cb4);
            func_ov005_0228bb40((u8) list->sort, list->count, list->order);
            func_ov005_0228b650(data_021e5c94, list->sort, list->scroll, list->count, list->order, list->sprites, 0, 0xC, 2);
            panel->state++;
            break;
        case 0x321:
            list = (struct Task0228e23c *) findTask(data_021e5cb4);
            setGoodsPanelGoods(getFarmGoodsIdAt(list->order[list->scroll + list->cursor]));
            panel->state = 0x12C;
            break;
    }
}

/* Fills the goods panel's actor window: frees its actors, makes the goods'
 * actors or clears its map, and sets the three rows' values. */
void func_ov005_0228cedc(struct GoodsPanel *panel, s32 goodsId, u8 windowIndex) {
    struct Window *window;
    struct FarmGoods *goods;
    struct FarmGoodsData *data;
    s32 i;

    window = getWindow(windowIndex);
    if (goodsId == 0) {
        goods = NULL;
        data  = NULL;
    } else {
        goods = findFarmGoods(goodsId);
        data  = getFarmGoodsData(goods->dataIndex);
    }
    func_020a8a98(windowIndex, -1, -1, -1, -1, 0xFFFF);
    i = 0;
    while (i < 2 && panel->actors[i] != 0xFFFF) {
        func_020c7060(panel->actors[i]);
        panel->actors[i] = 0xFFFF;
        i++;
    }
    for (i = 0; goodsId != 0 && i < 2 && data->actors[i] != 0xFFFF; i++) {
        panel->actors[i] = func_020c8410(data->actors[i], (s16) ((window->x + 6) * 8), (s16) ((window->y + 0xF) * 8), 0x18);
        func_020c2158(panel->actors[i], 1);
        setActorAnimation(getMainActor(panel->actors[i]), 0);
    }
    if (goodsId == 0) {
        setTextArg(0, getFarmText(0x20));
    } else {
        func_0209cfc4(0, goods->stage, 1);
    }
    func_020a6990(windowIndex, 9, 0x11, 3, 2, getFarmText(0x1C), 0, 2, 8);
    if (goodsId == 0) {
        setTextArg(0, getFarmText(0x22));
    } else {
        func_0209cfc4(0, goods->unkE, 3);
    }
    func_020a6990(windowIndex, 8, 0x13, 4, 2, getFarmText(0x1D), 6, 2, 2);
    if (goodsId == 0 || goods->stage == 3) {
        setTextArg(0, getFarmText(0x21));
    } else {
        func_0209cfc4(0, goods->countdown, 2);
    }
    func_020a6990(windowIndex, 9, 0x15, 3, 2, getFarmText(0x1D), 0xE, 2, 2);
}

/* Draws the goods panel's info window, view 0: the goods' name, chance and
 * stage and countdown. */
void func_ov005_0228cd0c(s32 goodsId, u8 windowIndex) {
    struct Window *window;
    struct FarmGoods *goods;
    struct FarmGoodsData *data;
    struct Rect rect;
    u16 text[0x10];
    void *name;
    void *desc;

    window = getWindow(windowIndex);
    getWindow(data_021e5c94);
    window->unk2A = 0x2B;
    window->unk2C = 1;
    rect.x        = window->unk2A;
    rect.y        = window->unk2C;
    rect.width    = window->width;
    rect.height   = window->height;
    func_020a89f4(windowIndex, window->gfxSlot, rect, 0, 0);
    func_020a8a98(windowIndex, 0, 0, window->width, window->height, window->unk4);
    if (goodsId == 0) {
        name = getFarmText(0x28);
        desc = getFarmText(0x24);
    } else {
        goods = findFarmGoods(goodsId);
        data  = getFarmGoodsData(goods->dataIndex);
        name  = func_0209d378((s16) goods->dataIndex);
        desc  = text;
        func_020a6990(windowIndex, 2, 5, 0x12, 8, func_0209d334((s16) goods->dataIndex), 0x10, 2, 0);
        formatNumber(data->effects[0].chance, 3, text, 2);
    }
    func_020a6990(windowIndex, 6, 1, 8, 2, name, 0, 2, 0);
    func_020a6990(windowIndex, 0xF, 0xD, 4, 2, desc, 0xA0, 2, 2);
}

/* Draws the goods panel's info window, view 1. */
void func_ov005_0228cb98(s32 goodsId, u8 windowIndex) {
    struct Window *window;
    struct FarmGoods *goods;
    struct Rect rect;
    void *text;

    window = getWindow(windowIndex);
    getWindow(data_021e5c94);
    window->unk2A = 0x2B;
    window->unk2C = 0x19;
    rect.x        = window->unk2A;
    rect.y        = window->unk2C;
    rect.width    = window->width;
    rect.height   = window->height;
    func_020a89f4(windowIndex, window->gfxSlot, rect, 0, 0);
    func_020a8a98(windowIndex, 0, 0, window->width, window->height, 0);
    if (goodsId == 0) {
        text = getFarmText(0x28);
    } else {
        goods = findFarmGoods(goodsId);
        getFarmGoodsData(goods->dataIndex);
        text = func_0209d378((s16) goods->dataIndex);
        func_020a6990(windowIndex, 2, 5, 0x12, 8, func_0209d350((s16) goods->dataIndex), 0, 2, 0);
    }
    func_020a6990(windowIndex, 6, 1, 8, 2, text, 0x90, 2, 0);
}

/* Shows the goods' icon and two texts in the goods panel's name window. */
void func_ov005_0228ca20(s32 goodsId, u8 windowIndex) {
    struct Window *window;
    struct FarmGoods *goods;
    struct FarmGoodsData *data;
    void *name;
    void *farmName;

    window = getWindow(windowIndex);
    func_020a8a98(windowIndex, -1, -1, -1, -1, 0xFFFF);
    if (window->sprites[0] != 0xFF) {
        freeMainSprite(window->sprites[0]);
    }
    if (goodsId == 0) {
        name     = getFarmText(0x28);
        farmName = getFarmText(0x28);
    } else {
        goods              = findFarmGoods(goodsId);
        data               = getFarmGoodsData(goods->dataIndex);
        name               = func_0209d320((s16) (data->icon - 0x18F));
        window->sprites[0] = (u8) createLoopingSubSprite(data->icon, (s16) ((window->x + 0x11) * 8),
                                                         (s16) ((window->y + 2) * 8), 0, 0, 0, 0, 0);
        if (goods->unk8 == 0) {
            farmName = getFarmText(0x28);
        } else {
            farmName = (u8 *) getGroupById(goods->unk8) + 8;
        }
    }
    func_020a6990(windowIndex, 7, 2, 8, 2, name, 0, 2, 0);
    func_020a6990(windowIndex, 9, 4, 9, 2, farmName, 0x10, 2, 8);
}

/* Moves the goods panel's actors into its actor window. */
void func_ov005_0228c994(u16 flags, struct Window *window) {
    struct GoodsPanel *panel;
    struct Actor *actor;
    s32 i;

    (void) flags;
    panel = (struct GoodsPanel *) findTask(data_021e5cb8);
    if (panel == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (panel->actors[i] == 0xFFFF) {
            return;
        }
        actor = (struct Actor *) getMainActor(panel->actors[i]);
        if (actor == NULL) {
            return;
        }
        actor->x = (s16) ((window->x + 6) * 8);
        actor->y = (s16) ((window->y + 0xF) * 8);
    }
}

/* Keeps the window's first sprite by its right side. */
void func_ov005_0228c950(u16 flags, struct Window *window) {
    if (window->sprites[0] == 0xFF) {
        return;
    }
    setMainSpritePos(window->sprites[0], (window->x + 17) * 8, (window->y + 2) * 8);
}

/* Turns the goods panel to other goods, once its task gets to them. */
void setGoodsPanelGoods(s32 goodsId) {
    struct GoodsPanel *panel = findTask(data_021e5cb8);

    if (panel != NULL) {
        panel->next = goodsId;
    }
}

/* Switches the goods panel to its other text. */
void toggleGoodsPanelText(void) {
    struct GoodsPanel *panel = findTask(data_021e5cb8);

    if (panel == NULL) {
        return;
    }
    if (panel->state != 300) {
        return;
    }
    if (panel->view) {
        panel->view = 0;
    } else {
        panel->view = 1;
    }
    panel->state = 700;
}

/* Sorts the goods list the next of its three ways. */
void sortGoodsList(void) {
    struct Task0228e23c *list = findTask(data_021e5cb4);
    struct GoodsPanel *panel  = findTask(data_021e5cb8);

    if (list == NULL) {
        return;
    }
    list->sort++;
    if (list->sort > 2) {
        list->sort = 0;
    }
    panel->state = 800;
}

/* Frees the goods panel's actors, windows, graphics slot and task. */
void func_ov005_0228c7f0(void) {
    struct GoodsPanel *panel;
    s32 i;

    panel = (struct GoodsPanel *) findTask(data_021e5cb8);
    if (panel == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        if (panel->actors[i] != 0xFFFF) {
            func_020c7060(panel->actors[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        closeWindowAndClear((u8 *) &panel->actorWindow + i);
    }
    releaseGfxSlot(panel->gfxSlot);
    endTask(panel);
    data_021e5cb8 = 0;
    freeTextBank();
}

/* Frees a main screen sprite, if there is one, and marks it none. */
void func_ov005_0228c7c4(u16 *sprite) {
    if (*sprite != 0xFFFF) {
        freeMainSprite(*sprite);
    }
    *sprite = 0xFFFF;
}

/* Frees a sub screen sprite, if there is one, and marks it none. */
void func_ov005_0228c798(u16 *sprite) {
    if (*sprite != 0xFFFF) {
        freeSubSprite(*sprite);
    }
    *sprite = 0xFFFF;
}

/* Runs the goods list's buttons and scroll bar. */
void func_ov005_0228c1c0(s16 touched, s16 selected, struct ButtonGroup *group) {
    struct Task0228e23c *task;
    struct Window *window;
    u16 pressed;
    u16 repeat;
    s16 oldScroll;
    s16 oldCursor;
    s32 x;
    s32 y;
    s32 action;

    (void) group;
    task      = (struct Task0228e23c *) findTask(data_021e5cb4);
    window    = getWindow(data_021e5c94);
    pressed   = getPadPressed();
    repeat    = getPadRepeat();
    oldScroll = task->scroll;
    oldCursor = task->cursor;
    if (pressed & PAD_BUTTON_B) {
        playSound(3);
        data_021e5ca8 = 9999;
    } else if ((pressed & PAD_BUTTON_A) || takeButtonGroupTap(data_021e5cac) == 1) {
        playSound(1);
        if ((pressed & PAD_BUTTON_A) == 0) {
            selected = touched;
        }
        action = task->buttonActions[selected];
        switch (action) {
            case 0:
                data_021e5ca8 = 9999;
                break;
            case 1:
                if (task->scroll > 0) {
                    task->scroll--;
                }
                break;
            case 2:
                if (task->scroll + 6 < task->count) {
                    task->scroll++;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                data_021e5ca8 = task->order[task->scroll + task->cursor];
                break;
            case 9:
                sortGoodsList();
                playSound(0);
                break;
            case 10:
                toggleGoodsPanelText();
                break;
        }
    } else if (getTouchHeld() != 0) {
        x = getTouchX();
        y = getTouchY() - 8;
        if (x > 0xE7 && x < 0xF7 && y > window->y * 8 && y < window->y * 8 + 0x60) {
            if (task->count > 6) {
                setSubSpritePos(window->sprites[3], 0xE7, (u16) y);
                task->scroll = (s16) ((task->count - 6) * ((y - window->y * 8 + 1) * 100 / 96) / 100);
            } else {
                setSubSpritePos(window->sprites[3], 0x3E7, 0x3E7);
            }
        } else {
            task->cursor = selected - 3;
        }
    } else {
        if (repeat & PAD_KEY_UP) {
            if (task->cursor == 0 && task->scroll > 0) {
                task->scroll--;
            } else if (task->cursor > 0) {
                task->cursor--;
            }
        } else if (repeat & PAD_KEY_DOWN) {
            if (task->cursor == 5 && task->scroll < task->count - 6) {
                task->scroll++;
            } else if (task->cursor < 5 && task->cursor + task->scroll < task->count - 1) {
                task->cursor++;
            }
        } else if (repeat & PAD_KEY_LEFT) {
            task->scroll -= 5;
            if (task->scroll < 0) {
                task->cursor = 0;
                task->scroll = 0;
            }
        } else if (repeat & PAD_KEY_RIGHT) {
            task->scroll += 5;
            if (task->count <= 6) {
                task->cursor = task->count - 1;
                task->scroll = 0;
            } else if (task->scroll > task->count - 6) {
                task->cursor = 5;
                task->scroll = task->count - 6;
            }
        } else if (pressed & PAD_BUTTON_X) {
            sortGoodsList();
            playSound(0xE);
        } else if (pressed & 0x4) {
            toggleGoodsPanelText();
        }
        if (task->count > 6) {
            setSubSpritePos(window->sprites[3], 0xE7, (u16) (task->scroll * 0x60 / (task->count - 6) + window->y * 8));
        } else {
            setSubSpritePos(window->sprites[3], 0x3E7, 0x3E7);
        }
    }
    if (oldScroll != task->scroll || oldCursor != task->cursor) {
        playSound(0);
        if (oldCursor != task->cursor) {
            if (data_021e5c98 != -1) {
                restoreSubPalette(0xC0, 0x10);
                stopSubPaletteEffects(data_021e5c98);
            }
            data_021e5c98 = func_020839c8((s16) (task->cursor + 0xCA), 1, 0x7FFF, 0x50, 1, 2, 10000);
        }
        func_ov005_0228b650(data_021e5c94, task->sort, task->scroll, task->count, task->order, task->sprites, 0, 0xC, 2);
        setGoodsPanelGoods(getFarmGoodsIdAt(task->order[task->scroll + task->cursor]));
    }
    if (task->scroll > 0) {
        setSubSpritePos(window->sprites[4], (u16) ((window->x + 0xE) * 8), (u16) ((window->y - 1) * 8 + 4));
    } else {
        setSubSpritePos(window->sprites[4], (u16) ((window->x + 0xE) * 8 + 0x100), (u16) ((window->y - 1) * 8 + 4));
    }
    if (task->scroll < task->count - 6) {
        setSubSpritePos(window->sprites[5], (u16) ((window->x + 0xE) * 8), (u16) ((window->y + 0xD) * 8));
    } else {
        setSubSpritePos(window->sprites[5], (u16) ((window->x + 0xE) * 8 + 0x100), (u16) ((window->y + 0xD) * 8));
    }
    func_020a58c0(&data_ov005_022a1e00, 0xE0, 0x88);
}

/* Sorts the goods list into its three orders, with the temporary buffers of
 * names, keys and text pointers. */
void func_ov005_0228bb40(s32 mode, s32 count, s8 *order) {
    u16 *names;
    struct GoodsSortEntry *a;
    struct GoodsSortEntry *b;
    struct FarmGoods *goods;
    struct Farm *farm;
    u16 *text;
    s32 i;
    s32 j;

    names = (u16 *) allocVramTransferData(0x640);
    a     = (struct GoodsSortEntry *) allocVramTransferData(0x190);
    b     = (struct GoodsSortEntry *) allocVramTransferData(0x190);
    switch (mode) {
        case 0:
            for (i = 0; i < count; i++) {
                b[i].id        = order[i];
                b[i].value.key = getFarmGoodsAt((s8) b[i].id)->stage;
            }
            func_020b0b9c(b, count, 1);
            for (i = 0; i < count; i++) {
                a[i].id = b[i].id;
                goods   = getFarmGoodsAt((s8) a[i].id);
                if (goods->unk8 == 0) {
                    a[i].value.text = data_ov005_022a1bf4;
                } else {
                    farm            = (struct Farm *) getGroupById(goods->unk8);
                    a[i].value.text = &names[i * 16];
                    for (j = 0; farm->name[j] != 0xFFFF; j++) {
                        names[i * 16 + j] = data_ov005_022951bc[farm->name[j]];
                    }
                    names[i * 16 + j] = 0xFFFF;
                }
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                a[i].id         = b[i].id;
                a[i].value.text = &names[i * 16];
                goods           = getFarmGoodsAt((s8) a[i].id);
                text            = (u16 *) func_0209d378((s16) goods->dataIndex);
                for (j = 0; text[j] != 0xFFFF; j++) {
                    names[i * 16 + j] = data_ov005_022951bc[text[j]];
                }
                names[i * 16 + j] = 0xFFFF;
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                order[i] = a[i].id;
            }
            break;
        case 1:
            for (i = 0; i < count; i++) {
                a[i].id         = order[i];
                a[i].value.text = &names[i * 16];
                goods           = getFarmGoodsAt((s8) a[i].id);
                text            = (u16 *) func_0209d378((s16) goods->dataIndex);
                for (j = 0; text[j] != 0xFFFF; j++) {
                    names[i * 16 + j] = data_ov005_022951bc[text[j]];
                }
                names[i * 16 + j] = 0xFFFF;
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                b[i].id        = a[i].id;
                b[i].value.key = getFarmGoodsAt((s8) b[i].id)->stage;
            }
            func_020b0b9c(b, count, 1);
            for (i = 0; i < count; i++) {
                a[i].id = b[i].id;
                goods   = getFarmGoodsAt((s8) a[i].id);
                if (goods->unk8 == 0) {
                    a[i].value.text = data_ov005_022a1bf4;
                } else {
                    farm            = (struct Farm *) getGroupById(goods->unk8);
                    a[i].value.text = &names[i * 16];
                    for (j = 0; farm->name[j] != 0xFFFF; j++) {
                        names[i * 16 + j] = data_ov005_022951bc[farm->name[j]];
                    }
                    names[i * 16 + j] = 0xFFFF;
                }
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                order[i] = a[i].id;
            }
            break;
        case 2:
            for (i = 0; i < count; i++) {
                a[i].id         = order[i];
                a[i].value.text = &names[i * 16];
                goods           = getFarmGoodsAt((s8) a[i].id);
                text            = (u16 *) func_0209d378((s16) goods->dataIndex);
                for (j = 0; text[j] != 0xFFFF; j++) {
                    names[i * 16 + j] = data_ov005_022951bc[text[j]];
                }
                names[i * 16 + j] = 0xFFFF;
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                goods = getFarmGoodsAt((s8) a[i].id);
                if (goods->unk8 == 0) {
                    a[i].value.text = data_ov005_022a1bf4;
                } else {
                    farm            = (struct Farm *) getGroupById(goods->unk8);
                    a[i].value.text = &names[i * 16];
                    for (j = 0; farm->name[j] != 0xFFFF; j++) {
                        names[i * 16 + j] = data_ov005_022951bc[farm->name[j]];
                    }
                    names[i * 16 + j] = 0xFFFF;
                }
            }
            func_020b0d34(a, count, 0);
            for (i = 0; i < count; i++) {
                b[i].id        = a[i].id;
                b[i].value.key = getFarmGoodsAt((s8) b[i].id)->stage;
            }
            func_020b0b9c(b, count, 1);
            for (i = 0; i < count; i++) {
                order[i] = b[i].id;
            }
            break;
    }
}

/* Draws the six rows of the goods list's window from its entries, in the
 * window's palette, with the goods' names and their stage or farm. */
void func_ov005_0228b650(u8 windowIndex, s32 sort, s32 scroll, s32 count, s8 *order, u16 *sprites, u16 unk7, u16 unk8,
                         u16 unk9) {
    struct Window *window;
    struct FarmGoods *goods;
    struct Farm *farm;
    u16 text[0x40];
    s8 unk7C;
    s8 unk7D;
    s32 prios[4];
    s32 i;
    s32 j;
    s32 offset;
    s32 tiles1;
    s32 y;
    s32 tiles2;
    u16 mode;

    window = getWindow(windowIndex);
    func_020aa2e4(&unk7D, &unk7C);
    getSubBgPriorities(&prios[0], &prios[1], &prios[2], &prios[3]);
    i      = 0;
    y      = 1;
    tiles2 = 0x10;
    tiles1 = 0;
    offset = 0;
    mode   = unk7;
    for (; i < 6 && scroll < count; i++) {
        goods = getFarmGoodsAt(order[scroll]);
        for (j = 0; j < 0x1A; j++) {
            text[j] = 0;
        }
        text[j] = 0xFFFF;
        if (goods != NULL) {
            func_0209d2d0((u16 *) func_0209d378((s16) goods->dataIndex), text);
            func_020a6808(windowIndex, 5, (s16) y, 8, 2, text, (u16) tiles1, (u8) unk8, (u8) (i + 0xA), 2, 0);
            text[0] = 0xFFFF;
            switch (mode) {
                case 0:
                    if (goods->unk8 != 0) {
                        farm = (struct Farm *) getGroupById(goods->unk8);
                        func_0209d2d0(farm->name, text);
                    }
                    break;
                case 1:
                    if (sprites[i + 6] != 0xFFFF) {
                        freeSubSprite(sprites[i + 6]);
                        sprites[i + 6] = 0xFFFF;
                    }
                    if (goods->flags & 1) {
                        func_0209d2d0((u16 *) getFarmText(0x10), text);
                        sprites[i + 6] = (u16) createLoopingMainSprite(0x3D0, (s16) ((window->x + 0x10) * 8),
                                                                       (s16) ((window->y + offset + 1) * 8), (u16) (unk9 + 1),
                                                                       0, (s16) (unk7C << 6), (u16) unk7C, 0);
                    }
                    break;
            }
            if (sprites[i] != 0xFFFF) {
                freeSubSprite(sprites[i]);
                freeSubSprite(sprites[i + 0xC]);
            }
            sprites[i] =
                (u16) createLoopingMainSprite(0x1D5, (s16) ((window->x + 0xD) * 8), (s16) ((window->y + offset + 1) * 8), unk9,
                                              0, (s16) (prios[unk7C] << 6), (u16) prios[unk7C], (s16) (goods->stage - 1));
            sprites[i + 0xC] =
                (u16) createLoopingMainSprite(0x1D8, (s16) ((window->x + 3) * 8), (s16) ((window->y + offset + 1) * 8), unk9,
                                              0, (s16) (prios[unk7C] << 6), (u16) prios[unk7C], 0);
        } else {
            if (sprites[i + 6] != 0xFFFF) {
                freeSubSprite(sprites[i + 6]);
                sprites[i + 6] = 0xFFFF;
            }
            if (sprites[i] != 0xFFFF) {
                freeSubSprite(sprites[i]);
                sprites[i] = 0xFFFF;
                freeSubSprite(sprites[i + 0xC]);
                sprites[i + 0xC] = 0xFFFF;
            }
            func_0209d2d0((u16 *) getFarmText(0x28), text);
        }
        func_020a6808(windowIndex, 0x10, (s16) y, 0xA, 2, text, (u16) tiles2, (u8) unk8, (u8) (i + 0xA), 2, 8);
        offset += 2;
        scroll++;
        tiles1 += 0x34;
        y += 2;
        tiles2 += 0x34;
    }
    if (window->sprites[1] != 0xFF) {
        setSubSpriteAnim(window->sprites[1], data_ov005_022a1bac[sort], -1);
    }
}

/* The task that shows the goods a farm can place: makes the window and its
 * help buttons, previews the picked goods, and sets the goods panel to them. */
void func_ov005_0228b19c(void) {
    struct FarmTaskState *farm;
    struct Task0228b19c *task;
    struct WindowParams params;
    union Fixed16 viewX;
    union Fixed16 viewY;
    struct FarmLayout *layout;
    struct FarmGoods *goods;
    struct Window *window;
    s32 i;
    s32 j;

    farm = (struct FarmTaskState *) findTask(FARM_TASK_ID);
    task = (struct Task0228b19c *) getCurrentTask();
    getPadPressed();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            farm->unk4C = 0;
            farm->unk4E = 0;
            func_ov005_0228ac88();
            task->gfxSlot = func_020a9da0(0x3B, -1, 0xE);
            task->sprite  = (u16) createLoopingMainSprite(0x1D0, 0, 0xC0, 8, 0, 0x80, 2, 2);
            farm->iconX   = 0x80;
            farm->iconY   = 0x60;
            openGoodsPanel(0, 0, 0);
            task->state = 0xC8;
            break;
        case 0xC8:
            task->shownGoods = 0;
            for (i = 0; i < 0x20; i++) {
                task->buttons[i] = 0xFF;
            }
            farm->icon       = createSubSprite(0x1CF, farm->iconX, farm->iconY, 0, 0);
            data_021e5cac    = createButtonGroup(0, 0, func_ov005_0228b060);
            task->buttons[0] = (u8) func_020b139c(task->sprite, 0, data_021e5cac);
            for (i = 0; i < 8 && data_ov005_022a1d5c[i][0] != 0xFFFF; i++) {
                for (j = 0; j < 2 && data_ov005_022a1d5c[i][j] != 0xFFFF; j++) {
                    task->buttons[i + 1] = (u8) addObjectButton(data_ov005_022a1d5c[i][j], 8, data_021e5cac);
                }
            }
            params.flags    = 0xD;
            params.x        = 4;
            params.y        = 1;
            params.gfxSlot  = task->gfxSlot;
            params.unk8     = 0;
            params.unkA     = 0x12;
            params.width    = 0x18;
            params.height   = 2;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = func_ov005_0228afd8;
            task->window    = func_020a91c4(&params);
            task->result    = -1;
            data_021e5ca8   = -1;
            task->state     = 0x12C;
            break;
        case 0x12C:
            if (task->result == -1) {
                break;
            }
            closeButtonGroup(data_021e5cac);
            data_021e5cac = 0;
            closeWindowAndClear(&task->window);
            freeSubSprite(farm->icon);
            farm->icon = 0xFFFF;
            if (task->result == 9999) {
                task->state = 0x2710;
            } else {
                task->state++;
            }
            break;
        case 0x12D:
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            layout       = getFarmLayoutBySlot(task->slot);
            goods        = findFarmGoods(getFarmGoodsIdBySlot(task->slot, (s8) task->result));
            task->marker = createSubSprite(0x1C5, (s16) (layout->goodsPos[goods->unkC][0] - viewX.part.whole),
                                           (s16) (layout->goodsPos[goods->unkC][1] - viewY.part.whole + 8), 1, 0);
            playSound(0x8B);
            task->state++;
            task->wait = 0x5A;
            break;
        case 0x12E:
            freeSubSprite(task->marker);
            func_ov005_0228a8b8();
            func_ov005_02286010(getFarmGoodsIdBySlot(task->slot, (s8) task->result));
            task->state++;
            break;
        case 0x12F:
            func_ov005_0228a980((s8) farm->slot);
            task->state = 0xC8;
            break;
        case 0x2710:
            freeSubSprite(task->sprite);
            releaseGfxSlot(task->gfxSlot);
            task->state++;
            break;
        case 0x2711:
            func_ov005_0228c7f0();
            func_ov005_0228ad10((s8) farm->slot);
            endTask(task);
            data_021e5ca4 = 0;
            break;
    }
}

/* The handler of the goods placement's touch buttons: A picks the farm's
 * digimon slot's goods or B cancels. */
void func_ov005_0228b060(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct FarmTask *farm;
    struct Task0228b19c *task;
    u16 pressed;
    s32 goodsId;

    (void) cursor;
    (void) group;
    farm    = (struct FarmTask *) findTask(FARM_TASK_ID);
    task    = (struct Task0228b19c *) findTask(data_021e5cb4);
    pressed = getPadPressed();
    if (pressed & PAD_BUTTON_B) {
        playSound(3);
        task->result = 9999;
    } else if ((pressed & PAD_BUTTON_A) && farm->picked != -1) {
        playSound(1);
        task->result = farm->picked;
    } else if (takeButtonGroupTap(data_021e5cac) == 1) {
        if (touched == 0) {
            task->result = 9999;
        } else if (touched < 9) {
            task->result = touched - 1;
        }
    }
    func_ov005_0228586c(farm, 0x280);
    if (task->result != -1 && farm->picked != -1) {
        resumeSubActorWander(data_ov005_022a1d5c[farm->picked][0]);
        farm->picked = -1;
    }
    if (farm->picked == -1) {
        goodsId = 0;
    } else {
        goodsId = getFarmGoodsIdBySlot(task->slot, (s8) farm->picked);
    }
    if (goodsId == task->shownGoods) {
        return;
    }
    setGoodsPanelGoods(goodsId);
    task->shownGoods = goodsId;
}

/* Moves the window to the bottom of the screen when the goods' icon is at the
 * top, and to the top when the icon is at the bottom. */
void func_ov005_0228afd8(u16 flags, struct Window *window) {
    struct FarmTask *task = findTask(FARM_TASK_ID);
    struct Sprite *icon   = getSubSprite(task->icon);
    s16 y;

    if (task == NULL || icon == NULL) {
        return;
    }
    y = icon->y;
    if (y < 0x48) {
        func_020a8e3c(window->index, 4, 0x15);
    } else if (y > 0x78) {
        func_020a8e3c(window->index, 4, 1);
    }
}

/* Makes the digimon of a farm as main actors. */
void func_ov005_0228ae74(s8 slot) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmLayout *layout;
    struct Digimon *digimon;
    s32 count;
    s32 i;
    u16 kindId;

    farm   = getGroup(slot);
    kind   = getFarmKind(farm->kind);
    layout = getFarmLayout(kind->layouts[farm->layoutLevel - 1]);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        data_ov005_022a1d7c[i] = 0;
        data_ov005_022a1d4c[i] = 0xFFFF;
    }
    count = 0;
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (farm->digimon[i] != 0 && (func_020a2ca8(farm->digimon[i]) & 4) == 0) {
            data_ov005_022a1d7c[count++] = farm->digimon[i];
        }
    }
    for (i = 0; i < count; i++) {
        digimon = (struct Digimon *) getDigimon(data_ov005_022a1d7c[i]);
        data_ov005_022a1d4c[i] =
            (u16) func_020c8410((u16) func_020a3224(digimon->species), layout->digimonPos[data_ov005_022a1d34[i]][0],
                                layout->digimonPos[data_ov005_022a1d34[i]][1], (u16) (0x20 + i));
        setMainActorFlags(data_ov005_022a1d4c[i], 0x100);
        if ((digimon->unk108 & 0x10) == 0) {
            startMainActorWander(data_ov005_022a1d4c[i], 0x40, 0x30);
        }
    }
}

/* Makes the digimon of a farm as sub actors. */
void func_ov005_0228ad10(s8 slot) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmLayout *layout;
    struct Digimon *digimon;
    s32 count;
    s32 i;
    u16 kindId;

    farm   = getGroup(slot);
    kind   = getFarmKind(farm->kind);
    layout = getFarmLayout(kind->layouts[farm->layoutLevel - 1]);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        data_ov005_022a1d9c[i] = 0;
        FARM_DIGIMON_ACTORS[i] = 0xFFFF;
    }
    count = 0;
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (farm->digimon[i] != 0 && (func_020a2ca8(farm->digimon[i]) & 4) == 0) {
            data_ov005_022a1d9c[count++] = farm->digimon[i];
        }
    }
    for (i = 0; i < count; i++) {
        digimon = (struct Digimon *) getDigimon(data_ov005_022a1d9c[i]);
        FARM_DIGIMON_ACTORS[i] =
            (u16) func_020c7ed8((u16) func_020a3224(digimon->species), layout->digimonPos[data_021e5cd0[i]][0],
                                layout->digimonPos[data_021e5cd0[i]][1], (u16) (0x20 + i));
        setSubActorFlags(FARM_DIGIMON_ACTORS[i], 0x100);
        if ((digimon->unk108 & 0x10) == 0) {
            startSubActorWander(FARM_DIGIMON_ACTORS[i], 0x40, 0x30);
        }
    }
}

/* Frees the actors of data_ov005_022a1d4c. */
void func_ov005_0228accc(void) {
    s32 i;

    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (data_ov005_022a1d4c[i] != 0xFFFF) {
            func_020c7060(data_ov005_022a1d4c[i]);
            data_ov005_022a1d4c[i] = 0xFFFF;
        }
    }
}

/* Frees the actors of the farm's digimon. */
void func_ov005_0228ac88(void) {
    s32 i;

    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (FARM_DIGIMON_ACTORS[i] != 0xFFFF) {
            func_020c6fb8(FARM_DIGIMON_ACTORS[i]);
            FARM_DIGIMON_ACTORS[i] = 0xFFFF;
        }
    }
}

/* Makes the goods of a farm as main actors on the farm's screen. */
void func_ov005_0228ab04(s8 slot) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmGoodsData *data;
    struct FarmGoods *goods;
    struct FarmLayout *layout;
    struct Actor *actor;
    s32 i;
    s32 j;

    farm   = getGroup(slot);
    kind   = getFarmKind(farm->kind);
    layout = getFarmLayout(kind->layouts[farm->layoutLevel - 1]);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        for (j = 0; j < 2; j++) {
            data_ov005_022a1dbc[i][j] = 0xFFFF;
        }
        if (farm->goods[i] != 0) {
            goods = findFarmGoods(farm->goods[i]);
            data  = getFarmGoodsData(goods->dataIndex);
            for (j = 0; j < 2; j++) {
                if (data->actors[j] == 0xFFFF) {
                    break;
                }
                data_ov005_022a1dbc[i][j] = (u16) func_020c8410(data->actors[j], layout->goodsPos[goods->unkC][0],
                                                                layout->goodsPos[goods->unkC][1], (u16) (0x10 + i * 2 + j));
                setActorAnimation(getMainActor(data_ov005_022a1dbc[i][j]), 0);
            }
        }
    }
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (data_ov005_022a1dbc[i][0] != 0xFFFF) {
            func_020c4c70(data_ov005_022a1dbc[i][0]);
        }
        if (data_ov005_022a1dbc[i][1] != 0xFFFF) {
            actor = (struct Actor *) getMainActor(data_ov005_022a1dbc[i][0]);
            actor->flags |= 0x80000;
            actor = (struct Actor *) getMainActor(data_ov005_022a1dbc[i][1]);
            actor->flags |= 0x80000;
        }
    }
}

/* Makes the goods of a farm as sub actors on the farm's screen. */
void func_ov005_0228a980(s8 slot) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmGoodsData *data;
    struct FarmGoods *goods;
    struct FarmLayout *layout;
    struct Actor *actor;
    s32 i;
    s32 j;

    farm   = getGroup(slot);
    kind   = getFarmKind(farm->kind);
    layout = getFarmLayout(kind->layouts[farm->layoutLevel - 1]);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        for (j = 0; j < 2; j++) {
            data_ov005_022a1d5c[i][j] = 0xFFFF;
        }
        if (farm->goods[i] != 0) {
            goods = findFarmGoods(farm->goods[i]);
            data  = getFarmGoodsData(goods->dataIndex);
            for (j = 0; j < 2; j++) {
                if (data->actors[j] == 0xFFFF) {
                    break;
                }
                data_ov005_022a1d5c[i][j] = (u16) func_020c7ed8(data->actors[j], layout->goodsPos[goods->unkC][0],
                                                                layout->goodsPos[goods->unkC][1], (u16) (0x10 + i * 2 + j));
                setActorAnimation(getSubActor(data_ov005_022a1d5c[i][j]), 0);
            }
        }
    }
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (data_ov005_022a1d5c[i][0] != 0xFFFF) {
            func_020c4bd4(data_ov005_022a1d5c[i][0]);
        }
        if (data_ov005_022a1d5c[i][1] != 0xFFFF) {
            actor = (struct Actor *) getSubActor(data_ov005_022a1d5c[i][0]);
            actor->flags |= 0x80000;
            actor = (struct Actor *) getSubActor(data_ov005_022a1d5c[i][1]);
            actor->flags |= 0x80000;
        }
    }
}

/* Frees the main actors of data_ov005_022a1dbc. */
void func_ov005_0228a91c(void) {
    s32 i;
    s32 j;

    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        for (j = 0; j < 2; j++) {
            if (data_ov005_022a1dbc[i][j] == 0xFFFF) {
                break;
            }
            func_020c7060(data_ov005_022a1dbc[i][j]);
            data_ov005_022a1dbc[i][j] = 0xFFFF;
        }
    }
}

/* Frees the sub actors of data_ov005_022a1d5c. */
void func_ov005_0228a8b8(void) {
    s32 i;
    s32 j;

    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        for (j = 0; j < 2; j++) {
            if (data_ov005_022a1d5c[i][j] == 0xFFFF) {
                break;
            }
            func_020c6fb8(data_ov005_022a1d5c[i][j]);
            data_ov005_022a1d5c[i][j] = 0xFFFF;
        }
    }
}

/* Makes the goods list's window, its sprites and buttons, the first time and
 * after a change of the goods. */
void func_ov005_0228a54c(u16 cursor, u16 cursor2, s8 gfxSlot, s8 gfxSlot2) {
    struct WindowParams params;
    struct ButtonGroup *group;

    data_021e5ca0 = 0;
    data_021e5c80 = -1;
    data_021e5c98 = -1;
    closeWindowAndClear(&data_021e5c90);
    params.flags     = 0xD;
    params.x         = 5;
    params.y         = 1;
    params.gfxSlot   = gfxSlot;
    params.unk8      = 0;
    params.unkA      = 0;
    params.width     = 0x16;
    params.height    = 2;
    params.unk10     = 0;
    params.unk12     = 0;
    params.unk14     = 0xFFFF;
    params.unk16     = 0xFFFF;
    params.unk18     = 0xFFFF;
    params.callback  = NULL;
    data_021e5c90    = func_020a91c4(&params);
    params.flags     = 3;
    params.x         = 0;
    params.y         = 0x20;
    params.gfxSlot   = gfxSlot2;
    params.unk8      = 0;
    params.unkA      = 0;
    params.width     = 0xC;
    params.height    = 0xC;
    params.unk10     = 0;
    params.unk12     = 0;
    params.unk14     = 0xFFFF;
    params.unk16     = 0x50;
    params.unk18     = 0xFFFF;
    params.callback  = NULL;
    data_021e5c94    = func_020a91c4(&params);
    data_021e5cc8[0] = createSubSprite(0x1D0, 0x18, 0xA0, 8, 0);
    data_021e5cc8[1] = createSubSprite(0x1D1, 0x4C, 0x104, 9, 0);
    data_021e5cc8[2] = createSubSprite(0x1D2, 0x98, 0x104, 0xA, 0);
    data_021e5cc8[3] = createSubSprite(0x1D3, 0xE0, 0x104, 0xB, 0);
    data_021e5cac    = createButtonGroup(4, (s16) cursor, func_ov005_0228a288);
    group            = (struct ButtonGroup *) findTask(data_021e5cac);
    group->work[0]   = (s16) func_020b139c(data_021e5cc8[0], 0, data_021e5cac);
    group->work[1]   = (s16) addRectButton(0x29, 0x80, 0x5A, 0x40, 0, data_021e5cac);
    group->work[2]   = (s16) addRectButton(0x79, 0x81, 0x48, 0x3D, 0, data_021e5cac);
    group->work[3]   = (s16) addRectButton(0xC0, 0x6C, 0x40, 0x54, 0, data_021e5cac);
    data_021e5cc0    = createButtonGroup(2, (s16) cursor2, func_ov005_02289fd4);
    group            = (struct ButtonGroup *) findTask(data_021e5cc0);
    group->work[0]   = (s16) addRectButton(0, 0x48, 0x50, 0x10, 0, data_021e5cc0);
    group->work[1]   = (s16) addRectButton(0, 0x58, 0x50, 0x10, 0, data_021e5cc0);
    group->work[2]   = (s16) addRectButton(0, 0x68, 0x50, 0x10, 0, data_021e5cc0);
    group->work[3]   = (s16) addRectButton(0, 0x78, 0x50, 0x10, 0, data_021e5cc0);
    createTask(func_ov005_02289cd8, 0x10F);
}

/* The handler of the goods list's left button group: picks a goods or
 * switches between the two info texts. */
void func_ov005_0228a288(s16 touched, s16 cursor, struct ButtonGroup *group) {
    if (data_021e5ca4 != -1) {
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_B) || ((getPadPressed() & PAD_BUTTON_A) && cursor == 0) ||
        (takeButtonGroupTap(data_021e5cac) == 1 && cursor == 0)) {
        playSound(3);
        data_021e5ca4 = 0;
        return;
    }
    if (data_021e5c80 != -1) {
        if (touched == -1) {
            return;
        }
        if (touched != cursor) {
            return;
        }
    }
    if (data_021e5cc8[1] != 0xFFFF) {
        setSubSpritePos(data_021e5cc8[1], 0x4C, 0x104);
    }
    if (data_021e5cc8[2] != 0xFFFF) {
        setSubSpritePos(data_021e5cc8[2], 0x98, 0x104);
    }
    if (data_021e5cc8[3] != 0xFFFF) {
        setSubSpritePos(data_021e5cc8[3], 0xE0, 0x104);
    }
    if (data_021e5c80 != -1) {
        stopSubPaletteEffects(data_021e5c80);
        restoreSubPalette((s16) ((group->work[4] + 8) * 16 + 0x900), 0x10);
        data_021e5c80 = -1;
    }
    switch (cursor) {
        case 0:
            data_021e5c80 = func_020839c8(0x980, 0x10, 0x7FFF, 0x3C, 0, 1, 10000);
            break;
        case 1:
            setSubSpritePos(data_021e5cc8[1], 0x4C, 0xA0);
            data_021e5c80 = func_020839c8(0x990, 0x10, 0x7FFF, 0x3C, 0, 1, 10000);
            break;
        case 2:
            setSubSpritePos(data_021e5cc8[2], 0x98, 0xA0);
            data_021e5c80 = func_020839c8(0x9A0, 0x10, 0x7FFF, 0x3C, 0, 1, 10000);
            break;
        case 3:
            setSubSpritePos(data_021e5cc8[3], 0xE0, 0xA0);
            data_021e5c80 = func_020839c8(0x9B0, 0x10, 0x7FFF, 0x3C, 0, 1, 10000);
            break;
    }
    group->work[4] = cursor;
    data_021e5ca0 |= 1;
}

/* The handler of the goods list's right button group: picks the goods and
 * updates the cursor effect. */
void func_ov005_02289fd4(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 limit;
    u16 cursorIndex;
    s32 i;

    findTask(FARM_TASK_ID);
    if (data_021e5ca4 != -1) {
        return;
    }
    getWindow(data_021e5c94);
    cursorIndex = (u16) getButtonGroupCursor(data_021e5cac);
    if (cursorIndex != 0) {
        if ((getPadPressed() & PAD_BUTTON_A) || takeButtonGroupTap(data_021e5cc0) == 1) {
            switch (cursorIndex) {
                case 0:
                    playSound(3);
                    data_021e5ca4 = (s16) (cursorIndex * 10 + cursor);
                    return;
                case 1:
                case 2:
                case 3:
                    playSound(1);
                    data_021e5ca4 = (s16) (cursorIndex * 10 + cursor);
                    return;
            }
            return;
        }
    }
    if ((data_021e5ca0 & 1) == 0) {
        if (touched == -1) {
            return;
        }
        if (touched != cursor) {
            return;
        }
    }
    if (cursorIndex == 0) {
        limit = 0;
    } else if (cursorIndex == 1) {
        limit = 1;
    } else if (cursorIndex == 2) {
        limit = 2;
    } else if (cursorIndex == 3) {
        limit = 2;
    }
    if (data_021e5ca0 & 1) {
        setButtonGroupCursor(0, data_021e5cc0);
        cursor = 0;
        if (cursorIndex == 0) {
            data_021e5ca0 |= 0x10;
        } else {
            for (i = 0; i < limit + 1; i++) {
                enableButton((s16) i, data_021e5cc0);
            }
            for (; i < 4; i++) {
                disableButton((s16) i, data_021e5cc0);
            }
            data_021e5ca0 |= 8;
            func_ov005_02289df4(cursorIndex, data_021e5c94);
        }
        pauseButtonGroup(data_021e5cc0);
    }
    if (data_021e5c98 != -1 && cursor != group->work[4]) {
        stopSubPaletteEffects(data_021e5c98);
        data_021e5c98 = -1;
        restoreSubPalette(0xDC, 4);
    }
    if (cursor <= limit && data_021e5c98 == -1) {
        data_021e5c98 = func_020839c8((s16) (cursor + 0xDC), 1, 0x6BDF, 0x50, 1, 1, 10000);
    }
    group->work[4] = cursor;
    data_021e5ca0 &= ~1;
}

/* Frees the goods list's windows, sub screen sprites, palette effects and
 * background. */
void func_ov005_02289f1c(void) {
    s32 i;

    closeWindowAndClear(&data_021e5c90);
    closeWindowAndClear(&data_021e5c88);
    closeWindowAndClear(&data_021e5c94);
    for (i = 0; i < 4; i++) {
        if (data_021e5cc8[i] != 0xFFFF) {
            freeSubSprite(data_021e5cc8[i]);
        }
        data_021e5cc8[i] = 0xFFFF;
    }
    if (data_021e5c80 != -1) {
        stopSubPaletteEffects(data_021e5c80);
        data_021e5c80 = -1;
    }
    if (data_021e5c98 != -1) {
        stopSubPaletteEffects(data_021e5c98);
        data_021e5c98 = -1;
    }
}

/* Shows the goods type's rows of the goods panel: one row for each of the
 * type's texts at the window. */
void func_ov005_02289df4(s32 row, u8 windowIndex) {
    struct Window *window;
    struct Rect rect;
    s32 i;

    window = getWindow(windowIndex);
    rect   = data_ov005_022a1bb4;
    func_020a89f4(windowIndex, window->gfxSlot, rect, 0, 0);
    for (i = 0; i < 3 && data_ov005_022a1bdc[row][i] != -1; i++) {
        func_020a6808(windowIndex, 1, (s16) (1 + i * 2), 0xA, 2, getFarmText(data_ov005_022a1bdc[row][i]), (u16) (i * 0x14),
                      0xD, (u8) (i + 0xC), 2, 0);
    }
}

/* Closes the goods list's task once its window closes. */
void func_ov005_02289cd8(void) {
    struct Window *window;
    struct Task *task;

    if (data_021e5c94 == 0) {
        return;
    }
    window = getWindow(data_021e5c94);
    task   = getCurrentTask();
    if (data_021e5ca0 & 8) {
        pauseButtonGroup(data_021e5cc0);
        if (window->y > 8) {
            func_020a8d80(data_021e5c94, 0, -2);
        } else {
            resumeButtonGroup(data_021e5cc0);
            data_021e5ca0 &= ~8;
        }
    }
    if (data_021e5ca0 & 0x10) {
        pauseButtonGroup(data_021e5cc0);
        if (window->y < 0x20) {
            func_020a8d80(data_021e5c94, 0, 2);
        } else {
            resumeButtonGroup(data_021e5cc0);
            data_021e5ca0 &= ~0x10;
        }
    }
    if (data_021e5ca0 & 0x8000) {
        data_021e5ca0 &= ~0x8000;
        endTask(task);
    }
}

/* Loads the fonts and clears the background character slots of the goods
 * panel. */
void func_ov005_02289b80(void) {
    s32 *data;
    s32 i;

    func_020a9c40(4, -1, 0x1F);
    func_020a9c40(5, -1, 0xF);
    func_020a9c40(1, -1, 0xF);
    func_020a9c40(2, -1, 0xF);
    func_020a9ae0(4, -1, 0x1F);
    func_020a9ae0(5, -1, 0xF);
    func_020a9ae0(0, -1, 0xF);
    func_020a9ae0(1, -1, 0xF);
    func_020a9ae0(2, -1, 0xF);
    data = allocVramTransferData(0x20);
    for (i = 0; i < 8; i++) {
        data[i] = 0;
    }
    putMainBgChars(0, 0, 1, (s32) data);
    putMainBgChars(1, 0, 1, (s32) data);
    putMainBgChars(2, 0, 1, (s32) data);
    putMainBgChars(3, 0, 1, (s32) data);
    putSubBgChars(0, 0, 1, (s32) data);
    putSubBgChars(1, 0, 1, (s32) data);
    putSubBgChars(2, 0, 1, (s32) data);
    putSubBgChars(3, 0, 1, (s32) data);
}

/* Releases the graphics of BGs 1, 2, 4 and 5 (func_020a98a8) and of 0 to 2, 4
 * and 5 (func_020a9844). */
void func_ov005_02289b28(void) {
    func_020a98a8(4);
    func_020a98a8(5);
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a9844(4);
    func_020a9844(5);
    func_020a9844(0);
    func_020a9844(1);
    func_020a9844(2);
}

/* Loads the background of entry 0x39 of data_0213537c. */
void func_ov005_02289a78(void) {
    s32 *files = func_0204871c(0x39);

    data_021e5cd8.paletteFile = (void *) loadTempPaletteFile(&data_021e5cd8.palette, files[0]);
    data_021e5cd8.charFile    = (void *) loadTempCharFile(&data_021e5cd8.chars, files[1]);
    data_021e5cd8.screenFile  = (void *) loadTempScreenFile(&data_021e5cd8.screen, files[2]);
    data_021e5c9c             = func_02085f34(&data_021e5cd8, 3, 0xFFFF, 2, 0, 0, 0x20, 0x18, 0, 0);
}

/* Frees the background of func_ov005_02289a78. */
void func_ov005_02289a34(void) {
    if (data_021e5c9c != 0xFFFF) {
        func_0208577c(3, data_021e5c9c);
        data_021e5c9c = 0xFFFF;
    }
}

/* Opens the status window of the farm in a slot. */
void openFarmStatusBySlot(s32 slot, s8 gfxSlot) {
    openFarmStatus(0, getGroupId(slot), gfxSlot, 0, 3);
}

/* The same in mode 1. */
void func_ov005_022899cc(s32 slot, s8 gfxSlot) {
    openFarmStatus(1, getGroupId(slot), gfxSlot, 0, 3);
}

/* Opens the status window of the farm with an id. */
void openFarmStatusById(s32 farm, s8 gfxSlot) {
    openFarmStatus(0, farm, gfxSlot, 0, 3);
}

/* Opens the status window of the farm makeTempFarm made in a buffer
 * (id -2), at its address. */
void func_ov005_02289964(s32 value, s8 gfxSlot) {
    TEMP_FARM = value;
    openFarmStatus(0, -2, gfxSlot, 0, 3);
}

/* Opens the farm status window (unless it is open) and draws the farm. */
void openFarmStatus(s32 flags, s32 id, s8 gfxSlot, s32 palette, s32 unk) {
    struct WindowParams params;
    s32 i;

    (void) unk;
    if (getUiFlag(0xB) == 0) {
        params.flags    = flags;
        params.x        = 0;
        params.y        = 1;
        params.gfxSlot  = gfxSlot;
        params.unk8     = 0;
        params.unkA     = 0;
        params.width    = 0x20;
        params.height   = 0x15;
        params.unk10    = 0;
        params.unk12    = 0;
        params.unk14    = 0x72;
        params.unk16    = 0xFFFF;
        params.unk18    = 0xFFFF;
        params.callback = NULL;
        data_021e5c84   = func_020a91c4(&params);
        if (flags & 1) {
            func_020a8744(0x1E9, 0x3E7, 0x3E7, 2, 0, 0, 0, 0, data_021e5c84, 0x10);
            func_020a8744(0x1E9, 0x3E7, 0x3E7, 2, 0, 0, 0, 1, data_021e5c84, 0x11);
        }
        for (i = 0; i < 0xF; i++) {
            func_020a8744(0x1D4, 0x3E7, 0x3E7, palette, 0, 0, 0, 0, data_021e5c84, (s8) i);
        }
        setUiFlag(0xB);
    }
    drawFarmStatus(id);
}

/* Draws the status of the farm in a slot in its window. */
void drawFarmStatusBySlot(s32 slot) {
    drawFarmStatus(getGroupId(slot));
}

/* Draws the farm status window's contents: its name, capacity, goods, EXP
 * and food, and its layout and bonus sprites. */
void drawFarmStatus(s32 id) {
    struct FarmKind *kind;
    struct Farm *farm;
    struct FarmLayout *layout;
    u16 text[0x20];
    s32 exp[9];
    s32 i;
    s32 last;

    if (getUiFlag(0xB) == 0) {
        return;
    }
    getWindow(data_021e5c84);
    if (id == 0) {
        func_020a8e3c(data_021e5c84, 0, 0x18);
        func_020a8704(data_021e5c84, 0xF);
        for (i = 0; i < 0xF; i++) {
            func_020a869c(data_021e5c84, i, 0x3E7, 0x3E7);
        }
        return;
    }
    func_020a8e3c(data_021e5c84, 0, 0);
    farm   = (struct Farm *) getGroupById(id);
    kind   = getFarmKind(farm->kind);
    layout = (struct FarmLayout *) getFarmLayout(kind->layouts[farm->layoutLevel - 1]);
    func_020a6990(data_021e5c84, 0x10, 1, 0xA, 2, farm->name, 0, 2, 0x84);
    formatNumber(func_020b4c34(id), 1, text, 0);
    formatNumber(kind->capacity[farm->capacityLevel - 1], 1, text + 2, 0);
    text[1] = 0xB;
    text[3] = 0xFFFF;
    func_020a6990(data_021e5c84, 0x18, 7, 8, 2, text, 0x14, 2, 0x82);
    formatNumber(countFarmGoods(id), 1, text, 0);
    formatNumber(kind->goodsCapacity[farm->goodsLevel - 1], 1, text + 2, 0);
    text[1] = 0xB;
    text[3] = 0xFFFF;
    func_020a6990(data_021e5c84, 0x18, 9, 8, 2, text, 0x24, 2, 0x82);
    formatNumber(func_ov005_02288750(exp, id), 5, text, 0);
    text[5] = 0x54;
    text[6] = 0x67;
    text[7] = 0x5F;
    text[8] = 0xFFFF;
    func_020a6990(data_021e5c84, 0x16, 0xB, 9, 2, text, 0x34, 2, 0x82);
    formatNumber(getFarmFoodProducedById(id), 5, text, 0);
    text[5] = 0x35;
    text[6] = 0xFFFF;
    func_020a6990(data_021e5c84, 0x16, 0xD, 6, 2, text, 0x46, 2, 0x82);
    func_020a6990(data_021e5c84, 0x18, 0xF, 7, 2, getFarmText((s16) (*(s16 *) (kind->unk35 + 1) + 6)), 0x52, 2, 0x80);
    func_020a6990(data_021e5c84, 0x18, 0x11, 7, 2, getFarmText((s16) (*(s16 *) (kind->unk35 + 3) + 6)), 0x62, 2, 0x80);
    func_020a8744(layout->unk2, 0xC, 4, 3, 0, 0, 0, 0, data_021e5c84, 0xF);
    for (last = 0; last < 5 && kind->layouts[last] != -1; last++) {
    }
    for (i = 0; i < 5; i++) {
        func_020a869c(data_021e5c84, i, (s16) (0x10 + i * 0xC), 0x58);
        if (i < farm->layoutLevel) {
            func_020a8638(data_021e5c84, i, 0);
        } else if (i < last) {
            func_020a8638(data_021e5c84, i, 1);
        } else {
            func_020a8638(data_021e5c84, i, 9);
        }
    }
    for (last = 0; last < 5 && kind->exp[last] != -1; last++) {
    }
    for (i = 0; i < 5; i++) {
        func_020a869c(data_021e5c84, i + 5, (s16) (0x10 + i * 0xC), 0x70);
        if (i < farm->expLevel) {
            func_020a8638(data_021e5c84, i + 5, 2);
        } else if (i < last) {
            func_020a8638(data_021e5c84, i + 5, 3);
        } else {
            func_020a8638(data_021e5c84, i + 5, 9);
        }
    }
    for (last = 0; last < 5 && kind->food[last] != -1; last++) {
    }
    for (i = 0; i < 5; i++) {
        func_020a869c(data_021e5c84, i + 0xA, (s16) (0x10 + i * 0xC), 0x88);
        if (i < farm->foodLevel) {
            func_020a8638(data_021e5c84, i + 0xA, 4);
        } else if (i < last) {
            func_020a8638(data_021e5c84, i + 0xA, 5);
        } else {
            func_020a8638(data_021e5c84, i + 0xA, 9);
        }
    }
    func_020a869c(data_021e5c84, 0x10, 0x68, 8);
    func_020a869c(data_021e5c84, 0x11, 0xC8, 8);
}

/* Closes the farm status window and frees its text bank. */
void func_ov005_022890f0(void) {
    if (getUiFlag(0xB) == 0) {
        return;
    }
    freeTextBank();
    closeWindow(data_021e5c84);
    clearUiFlag(0xB);
}

/* Opens the window of func_ov005_02288e40, unless it is open, and has that
 * function fill it for index. */
void func_ov005_02289044(s32 index, s8 gfxSlot) {
    struct WindowParams params;

    if (data_021e5c8c == 0xFF) {
        params.flags    = 0;
        params.x        = 8;
        params.y        = 4;
        params.gfxSlot  = gfxSlot;
        params.unk8     = 0;
        params.unkA     = 0x15;
        params.width    = 0xF;
        params.height   = 0x10;
        params.unk10    = 0;
        params.unk12    = 0;
        params.unk14    = 0x72;
        params.unk16    = 0xFFFF;
        params.unk18    = 0xFFFF;
        params.callback = func_ov005_02289004;
        data_021e5c8c   = func_020a91c4(&params);
        getWindow(data_021e5c8c);
    }
    func_ov005_02288e40(index);
}

/* Keeps the window's first sprite by its top left corner. */
void func_ov005_02289004(u16 flags, struct Window *window) {
    setMainSpritePos(window->sprites[0], (window->x + 3) * 8 - 4, (window->y + 4) * 8 - 0x10);
}
