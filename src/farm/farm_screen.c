#define FARM_SCREEN_SOURCE
#include "farm/farm_screen.h"
/* getOtherDsDigimonStatus is declared void, though the binary uses the value its call
 * leaves in r0 (getDigimonStatusBits's). */
#define getOtherDsDigimonStatus func_02095798_void
#include "engine/script/interpreter.h"
#undef getOtherDsDigimonStatus
s32 getOtherDsDigimonStatus(s32 id);
#include "eggs/egg_hatch.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/script/cmd_core.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/effects.h"
#include "farm/events.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_task.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/open_pick_farm.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_walk.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_state.h"
#include "nitro/g2.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

s32 canDigivolve(struct Digimon *digimon);

/* The task startFarmScreenEventForItem starts and tickFarmScreenEventTask runs: an event
 * of a farm, running its script on one of its digimon or goods. */
struct FarmScreenEvent {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s16 wait;
    /* 0x22 */ s16 unk22; /* the goods data index / 3 */
    /* 0x24 */ u8 thread;
    /* 0x25 */ u8 unk25[3];
    /* 0x28 */ s32 owner; /* the farm screen task's id */
    /* 0x2C */ s32 farm;
    /* 0x30 */ s32 digimon;
    /* 0x34 */ s32 item;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s16 fade;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s32 after;
    /* 0x44 */ s32 before;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ u16 actor; /* 0xFFFF for none */
    /* 0x4C */ u8 unk4C[0xC4];
};

/* Shows the event's name, chance and value in the panel's window. */
void drawFarmEventInfo(s32 index) {
    struct Window *window;
    struct FarmEventData *event;
    s16 eventIndex;
    u16 text[16];

    window     = (struct Window *) getWindow(data_021e5c8c);
    event      = (struct FarmEventData *) &FARM_EVENTS[index];
    eventIndex = (s16) index;
    drawWindowText(data_021e5c8c, 5, 2, 8, 2, getFarmEventName(eventIndex), 0, 2, 0);
    drawWindowText(data_021e5c8c, 2, 4, 0xB, 6, getFarmEventDescription(eventIndex), 0x10, 2, 0);
    formatNumber(event->effects[0].chance, 3, text, 2);
    drawWindowText(data_021e5c8c, 8, 0xA, 5, 2, text, 0x52, 2, 8);
    formatSignedNumberText(event->unk0, 4, text);
    drawWindowText(data_021e5c8c, 8, 0xC, 5, 2, text, 0x5C, 2, 8);
    createWindowSprite((u16) (index + 0x18F), (s16) ((window->x + 3) * 8 - 4), (s16) ((window->y + 4) * 8 - 0x10), 0, 0, 0x80,
                       2, 0, data_021e5c8c, 0);
}

/* Closes the window of openFarmEventInfo. */
void closeFarmEventInfo(void) {
    closeWindowAndClear(&data_021e5c8c);
    freeTextBank();
}

/* Sets up the main map of the farm in a slot and shuffles its actors. */
void setupMainFarmMap(u16 slot, s16 x, s16 y) {
    struct FarmKind *kind;
    struct Farm *farm;
    s32 i;
    u16 indexA;
    u16 indexB;
    s8 temp;

    data_ov005_022a1d04 = 0;
    data_ov005_022a1d2c = getFarmId((s8) slot);
    loadMainMap(getFarmLayoutIndex((s16) slot), x, y);
    scrollMainMapTo(x, y, -1);
    startMainMapScrollEffects();
    farm = getFarmById(data_ov005_022a1d2c);
    kind = getFarmKindById(data_ov005_022a1d2c);
    for (i = 0; i < 8; i++) {
        data_ov005_022a1d34[i] = i;
    }
    for (i = 0; i < 16; i++) {
        /* match depends on the casts: they zero-extend getRandom's u16 result. */
        indexA                      = (s32) getRandom(kind->capacity[farm->capacityLevel - 1]);
        indexB                      = (s32) getRandom(kind->capacity[farm->capacityLevel - 1]);
        temp                        = data_ov005_022a1d34[indexB];
        data_ov005_022a1d34[indexB] = data_ov005_022a1d34[indexA];
        data_ov005_022a1d34[indexA] = temp;
    }
}

/* Loads the layout of the farm in a slot and shuffles its actors. */
void setupSubFarmMap(u16 slot, s16 x, s16 y) {
    struct FarmKind *kind;
    struct Farm *farm;
    s32 i;
    u16 indexA;
    u16 indexB;
    s8 temp;

    data_ov005_022a1d00 = 0;
    data_ov005_022a1d0c = getFarmId((s8) slot);
    loadSubMap((u16) getFarmLayoutIndex((s16) slot), x, y);
    scrollSubMapTo(x, y, -1);
    startSubMapScrollEffects();
    farm = getFarmById(data_ov005_022a1d0c);
    kind = getFarmKindById(data_ov005_022a1d0c);
    for (i = 0; i < 8; i++) {
        data_021e5cd0[i] = i;
    }
    for (i = 0; i < 16; i++) {
        /* match depends on the casts: they zero-extend getRandom's u16 result. */
        indexA                = (s32) getRandom(kind->capacity[farm->capacityLevel - 1]);
        indexB                = (s32) getRandom(kind->capacity[farm->capacityLevel - 1]);
        temp                  = data_021e5cd0[indexB];
        data_021e5cd0[indexB] = data_021e5cd0[indexA];
        data_021e5cd0[indexA] = temp;
    }
}

/* Applies the farm's daily growth rates to a digimon's daily EXP. */
void applyFarmGrowthRatesToExp(s32 *exp, s32 id, s32 digimon, s32 *rates) {
    struct Farm *farm;
    struct Digimon *record;
    s32 i;

    farm = getFarmById(id);
    getFarmKind(farm->kind);
    record = getDigimon(digimon);
    for (i = 0; i < 9; i++) {
        exp[i] = 0;
    }
    getFarmDailyExp(exp, id);
    for (i = 0; i < 9; i++) {
        exp[i] = exp[i] * rates[record->unk1A] / 100;
        if (exp[i] > 99999) {
            exp[i] = 99999;
        }
        if (exp[i] < 0) {
            exp[i] = 0;
        }
    }
}

/* The daily EXP of the farm's digimon types: the kind's base and its goods'
 * EXP effects; returns their sum. */
s32 getFarmDailyExp(s32 *exp, s32 id) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmGoodsData *goods;
    struct FarmEffect *effect;
    s32 i;
    s32 total;

    farm = getFarmById(id);
    kind = getFarmKind(farm->kind);
    for (i = 0; i < 9; i++) {
        exp[i] = 0;
    }
    switch (kind->expType) {
        case 1:
            exp[0] = kind->exp[farm->expLevel - 1];
            break;
        case 2:
            exp[1] = kind->exp[farm->expLevel - 1];
            break;
        case 3:
            exp[2] = kind->exp[farm->expLevel - 1];
            break;
        case 4:
            exp[3] = kind->exp[farm->expLevel - 1];
            break;
        case 5:
            exp[4] = kind->exp[farm->expLevel - 1];
            break;
        case 6:
            exp[5] = kind->exp[farm->expLevel - 1];
            break;
        case 7:
            exp[6] = kind->exp[farm->expLevel - 1];
            break;
        case 8:
            exp[7] = kind->exp[farm->expLevel - 1];
            break;
        case 9:
            exp[0] = kind->exp[farm->expLevel - 1];
            exp[1] = kind->exp[farm->expLevel - 1];
            exp[2] = kind->exp[farm->expLevel - 1];
            exp[3] = kind->exp[farm->expLevel - 1];
            exp[4] = kind->exp[farm->expLevel - 1];
            exp[5] = kind->exp[farm->expLevel - 1];
            exp[6] = kind->exp[farm->expLevel - 1];
            exp[7] = kind->exp[farm->expLevel - 1];
            break;
    }
    for (i = 0; i < FARM_SLOT_COUNT && farm->goods[i] != 0; i++) {
        goods  = getFarmGoodsDataForId(farm->goods[i]);
        effect = &goods->effects[0];
        switch (effect->kind) {
            case FARM_EFFECT_EXP_DRAGON:
                exp[0] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_BEAST:
                exp[1] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_AQUAN:
                exp[2] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_BIRD:
                exp[3] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_INSECT:
                exp[4] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_MACHINE:
                exp[5] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_DARK:
                exp[6] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_HOLY:
                exp[7] += rollFarmEffect(effect);
                break;
            case FARM_EFFECT_EXP_ALL:
                exp[0] += rollFarmEffect(effect);
                exp[1] += rollFarmEffect(effect);
                exp[2] += rollFarmEffect(effect);
                exp[3] += rollFarmEffect(effect);
                exp[4] += rollFarmEffect(effect);
                exp[5] += rollFarmEffect(effect);
                exp[6] += rollFarmEffect(effect);
                exp[7] += rollFarmEffect(effect);
                break;
        }
    }
    total = 0;
    for (i = 0; i < 9; i++) {
        total += exp[i];
    }
    return total;
}

/* The effect's value if its chance comes up, else 0. */
s16 rollFarmEffect(struct FarmEffect *effect) {
    if (getRandom(100) < effect->chance) {
        return effect->value;
    }
    return 0;
}

/* Gives the digimon what the goods of its farm do. */
void giveFarmGoodsEffects(s32 id, s32 digimon) {
    struct Farm *farm = getFarmById(id);
    s32 i;

    for (i = 0; i < FARM_SLOT_COUNT && farm->goods[i] != 0; i++) {
        applyFarmGoodsEffect(digimon, id, farm->goods[i]);
    }
}

/* Gives a goods' effect to a digimon: its stat boosts or its stress or
 * friendship, if its chance comes up. */
void applyFarmGoodsEffect(s32 digimon, s32 id, s32 item) {
    struct Digimon *record;
    struct FarmGoodsData *data;
    struct FarmEffect *effect;
    s32 rates[9];

    record = getDigimon(digimon);
    data   = getFarmGoodsDataForId(item);
    computeFarmGrowthRates(rates, id);
    effect = &data->effects[0];
    if (!rollFarmEffectChance(effect->chance, (s8) record->unk1A, rates)) {
        return;
    }
    switch (effect->kind) {
        case FARM_EFFECT_HP:
            if (record->maxHp < effect->max) {
                record->maxHp += effect->value;
                if (record->maxHp > effect->max) {
                    record->maxHp = effect->max;
                }
                if (record->maxHp < 1) {
                    record->maxHp = 1;
                }
                record->hp = record->maxHp;
            }
            break;
        case FARM_EFFECT_MP:
            if (record->maxMp < effect->max) {
                record->maxMp += effect->value;
                if (record->maxMp > effect->max) {
                    record->maxMp = effect->max;
                }
                if (record->maxMp < 1) {
                    record->maxMp = 1;
                }
                record->mp = record->maxMp;
            }
            break;
        case FARM_EFFECT_ATTACK:
            if (record->attack < effect->max) {
                record->attack += effect->value;
                if (record->attack > effect->max) {
                    record->attack = effect->max;
                }
                if (record->attack < 1) {
                    record->attack = 1;
                }
            }
            break;
        case FARM_EFFECT_DEFENSE:
            if (record->defense < effect->max) {
                record->defense += effect->value;
                if (record->defense > effect->max) {
                    record->defense = effect->max;
                }
                if (record->defense < 1) {
                    record->defense = 1;
                }
            }
            break;
        case FARM_EFFECT_SPIRIT:
            if (record->spirit < effect->max) {
                record->spirit += effect->value;
                if (record->spirit > effect->max) {
                    record->spirit = effect->max;
                }
                if (record->spirit < 1) {
                    record->spirit = 1;
                }
            }
            break;
        case 15:
            if (record->maxLevel < effect->max) {
                record->maxLevel += effect->value;
                if (record->maxLevel > effect->max) {
                    record->maxLevel = effect->max;
                }
                if (record->maxLevel < 1) {
                    record->maxLevel = 1;
                }
            }
            break;
        case FARM_EFFECT_SPEED:
            if (record->speed < effect->max) {
                record->speed += effect->value;
                if (record->speed > effect->max) {
                    record->speed = effect->max;
                }
                if (record->speed < 1) {
                    record->speed = 1;
                }
            }
            break;
        case FARM_EFFECT_STRESS:
            addDigimonUnk72(digimon, effect->value);
            break;
        case FARM_EFFECT_FRIENDSHIP:
            if (addDigimonUnk70(digimon, effect->value) < 1) {
                addDigimonUnk70(digimon, 1);
            }
            break;
    }
}

/* Whether rollFarmEffectChance's chance comes up for the digimon's type. */
s32 rollFarmEffectChance(s32 chance, s32 type, s32 *rates) {
    s32 threshold;

    if (chance == 100) {
        return 1;
    }
    threshold = chance * (rates[type] + 400) / 500;
    return getRandom(100) < threshold;
}

/* The farm value of a digimon: its type's growth rate of its farm. */
s32 getDigimonFarmValue(s32 id) {
    struct Digimon *record;
    s32 rates[9];
    s32 farmId;

    if (id == 0) {
        return 0;
    }
    record = getDigimon(id);
    farmId = getDigimonFarmId(id);
    if (farmId == 0) {
        return 0;
    }
    computeFarmGrowthRates(rates, farmId);
    return rates[record->unk1A];
}

/* Adds to the growth rates of the 8 types of digimon (see
 * computeFarmGrowthRates) what the goods of getDigimonItem's entries of the farm
 * add: FARM_EFFECT_GROWTH_DRAGON to FARM_EFFECT_GROWTH_HOLY to one type each,
 * FARM_EFFECT_GROWTH_ALL to the 8. */
void addFarmItemGrowthRates(s32 *rates, struct Farm *farm) {
    s32 i;
    struct DigimonItem *entry;
    struct FarmGoodsData *data;
    struct FarmEffect *effect;

    for (i = 0; i < 8; i++) {
        entry = getDigimonItem(i);
        if (entry == NULL) {
            return;
        }
        if (entry->owner != farm->id) {
            continue;
        }
        data   = getFarmGoodsData(entry->item);
        effect = &data->effects[0];
        switch (effect->kind) {
            case FARM_EFFECT_GROWTH_DRAGON:
                addFarmGrowthRate(0, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_BEAST:
                addFarmGrowthRate(1, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_AQUAN:
                addFarmGrowthRate(2, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_BIRD:
                addFarmGrowthRate(3, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_INSECT:
                addFarmGrowthRate(4, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_MACHINE:
                addFarmGrowthRate(5, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_DARK:
                addFarmGrowthRate(6, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_HOLY:
                addFarmGrowthRate(7, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_ALL:
                addFarmGrowthRate(0, effect->value, rates);
                addFarmGrowthRate(1, effect->value, rates);
                addFarmGrowthRate(2, effect->value, rates);
                addFarmGrowthRate(3, effect->value, rates);
                addFarmGrowthRate(4, effect->value, rates);
                addFarmGrowthRate(5, effect->value, rates);
                addFarmGrowthRate(6, effect->value, rates);
                addFarmGrowthRate(7, effect->value, rates);
                break;
        }
    }
}

/* The growth rates of the 8 digimon types of the farm: its kind's base
 * rates, the goods' growth effects, and the farm's bonus. */
void computeFarmGrowthRates(s32 *rates, s32 id) {
    struct Farm *farm;
    struct FarmKind *kind;
    struct FarmGoodsData *data;
    struct FarmEffect *effect;
    s32 i;
    s32 bonus;

    farm = getFarmById(id);
    kind = getFarmKind(farm->kind);
    for (i = 0; i < 9; i++) {
        /* unk0 is signed in the binary; the shared struct has it unsigned. */
        rates[i] = ((s16 *) kind->unk0)[i];
    }
    for (i = 0; i < FARM_SLOT_COUNT && farm->goods[i] != 0; i++) {
        data   = getFarmGoodsDataForId(farm->goods[i]);
        effect = &data->effects[0];
        switch (effect->kind) {
            case FARM_EFFECT_GROWTH_DRAGON:
                addFarmGrowthRate(0, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_BEAST:
                addFarmGrowthRate(1, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_AQUAN:
                addFarmGrowthRate(2, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_BIRD:
                addFarmGrowthRate(3, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_INSECT:
                addFarmGrowthRate(4, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_MACHINE:
                addFarmGrowthRate(5, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_DARK:
                addFarmGrowthRate(6, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_HOLY:
                addFarmGrowthRate(7, effect->value, rates);
                break;
            case FARM_EFFECT_GROWTH_ALL:
                addFarmGrowthRate(0, effect->value, rates);
                addFarmGrowthRate(1, effect->value, rates);
                addFarmGrowthRate(2, effect->value, rates);
                addFarmGrowthRate(3, effect->value, rates);
                addFarmGrowthRate(4, effect->value, rates);
                addFarmGrowthRate(5, effect->value, rates);
                addFarmGrowthRate(6, effect->value, rates);
                addFarmGrowthRate(7, effect->value, rates);
                break;
        }
    }
    addFarmItemGrowthRates(rates, farm);
    if (!isFoodSufficient()) {
        for (i = 0; i < 9; i++) {
            rates[i] -= 0x14;
            if (rates[i] < 0) {
                rates[i] = 0;
            }
        }
    }
    bonus = countFarmDigimonWithStatusBit1(id) * 0x28;
    for (i = 0; i < 9; i++) {
        rates[i] += bonus;
    }
}

/* Adds amount to a growth rate, up to 999. */
void addFarmGrowthRate(s32 type, s8 amount, s32 *rates) {
    rates[type] += amount;
    if (rates[type] > 999) {
        rates[type] = 999;
    }
}

/* The food the farm's digimon eat in a day, FOOD_PER_STAGE's amount for
 * each one's stage, leaving out the ones with bit 2 or 4 of getDigimonStatusBits;
 * up to 99999. */
s32 getFarmFoodConsumed(s32 id) {
    struct Farm *farm;
    s32 i;
    s32 total;
    struct Digimon *digimon;

    farm  = getFarmById(id);
    total = 0;
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (farm->digimon[i] != 0) {
            digimon = getDigimon(farm->digimon[i]);
            if (!(getDigimonStatusBits(digimon) & 0x14)) {
                total += FOOD_PER_STAGE[digimon->stage];
            }
        }
    }
    if (total > 99999) {
        total = 99999;
    }
    if (total < 0) {
        total = 0;
    }
    return total;
}

/* The food the digimon of all the farms eat in a day, up to 999999. */
s32 getFoodConsumed(void) {
    s32 i;
    s32 total;
    s32 id;

    for (i = 0, total = 0; i < FARM_COUNT; i++) {
        id = getFarmIdAt(i);
        if (id == 0) {
            break;
        }
        total += getFarmFoodConsumed(id);
    }
    if (total < 0) {
        total = 0;
    }
    if (total > 999999) {
        total = 999999;
    }
    return total;
}

/* The food the farm gathers in a day, within 0 and 999999. */
s32 getFarmFoodProduced(s32 id) {
    s32 food = rollFarmFoodProduced(id);

    if (food > 999999) {
        food = 999999;
    }
    if (food < 0) {
        food = 0;
    }
    return food;
}

/* The food all the farms gather in a day. */
s32 getFoodProduced(void) {
    s32 i;
    s32 total;
    s32 id;

    for (i = 0, total = 0; i < FARM_COUNT; i++) {
        id = getFarmIdAt(i);
        if (id == 0) {
            break;
        }
        total += getFarmFoodProduced(id);
    }
    return total;
}

/* The food the farm gathers in a day, with the goods' effects and the
 * farm's daily food. */
s32 rollFarmFoodProduced(s32 id) {
    struct Farm *farm;
    struct FarmKind *kind;
    s32 i;
    s32 food;
    struct FarmGoodsData *data;
    struct FarmEffect *effect;

    farm = getFarmById(id);
    kind = getFarmKind(farm->kind);
    food = kind->food[farm->foodLevel - 1];
    for (i = 0; i < FARM_SLOT_COUNT && farm->goods[i] != 0; i++) {
        if (id == -2) {
            data = getOtherFarmGoodsData(farm->goods[i]);
        } else {
            data = getFarmGoodsDataForId(farm->goods[i]);
        }
        effect = &data->effects[0];
        if (effect->kind == FARM_EFFECT_FOOD) {
            if (getRandom(100) < effect->chance) {
                food += effect->value;
            }
        }
    }
    return food;
}

/* Opens the screen of the farm, unless it is open. A farm day lasts 46080
 * frames, 12 minutes and 48 seconds. */
void openFarmScreen(s32 id) {
    struct FarmScreen *screen;

    if (FARM_SCREEN_TASK_ID != 0) {
        return;
    }
    clearMainScreenPalettesAndGraphics();
    screen              = createTask(&tickFarmScreen, 0x110);
    screen->state       = 0;
    screen->wait        = 0;
    screen->farm        = id;
    FARM_SCREEN_TASK_ID = getTaskId(screen);
    FARM_DAY_LENGTH     = 46080;
}

/* The farm screen's task: its setup, the actors and view, and its closing. */
void tickFarmScreen(void) {
    struct FarmScreen *screen;
    s32 i;
    s32 j;

    screen = (struct FarmScreen *) getCurrentTask();
    if (screen->wait > 0) {
        screen->wait--;
        return;
    }
    switch (screen->state) {
        case 0:
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                data_ov005_022a1d7c[i] = 0;
                data_ov005_022a1d4c[i] = 0xFFFF;
                data_ov005_022a1d9c[i] = 0;
                FARM_DIGIMON_ACTORS[i] = 0xFFFF;
            }
            for (i = 0; i < FARM_SLOT_COUNT; i++) {
                for (j = 0; j < 2; j++) {
                    data_ov005_022a1dbc[i][j] = 0xFFFF;
                    data_ov005_022a1d5c[i][j] = 0xFFFF;
                }
            }
            setupDisplayModeScreens(1);
            lockMainPalettes();
            setMainWindowBackgrounds(0, 1);
            loadMainFontEntry(1, -1, 0xF);
            loadMainFontEntry(2, -1, 0xF);
            setupFarmScreen(screen);
            screen->unk32   = loadMainFontFileBgA(7, -1, 0xB);
            screen->gfxSlot = loadMainFontFileSlot(8, -1, 0xB);
            screen->unk34   = loadMainFontFileBgA(0x5E, -1, 0xD);
            setupFarmScreenWindow(screen);
            if (screen->farm == 0) {
                screen->state = 0x1F4;
                return;
            }
            unlockMainPalettes();
            shuffleFarmActors(screen);
            focusNextFarmActor(screen);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            /* fall through */
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            startMainMapScrollEffects();
            screen->state = 0x12C;
            break;
        case 0x12C:
            if (getGameFlag(0x66) != 0) {
                return;
            }
            if (isMainMapScrollDone()) {
                stopMainMapScroll();
                screen->wait = 0xC0;
                screen->state++;
                return;
            }
            tryStartFarmEvent(screen);
            break;
        case 0x12D:
            focusNextFarmActor(screen);
            screen->state = 0x12C;
            break;
        case 0x1F4:
            unlockMainPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 0x258:
            fadeOutMainPalette(0, 0x100, 0, 0, 8);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 8);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 8);
            screen->wait  = 4;
            screen->state = 0x2710;
            break;
        case 0x2BC:
            screen->state = 0x12C;
            screen->wait  = 8;
            break;
        case 0x2710:
            if (getGameFlag(0x66) != 0) {
                return;
            }
            closeWindow(screen->window);
            releaseGfxSlot(screen->unk32);
            releaseGfxSlot(screen->gfxSlot);
            releaseGfxSlot(screen->unk34);
            releaseMainGfxSlotsWithFile(1);
            releaseMainGfxSlotsWithFile(2);
            if (screen->farm != 0) {
                freeFarmDigimonMainActors();
                freeGoodsMainActors();
                freeMainSprites();
                endMainActorTask();
                stopMainMapTask();
            }
            screen->state++;
            break;
        case 0x2711:
            clearMainScreenPalettesAndGraphics();
            if (screen->timerTask != 0) {
                endTaskById(screen->timerTask);
            }
            endTask(screen);
            FARM_SCREEN_TASK_ID = 0;
            break;
        case 0x1F5:
            break;
    }
}

/* Runs the farm day: every frame that flags 0x5E, 0x66, 0x62 and 0x409 are
 * clear, the save's count goes up; flag 0x5E (an event is due) is set at every
 * eighth of the day and flag 0x62 (the day is over, setFarmDayOverFlag) once it is
 * full. */
void tickFarmDayTimer(void) {
    struct FarmDayTimer *timer = (struct FarmDayTimer *) getCurrentTask();
    struct Window *window;
    s32 limit;
    u32 frames;

    switch (timer->state) {
        case 0:
            /* getGfxSlot returns the slot's address as an s32 */
            window            = getWindow(timer->window);
            timer->paletteRow = ((struct GfxSlot *) getGfxSlot(window->gfxSlot))->palette;
            MIi_CpuCopy16(getMainPaletteBase((s16) (timer->paletteRow * 16)), timer->full, sizeof(timer->full));
            MIi_CpuCopy16(getMainPaletteBase((s16) ((timer->paletteRow + 1) * 16)), timer->empty, sizeof(timer->empty));
            timer->state = 300;
        case 300:
            if (getGameFlag(0x5E) == 0 && getGameFlag(0x66) == 0 && getGameFlag(0x62) == 0 && getGameFlag(0x409) == 0) {
                limit  = FARM_DAY_LENGTH;
                frames = SAVE->farmDayTimer;
                if (frames < limit) {
                    SAVE->farmDayTimer = ++frames;
                    if (frames % (limit / 8) == 0) {
                        setGameFlag(0x5E);
                    }
                } else {
                    SAVE->farmDayTimer = limit;
                    setFarmDayOverFlag();
                }
            }
            drawFarmDayTimerGauge(timer);
            break;
    }
}

/* Shows the farm timer's gauge in the window: the eighth part done so far. */
void drawFarmDayTimerGauge(struct FarmDayTimer *timer) {
    s32 eighths;
    s32 i;

    eighths = SAVE->farmDayTimer / (FARM_DAY_LENGTH / 8);
    MIi_CpuCopy16(timer->empty, timer->shown, sizeof(timer->shown));
    for (i = 0; i < eighths; i++) {
        timer->shown[8 + i] = timer->full[8 + i];
    }
    loadMainPalette((u16) (timer->paletteRow * 16), 0x10, (s32) timer->shown);
}

/* Starts an event of the farm when flag 0x5E calls for one, unless the day is
 * over (flag 0x62), flag 0x66 is set or a screen fades. The kind of event
 * pickFarmEventKind picks becomes a goods entry: farm goods at random, or
 * one of the events -0xFF to -0xF5, some by getSaveRankUnk3E34's level. */
void tryStartFarmEvent(struct FarmScreen *screen) {
    s32 digimon;
    s32 item;
    u8 level;

    getPadPressed();
    getPadHeld();
    if (getGameFlag(0x62) != 0) {
        return;
    }
    if (getGameFlag(0x66) != 0) {
        return;
    }
    if (isMainPaletteEffectRunning(-1) == 1) {
        return;
    }
    if (isSubPaletteEffectRunning(-1) == 1) {
        return;
    }
    if (getGameFlag(0x5E) == 0) {
        return;
    }
    level = getSaveRankUnk3E34();
    switch (pickFarmEventKind(screen->farm, &digimon)) {
        case -1:
            break;
        case 0:
            item          = pickFarmGoods(getFarmById(screen->farm));
            screen->unk36 = startFarmScreenEventForItem(screen->farm, item, digimon, getTaskId(screen));
            break;
        case 1:
            if (level > 2) {
                item = -0xFE;
            } else {
                item = -0xFF;
            }
            screen->unk36 = startFarmScreenEventForItem(screen->farm, item, digimon, getTaskId(screen));
            break;
        case 2:
            if (level > 2) {
                item = -0xFC;
            } else {
                item = -0xFD;
            }
            screen->unk36 = startFarmScreenEventForItem(screen->farm, item, digimon, getTaskId(screen));
            break;
        case 3:
            if (level > 3) {
                item = -0xF9;
            } else if (level > 1) {
                item = -0xFA;
            } else {
                item = -0xFB;
            }
            screen->unk36 = startFarmScreenEventForItem(screen->farm, item, digimon, getTaskId(screen));
            break;
        case 4:
            screen->unk36 = startFarmScreenEventForItem(screen->farm, -0xF7, digimon, getTaskId(screen));
            break;
        case 5:
            screen->unk36 = startFarmScreenEventForItem(screen->farm, -0xF6, digimon, getTaskId(screen));
            break;
        case 6:
            screen->unk36 = startFarmScreenEventForItem(screen->farm, -0xF5, digimon, getTaskId(screen));
            break;
    }
    clearGameFlag(0x3F3);
    clearGameFlag(0x5E);
    if (getGameFlag(0x5F) != 0) {
        setGameFlag(0x3F3);
        return;
    }
    clearGameFlag(0x3F3);
}

/* Starts an event's task for an item on a digimon: its chances and the
 * goods effect it applies to the digimon. */
u16 startFarmScreenEventForItem(s32 id, s32 item, s32 digimon, s32 owner) {
    struct FarmScreenEvent *task;
    struct Digimon *record;
    struct FarmGoodsData *data;
    s32 rates[9];
    s16 roll;
    s16 applied;
    s16 goodsData;
    u16 taskId;

    record = getDigimon(digimon);
    data   = getFarmGoodsDataForId(item);
    computeFarmGrowthRates(rates, id);
    roll = (s16) rollFarmEffectChance(data->effects[0].chance, (s8) record->unk1A, rates);
    if (item == -0xF5) {
        applied = (s16) (roll ^ 1);
    } else {
        applied = roll;
    }
    task          = createTask(&tickFarmScreenEventTask, 0x110);
    task->state   = 0;
    task->wait    = 0;
    task->owner   = owner;
    task->farm    = id;
    task->digimon = digimon;
    task->item    = item;
    task->unk38   = applied;
    task->unk3A   = roll;
    taskId        = (u16) getTaskId(task);
    goodsData     = getFarmGoodsDataById(item);
    addDigimonItem(task->farm, digimon, goodsData, (u8) roll);
    if (applied != 0) {
        applyGoodsEffect((struct Digimon *) getDigimon(digimon), &task->after, &task->before, item);
    }
    setGameFlag(0x66);
    stopMainMapScroll();
    return taskId;
}

/* Picks an event kind for the farm and the digimon that goes through it:
 * 4 the first time a farm's goods are picked, 5 a digimon with flags 4,
 * 6 one with flags 8, and 0 to 3 from the table of the farmer's goods. */
s32 pickFarmEventKind(s32 id, s32 *digimon) {
    s8 place;
    s32 count;
    s8 roll;
    s8 sum;
    const s8 *row;
    s32 i;

    if (id == 0) {
        return -1;
    }
    place    = getFarmPlaceById(id);
    *digimon = pickRandomActiveFarmDigimonId(id, 0x8);
    if (*digimon != 0) {
        setDigimonFlags(*digimon, 0x1000);
        return 6;
    }
    *digimon = pickRandomActiveFarmDigimonId(id, 0x4);
    if (*digimon != 0) {
        setDigimonFlags(*digimon, 0x1000);
        return 5;
    }
    *digimon = pickRandomActiveFarmDigimon(data_ov005_022a1d7c, 8);
    if (*digimon == 0) {
        return -1;
    }
    if (getGameFlag(place + 0x44C) == 0 && isFoodSufficient() == 0) {
        setGameFlag(place + 0x44C);
        return 4;
    }
    count = countFarmGoods(id);
    roll  = (s8) (getRandom(10000) / 100);
    row   = data_ov005_02295090[count];
    i     = 0;
    sum   = 0;
    for (;;) {
        sum = (s8) (sum + *row);
        if (roll < sum) {
            break;
        }
        row++;
        i++;
    }
    if (i > 3) {
        return -1;
    }
    return i;
}

/* Picks one of the farm's digimon not busy with another event, at random. */
s32 pickRandomActiveFarmDigimon(s32 *digimon, s32 count) {
    s32 valid[40];
    struct Digimon *record;
    s32 i;
    s32 n;
    s32 roll;

    i = 0;
    n = 0;
    for (; i < count; i++) {
        if (digimon[i] != 0) {
            record = getDigimon(digimon[i]);
            if ((getDigimonStatusBits(record) & 0x14) == 0) {
                valid[n] = digimon[i];
                n++;
            }
        }
    }
    if (n == 0) {
        return 0;
    }
    roll = getRandom((u16) (n * 100)) / 100;
    return valid[roll];
}

/* The goods of the farm, picked at random. */
s32 pickFarmGoods(struct Farm *farm) {
    s32 roll = getRandom((u16) (countFarmGoods(farm->id) * 100));

    return farm->goods[roll / 100];
}

/* The event task's per-frame update: starts the event's script, shows its
 * message, plays its effect and blends the screen back in. */
void tickFarmScreenEventTask(void) {
    struct FarmScreenEvent *task;
    struct Farm *farm;
    struct FarmLayout *layout;
    struct FarmGoods *goods;
    struct FarmScreen *screen;
    struct Window *window;
    struct FarmGoodsData *goodsData;
    struct FarmEffect *effect;
    s32 i;
    s32 slot;
    s32 pos;
    s32 rowIndex;
    s32 variant;
    u16 actor1;
    u16 actor2;
    u16 script;
    s16 stage;
    s16 roll;
    u8 thread;

    task   = (struct FarmScreenEvent *) getCurrentTask();
    farm   = getFarmById(task->farm);
    layout = getFarmLayoutById(task->farm);
    goods  = findFarmGoods(task->item);
    screen = findTask(task->owner);
    window = (struct Window *) getWindow(screen->window);
    switch (task->state) {
        case 0:
            task->actor = 0xFFFF;
            setMainSpritePos(window->sprites[0], 0x4E6, 0xC);
            freeFarmDigimonMainActors();
            task->fade = 0x23;
            task->state++;
            break;
        case 1:
            task->fade -= 2;
            if (task->fade < 1) {
                task->fade  = 0;
                task->state = 0x1F4;
            }
            setFarmBlendPercent(task->fade);
            break;
        case 0x1F4:
            fillFarmScreenWindow(screen->window);
            stage       = getFarmGoodsDataById(task->item);
            slot        = findGoodsInFarm(task->farm, task->item);
            task->unk22 = (s16) (stage / 3);
            if (task->unk22 < 0x53) {
                rowIndex = goods->unkC;
                pos      = rowIndex;
                actor1   = data_ov005_022a1dbc[slot][0];
                actor2   = data_ov005_022a1dbc[slot][1];
            } else {
                rowIndex    = 0;
                pos         = 8;
                task->actor = (u16) createSubActorInFreeSlot(0x1B4, layout->unk44[0], layout->unk44[1], 0x28);
                actor1      = task->actor;
                actor2      = 0xFFFF;
            }
            variant      = data_ov005_022953b4[task->unk22].variant;
            script       = data_ov005_02295270[farm->kind * 9 + rowIndex][variant];
            thread       = startEventScript(script);
            task->thread = thread;
            setScriptThreadVar(task->thread, 0, layout->goodsPos[pos][0]);
            setScriptThreadVar(task->thread, 1, layout->goodsPos[pos][1]);
            setScriptThreadVar(task->thread, 2, (s16) actor1);
            setScriptThreadVar(task->thread, 3, (s16) actor2);
            setScriptThreadVar(task->thread, 4, (s16) (0x2710 + findDigimonIndex(task->digimon)));
            setScriptThreadVar(task->thread, 5, task->unk38);
            task->state++;
            break;
        case 0x1F5:
            if (getGameFlag(0x61) != 0) {
                task->state = 0x2BC;
                break;
            }
            if (isScriptThreadUsed(task->thread) == 0) {
                task->state = 0x258;
            }
            break;
        case 0x258:
            script = data_ov005_022953b4[task->unk22].script;
            slot   = findGoodsInFarm(task->farm, task->item);
            if (task->unk22 < 0x53) {
                pos    = goods->unkC;
                actor1 = data_ov005_022a1dbc[slot][0];
                actor2 = data_ov005_022a1dbc[slot][1];
            } else {
                actor1 = task->actor;
                actor2 = 0xFFFF;
                pos    = 8;
            }
            task->thread = startEventScript(script);
            setScriptThreadVar(task->thread, 0, layout->goodsPos[pos][0]);
            setScriptThreadVar(task->thread, 1, layout->goodsPos[pos][1]);
            setScriptThreadVar(task->thread, 2, (s16) actor1);
            setScriptThreadVar(task->thread, 3, (s16) actor2);
            setScriptThreadVar(task->thread, 4, (s16) (0x2710 + findDigimonIndex(task->digimon)));
            setScriptThreadVar(task->thread, 5, task->unk38);
            task->state++;
            break;
        case 0x259:
            if (getGameFlag(0x61) != 0) {
                task->state = 0x2BC;
                break;
            }
            if (isScriptThreadUsed(task->thread) == 0) {
                task->state++;
            }
            break;
        case 0x25A:
            if (getScriptGlobal(SCRIPT_GLOBAL(9)) == 2) {
                if (task->unk3A == 0) {
                    variant = 1;
                } else {
                    variant = 0;
                }
                stage = getFarmGoodsDataById(task->item);
                openMessage(getTableString((s32 *) data_ov005_0229953c, stage * 2 + variant), 0, 0xD, 8, 0x406);
                task->state++;
            } else {
                task->state = 0x2710;
            }
            break;
        case 0x25B:
            if (getMessageWindowResult() == 9999) {
                task->state = 0x2710;
                break;
            }
            if (getGameFlag(0x61) == 0) {
                break;
            }
            closeMessageWindow();
            task->state = 0x2710;
            break;
        case 0x2BC:
            endScriptThread(task->thread);
            if (data_021d8cbc != 0) {
                closeTextPictureTask((void *) data_021d8cbc);
                data_021d8cbc = 0;
            }
            closeMainTextBox();
            clearGameFlag(0x3F6);
            endMainActor(4);
            endMainActor(5);
            endMainActor(6);
            endMainActor(7);
            redrawFarmScreenWindow(screen->window);
            task->fade = 0x23;
            setFarmBlendPercent(task->fade);
            task->state = 0x2712;
            break;
        case 0x2710:
            redrawFarmScreenWindow(screen->window);
            task->fade = 0;
            setFarmBlendPercent(task->fade);
            task->state++;
            break;
        case 0x2711:
            task->fade += 4;
            if (task->fade > 0x23) {
                task->fade = 0x23;
                task->state++;
            }
            setFarmBlendPercent(task->fade);
            break;
        case 0x2712:
            if (task->actor != 0xFFFF) {
                endSubActor(task->actor);
            }
            createFarmDigimonMainActors(findFarmSlot(data_ov005_022a1d2c));
            shuffleFarmActors(screen);
            setMainSpritePos(window->sprites[0], 0xFF, 0xC);
            task->state++;
            break;
        case 0x2713:
            endTask(task);
            clearGameFlag(0x66);
            clearGameFlag(0x61);
            clearGameFlag(0x3F3);
            break;
    }
}

/* Sets the screen up for its farm: the map, the view and the actors. */
void setupFarmScreen(struct FarmScreen *screen) {
    u16 x;
    u16 y;

    if (screen->farm == 0) {
        return;
    }
    startMainMap();
    startMainActorTask();
    getFarmById(screen->farm);
    screen->slot  = findFarmSlot(screen->farm);
    screen->unk2C = getFarmLayoutIndex((s16) screen->slot);
    x             = getRandom(32);
    y             = getRandom(32);
    setupMainFarmMap(screen->slot, (s16) x * 8, (s16) y * 8);
    getMainMapView(NULL, NULL, &screen->unk2E, &screen->unk30);
    createGoodsMainActors(screen->slot);
    createFarmDigimonMainActors(screen->slot);
}

/* Sets the screen's window, window contents and day timer up. */
void setupFarmScreenWindow(struct FarmScreen *screen) {
    struct Farm *farm;
    struct WindowParams params;
    struct Window *window;
    struct Rect rect;
    struct FarmDayTimer *timer;

    farm            = getFarmById(screen->farm);
    params.flags    = 0;
    params.x        = 0;
    params.y        = 0;
    params.gfxSlot  = screen->gfxSlot;
    params.unk8     = 0;
    params.unkA     = 0;
    params.width    = 0x20;
    params.height   = 0x18;
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0x12;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    screen->window  = createWindow(&params);
    window          = (struct Window *) getWindow(screen->window);
    if (screen->farm == 0) {
        rect.x = 0x20;
        rect.y = 0;
    } else {
        rect.x = 0;
        rect.y = 0;
    }
    rect.width  = 0x20;
    rect.height = 0x18;
    drawWindowFrame24(screen->window, screen->unk32, rect, 0, 0);
    if (screen->farm != 0) {
        window->sprites[0] = createLoopingSubSprite(0x1C2, 0xFF, 0xC, 0xE, 0, 0x40, 1, 0);
        drawWindowTextBg2(screen->window, 0x15, 0x15, 9, 2, farm->name, 0, 0xB, 3, 2, 4);
        timer             = createTask(&tickFarmDayTimer, 0x125);
        timer->state      = 0;
        timer->wait       = 0;
        timer->window     = screen->window;
        screen->timerTask = getTaskId(timer);
    } else {
        screen->timerTask = 0;
    }
    redrawWindow(screen->window);
    setDefaultFarmBlend();
}

/* Writes the farm's name in the screen's window. */
void drawFarmName(void) {
    struct FarmScreen *screen;
    struct Farm *farm;

    if (FARM_SCREEN_TASK_ID == 0) {
        return;
    }
    screen = findTask(FARM_SCREEN_TASK_ID);
    if (screen->farm == 0) {
        return;
    }
    farm = getFarmById(screen->farm);
    drawWindowTextBg2(screen->window, 0x15, 0x15, 9, 2, farm->name, 0, 0xB, 3, 2, 0);
}

/* Fills the window's whole screen, 32 by 24 tiles, with its unk6 and redraws
 * it. */
void fillFarmScreenWindow(s32 index) {
    struct Window *window = getWindow(index);

    fillWindowMap20(index, 0, 0, 0x20, 0x18, window->unk6);
    redrawWindow(index);
}

/* Redraws the farm screen's window: fills it and lays the palette out. */
void redrawFarmScreenWindow(u8 window) {
    struct Window *w;
    struct Rect rect;

    w           = (struct Window *) getWindow(window);
    rect.x      = 0;
    rect.y      = 0;
    rect.width  = 0x20;
    rect.height = 0x18;
    drawWindowFrame20(window, w->gfxSlot, rect, 0, 0);
    redrawWindow(window);
    setDefaultFarmBlend();
}

/* Closes the farm screen. */
void closeFarmScreen(void) {
    struct FarmScreen *screen;

    if (FARM_SCREEN_TASK_ID == 0) {
        return;
    }
    screen        = findTask(FARM_SCREEN_TASK_ID);
    screen->state = 600;
    screen->wait  = 0;
}

/* The farm screen's task. */
struct FarmScreen *getFarmScreen(void) {
    return findTask(FARM_SCREEN_TASK_ID);
}

/* Blends BG1 over the rest at 35%. */
void setDefaultFarmBlend(void) {
    setFarmBlendPercent(35);
}

/* Blends BG1 over the rest, percent of it showing. */
void setFarmBlendPercent(s32 percent) {
    G2_SetBlendAlpha(2, 0x3C, percent * 31 / 100, (100 - percent) * 31 / 100);
}

/* Shuffles the screen's actors and starts the view at the first. */
void shuffleFarmActors(struct FarmScreen *screen) {
    s32 count;
    s32 i;
    u16 a;
    u16 b;
    u16 temp;

    count = 0;
    for (i = 0; i < FARM_SLOT_COUNT && data_ov005_022a1d4c[i] != 0xFFFF; i++) {
        screen->actors[count] = data_ov005_022a1d4c[i];
        count++;
    }
    for (i = 0; i < FARM_SLOT_COUNT && data_ov005_022a1dbc[i][0] != 0xFFFF; i++) {
        screen->actors[count] = data_ov005_022a1dbc[i][0];
        count++;
    }
    for (i = 0; i < count * 2; i++) {
        a                 = getRandom((u16) count);
        b                 = getRandom((u16) count);
        temp              = screen->actors[a];
        screen->actors[a] = screen->actors[b];
        screen->actors[b] = temp;
    }
    screen->actorCount = (s16) count;
    screen->actorIndex = 0;
}

/* Moves the view to the next actor, or somewhere at random if there is none. */
void focusNextFarmActor(struct FarmScreen *screen) {
    struct Actor *actor;

    if (screen->actorCount != 0) {
        if (screen->actorIndex >= screen->actorCount) {
            shuffleFarmActors(screen);
        }
        screen->actor = screen->actors[screen->actorIndex];
        actor         = getMainActor(screen->actor);
        scrollMainMapTo(actor->x - 0x80, actor->y - 0x60, 1);
        screen->actorIndex++;
        return;
    }
    scrollMainMapTo(getRandom(999), getRandom(999), 1);
}

/* Moves the day's timer `frames` frames forward, stopping at an eighth of
 * the day (flag 0x5E) or at its end (flag 0x62). */
void advanceFarmDayTimer(s32 frames) {
    s32 i;
    s32 limit;
    s32 step;

    if (countFarms() < 1) {
        return;
    }
    limit = FARM_DAY_LENGTH;
    step  = limit / 8;
    i     = 0;
    while (i < frames) {
        if (SAVE->farmDayTimer < limit) {
            if (SAVE->farmDayTimer % step == 0) {
                setGameFlag(0x5E);
                return;
            }
            SAVE->farmDayTimer++;
        } else {
            SAVE->farmDayTimer = limit;
            setFarmDayOverFlag();
            return;
        }
        i++;
    }
}

/* Places a goods of the farm in its first free slot. */
s32 addFarmGoodsToFarm(s32 slot, s32 id, s8 spot) {
    struct Farm *farm;
    struct FarmGoods *goods;
    s32 i;

    farm  = getFarm(slot);
    goods = findFarmGoods(id);
    getFarmGoodsData(goods->dataIndex);
    if (farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (farm->goods[i] == 0) {
            farm->goods[i] = id;
            break;
        }
    }
    if (i == FARM_SLOT_COUNT) {
        return 0;
    }
    goods->unk8 = farm->id;
    goods->unkC = spot;
    goods->unkE = 0;
    if (setFlagsOnOtherFarmDigimon(farm->id, 0, 0x40) != 0) {
        *(s32 *) farm->unk68 = goods->id;
    }
    return 1;
}

/* Takes a goods off its farm: frees its slot, puts the later ones forward
 * and clears the farm's active goods if it was that one. */
s32 removeFarmGoodsFromFarm(s32 id) {
    s32 j;
    s32 i;
    struct Farm *farm;
    struct FarmGoods *goods;
    s32 result;
    s32 temp;

    result = 0;
    for (i = 0; i < FARM_COUNT; i++) {
        farm = getFarm(i);
        if (farm->id == 0) {
            continue;
        }
        for (j = 0; j < FARM_SLOT_COUNT; j++) {
            if (farm->goods[j] == id) {
                break;
            }
        }
        if (j >= FARM_SLOT_COUNT) {
            continue;
        }
        farm->goods[j] = 0;
        goods          = findFarmGoods(id);
        goods->unk8    = 0;
        goods->unkE    = 0;
        for (; j < FARM_SLOT_COUNT - 1; j++) {
            temp               = farm->goods[j + 1];
            farm->goods[j + 1] = farm->goods[j];
            farm->goods[j]     = temp;
        }
        if (id == *(s32 *) farm->unk68) {
            clearFarmDigimonFlags(farm->id, 0x40);
            *(s32 *) farm->unk68 = 0;
        }
        result = 1;
        break;
    }
    return result;
}

/* Handles the touch screen and the pad on the farm's actors and goods: scrolls
 * the view, cycles the actors and goods with L and R, picks the actor under
 * the view and places the marks over the screen's actors. */
void handleFarmScreenInput(struct FarmTask *task, s32 flags) {
    /* match depends on the declaration order, the scroll/move initializer order,
     * the operand order of the pad boundary additions, the inverted scroll test
     * with viewY before viewX, and the goto over the second selection test. */
    struct FarmLayout *layout;
    u16 actor;
    union Fixed16 viewX;
    union Fixed16 viewY;
    struct Rect rect;
    s32 touchX;
    s32 touchY;
    s32 scrollX;
    s32 scrollY;
    u16 pressed;
    s32 moveX;
    s32 moveY;
    u16 held;
    s32 i;
    s32 next;
    s32 actorIndex;
    s32 goodsIndex;
    s32 selected;
    s32 value;

    held = getPadHeld();
    getPadFastRepeat();
    pressed    = getPadPressed();
    actorIndex = task->unk4C;
    goodsIndex = task->unk4E;
    if ((flags & 0x400) != 0) {
        layout = (struct FarmLayout *) getOtherDsFarmLayout(data_ov005_022a1d0c);
    } else {
        layout = getFarmLayoutById(data_ov005_022a1d0c);
    }
    getSubMapView(&viewX.value, &viewY.value, (u16 *) &task->unk2C[0], (u16 *) &task->unk2C[2]);
    task->unk28 = viewX.part.whole;
    task->unk2A = viewY.part.whole;
    moveY       = 0;
    moveX       = 0;
    scrollY     = 0;
    scrollX     = 0;
    if (getTouchHeld() != 0) {
        touchX = getTouchX();
        touchY = getTouchY();
        if ((flags & 0x40) == 0) {
            switch (touchX / 42) {
                case 0:
                    scrollX = -4;
                    break;
                case 1:
                    scrollX = -2;
                    break;
                case 4:
                    scrollX = 2;
                    break;
                case 5:
                case 6:
                    scrollX = 4;
                    break;
            }
            switch (touchY / 32) {
                case 0:
                    scrollY = -4;
                    break;
                case 1:
                    scrollY = -2;
                    break;
                case 4:
                    scrollY = 2;
                    break;
                case 5:
                case 6:
                    scrollY = 4;
                    break;
            }
        }
        if (touchX < 0x20) {
            touchX = 0x20;
        }
        if (touchX > 0xE0) {
            touchX = 0xE0;
        }
        task->iconX = (s16) ((task->iconX + touchX) / 2);
        if (touchY < 0x20) {
            touchY = 0x20;
        }
        if (touchY > 0xA8) {
            touchY = 0xA8;
        }
        task->iconY = (s16) ((task->iconY + touchY) / 2);
    } else if ((held & 0xF0) != 0) {
        if ((flags & 0x40) == 0) {
            s32 x = task->iconX;
            s32 y = task->iconY;
            if ((held & PAD_KEY_UP) != 0) {
                moveY = -3;
            } else if ((held & PAD_KEY_DOWN) != 0) {
                moveY = 3;
            }
            if ((held & PAD_KEY_LEFT) != 0) {
                moveX = -3;
            } else if ((held & PAD_KEY_RIGHT) != 0) {
                moveX = 3;
            }
            if (moveX < 0 && moveX + x < 0x40 && task->unk28 + moveX > 0) {
                scrollX = moveX;
                moveX   = 0;
            }
            if (moveX > 0 && moveX + x > 0xC0 && task->unk28 + 0x100 < ((s16 *) task->unk2C)[0] * 8) {
                scrollX = moveX;
                moveX   = 0;
            }
            if (moveY < 0 && moveY + y < 0x40 && task->unk2A + moveY > 0) {
                scrollY = moveY;
                moveY   = 0;
            }
            if (moveY > 0 && moveY + y > 0x80 && task->unk2A + 0xC0 < ((s16 *) task->unk2C)[1] * 8) {
                scrollY = moveY;
                moveY   = 0;
            }
            x = x + moveX;
            y = y + moveY;
            if (x < 0x20) {
                x = 0x20;
            }
            if (x > 0xE0) {
                x = 0xE0;
            }
            if (y < 0x20) {
                y = 0x20;
            }
            if (y > 0xA8) {
                y = 0xA8;
            }
            task->iconX = (s16) x;
            task->iconY = (s16) y;
        }
    } else if ((pressed & 0x100) != 0) {
        if ((flags & 0x100) != 0) {
            next = actorIndex + 1;
            for (i = 0; i < FARM_SLOT_COUNT; i++, next++) {
                if (next >= FARM_SLOT_COUNT) {
                    next = 0;
                }
                if (FARM_DIGIMON_ACTORS[next] == 0xFFFF) {
                    continue;
                }
                {
                    struct Actor *target = getSubActor(FARM_DIGIMON_ACTORS[next]);
                    scrollSubMapTo(target->x - 0x80, target->y - 0x60, -1);
                }
                task->unk4C = (s16) next;
                break;
            }
        } else if ((flags & 0x200) != 0) {
            next = goodsIndex + 1;
            for (i = 0; i < FARM_SLOT_COUNT; i++, next++) {
                if (next >= FARM_SLOT_COUNT) {
                    next = 0;
                }
                if (layout->goodsPos[next][0] == 0) {
                    continue;
                }
                scrollSubMapTo(layout->goodsPos[next][0] - 0x80, layout->goodsPos[next][1] - 0x80, -1);
                task->unk4E = (s16) next;
                break;
            }
        }
    } else if ((pressed & 0x200) != 0) {
        if ((flags & 0x100) != 0) {
            next = actorIndex - 1;
            for (i = 0; i < FARM_SLOT_COUNT; i++, next--) {
                if (next < 0) {
                    next = 7;
                }
                if (FARM_DIGIMON_ACTORS[next] == 0xFFFF) {
                    continue;
                }
                {
                    struct Actor *target = getSubActor(FARM_DIGIMON_ACTORS[next]);
                    scrollSubMapTo(target->x - 0x80, target->y - 0x60, -1);
                }
                task->unk4C = (s16) next;
                break;
            }
        } else if ((flags & 0x200) != 0) {
            next = goodsIndex - 1;
            for (i = 0; i < FARM_SLOT_COUNT; i++, next--) {
                if (next < 0) {
                    next = 7;
                }
                if (layout->goodsPos[next][0] == 0) {
                    continue;
                }
                scrollSubMapTo(layout->goodsPos[next][0] - 0x80, layout->goodsPos[next][1] - 0x80, -1);
                task->unk4E = (s16) next;
                break;
            }
        }
    }
    if ((pressed & 0x300) == 0) {
        viewY.part.whole = (s16) scrollY;
        viewX.part.whole = (s16) scrollX;
        viewX.part.frac  = 0;
        viewY.part.frac  = 0;
        scrollSubMap(viewX.part.whole, viewY.part.whole, 0x63);
    } else {
        playSound(0xD);
    }
    if ((flags & 0x4) != 0) {
        if (task->picked != -1) {
            resumeSubActorWander(FARM_DIGIMON_ACTORS[task->picked]);
            setSubSpritePos(task->unk3A, 999, 999);
            task->picked = -1;
        }
    } else {
        if ((flags & 0x80) == 0) {
            selected = findDigimonActorAtPoint(task->iconX, task->iconY);
            actor    = FARM_DIGIMON_ACTORS[selected];
        } else {
            selected = findGoodsActorAtPoint(task->iconX, task->iconY);
            actor    = data_ov005_022a1d5c[selected][0];
        }
        if (selected == -1) {
            if (task->picked != -1) {
                if ((flags & 0x80) == 0) {
                    actor = FARM_DIGIMON_ACTORS[task->picked];
                } else {
                    actor = data_ov005_022a1d5c[task->picked][0];
                }
                setSubSpritePos(task->unk3A, 999, 999);
                resumeSubActorWander(actor);
                task->picked = -1;
                goto selectedDone;
            }
        }
        if (selected != -1 && task->picked != selected) {
            resumeSubActorWander(FARM_DIGIMON_ACTORS[task->picked]);
            pauseSubActorWander(actor);
            task->picked = (s16) selected;
        }
    selectedDone:;
    }
    if (task->icon != 0xFFFF) {
        setSubSpritePos(task->icon, task->iconX, task->iconY);
    }
    if (task->unk3A != 0xFFFF && task->picked != -1 && (flags & 0x4) == 0) {
        struct Actor *pickedActor;

        pickedActor = getSubActor((u32) actor);
        setSubSpritePos(task->unk3A, (u16) (pickedActor->x - task->unk28), (u16) (pickedActor->y - task->unk2A));
        setSubSpriteUnk1D(task->unk3A, pickedActor->extra.unk2A);
    }
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        if (FARM_DIGIMON_ACTORS[i] == 0xFFFF) {
            continue;
        }
        /* The shared declaration is signed; the binary reads it unsigned. */
        if (((u16) data_ov005_022a1d00 & 1) != 0) {
            value = getOtherDsDigimonStatus(data_ov005_022a1d9c[i]);
        } else {
            value = getDigimonStatusBitsById(data_ov005_022a1d9c[i]);
        }
        if ((value & 0xA) != 0) {
            getSubActorRect(&rect, FARM_DIGIMON_ACTORS[i]);
            setSubSpritePos(task->marks[i], (u16) (rect.x + rect.width), (u16) rect.y);
            setSubSpriteAnim(task->marks[i], (value & 8) != 0 ? 1 : 0, -1);
        } else {
            setSubSpritePos(task->marks[i], 999, 999);
        }
    }
}

/* The rectangle of the digimon actor at index i, if the point is in it. */
s32 findDigimonActorAtPoint(s32 x, s32 y) {
    struct Rect rect;
    s32 i;
    s32 result;

    result = -1;
    for (i = 0; i < FARM_SLOT_COUNT && FARM_DIGIMON_ACTORS[i] != 0xFFFF; i++) {
        getSubActorRect(&rect, FARM_DIGIMON_ACTORS[i]);
        if (x >= rect.x && y >= rect.y && x < rect.x + rect.width && y < rect.y + rect.height) {
            result = i;
            break;
        }
    }
    return result;
}

/* The rectangle of the sub actor in row i of data_ov005_022a1d5c, if the
 * point is in it. */
s32 findGoodsActorAtPoint(s32 x, s32 y) {
    struct Rect rect;
    s32 i;
    s32 j;
    s32 result;

    result = -1;
    for (i = 0; result == -1 && i < FARM_SLOT_COUNT && data_ov005_022a1d5c[i][0] != 0xFFFF; i++) {
        for (j = 0; j < 2 && data_ov005_022a1d5c[i][j] != 0xFFFF; j++) {
            getSubActorRect(&rect, data_ov005_022a1d5c[i][j]);
            if (x >= rect.x && y >= rect.y && x < rect.x + rect.width && y < rect.y + rect.height) {
                result = i;
                break;
            }
        }
    }
    return result;
}

/* The event a digimon of the farm is due for: the text arguments it needs,
 * its set flags' event, or a random interaction of its kind. */
s16 pickFarmDigimonEvent(s32 digimon, s32 farm) {
    struct Digimon *record;
    struct Farm *group;
    s32 i;
    s16 event;

    record = getDigimon(digimon);
    group  = getFarmById(farm);
    for (i = 0; i < FARM_SLOT_COUNT; i++) {
        setTextArg((s16) i, getFarmText(5));
    }
    setTextArg(0, getTypeName(record->unk1A));
    setTextArg(1, getSpeciesShortName(record->species));
    setTextArg(2, getDigimonName(digimon));
    event = getFlaggedFarmEvent(farm, digimon);
    if (event != -1) {
        return event;
    }
    return pickFarmInteractionEvent(farm, digimon);
}

/* The event of a digimon of the farm by the flags it has: -1 if none, or
 * the event id (0x10 to 0x29). */
s16 pickFarmInteractionEvent(s32 farm, s32 digimon) {
    const struct FarmInteractionData *interaction;
    struct Digimon *record;
    u16 roll;
    s32 i;
    s32 value;
    s16 result;
    s32 hours;
    s32 minutes;

    getFarmById(farm);
    record      = getDigimon(digimon);
    interaction = &data_ov005_0229513c[record->unk1D];
    roll        = (s32) getRandom(((u16 *) interaction->unk4)[10]);
    i           = 0;
    while (1) {
        if (roll < ((u16 *) interaction->unk4)[i]) {
            break;
        }
        i++;
    }
    if ((u32) (i - 7) <= 2 && (record->flags & 0x400) != 0) {
        i = 0;
    }
    switch (i) {
        case 1:
            if (record->unk70 < 0x32) {
                result = 0x10;
            } else if (record->unk70 < 0x5A) {
                result = 0x11;
            } else {
                result = 0x12;
            }
            break;
        case 2:
            if (record->unk72 < 0x14) {
                result = 0x13;
            } else if (record->unk72 < 0x32) {
                result = 0x14;
            } else if (record->unk72 < 0x5A) {
                result = 0x15;
            } else {
                result = 0x16;
            }
            break;
        case 3: {
            s32 food;
            s32 consumed;

            food     = addFood(0) + getFoodProduced();
            consumed = getFoodConsumed();
            if (food < consumed) {
                result = 0x17;
            } else if (food > consumed * 2) {
                result = 0x19;
            } else {
                result = 0x18;
            }
            break;
        }
        case 4:
            value = SAVE->unk3E34;
            if (value == 5) {
                result = 0x1F;
            } else if (value == 4) {
                result = 0x1E;
            } else if (value == 3) {
                result = 0x1D;
            } else if (value == 2) {
                result = 0x1C;
            } else if (value == 1) {
                result = 0x1B;
            } else {
                result = 0x1A;
            }
            break;
        case 5:
            result = 0x20;
            getPlayTimeParts(&hours, &minutes, NULL);
            setNumberTextArg(0, hours, 2);
            setNumberTextArg(1, minutes, 2);
            break;
        case 6:
            result = 0x21;
            setNumberTextArg(0, countListedSpeciesFlags640(), 3);
            break;
        case 7:
            result = 0x22;
            break;
        case 8:
            switch (record->stage) {
                case 2:
                    result = 0x24;
                    break;
                case 3:
                case 5:
                    result = 0x25;
                    break;
                case 4:
                    result = 0x26;
                    break;
                default:
                    result = 0x23;
                    break;
            }
            break;
        case 9:
            result = 0x27;
            break;
        case 10:
            if (canDigivolve(record) != 0) {
                result = 0x28;
            } else {
                result = 0x29;
            }
            break;
        default:
            result = (s16) getRandom(0x10);
            break;
    }
    return result;
}

/* The event and its text arguments for a digimon's farm flags, or -1 for
 * none; an egg's hatch state comes first. */
s16 getFlaggedFarmEvent(s32 farm, s32 digimon) {
    struct Farm *group;
    struct Digimon *record;
    struct Digimon *other;
    struct FarmKind *kind;
    struct FarmEffect *effect;
    u32 i;
    u16 mask;
    s16 result;
    s32 lastFarm;
    s32 flags;

    group  = getFarmById(farm);
    record = getDigimon(digimon);
    result = -1;
    if ((getDigimonStatusBits(record) & 0x10) != 0) {
        if (isEggReadyToHatch(record) == 1) {
            return 0x4E;
        }
        return 0x4D;
    }
    for (i = 0; i < 9 && result == -1; i++) {
        mask  = data_ov005_022a1bc8[i];
        flags = record->flags;
        if ((flags & mask) == 0) {
            continue;
        }
        switch (i) {
            case 0:
                if ((flags & 1) == 0) {
                    result = 0x2A;
                }
                break;
            case 1:
                if (record->unk70 <= 0x13) {
                    result = 0x39;
                }
                break;
            case 2:
                if (record->unk70 <= 0x9) {
                    result = 0x38;
                }
                break;
            case 3:
                if (SAVE->unk4438 != 0) {
                    kind = getFarmKindById(SAVE->unk4438);
                    if (*(s16 *) (kind->unk35 + 1) == record->unk1A) {
                        result = 0x3A;
                    } else if (*(s16 *) (kind->unk35 + 3) == record->unk1A) {
                        result = 0x3B;
                    } else {
                        result = 0x3C;
                    }
                    setTextArg(0, getFarmNameById(SAVE->unk4438));
                    setTextArg(1, getTypeName(record->unk1A));
                }
                break;
            case 4:
                if (group->unk64 != 0) {
                    other = getDigimon(group->unk64);
                    if (record->unk1A == other->unk1A) {
                        result = 0x3D;
                    } else {
                        result = 0x3F;
                    }
                    setTextArg(0, getDigimonName(group->unk64));
                }
                break;
            case 5:
                if (*(s32 *) group->unk68 != 0) {
                    getFarmGoodsDataForId(*(s32 *) group->unk68);
                    effect = getFarmGoodsEffect(*(s32 *) group->unk68, 0);
                    switch (effect->kind) {
                        case FARM_EFFECT_HP:
                        case FARM_EFFECT_MP:
                            result = 0x40;
                            break;
                        case FARM_EFFECT_EXP_DRAGON:
                            if (record->unk1A == 0) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_BEAST:
                            if (record->unk1A == 1) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_AQUAN:
                            if (record->unk1A == 2) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_BIRD:
                            if (record->unk1A == 3) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_INSECT:
                            if (record->unk1A == 4) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_MACHINE:
                            if (record->unk1A == 5) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_DARK:
                            if (record->unk1A == 6) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_HOLY:
                            if (record->unk1A == 7) {
                                result = 0x41;
                            }
                            break;
                        case FARM_EFFECT_EXP_ALL:
                            result = 0x41;
                            break;
                        case FARM_EFFECT_ATTACK:
                            result = 0x42;
                            break;
                        case FARM_EFFECT_DEFENSE:
                            result = 0x43;
                            break;
                        case FARM_EFFECT_SPEED:
                            result = 0x44;
                            break;
                        case FARM_EFFECT_STRESS:
                            result = 0x45;
                            break;
                        case FARM_EFFECT_FRIENDSHIP:
                            result = 0x46;
                            break;
                        case FARM_EFFECT_FOOD:
                            result = 0x47;
                            break;
                    }
                    setTextArg(0, getTypeName(record->unk1A));
                }
                break;
            case 6:
            case 7:
            case 8:
                result = getRandom(0x10);
                break;
        }
        clearDigimonFlags(digimon, mask);
    }
    return result;
}

/* Whether the window of openDigimonNameWindow is open. */
s32 isDigimonNameWindowOpen(void) {
    if (data_ov005_022a1d1c != 0) {
        return 1;
    }
    return 0;
}

/* Opens a window with the digimon's name and icon for an event of its farm. */
void openDigimonNameWindow(u16 actor, s32 digimon, s32 farm, s16 event) {
    struct DigimonNameWindow *window;

    window              = createTask(&tickDigimonNameWindowTask, 0x112);
    data_ov005_022a1d1c = getTaskId(window);
    window->state       = 0;
    window->wait        = 0;
    window->farm        = farm;
    window->digimon     = digimon;
    window->unk2C       = event;
    window->actor       = actor;
    window->unk4A       = 0;
}
