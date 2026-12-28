#include "engine/digimon/game_data.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/species_flags.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/save/progress.h"
#include "engine/system/display_modes.h"
#include "farm/data.h"
#include "items/inventory.h"

/* What a Digimon needs to digivolve to one form: its type and value, one of
 * meetsDigivolutionCondition's conditions. */
struct DigimonCondition {
    /* 0x0 */ s32 type;
    /* 0x4 */ s16 value;
    /* 0x6 */ s16 unk6;
};

/* A species' digivolution record (loadDigivolutionData), as far as game_data.c reads
 * it: three next forms and three conditions for each. The previous species is
 * at 0x54. */
struct DigivolutionRecord {
    /* 0x0 */ s32 nextSpecies[3];
    /* 0xC */ struct DigimonCondition conditions[3][3];
};

u8 meetsDigivolutionCondition(struct Digimon *digimon, struct DigimonCondition *condition);

/* Whether a Digimon meets the conditions of a species it can digivolve into,
 * and the form is one of its three next forms. */
s32 canDigivolveToSpecies(struct Digimon *digimon, s32 species, s32 index) {
    s32 i;
    struct DigivolutionRecord *record;

    record = (struct DigivolutionRecord *) loadDigivolutionData(digimon->species);
    for (i = 0; i < 3; i++) {
        if (record->nextSpecies[i] == species) {
            if (meetsDigivolutionCondition(digimon, &record->conditions[i][index])) {
                return 1;
            }
        }
    }
    return 0;
}

/* Whether a Digimon meets the three conditions of any of the three forms it
 * can digivolve into. */
s32 canDigivolve(struct Digimon *digimon) {
    struct DigivolutionRecord *record;
    u8 ok[3];
    s32 i;
    s32 j;

    record = (struct DigivolutionRecord *) loadDigivolutionData(digimon->species);
    for (i = 0; i < 3; i++) {
        if (record->nextSpecies[i] == -1) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            ok[j] = 0;
            if (meetsDigivolutionCondition(digimon, &record->conditions[i][j])) {
                ok[j] = 1;
            }
        }
        if (ok[0] && ok[1] && ok[2]) {
            return 1;
        }
    }
    return 0;
}

/* Whether one of the digivolution conditions of meetsDigivolutionCondition is met. */
u8 meetsDigivolutionCondition(struct Digimon *digimon, struct DigimonCondition *condition) {
    s32 i;
    u32 sum;
    s32 hours;

    if (condition == NULL) {
        return 0;
    }
    switch (condition->type) {
        case 0:
            return 1;
        case 1:
            return digimon->level >= condition->value;
        case 2:
            return digimon->exp[0] >= condition->value * 10;
        case 3:
            return digimon->exp[1] >= condition->value * 10;
        case 4:
            return digimon->exp[2] >= condition->value * 10;
        case 5:
            return digimon->exp[3] >= condition->value * 10;
        case 6:
            return digimon->exp[4] >= condition->value * 10;
        case 7:
            return digimon->exp[5] >= condition->value * 10;
        case 8:
            return digimon->exp[6] >= condition->value * 10;
        case 9:
            return digimon->exp[7] >= condition->value * 10;
        case 10:
            sum = 0;
            for (i = 0; i < 9; i++) {
                sum += digimon->exp[i];
            }
            return sum >= condition->value * 10;
        case 11:
            return digimon->attack >= condition->value;
        case 12:
            return digimon->defense >= condition->value;
        case 13:
            return digimon->spirit >= condition->value;
        case 14:
            return digimon->maxLevel >= condition->value;
        case 15:
            return digimon->unk72 >= condition->value;
        case 16:
            return digimon->unk72 <= condition->value;
        case 17:
            return digimon->unk70 >= condition->value;
        case 18:
            return digimon->unk70 <= condition->value;
        case 19:
            return hasItem((u16) condition->value) != 0;
        case 20:
            return countDigimonOfSpecies(condition->value) > 0;
        case 21:
            return getSpeciesFlag640(condition->value) != 0;
        case 22:
            return 1;
        case 23:
            getPlayTimeParts(&hours, NULL, NULL);
            return condition->value <= hours;
    }
    return 0;
}

/* Returns the index of a Digimon's record by its id, or -1. */
s32 findDigimonIndex(s32 id) {
    s32 i;

    if (id == 0) {
        return -1;
    }
    for (i = 0; i < 40; i++) {
        if (id == SAVE->digimon[i].id) {
            return i;
        }
    }
    return -1;
}

/* Returns one of the 40 Digimon records by its id, or NULL; -2 is the Digimon
 * of the farm visit (data_ov005_022a1d14). */
void *getDigimon(s32 id) {
    s32 i;

    if (id == -2) {
        return (void *) data_ov005_022a1d14;
    }
    if (id == 0) {
        return NULL;
    }
    for (i = 0; i < 40; i++) {
        if (SAVE->digimon[i].id == id) {
            return &data_021db82c[i];
        }
    }
    return NULL;
}

/* Returns one of the 40 Digimon records, or NULL. */
void *getDigimonAt(s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= 40) {
        return NULL;
    }
    return &data_021db82c[index];
}

/* Returns the index of the first free Digimon record, or -1. */
s32 findFreeDigimonIndex(void) {
    s32 i;

    for (i = 0; i < 40; i++) {
        if (SAVE->digimon[i].id == 0) {
            return i;
        }
    }
    return -1;
}

/* Loads the species record of an id from "/dat/dm/<id / 8>": the last file
 * loaded stays in data_021da798. */
struct SpeciesData *loadSpeciesData(s32 id) {
    char name[9];
    char path[0x1B];
    s32 file  = id / 8;
    s32 index = id % 8;

    if (file != data_021da784) {
        OS_SPrintf(name, data_02137698, file);
        joinPath(path, data_0213769c, name);
        if (readWholeFile(path, data_021da798) == 0) {
            OS_Terminate();
        }
        data_021da784 = file;
    }
    return (struct SpeciesData *) (data_021da798 + ((s32 *) data_021da798)[index]);
}

/* Loads the record of an id from "/dat/en/<id / 8>", whose 8 records follow
 * a table of their offsets; the last file loaded stays in data_021db278. */
struct EnemyData *getEnemyData(s32 id) {
    char name[9];
    char path[0x1B];
    s32 file  = id / 8;
    s32 index = id % 8;

    if (file != data_021da77c) {
        OS_SPrintf(name, data_02137688, file);
        joinPath(path, data_0213768c, name);
        if (readWholeFile(path, data_021db278) == 0) {
            OS_Terminate();
        }
        data_021da77c = file;
    }
    return (struct EnemyData *) (data_021db278 + ((s32 *) data_021db278)[index]);
}

/* Loads the record of an equipment item (0x32 to 0x1AC) from
 * "/dat/eq/<(id - 0x32) / 8>", or returns NULL for another item. */
u8 *getEquipmentData(u32 id) {
    char name[9];
    char path[0x1B];
    s32 offset;
    s32 file;
    s32 index;

    if (id < 50 || id >= 429) {
        return NULL;
    }
    offset = id - 50;
    file   = offset / 8;
    index  = offset % 8;
    if (file != data_021da778) {
        OS_SPrintf(name, data_02137678, file);
        joinPath(path, data_0213767c, name);
        if (readWholeFile(path, data_021da998) == 0) {
            OS_Terminate();
        }
        data_021da778 = file;
    }
    return data_021da998 + ((s32 *) data_021da998)[index];
}

/* Returns the record of one of the 50 items that are not equipment, or NULL. */
void *getConsumableItemData(u32 item) {
    if (item < 50) {
        return data_0210bc6c[item];
    }
    return NULL;
}

/* Loads the digivolution record of a species from "/dat/sk/<id / 8>" (sk:
 * shinka, evolution); the last file loaded stays in data_021dac48. */
u8 *loadDigivolutionData(s32 id) {
    char name[9];
    char path[0x1B];
    s32 file  = id / 8;
    s32 index = id % 8;

    if (file != data_021da788) {
        OS_SPrintf(name, data_02137668, file);
        joinPath(path, data_0213766c, name);
        if (readWholeFile(path, data_021dac48) == 0) {
            OS_Terminate();
        }
        data_021da788 = file;
    }
    return data_021dac48 + ((s32 *) data_021dac48)[index];
}

/* Returns the category of an item: 0 for the first 50 and 1 to 3 for the
 * three ranges of equipment, as the item_* help files split them. */
s32 getItemCategory(u32 item) {
    if (item < 50) {
        return 0;
    }
    if (item >= 50 && item < 187) {
        return 1;
    }
    if (item >= 187 && item < 355) {
        return 2;
    }
    if (item >= 355 && item < 429) {
        return 3;
    }
    return 0;
}

/* Loads the record of an id from "/dat/ec/<id / 8>"; it hangs when the file
 * can't be read. */
struct EncounterRecord *getEncounterData(u32 id) {
    char name[9];
    char path[0x43];
    u32 file  = id / 8;
    s32 index = (s32) id % 8;

    if (file != data_021da780) {
        OS_SPrintf(name, data_02137658, file);
        joinPath(path, data_0213765c, name);
        if (readWholeFile(path, data_021daf28) == 0) {
            while (1) {
            }
        }
        data_021da780 = file;
    }
    return (struct EncounterRecord *) (data_021daf28 + ((s32 *) data_021daf28)[index]);
}

/* Returns one of the 0x1B3 records of data_02113698, or NULL. */
struct SkillData *getSkillData(u32 index) {
    if (index >= 0x1B3) {
        return NULL;
    }
    return (struct SkillData *) data_02113698[index];
}

/* Returns one of the 0xB1 records of data_0210c11c, or NULL. */
void *getAbilityData(u32 index) {
    if (index >= 0xB1) {
        return NULL;
    }
    return data_0210c11c[index];
}

/* Returns the table of data_0210c6a4. */
s32 *getSpeciesOrderTable(void) {
    return &data_0210c6a4;
}

/* Returns the 10 party slots. */
s32 *getPartySlots(void) {
    return data_021db804;
}

/* Returns the id of the index-th (0 to 2) Digimon of the first 5 party
 * slots, or 0. */
s32 getActivePartyDigimonId(s16 index) {
    s32 i;
    s16 count;
    s32 id;

    if (index > 2) {
        return 0;
    }
    for (i = 0, count = 0; i < 5; i++) {
        id = SAVE->party[i];
        if (id != 0) {
            if (index == count) {
                return id;
            }
            count++;
        }
    }
    return 0;
}
