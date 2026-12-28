#include "engine/save/game_state.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/save/progress.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"

#define MAX_AMOUNT 999999
#define MAX_COUNT 999
#define MAX_COUNT_TOTAL 99999
#define MAX_UNK4444 9999
#define MAX_UNK72 100
#define SPECIES_COUNT 426
#define PLAYER_GOODS_COUNT 50
#define FLAG_UNK68 0x68
#define FLAGS_UNK12D 301   /* 60 flags, getFirstSetQuestIndex */
#define FLAGS_UNK1C9 0x1C9 /* 60 flags, countSetFlags1C9 */
#define FLAGS_UNK2BC 0x2BC
#define DIGIMON_FLAGS_CLEARED 0x1780 /* by addDay */

/* Takes amount from a Digimon's unk72, kept within 0 to 100. */
s16 subtractDigimonUnk72(s32 id, s32 amount) {
    struct Digimon *digimon = getDigimon(id);

    digimon->unk72 -= amount;
    if (digimon->unk72 > MAX_UNK72) {
        digimon->unk72 = MAX_UNK72;
    }
    if (digimon->unk72 < 0) {
        digimon->unk72 = 0;
    }
    return digimon->unk72;
}

/* Adds amount to a Digimon's unk70, kept within 0 to 100, and updates flags
 * 2 and 3 from its new value. */
s32 addDigimonUnk70(s32 id, s32 amount) {
    struct Digimon *digimon = getDigimon(id);

    digimon->unk70 += amount;
    if (digimon->unk70 > MAX_UNK72) {
        digimon->unk70 = MAX_UNK72;
    }
    if (digimon->unk70 < 0) {
        digimon->unk70 = 0;
    }
    digimon->flags &= ~0xC;
    if (digimon->unk70 < 10) {
        digimon->flags |= 0x8;
    } else if (digimon->unk70 < 20) {
        digimon->flags |= 0x4;
    }
    return digimon->unk70;
}

/* Adds to the farms' food, kept within 0 to 999999, and returns it. */
s32 addFood(s32 amount) {
    struct SaveData *save = SAVE;
    s32 food;

    food       = save->food + amount;
    save->food = food;
    if (food > MAX_AMOUNT) {
        save->food = MAX_AMOUNT;
    }
    if (save->food < 0) {
        save->food = 0;
    }
    return save->food;
}

/* Returns whether the food, with what the groups bring in
 * (getFoodProduced), covers what they cost (getFoodConsumed). */
BOOL isFoodSufficient(void) {
    s32 food;
    s32 income;

    food   = SAVE->food;
    income = getFoodProduced();
    if (income + food >= getFoodConsumed()) {
        return TRUE;
    }
    return FALSE;
}

/* Adds to the save's unk3E38, up to 999999, and returns it. */
s32 addSaveUnk3E38(s32 amount) {
    s32 value;

    value         = SAVE->unk3E38 + amount;
    SAVE->unk3E38 = value;
    if (value > MAX_AMOUNT) {
        SAVE->unk3E38 = MAX_AMOUNT;
    }
    return SAVE->unk3E38;
}

/* Returns the save's unk3E34. */
u8 getSaveRankUnk3E34(void) {
    return SAVE->unk3E34;
}

/* Adds to the money, up to 999999, and returns it. */
u32 addMoney(s32 amount) {
    u32 money;

    money       = SAVE->money + amount;
    SAVE->money = money;
    if (money > MAX_AMOUNT) {
        SAVE->money = MAX_AMOUNT;
    }
    return SAVE->money;
}

/* Sets the save's day, kept within 0 to 999. */
s16 setDay(s16 value) {
    SAVE->day = value;
    if (SAVE->day < 0) {
        SAVE->day = 0;
    } else if (SAVE->day > MAX_COUNT) {
        SAVE->day = MAX_COUNT;
    }
    return SAVE->day;
}

/* Adds to the save's day, kept within 0 to 999, then clears the "grew"
 * flag of every group item and flags 0x1780 of every Digimon. A script
 * command adds 1 with it. */
s32 addDay(s32 delta) {
    s32 i;
    struct FarmGoods *item;

    SAVE->day = SAVE->day + delta;
    if (SAVE->day < 0) {
        SAVE->day = 0;
    } else if (SAVE->day > MAX_COUNT) {
        SAVE->day = MAX_COUNT;
    }
    for (i = 0; i < PLAYER_GOODS_COUNT; i++) {
        item = getFarmGoodsAt((s8) i);
        if (item->id == 0) {
            break;
        }
        item->flags &= ~1;
    }
    clearAllDigimonFlags(DIGIMON_FLAGS_CLEARED);
    return SAVE->day;
}

/* Returns the save's day. */
s16 getDay(void) {
    return SAVE->day;
}

/* Sets or clears flag 0x68. */
void setFlag68(BOOL set) {
    if (set) {
        setGameFlag(FLAG_UNK68);
        return;
    }
    clearGameFlag(FLAG_UNK68);
}

/* Adds to the first count of a species, kept within 0 to 999. A form with
 * listed 0 counts as the first species with its getSpeciesKey key. */
u32 addSpeciesFirstCount(s32 id, s32 delta) {
    s16 count;
    struct SpeciesRecord *record;
    struct SpeciesData *species;

    species = loadSpeciesData(id);
    if (species->listed == 0) {
        id = findSpeciesByKey(getSpeciesKey(id));
    }
    record = getSpeciesRecord(id);
    count  = delta + record->count0;
    if (count > MAX_COUNT) {
        count = MAX_COUNT;
    } else if (count < 0) {
        count = 0;
    }
    record->count0 = count;
    return record->count0;
}

/* The same as addSpeciesFirstCount, for the second count. */
u32 addSpeciesSecondCount(s32 id, s32 delta) {
    s16 count;
    struct SpeciesRecord *record;
    struct SpeciesData *species;

    species = loadSpeciesData(id);
    if (species->listed == 0) {
        id = findSpeciesByKey(getSpeciesKey(id));
    }
    record = getSpeciesRecord(id);
    count  = delta + record->count1;
    if (count > MAX_COUNT) {
        count = MAX_COUNT;
    } else if (count < 0) {
        count = 0;
    }
    record->count1 = count;
    return record->count1;
}

/* Sums the second counts of the species listed, up to 99999. */
s32 sumSpeciesSecondCounts(void) {
    s32 i;
    s32 total;
    struct SpeciesData *species;

    total = 0;
    for (i = 0; i < SPECIES_COUNT; i++) {
        species = loadSpeciesData(i);
        if (species->listed != 0) {
            total += addSpeciesSecondCount(i, 0);
        }
    }
    if (total > MAX_COUNT_TOTAL) {
        total = MAX_COUNT_TOTAL;
    } else if (total < 0) {
        total = 0;
    }
    return total;
}

/* The same as addSpeciesFirstCount, for the third count; from 100 on, the species'
 * flags are set (setSpeciesFlags640And7D0). */
u32 addSpeciesThirdCount(s32 id, s32 delta) {
    s16 count;
    struct SpeciesRecord *record;
    struct SpeciesData *species;

    species = loadSpeciesData(id);
    if (species->listed == 0) {
        id = findSpeciesByKey(getSpeciesKey(id));
    }
    record = getSpeciesRecord(id);
    count  = delta + record->count2;
    if (count > MAX_COUNT) {
        count = MAX_COUNT;
    } else if (count < 0) {
        count = 0;
    }
    if (count >= 100) {
        setSpeciesFlags640And7D0(id);
    }
    record->count2 = count;
    updateQuestEventFlags();
    return record->count2;
}

/* Returns the third count of a species. */
u32 getSpeciesThirdCount(s32 id) {
    struct SpeciesRecord *record = getSpeciesRecord(id);

    return record->count2;
}

/* Returns the record of a species, or NULL for an id out of range. */
void *getSpeciesRecord(s32 id) {
    if (id < 0 || id >= SPECIES_COUNT) {
        return NULL;
    }
    return &SPECIES_RECORDS[id];
}

/* Raises the save's unk4444 to value, kept within 0 to 9999. */
s16 raiseSaveUnk4444(s32 value) {
    if (SAVE->unk4444 < value) {
        SAVE->unk4444 = value;
    }
    if (SAVE->unk4444 > MAX_UNK4444) {
        SAVE->unk4444 = MAX_UNK4444;
    } else if (SAVE->unk4444 < 0) {
        SAVE->unk4444 = 0;
    }
    return SAVE->unk4444;
}

/* Heals the first three party Digimon and the first three of the other
 * kind (getActivePartyDigimonId and getReservePartyDigimonId). */
void healPartyDigimon(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        healDigimon(getActivePartyDigimonId(i));
        healDigimon(getReservePartyDigimonId(i));
    }
}

/* Heals a Digimon fully: its HP and MP back to their maximum. */
void healDigimon(s32 id) {
    struct Digimon *digimon;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        return;
    }
    digimon = getDigimon(id);
    if (digimon != NULL) {
        digimon->hp = digimon->maxHp;
        digimon->mp = digimon->maxMp;
    }
}

/* Records the highest level of the Digimon kept, but those with status bit
 * 2 (getDigimonStatusBits). */
void recordHighestLevel(void) {
    s16 level;
    s32 i;
    struct Digimon *digimon;

    i = 0;
    do {
        digimon = getDigimonAt(i);
        if (digimon->id != 0 && !(digimon->unk108 & 2)) {
            level = digimon->level;
            if (SAVE->highestLevel < level) {
                SAVE->highestLevel = level;
            }
        }
        i++;
    } while (i < 40);
}

/* Returns the highest level the Digimon kept reached. */
s16 getHighestLevel(void) {
    return SAVE->highestLevel;
}

/* Raises the save's unk4442 to the number of Digimon records in use. */
void recordDigimonRecordCount(void) {
    s32 i;
    s32 count;
    struct Digimon *digimon;

    count = 0;
    i     = 0;
    do {
        digimon = getDigimonAt(i);
        i++;
        if (digimon->id != 0) {
            count++;
        }
    } while (i < 40);
    if (SAVE->unk4442 < count) {
        SAVE->unk4442 = count;
    }
}

/* Counts the set flags of the 60 from 0x1C9. */
s16 countSetFlags1C9(void) {
    s16 total = 0;
    s16 i;

    for (i = 0; i < 60; i++) {
        total += getGameFlag(i + FLAGS_UNK1C9);
    }
    return total;
}

/* Returns one of the 60 flags from 0x1C9. */
s16 getFlag1C9(s32 index) {
    return getGameFlag(index + FLAGS_UNK1C9);
}

/* Sets one of the flags from 0x2BC. */
void setFlag2BC(s32 index) {
    setGameFlag(index + FLAGS_UNK2BC);
}

/* Returns one of the flags from 0x2BC. */
s32 getFlag2BC(s32 index) {
    return getGameFlag(index + FLAGS_UNK2BC);
}

/* Returns one of the 32-byte entries of data_02127678. */
struct QuestRecord *getQuestRecord(s32 index) {
    return (struct QuestRecord *) (data_02127678 + (index << 5));
}

/* Returns the first set flag of the 60 from 301, or -1. */
s32 getFirstSetQuestIndex(void) {
    s16 i;

    for (i = 0; i < 60; i++) {
        if (getGameFlag(i + FLAGS_UNK12D) != 0) {
            break;
        }
    }
    if (i == 60) {
        return -1;
    }
    return i;
}

/* Returns whether the Digimon in the save's unk443C is in a group. */
BOOL isSaveDigimonInGroup(s32 group) {
    if (SAVE->unk443C == 0) {
        return FALSE;
    }
    if (group == getDigimonFarmId(SAVE->unk443C)) {
        return TRUE;
    }
    return FALSE;
}

/* Starts the task that counts the play time (tickPlayTimeClock), up to 100
 * hours. */
s32 startPlayTimeClock(void) {
    struct PlayTimeTask *task;
    s32 id;

    task          = createTask(tickPlayTimeClock, 0x125);
    task->state   = 0;
    task->wait    = 0;
    id            = getTaskId(task);
    data_021da78c = id;
    return id;
}
