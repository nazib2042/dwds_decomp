#include "farm/events.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/game_state.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "field/actors/actor_walk.h"

/* match depends on these local prototypes: effects.h declares
 * getFarmGoodsIcon as u16, but the binary passes its result without a
 * sign extension. */
void tickFarmEventTask(void);
s16 getFarmGoodsIcon(void);
void createFarmGoodsIcon(s32 kind, s16 x, s16 y);
void freeFarmGoodsIcon(void);

struct EventMenuTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s16 state;
    /* 0x1E */ s16 wait;
    /* 0x20 */ u16 farmSlot;
    /* 0x22 */ u8 unk22[0x16];
    /* 0x38 */ u16 sprite;
    /* 0x3A */ u8 unk3A[0x16];
    /* 0x50 */ s16 scroll;
    /* 0x52 */ s16 cursor;
    /* 0x54 */ s16 count;
    /* 0x56 */ u16 entries[8];
    /* 0x66 */ u16 event;
    /* 0x68 */ u16 slot;
    /* 0x6A */ u8 buttons[7];
    /* 0x71 */ u8 unk71;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ u8 unk74[6];
    /* 0x7A */ u16 sprites[4];
    /* 0x82 */ u16 upSprite;
    /* 0x84 */ u16 downSprite;
    /* 0x86 */ u16 cursorSprite;
    /* 0x88 */ u8 window;
    /* 0x89 */ u8 window2;
    /* 0x8A */ u8 unk8A[2];
    /* 0x8C */ s32 childTask;
    /* 0x90 */ u8 unk90[2];
    /* 0x92 */ s8 gfxSlot;
    /* 0x93 */ s8 palette;
};

/* The farm's event menu task: lists the farm's goods that have events, lets the player pick one and
 * starts its event. */
void tickFarmEventMenuTask(void) {
    struct EventMenuTask *task;
    struct FarmTaskState *farmTask;
    struct Farm *farm;
    struct FarmGoodsData *goodsData;
    struct Sprite *sprite;
    struct WindowParams params;
    struct Rect rect;
    s32 i;
    s32 count;
    s32 j;
    s32 thread;

    task     = (struct EventMenuTask *) getCurrentTask();
    farmTask = (struct FarmTaskState *) findTask(FARM_TASK_ID);
    farm     = getFarm(task->farmSlot);
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            if (countFarmGoodsIcons(farm) < 1) {
                task->state = 0x514;
                break;
            }
            farmTask->unk4C    = 0;
            farmTask->unk4E    = 0;
            task->gfxSlot      = loadMainFontFileSlot(0x3A, -1, 0);
            task->palette      = loadSubFontFileBgA(0x3B, -1, 0xE);
            task->sprite       = createLoopingMainSprite(0x1D0, 0, 0xC0, 8, 0, 0x80, 2, 2);
            task->upSprite     = createLoopingMainSprite(0x1DB, 0xF0, 0x3F7, 0xA, 0, 0, 0, 0);
            task->downSprite   = createLoopingMainSprite(0x1DB, 0xE8, 0x48F, 0xA, 0, 0, 0, 1);
            task->cursorSprite = createLoopingMainSprite(0x1D6, 0xE8, 0x417, 0xA, 0, 0x40, 1, 0);
            data_021e5c80      = startSubPaletteBlink(0x9A8, 2, 0x7FFF, 0x50, 0, 1, 0x2710);
            count              = 0;
            for (i = 0; i < 8; i++) {
                if (farm->goods[i] == 0) {
                    continue;
                }
                goodsData = getFarmGoodsDataForId(farm->goods[i]);
                if (goodsData->icon == 0x1C1) {
                    continue;
                }
                for (j = 0; j < i; j++) {
                    if (task->entries[j] == goodsData->icon - 0x18F) {
                        break;
                    }
                }
                if (j == i) {
                    task->entries[count++] = goodsData->icon - 0x18F;
                }
            }
            task->scroll = 0;
            task->cursor = 0;
            task->count  = count;
            openFarmEventInfo(task->entries[task->scroll + task->cursor], task->gfxSlot);
            params.flags    = 5;
            params.x        = 0x14;
            params.y        = 6;
            params.gfxSlot  = task->palette;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 8;
            params.height   = 2;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0x28;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            task->window    = createWindow(&params);
            params.flags    = 0xD;
            params.x        = 5;
            params.y        = 1;
            params.gfxSlot  = task->palette;
            params.unk8     = 0;
            params.unkA     = 2;
            params.width    = 0x18;
            params.height   = 2;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            task->window2   = createWindow(&params);
            task->state++;
            break;
        case 1:
            rect.x      = 0;
            rect.y      = 2;
            rect.width  = 0x18;
            rect.height = 2;
            drawWindowFrame24(task->window2, task->palette, rect, 0, 0);
            drawEventListCursorRow(task->window, task->entries[task->scroll + task->cursor], task->cursor, task->cursorSprite);
            setWindowRedrawRect(task->window2, 5, 1);
            for (i = 0; i < 4 && task->scroll + i < task->count; i++) {
                task->sprites[i] = createSubSprite((u16) (task->entries[task->scroll + i] + 0x18F), 0xE8,
                                                   (s16) (0x34 + i * 0x20), (u16) i, 0);
            }
            data_021e5cac    = createButtonGroup(0x32, (s16) (task->cursor + 3), onFarmEventListButton);
            task->buttons[0] = addSpriteButton(task->sprite, 8, data_021e5cac);
            task->buttons[1] = addSpriteButton(task->upSprite, 8, data_021e5cac);
            task->buttons[2] = addSpriteButton(task->downSprite, 8, data_021e5cac);
            for (i = 0; i < 4 && i < task->count; i++) {
                task->buttons[i + 3] = addSpriteButton(task->sprites[i], 0, data_021e5cac);
            }
            data_021e5ca8 = -1;
            task->state   = 0xC8;
            break;
        case 0xC8:
            if (data_021e5ca8 == 0x270F) {
                closeButtonGroup(data_021e5cac);
                data_021e5cac = 0;
                task->state   = 0x2710;
                break;
            }
            if (data_021e5ca8 > -1) {
                task->event = data_021e5ca8;
                setSubSpritePos(task->upSprite, 0x3E7, 0x3E7);
                setSubSpritePos(task->downSprite, 0x3E7, 0x3E7);
                setSubSpritePos(task->cursorSprite, 0x3E7, 0x3E7);
                for (i = 0; i < 4 && i < task->count; i++) {
                    freeSubSprite(task->sprites[i]);
                }
                closeButtonGroup(data_021e5cac);
                data_021e5cac = 0;
                setWindowRedrawRect(task->window, 0x14, 0x26);
                setWindowRedrawRect(task->window2, 5, 0x21);
                task->state++;
            }
            break;
        case 0xC9: {
            struct Task02290994 *newTask;

            newTask         = (struct Task02290994 *) createTask(tickFarmEventNumberTask, 0x10F);
            newTask->state  = 0;
            newTask->wait   = 0;
            task->childTask = getTaskId(newTask);
            createFarmGoodsIcon(task->entries[task->scroll + task->cursor], 0xE8, (s16) (0x34 + task->cursor * 0x20));
            thread = startEventScript(0x1B4);
            setScriptThreadSubSprite((u8) thread, getFarmGoodsIcon());
            task->wait = 0x50;
            task->state++;
            break;
        }
        case 0xCA:
            sprite          = getSubSprite(farmTask->icon);
            farmTask->iconX = sprite->x;
            farmTask->iconY = sprite->y;
            task->state     = 0x12C;
            break;
        case 0x12C:
            rect.x      = 0;
            rect.y      = 0xE;
            rect.width  = 0x18;
            rect.height = 2;
            drawWindowFrame24(task->window2, task->palette, rect, 0, 0);
            setWindowRedrawRect(task->window2, 4, 1);
            data_021e5cac    = createButtonGroup(0, 0, onFarmEventDigimonButton);
            task->buttons[0] = addSpriteButton(task->sprite, 0, data_021e5cac);
            for (i = 0; i < 8 && FARM_DIGIMON_ACTORS[i] != 0xFFFF; i++) {
                task->buttons[i + 1] = addObjectButton((s16) FARM_DIGIMON_ACTORS[i], 8, data_021e5cac);
            }
            data_021e5ca8 = -1;
            task->state++;
            break;
        case 0x12D:
            if (data_021e5ca8 == -1) {
                break;
            }
            if (data_021e5ca8 == 0x270F) {
                freeFarmGoodsIcon();
                setWindowRedrawRect(task->window2, 5, 0x21);
                closeButtonGroup(data_021e5cac);
                data_021e5cac = 0;
                freeFarmEventNumberTask(task->childTask);
                task->state = 1;
                break;
            }
            task->slot = data_021e5ca8;
            setWindowRedrawRect(task->window2, 5, 0x21);
            closeButtonGroup(data_021e5cac);
            data_021e5cac = 0;
            pauseSubActorWander(FARM_DIGIMON_ACTORS[task->slot]);
            task->state = 0x1F4;
            break;
        case 0x1F4:
            freeFarmGoodsIcon();
            task->unk72 = 0;
            task->state++;
            break;
        case 0x1F5:
            if (task->unk72 == 1) {
                task->state = 0x1F7;
            } else {
                startFarmEventTask(task->slot, task->event, task->unk72, task->childTask);
                data_021e5ca8 = -1;
                task->state++;
            }
            task->unk72++;
            break;
        case 0x1F6:
            if (data_021e5ca8 > -1) {
                struct Digimon *digimon = getDigimon(data_ov005_022a1d9c[task->slot]);

                if ((getDigimonStatusBits(digimon) & 2) != 0) {
                    addSaveUnk3E38(getFarmEventUnk0Step(task->event) * 5);
                } else {
                    addSaveUnk3E38(getFarmEventUnk0Step(task->event));
                }
                task->state = 0x1F5;
            }
            break;
        case 0x1F7:
            closeWindowAndClear(&data_021e5c90);
            resumeSubActorWander(FARM_DIGIMON_ACTORS[task->slot]);
            createFarmGoodsIcon(task->entries[task->scroll + task->cursor], farmTask->iconX, farmTask->iconY);
            task->state = 0x12C;
            break;
        case 0x514:
            playSound(4);
            openFarmMessage(0x62, 0, -1, 0xD, 9, 2);
            task->state++;
            break;
        case 0x515:
            if (getMessageWindowResult() != -1) {
                closeMessageWindow();
                endTask(task);
                data_021e5ca4 = 0;
            }
            break;
        case 0x2710:
            stopSubPaletteEffects(data_021e5c80);
            closeWindowAndClear(&task->window);
            closeWindowAndClear(&task->window2);
            closeFarmEventInfo();
            freeSubSprite(task->sprite);
            freeSubSprite(task->upSprite);
            freeSubSprite(task->downSprite);
            freeSubSprite(task->cursorSprite);
            for (i = 0; i < 4 && i < task->count; i++) {
                freeSubSprite(task->sprites[i]);
            }
            releaseGfxSlot(task->gfxSlot);
            releaseGfxSlot(task->palette);
            endTask(task);
            data_021e5ca4 = 0;
            break;
    }
}

/* Shows a number over each of the farm's Digimon during an event, updating its stress value as the
 * event runs. */
void tickFarmEventNumberTask(void) {
    struct Task02290994 *task;
    struct Task02290df8 *menu;
    struct FarmEventData *event;
    struct Digimon *digimon;
    struct Rect rect;
    s32 i;
    struct NumberSprite *number;

    task = (struct Task02290994 *) getCurrentTask();
    findTask(FARM_TASK_ID);
    menu  = (struct Task02290df8 *) findTask(data_021e5cb4);
    event = (struct FarmEventData *) &FARM_EVENTS[menu->event];
    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            task->numbers = heapAlloc(0x520, 4);
            for (i = 0; i < FARM_SLOT_COUNT && FARM_DIGIMON_ACTORS[i] != 0xFFFF; i++) {
                digimon = getDigimon(data_ov005_022a1d9c[i]);
                getSubActorRect(&rect, FARM_DIGIMON_ACTORS[i]);
                number          = &task->numbers[i];
                number->unk01   = 4;
                number->unk02   = 0xFFFF;
                number->palette = 7;
                number->unk05   = 0;
                number->digits  = 3;
                number->value   = digimon->unk72;
                number->unk0C   = digimon->unk72;
                number->unk10   = 0x64;
                number->unk14   = 2;
                number->unk16   = 0x81;
                if (event->unk0 > 0x64 - digimon->unk72) {
                    number->unk00 = 2;
                } else {
                    number->unk00 = 4;
                }
                number->x = (s16) (rect.x + rect.width / 2 - 0xC);
                number->y = (s16) (rect.y + rect.height + 3);
                initNumberSpriteAlt(number);
                redrawNumberSprites(number);
                task->sprites[i] = createSubSprite(0x1CE, (s16) (number->x + 0xC), number->y, 0xB, 0);
                if (number->unk00 == 2) {
                    setSubSpriteAnim(task->sprites[i], 1, -1);
                }
                setSubSpriteUnk1D(task->sprites[i], 0x81);
                setSubSpriteBgPriority(task->sprites[i], 2);
            }
            task->count = i;
            task->state = 500;
            return;
        case 500:
            for (i = 0; i < task->count; i++) {
                digimon = getDigimon(data_ov005_022a1d9c[i]);
                number  = &task->numbers[i];
                getSubActorRect(&rect, FARM_DIGIMON_ACTORS[i]);
                number->x = (s16) (rect.x + rect.width / 2 - 0xC);
                number->y = (s16) (rect.y + rect.height + 3);
                if (number->unk0C != number->value) {
                    if (number->unk0C > number->value) {
                        number->value++;
                    } else {
                        number->value--;
                    }
                    if (event->unk0 > 0x64 - number->value) {
                        number->unk00 = 2;
                    } else {
                        number->unk00 = 4;
                    }
                    redrawNumberSprites(number);
                } else {
                    setNumberPosition(number, number->x, number->y);
                }
                if (event->unk0 > 0x64 - digimon->unk72) {
                    number->unk00 = 2;
                    setSubSpriteAnim(task->sprites[i], 1, -1);
                } else {
                    number->unk00 = 4;
                    setSubSpriteAnim(task->sprites[i], 0, -1);
                }
                setSubSpritePos(task->sprites[i], number->x + 0xC, number->y);
            }
            return;
        case 0x270F:
        case 0x2710:
            freeFarmEventNumberTask(getTaskId(task));
            return;
    }
}

/* Frees a farm event's numbers and their sprites and ends its task. */
void freeFarmEventNumberTask(s32 taskId) {
    struct Task02290994 *task = findTask(taskId);
    s32 i;

    for (i = 0; i < task->count; i++) {
        freeNumberTiles(task->numbers + i);
        freeSubSprite(task->sprites[i]);
    }
    heapFree(task->numbers);
    endTask(task);
}
/* Starts the event of FARM_EVENTS for the digimon in slot of the
 * farm. */
void startFarmEventTask(u16 slot, u16 event, s16 unk72, s32 unk8C) {
    struct FarmEventTask *task = createTask(tickFarmEventTask, 0x10F);

    task->state   = 0;
    task->wait    = 0;
    task->event   = event;
    task->unk72   = unk72;
    task->slot    = slot;
    task->unk8C   = unk8C;
    task->digimon = data_ov005_022a1d9c[task->slot];
}
