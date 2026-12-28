#include "farm/effects.h"
#include "battle/exp_level_up.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/window.h"
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/events.h"
#include "farm/farm_groups.h"
#include "farm/farm_screen.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "nitro/pad.h"

/* The task startFarmEventTask starts: shows an event's effect on the digimon of
 * task->slot with its sprite and the change of its stress, and waits for the
 * player to dismiss it before ending. */
void tickFarmEventTask(void) {
    struct FarmEventTask *task  = (struct FarmEventTask *) getCurrentTask();
    struct FarmEventData *event = (struct FarmEventData *) &FARM_EVENTS[task->event];

    if (task->wait > 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0: {
            struct Task02290994 *panel;
            struct Rect rect;
            s32 before;
            s32 after;
            struct WindowParams params;
            struct WindowImage image;
            u16 text[18];
            s32 rates[9];
            struct Window *window;
            struct MapAnimFile *animFile;
            struct Digimon *digimon;
            struct Actor *actor;
            struct FarmEffect *effect;
            s16 x;
            s16 y;

            panel = findTask(task->unk8C);
            getSubActorRect(&rect, FARM_DIGIMON_ACTORS[task->slot]);
            effect        = &event->effects[task->unk72];
            digimon       = getDigimon(task->digimon);
            actor         = getSubActor(FARM_DIGIMON_ACTORS[task->slot]);
            animFile      = actor->animFile;
            task->gfxSlot = loadSubFontFileSlot(0x53, -1, 0xC);
            switch (event->unkA) {
                case 0:
                    x = (s16) (rect.x + rect.width / 2);
                    y = (s16) (rect.y + rect.height);
                    break;
                case 1:
                    x = (s16) (rect.x + rect.width / 2);
                    y = (s16) (rect.y + rect.height / 2);
                    break;
                case 2:
                    x = (s16) (rect.x + rect.width / 2);
                    y = (s16) (rect.y + rect.height - animFile->height);
                    break;
            }
            task->sprite    = 0xFFFF;
            task->indicator = 0xFFFF;
            /* match depends on the switch: a plain if predicates the state
             * store and return, while the binary branches past them. */
            switch (effect->kind) {
                case 0:
                    task->state = 10000;
                    return;
            }
            if (task->unk72 == 0) {
                if (getRandom(100) < event->unk1) {
                    panel->numbers[task->slot].unk0C = addDigimonUnk72(data_ov005_022a1d9c[task->slot], event->unk0);
                }
            }
            computeFarmGrowthRates(rates, data_ov005_022a1d0c);
            /* match depends on testing success first: it gives the original's
             * branch to the failure arm at the end of the task's states. */
            if (rollFarmEffectChance(effect->chance, (s8) digimon->unk1A, rates) != 0) {
                if (data_021e5c90 == 0xFF) {
                    params.flags = 1;
                    params.x     = 6;
                    /* match depends on assigning y in each arm: the original stores
                     * it conditionally in each too. */
                    if (rect.y + rect.height < 0x78) {
                        params.y = 0x10;
                    } else {
                        params.y = 0;
                    }
                    params.gfxSlot  = task->gfxSlot;
                    params.unk8     = 0;
                    params.unkA     = 0xE;
                    params.width    = 0x14;
                    params.height   = 8;
                    params.unk10    = 0;
                    params.unk12    = 0;
                    params.unk14    = 0x48;
                    params.unk16    = 0xFFFF;
                    params.unk18    = 0xFFFF;
                    params.callback = NULL;
                    data_021e5c90   = createWindow(&params);
                }
                drawScriptNumber(effect->value, (s16) (rect.x + rect.width / 2), (s16) (rect.y + rect.height - 0x20));
                task->sprite = createSubSprite(data_ov005_022a1c38[task->event].sprite, x, y, 6, 0);
                setSubSpriteAnim(task->sprite, 0, 1);
                window       = getWindow(data_021e5c90);
                image.flags  = 5;
                image.bg     = window->unk2;
                image.tiles  = window->unk8;
                image.file   = 2;
                image.width  = 0x12;
                image.height = 2;
                image.pixels = allocVramTransferData(image.width * image.height << 5);
                image.map    = allocVramTransferData(image.width * image.height * 2);
                initTextCanvas(&image);
                /* match depends on calling printExpandedText as void: its u16 return
                 * gives a later call's stack argument another register. */
                ((void (*)(void *, void *)) printExpandedText)(&image, getTableString(data_02118538, effect->kind));
                drawWindowPictureBg2(&image, 1, 2, data_021e5c90);
                applyEventEffect(digimon, &after, &before, task->event, task->unk50);
                formatNumber(before, 6, text, 0);
                /* The 0x28 is the arrow between the two numbers. */
                text[6] = 0;
                text[7] = 0x28;
                text[8] = 0;
                formatNumber(after, 6, text + 9, 0);
                image.tiles  = window->unk8 + 0x24;
                image.pixels = allocVramTransferData(image.width * image.height << 5);
                image.map    = allocVramTransferData(image.width * image.height * 2);
                printRawText(&image, text);
                drawWindowPictureBg2(&image, 2, 4, data_021e5c90);
                freeWindowImage(&image);
                playSound(data_ov005_022a1c38[task->event].sound);
                if (SAVE->unk443C == data_ov005_022a1d9c[task->slot]) {
                    setQuest330Flag251(0x14A);
                }
                task->wait = 0x78;
                task->state++;
                return;
            } else {
                closeWindowAndClear(&data_021e5c90);
                startEventScript1B5((s16) (rect.x + rect.width / 2), (s16) (rect.y + rect.height - 0x20));
                task->wait  = 0x46;
                task->state = 10000;
                return;
            }
        }
        case 1: {
            struct Task02290994 *panel = findTask(task->unk8C);
            struct Window *window      = getWindow(data_021e5c90);

            task->indicator = createSubSprite(0x21A, (s16) ((window->x + 0xA) * 8), (s16) ((window->y + 6) * 8), 0xC, 0);
            panel->numbers[task->slot].unk0C = addDigimonUnk72(data_ov005_022a1d9c[task->slot], 0);
            task->state++;
            break;
        }
        case 2:
            if ((getPadPressed() & PAD_BUTTON_A) != 0 || getTouchPressed() != 0) {
                playSound(1);
                task->state = 10000;
            }
            break;
        case 9999:
        case 10000:
            setDigimonFlags(data_ov005_022a1d9c[task->slot], 0x800);
            clearDigimonFlags(data_ov005_022a1d9c[task->slot], 0xC000);
            if (task->indicator != 0xFFFF) {
                freeSubSprite(task->indicator);
            }
            if (task->sprite != 0xFFFF) {
                freeSubSprite(task->sprite);
            }
            releaseGfxSlot(task->gfxSlot);
            endTask(task);
            data_021e5ca8 = 1;
            break;
    }
}

/* Puts event's effect n on the digimon, giving what the stat was before and
 * after. */
void applyEventEffect(struct Digimon *digimon, s32 *after, s32 *before, u16 event, u16 n) {
    applyFarmEffect(digimon, after, before, (struct FarmEffect *) &FARM_EVENTS[event].effects[n]);
}

/* Puts the effect of the goods with an id on the digimon, giving what the
 * stat was before and after. */
void applyGoodsEffect(struct Digimon *digimon, s32 *after, s32 *before, u32 id) {
    struct FarmGoodsData *item = getFarmGoodsDataForId(id);

    applyFarmEffect(digimon, after, before, &item->effects[0]);
}

/* Applies a farm effect to a digimon, giving the affected stat before and
 * after, and then gains the daily EXP and levels it up. */
void applyFarmEffect(struct Digimon *digimon, s32 *after, s32 *before, struct FarmEffect *effect) {
    s16 level;
    s16 max;
    s16 value;
    s8 kind;

    *after  = 0;
    *before = 0;
    kind    = effect->kind;
    value   = effect->value;
    max     = effect->max;
    switch (kind) {
        case FARM_EFFECT_HP:
            *before = digimon->maxHp;
            if (digimon->maxHp < max) {
                digimon->maxHp += value;
                if (digimon->maxHp > max) {
                    digimon->maxHp = max;
                }
                digimon->hp = digimon->maxHp;
            }
            *after = digimon->maxHp;
            break;
        case FARM_EFFECT_MP:
            *before = digimon->maxMp;
            if (digimon->maxMp < max) {
                digimon->maxMp += value;
                if (digimon->maxMp > max) {
                    digimon->maxMp = max;
                }
                digimon->mp = digimon->maxMp;
            }
            *after = digimon->maxMp;
            break;
        case FARM_EFFECT_EXP_DRAGON:
            data_ov005_022a1ddc[0] = value;
            *before                = digimon->exp[0];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_BEAST:
            data_ov005_022a1ddc[1] = value;
            *before                = digimon->exp[1];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_AQUAN:
            data_ov005_022a1ddc[2] = value;
            *before                = digimon->exp[2];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_BIRD:
            data_ov005_022a1ddc[3] = value;
            *before                = digimon->exp[3];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_INSECT:
            data_ov005_022a1ddc[4] = value;
            *before                = digimon->exp[4];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_MACHINE:
            data_ov005_022a1ddc[5] = value;
            *before                = digimon->exp[5];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_DARK:
            data_ov005_022a1ddc[6] = value;
            *before                = digimon->exp[6];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_HOLY:
            data_ov005_022a1ddc[7] = value;
            *before                = digimon->exp[7];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_EXP_ALL:
            data_ov005_022a1ddc[0] = value;
            data_ov005_022a1ddc[1] = value;
            data_ov005_022a1ddc[2] = value;
            data_ov005_022a1ddc[3] = value;
            data_ov005_022a1ddc[4] = value;
            data_ov005_022a1ddc[5] = value;
            data_ov005_022a1ddc[6] = value;
            data_ov005_022a1ddc[7] = value;
            *before                = digimon->exp[0];
            *after                 = *before + value;
            if (*after > EXP_CAP) {
                *after = EXP_CAP;
            }
            break;
        case FARM_EFFECT_ATTACK:
            *before = digimon->attack;
            if (digimon->attack < max) {
                digimon->attack += value;
                if (digimon->attack > max) {
                    digimon->attack = max;
                }
            }
            *after = digimon->attack;
            break;
        case FARM_EFFECT_DEFENSE:
            *before = digimon->defense;
            if (digimon->defense < max) {
                digimon->defense += value;
                if (digimon->defense > max) {
                    digimon->defense = max;
                }
            }
            *after = digimon->defense;
            break;
        case FARM_EFFECT_SPIRIT:
            *before = digimon->spirit;
            if (digimon->spirit < max) {
                digimon->spirit += value;
                if (digimon->spirit > max) {
                    digimon->spirit = max;
                }
            }
            *after = digimon->spirit;
            break;
        case 15:
            *before = digimon->maxLevel;
            if (digimon->maxLevel < max) {
                digimon->maxLevel += value;
                if (digimon->maxLevel > max) {
                    digimon->maxLevel = max;
                }
            }
            *after = digimon->maxLevel;
            break;
        case FARM_EFFECT_SPEED:
            *before = digimon->speed;
            if (digimon->speed < max) {
                digimon->speed += value;
                if (digimon->speed > max) {
                    digimon->speed = max;
                }
            }
            *after = digimon->speed;
            break;
        case FARM_EFFECT_STRESS:
            *before = addDigimonUnk72(digimon->id, 0);
            *after  = addDigimonUnk72(digimon->id, value);
            break;
        case FARM_EFFECT_FRIENDSHIP:
            *before = addDigimonUnk70(digimon->id, 0);
            *after  = addDigimonUnk70(digimon->id, value);
            break;
        case FARM_EFFECT_BITS:
            addMoney(value);
            break;
        case 38:
            digimon->maxHp -= digimon->maxHp * value / 100;
            digimon->hp = digimon->maxHp;
            digimon->maxMp -= digimon->maxMp * value / 100;
            digimon->mp = digimon->maxMp;
            digimon->attack -= digimon->attack * value / 100;
            digimon->defense -= digimon->defense * value / 100;
            digimon->spirit -= digimon->spirit * value / 100;
            digimon->speed -= digimon->speed * value / 100;
            break;
        case FARM_EFFECT_FOOD:
            addFood(value);
            break;
        case 29:
            *before = digimon->history.resistances[3];
            digimon->history.resistances[3] += value;
            if (digimon->history.resistances[3] > STAT_CAP) {
                digimon->history.resistances[3] = STAT_CAP;
            }
            *after = digimon->history.resistances[3];
            break;
        case 30:
            *before = digimon->history.resistances[6];
            digimon->history.resistances[6] += value;
            if (digimon->history.resistances[6] > STAT_CAP) {
                digimon->history.resistances[6] = STAT_CAP;
            }
            *after = digimon->history.resistances[6];
            break;
        case 31:
            *before = digimon->history.resistances[4];
            digimon->history.resistances[4] += value;
            if (digimon->history.resistances[4] > STAT_CAP) {
                digimon->history.resistances[4] = STAT_CAP;
            }
            *after = digimon->history.resistances[4];
            break;
        case 32:
            *before = digimon->history.resistances[5];
            digimon->history.resistances[5] += value;
            if (digimon->history.resistances[5] > STAT_CAP) {
                digimon->history.resistances[5] = STAT_CAP;
            }
            *after = digimon->history.resistances[5];
            break;
        case 33:
            *before = digimon->history.resistances[2];
            digimon->history.resistances[2] += value;
            if (digimon->history.resistances[2] > STAT_CAP) {
                digimon->history.resistances[2] = STAT_CAP;
            }
            *after = digimon->history.resistances[2];
            break;
        case 34:
            *before = digimon->history.resistances[1];
            digimon->history.resistances[1] += value;
            if (digimon->history.resistances[1] > STAT_CAP) {
                digimon->history.resistances[1] = STAT_CAP;
            }
            *after = digimon->history.resistances[1];
            break;
        case 35:
            *before = digimon->history.resistances[0];
            digimon->history.resistances[0] += value;
            if (digimon->history.resistances[0] > STAT_CAP) {
                digimon->history.resistances[0] = STAT_CAP;
            }
            *after = digimon->history.resistances[0];
            break;
    }
    level = digimon->level;
    digimon->level += (s16) gainExp(digimon, data_ov005_022a1ddc);
    recordHighestLevel();
    addLevelUpScore(level, digimon->level);
}

/* Makes the goods' icon at (x, y) and its back sprite, and the marks over
 * the farm's digimon. */
void createFarmGoodsIcon(s32 kind, s16 x, s16 y) {
    struct FarmTask *task = findTask(FARM_TASK_ID);
    s32 i;

    if (task == NULL) {
        return;
    }
    freeFarmGoodsIcon();
    task->icon  = createLoopingMainSprite((u16) (kind + 0x18F), x, y, 0, 0, 0, 0, 0);
    task->iconX = x;
    task->iconY = y;
    task->unk3A = createLoopingMainSprite(0x1C4, 0x3E7, 0x3E7, 1, 0, 0xC0, 3, 0);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        task->marks[i] = 0xFFFF;
        if (data_ov005_022a1d9c[i] != 0) {
            task->marks[i] = createLoopingMainSprite(0x1F4, 0x3E7, 0x3E7, 4, 0, 0x40, 1,
                                                     (getDigimonStatusBitsById(data_ov005_022a1d9c[i]) & 8) ? 1 : 0);
        }
    }
}

/* The sprite of the goods' icon, 0xFFFF for none. */
u16 getFarmGoodsIcon(void) {
    struct FarmTask *task = findTask(FARM_TASK_ID);

    if (task == NULL) {
        return 0xFFFF;
    }
    return task->icon;
}

/* Frees the goods' icon and the marks over the farm's digimon. */
void freeFarmGoodsIcon(void) {
    struct FarmTask *task = findTask(FARM_TASK_ID);
    s32 i;

    if (task == NULL) {
        return;
    }
    if (task->icon == 0xFFFF) {
        return;
    }
    freeSubSprite(task->icon);
    task->icon = 0xFFFF;
    freeSubSprite(task->unk3A);
    task->unk3A = 0xFFFF;
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (task->marks[i] != 0xFFFF) {
            freeSubSprite(task->marks[i]);
            task->marks[i] = 0xFFFF;
        }
    }
}
