#include "farm/goods_placing.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/panel_pick_farm.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The farm's goods list task: shows the farm's goods, lets the player sort and pick one, and opens
 * its panel or deletes it. */
void tickFarmGoodsListTask(void) {
    struct Task0228e23c *task;
    struct Farm *farm;
    struct Window *window;
    struct FarmGoods *goods;
    struct GoodsPlacement *placement;
    struct WindowParams params;
    u16 text[18];
    s8 unk14;
    s8 unk15;
    s32 i;
    s32 choice;

    findTask(FARM_TASK_ID);
    task = (struct Task0228e23c *) getCurrentTask();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->gfxSlot = loadSubFontFileSlot(0x53, -1, 0xB);
            if (task->unk50 == 0) {
                task->sprite = createLoopingMainSprite(0x1D0, 0, 0xC0, 8, 0, 0x80, 2, 2);
            } else {
                task->sprite = createLoopingMainSprite(0x1F7, 0x10, 0xA8, 8, 0, 0, 0, 0);
            }
            task->state++;
            break;
        case 1:
            data_021e5c98  = -1;
            task->scroll   = 0;
            task->cursor   = 0;
            task->selected = 0;
            task->sort     = 1;
            for (i = 0; i < 0x12; i++) {
                task->sprites[i] = 0xFFFF;
            }
            task->state = 0x64;
        case 0x64:
            farm = getFarm(task->slot);
            getSubWindowBackgrounds(&unk15, &unk14);
            restoreSubPalette(0xC0, 0x10);
            for (i = 0; i < 8; i++) {
                task->entries[i] = 0xFF;
            }
            task->count = 0;
            for (i = task->count; i < FARM_GOODS_COUNT; i++) {
                goods = getFarmGoodsAt((s8) i);
                if (goods->id == 0) {
                    break;
                }
                task->order[task->count++] = (s8) i;
                if (farm != NULL && farm->id == goods->unk8) {
                    task->entries[(s8) goods->unkC] = (u8) i;
                }
            }
            params.flags       = 3;
            params.x           = 1;
            params.y           = 3;
            params.gfxSlot     = task->gfxSlot;
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0x1F;
            params.height      = 0xE;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0xFFFF;
            params.unk16       = 0x138;
            params.unk18       = 6;
            params.callback    = NULL;
            data_021e5c94      = createWindow(&params);
            window             = getWindow(data_021e5c94);
            window->sprites[0] = createLoopingMainSprite(0x1D7, 0x88, 4, 0, 0, (s16) ((unk14 + 1) << 6), (u16) (unk14 + 1), 0);
            window->sprites[1] = createLoopingMainSprite(0x1DA, 0x10, 0x88, 1, 0, (s16) ((unk14 + 1) << 6), (u16) (unk14 + 1),
                                                         data_ov005_022a1bac[task->sort]);
            window->sprites[2] =
                createLoopingMainSprite(0x1D9, 0x70, 0x88, 1, 0, (s16) ((unk14 + 1) << 6), (u16) (unk14 + 1), 1);
            window->sprites[3] = createLoopingMainSprite(0x3A1, 0x3E7, 0x3E7, 3, 0, (s16) (unk14 << 6), (u16) unk14, 0);
            window->sprites[4] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y - 1) * 8 + 4), 4, 0,
                                        (s16) (unk14 << 6), (u16) unk14, 0);
            window->sprites[5] =
                createLoopingMainSprite(0x1DB, (s16) ((window->x + 0xE) * 8 + 0x100), (s16) ((window->y + 0xD) * 8 + 4), 4, 0,
                                        (s16) (unk14 << 6), (u16) unk14, 1);
            data_ov005_022a1e00.flags  = 3;
            data_ov005_022a1e00.bg     = 4;
            data_ov005_022a1e00.tiles  = window->unkC;
            data_ov005_022a1e00.file   = 4;
            data_ov005_022a1e00.width  = 4;
            data_ov005_022a1e00.height = 1;
            data_ov005_022a1e00.pixels = (void *) -1;
            data_ov005_022a1e00.map    = (void *) -1;
            data_ov005_022a1e00.unk24  = 0x7E;
            data_ov005_022a1e00.unk26  = 1;
            initTextCanvas(&data_ov005_022a1e00);
            formatNumber(task->count, 2, text, 0);
            text[2] = 0xB;
            formatNumber(0x32, 2, text + 3, 0);
            printExpandedText(&data_ov005_022a1e00, text);
            drawTextCanvasSprites(&data_ov005_022a1e00, 0x3E7, 0x3E7);
            sortGoodsEntries((u8) task->sort, task->count, task->order);
            drawGoodsListRows(data_021e5c94, task->sort, task->scroll, task->count, task->order, task->sprites, 0, 0xC, 2);
            task->state++;
            break;
        case 0x65:
            openGoodsPanel(getFarmGoodsIdAt(task->order[task->scroll + task->cursor]), 0, 0);
            task->state = 0xC8;
            break;
        case 0xC8:
            window        = getWindow(data_021e5c94);
            data_021e5cac = createButtonGroup(1, (s16) (task->cursor + 3), onGoodsListButton);
            task->buttonActions[addSpriteButton(task->sprite, 8, data_021e5cac)]       = 0;
            task->buttonActions[addSpriteButton(window->sprites[4], 8, data_021e5cac)] = 1;
            task->buttonActions[addSpriteButton(window->sprites[5], 8, data_021e5cac)] = 2;
            for (i = 0; i < 6 && i < task->count; i++) {
                task->buttonActions[addRectButton((s16) (window->x * 8), (s16) ((window->y + 1 + i * 2) * 8), 0xE0, 0x10, 0,
                                                  data_021e5cac)] = i + 3;
            }
            task->buttonActions[addSpriteButton(window->sprites[1], 8, data_021e5cac)] = 9;
            task->buttonActions[addSpriteButton(window->sprites[2], 8, data_021e5cac)] = 10;
            if (task->count != 0) {
                data_021e5c98 = startSubPaletteBlink((s16) (task->cursor + 0xCA), 1, 0x7FFF, 0x50, 1, 2, 0x2710);
            }
            data_021e5ca8 = -1;
            task->state   = 0x12C;
            break;
        case 0x12C:
            if (data_021e5ca8 == 0x270F) {
                closeButtonGroup(data_021e5cac);
                data_021e5cac = 0;
                task->state   = 0x2710;
            } else if (data_021e5ca8 > -1) {
                pauseButtonGroup(data_021e5cac);
                openMenu((u16) (task->unk50 == 0 ? 6 : 3), 0, 0xE, 9, 0);
                task->state++;
            }
            break;
        case 0x12D:
            choice = getMenuResult();
            if (choice != -1 && choice != 0x270F) {
                choice = *(data_ov005_022a1ba4 + task->unk50 * 3 + getMenuResult());
            }
            switch (choice) {
                case -1:
                    break;
                case 2:
                case 0x270F:
                    closeMenu();
                    resumeButtonGroup(data_021e5cac);
                    data_021e5ca8 = -1;
                    task->state   = 0x12C;
                    break;
                case 0:
                    closeMenu();
                    task->selected = getFarmGoodsIdAt((s8) data_021e5ca8);
                    if (findFarmGoods(task->selected)->unk8 == 0) {
                        closeButtonGroup(data_021e5cac);
                        data_021e5cac = 0;
                        if (data_021e5c98 != -1) {
                            stopSubPaletteEffects(data_021e5c98);
                            data_021e5c98 = -1;
                        }
                        for (i = 0; i < 0x12; i++) {
                            freeSubSpriteSlot(&task->sprites[i]);
                        }
                        closeWindowAndClear(&data_021e5c94);
                        task->state = 0x1F4;
                    } else {
                        task->message = 0x61;
                        task->state   = 0x514;
                    }
                    break;
                case 1:
                    closeMenu();
                    task->selected = getFarmGoodsIdAt((s8) data_021e5ca8);
                    if (findFarmGoods(task->selected)->unk8 != 0) {
                        task->message = 0x60;
                        task->state   = 0x514;
                    } else {
                        task->state = 0x258;
                    }
                    break;
            }
            break;
        case 0x1F4:
            placement          = (struct GoodsPlacement *) createTask(tickGoodsPlacementTask, 0x10F);
            data_021e5cc4      = getTaskId(placement);
            placement->state   = 0;
            placement->wait    = 0;
            placement->slot    = task->slot;
            placement->goodsId = task->selected;
            data_021e5ca8      = -1;
            task->state++;
            break;
        case 0x1F5:
            if (data_021e5ca8 == -1) {
                break;
            }
            closeGoodsPanel();
            task->state = 0x64;
            task->wait  = 8;
            break;
        case 0x258:
            setTextArg(0, getFarmGoodsName(getFarmGoodsDataById(task->selected)));
            openFarmMessage(0x5F, 1, -1, 0xD, 9, 0);
            task->state++;
            break;
        case 0x259:
            switch (getMessageWindowResult()) {
                case -1:
                    break;
                case 0:
                    closeMessageWindow();
                    closeGoodsPanel();
                    deleteFarmGoods(task->selected);
                    closeButtonGroup(data_021e5cac);
                    data_021e5cac = 0;
                    if (data_021e5c98 != -1) {
                        stopSubPaletteEffects(data_021e5c98);
                        data_021e5c98 = -1;
                    }
                    for (i = 0; i < 0x12; i++) {
                        freeSubSpriteSlot(&task->sprites[i]);
                    }
                    closeWindowAndClear(&data_021e5c94);
                    task->cursor = 0;
                    task->scroll = 0;
                    task->wait   = 8;
                    task->state  = 0x64;
                    break;
                case 1:
                case 0x270F:
                    closeMessageWindow();
                    resumeButtonGroup(data_021e5cac);
                    data_021e5ca8 = -1;
                    task->state   = 0x12C;
                    break;
            }
            break;
        case 0x514:
            playSound(4);
            openFarmMessage(task->message, 0, -1, 0xD, 9, 2);
            task->state++;
            break;
        case 0x515:
            if (getMessageWindowResult() == -1) {
                break;
            }
            closeMessageWindow();
            task->wait = 8;
            task->state++;
            break;
        case 0x516:
            resumeButtonGroup(data_021e5cac);
            data_021e5ca8 = -1;
            task->state   = 0x12C;
            break;
        case 0x2710:
            if (data_021e5c98 != -1) {
                stopSubPaletteEffects(data_021e5c98);
                data_021e5c98 = -1;
            }
            freeSubSpriteSlot((u16 *) &task->sprite);
            for (i = 0; i < 0x12; i++) {
                freeSubSpriteSlot(&task->sprites[i]);
            }
            closeGoodsPanel();
            closeWindowAndClear(&data_021e5c94);
            freeWindowImage(&data_ov005_022a1e00);
            releaseGfxSlot(task->gfxSlot);
            if (task->unk50 == 1) {
                openFarmPages(0, 2, 0);
            }
            endTask(task);
            data_021e5ca4 = 0;
            break;
    }
}

/* The task of placing a good on the farm's layout: shows the layout's spots and actors, and places
 * the good where picked. */
void tickGoodsPlacementTask(void) {
    struct FarmTaskState *farm;
    struct Task0228e23c *list;
    struct GoodsPlacement *task;
    struct Farm *group;
    struct FarmKind *kind;
    struct FarmLayout *layout;
    struct Actor *actor;
    union Fixed16 viewX;
    union Fixed16 viewY;
    u16 held;
    u16 pressed;
    s32 i;

    farm    = (struct FarmTaskState *) findTask(FARM_TASK_ID);
    list    = (struct Task0228e23c *) findTask(data_021e5cb4);
    task    = (struct GoodsPlacement *) getCurrentTask();
    held    = getPadHeld();
    pressed = getPadPressed();
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            farm->unk4C = 0;
            farm->unk4E = 0;
            task->unk46 = 0;
            task->unk48 = 0;
            task->unk4A = 0;
            task->spot  = -1;
            freeFarmDigimonSubActors();
            group        = getFarm(farm->slot);
            kind         = getFarmKind(group->kind);
            task->layout = kind->layouts[group->layoutLevel - 1];
            task->wait   = 0x10;
            task->state++;
            break;
        case 1:
            layout = getFarmLayout((s8) task->layout);
            for (i = 0; i < 0x11; i++) {
                task->buttons[i] = 0xFF;
            }
            task->result  = -1;
            data_021e5cac = createButtonGroup(1, 0, onGoodsPlacementButton);
            createGoodsPlacementActors(0x80, 0x60, task, farm);
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            task->buttons[0] = addSpriteButton(list->sprite, 8, data_021e5cac);
            for (i = 0; i < 8; i++) {
                task->marks[i] = 0xFFFF;
                if (data_ov005_022a1d5c[i][0] != 0xFFFF) {
                    task->buttons[i + 1] = addObjectButton((s16) data_ov005_022a1d5c[i][0], 8, data_021e5cac);
                }
                if (list->entries[i] == 0xFF) {
                    task->marks[i] = createSubSprite(0x1C3, (s16) (layout->goodsPos[i][0] - viewX.part.whole),
                                                     (s16) (layout->goodsPos[i][1] - viewY.part.whole), 0, 0);
                    setSubSpriteUnk1D(task->marks[i], 0xFA);
                    setSubSpriteBgPriority(task->marks[i], 2);
                    task->buttons[i + 9] = addSpriteButton(task->marks[i], 8, data_021e5cac);
                }
            }
            task->state++;
            break;
        case 2:
            task->state = 0x12C;
            break;
        case 0x12C:
            if (task->result == 9999) {
                task->state = 0x2710;
                break;
            }
            if (task->result > -1) {
                task->state = 0x1F4;
                break;
            }
            layout = getFarmLayout((s8) task->layout);
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            for (i = 0; i < 8; i++) {
                if (task->marks[i] != 0xFFFF) {
                    setSubSpritePos(task->marks[i], layout->goodsPos[i][0] - viewX.part.whole,
                                    layout->goodsPos[i][1] - viewY.part.whole);
                }
            }
            if (task->unk46 == 1) {
                handleFarmScreenInput((struct FarmTask *) farm, 0x244);
            } else {
                handleFarmScreenInput((struct FarmTask *) farm, 0x204);
            }
            if (pressed & 0x300) {
                task->unk48 = 0;
                task->unk46 = 0;
                task->unk4A = 1;
            }
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            task->spot = findNearestFreeGoodsSpot(layout->goodsPos, 8, task, list, farm);
            if (task->unk46 == 1) {
                if (getTouchHeld() != 0) {
                    if (task->spot != -1) {
                        break;
                    }
                    task->unk48--;
                } else if (held & 0xF0) {
                    task->unk48--;
                } else {
                    task->unk48 = 0x10;
                }
                if (task->unk48 > 0) {
                    break;
                }
                task->unk4A = 1;
                playSound(3);
            }
            if (task->unk46 == 0 && task->unk4A == 0) {
                if (task->spot != -1) {
                    task->unk46 = 1;
                    task->unk48 = 0x10;
                    farm->iconX = (s16) (layout->goodsPos[task->spot][0] - viewX.part.whole);
                    farm->iconY = (s16) (layout->goodsPos[task->spot][1] - viewY.part.whole);
                    playSound(0xD);
                }
            } else {
                task->unk46 = 0;
            }
            for (i = 0; i < 2; i++) {
                if (task->actors[i] == 0xFFFF) {
                    return;
                }
                actor = getSubActor(task->actors[i]);
                if (actor == NULL) {
                    return;
                }
                actor->x = (s16) (farm->iconX + viewX.part.whole);
                actor->y = (s16) (farm->iconY + viewY.part.whole);
            }
            break;
        case 0x1F4:
            layout = getFarmLayout((s8) task->layout);
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            playSound(0x8B);
            task->unk42 = createSubSprite(0x1C5, (s16) (layout->goodsPos[task->spot][0] - viewX.part.whole),
                                          (s16) (layout->goodsPos[task->spot][1] - viewY.part.whole + 8), 1, 0);
            setSubSpriteAnim(task->unk42, 0, 0);
            task->state++;
            task->wait = 0x64;
            break;
        case 0x1F5:
            freeSubSprite(task->unk42);
            freeGoodsSubActors();
            getFarmLayout((s8) task->layout);
            addFarmGoodsToFarm(task->slot, task->goodsId, (s8) task->spot);
            task->wait = 8;
            task->state++;
            break;
        case 0x1F6:
            freeGoodsPlacementActors(task);
            task->state = 0x2711;
            break;
        case 0x2710:
            freeGoodsPlacementActors(task);
            task->state++;
        case 0x2711:
            closeButtonGroup(data_021e5cac);
            data_021e5cac = 0;
            for (i = 0; i < 8; i++) {
                if (task->marks[i] != 0xFFFF) {
                    freeSubSprite(task->marks[i]);
                }
            }
            task->wait = 8;
            task->state++;
            break;
        case 0x2712:
            if (task->result <= -1) {
                task->state = 0x2714;
                break;
            }
            freeFarmDigimonSubActors();
            freeGoodsSubActors();
            task->state = 0x2713;
            break;
        case 0x2713:
            createGoodsSubActors(findFarmSlot(data_ov005_022a1d0c));
            createFarmDigimonSubActors(findFarmSlot(data_ov005_022a1d0c));
            task->state++;
            break;
        case 0x2714:
            data_021e5ca8 = task->result;
            endTask(task);
            break;
    }
}

/* Places the goods data's actors at (x, y) on the sub map and records the farm icon's position. */
void createGoodsPlacementActors(s16 x, s16 y, struct GoodsPlacement *task, struct FarmTaskState *farm) {
    struct FarmLayout *layout;
    struct FarmGoodsData *data;
    struct Actor *actor;
    union Fixed16 viewX;
    union Fixed16 viewY;
    s32 i;

    layout      = getFarmLayout((s8) task->layout);
    data        = getFarmGoodsDataForId(task->goodsId);
    farm->iconX = x;
    farm->iconY = y;
    for (i = 0; i < 2; i++) {
        task->actors[i] = 0xFFFF;
    }
    getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
    for (i = 0; i < 2 && data->actors[i] != 0xFFFF; i++) {
        task->actors[i] =
            createSubActorInFreeSlot(data->actors[i], (s16) (x + viewX.part.whole), (s16) (y + viewY.part.whole), 0x28);
        actor        = getSubActor(task->actors[i]);
        actor->unk80 = 1;
        actor->unk82 = 0x40;
        setActorAnimation(actor, 0);
    }
}

/* Frees the actors of the goods being placed. */
void freeGoodsPlacementActors(struct GoodsPlacement *placement) {
    s32 i;

    for (i = 0; i < 2; i++) {
        u16 actor = placement->actors[i];

        if (actor == 0xFFFF) {
            return;
        }
        endSubActor(actor);
    }
}

/* The handler of the placing's touch buttons: B or button 0 cancels, A or a
 * touch picks the spot under the stylus. Plays sound 3 to cancel and 1 to
 * pick. */
void onGoodsPlacementButton(s16 touched, s16 cursor, struct ButtonGroup *buttons) {
    struct GoodsPlacement *placement;
    u16 keys;

    findTask(FARM_TASK_ID);
    findTask(data_021e5cb4);
    placement = findTask(data_021e5cc4);
    getFarmLayout((s8) placement->layout);
    keys = getPadPressed();
    if ((keys & PAD_BUTTON_B) || touched == 0) {
        playSound(3);
        placement->result = 9999;
        return;
    }
    if (takeButtonGroupTap(data_021e5cac) == 0 && !(keys & PAD_BUTTON_A)) {
        return;
    }
    playSound(1);
    if (touched == 0) {
        placement->result = 9999;
        return;
    }
    if (placement->spot != -1) {
        placement->result = placement->spot;
    }
}

/* Finds the free layout spot nearest the farm's icon within 0x100 pixels of the sub map view, or
 * -1. */
s32 findNearestFreeGoodsSpot(s16 (*positions)[2], s32 count, struct GoodsPlacement *task, struct Task0228e23c *list,
                             struct FarmTaskState *farm) {
    union Fixed16 viewX;
    union Fixed16 viewY;
    s32 i;
    s32 bestDistance;
    s32 best;
    s32 distance;
    s32 dx;
    s32 dy;

    bestDistance = 1000000;
    best         = -1;
    getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
    for (i = 0; i < count; i++) {
        if (list->entries[i] == 0xFF) {
            dx       = farm->iconX + viewX.part.whole - positions[i][0];
            dy       = farm->iconY + viewY.part.whole - positions[i][1];
            distance = dx * dx + dy * dy;
            if (distance < 0x100) {
                if (distance < bestDistance) {
                    bestDistance = distance;
                    best         = i;
                }
            }
        }
    }
    if (task->unk4A == 1 && best == -1) {
        task->unk4A = 0;
    }
    return best;
}

/* Opens the panel of the goods, or turns it to them if it is open. */
void openGoodsPanel(s32 goodsId, s8 view, s8 palette) {
    struct GoodsPanel *panel;
    s32 i;

    if (data_021e5cb8 != 0) {
        setGoodsPanelGoods(goodsId);
        return;
    }
    panel         = createTask(tickGoodsPanelTask, 0x10F);
    data_021e5cb8 = getTaskId(panel);
    panel->state  = 0;
    panel->wait   = 0;
    panel->view   = view;
    for (i = 0; i < 2; i++) {
        panel->actors[i] = 0xFFFF;
    }
    panel->actorWindow = 0xFF;
    panel->infoWindow  = 0xFF;
    panel->nameWindow  = 0xFF;
    panel->palette     = palette;
    panel->goodsId     = goodsId;
    panel->next        = -1;
}
