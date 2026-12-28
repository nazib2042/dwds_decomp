#include "engine/digimon/digivolution.h"
#include "battle/exp_level_up.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/ui/digimon_list.h"

/* Digivolves a Digimon into the species of the given id. The ability
 * pointer receives the species' ability; the return value is whether
 * addDigivolutionSlot added it. */
BOOL digivolveDigimon(struct Digimon *digimon, s32 species, s16 *ability) {
    /* match depends on this declaration order: register allocation follows it. */
    struct SpeciesData *speciesData;
    struct Digimon *next;
    struct DigimonHistory *history;
    u8 stage;
    u8 newStage;
    s32 slot;
    s16 *row;
    s32 value;
    BOOL added;

    *ability = -1;
    if (species < 0 || species >= SPECIES_COUNT) {
        return FALSE;
    }
    history  = &digimon->history;
    stage    = getSpeciesStage(digimon->species);
    newStage = getSpeciesStage(species);
    slot     = 0;
    switch (stage) {
        case STAGE_IN_TRAINING:
            if (newStage != STAGE_ROOKIE) {
                return FALSE;
            }
            slot = 1;
            break;
        case STAGE_ROOKIE:
            if (newStage != STAGE_CHAMPION) {
                return FALSE;
            }
            slot = 2;
            break;
        case STAGE_CHAMPION:
            if (newStage != STAGE_ULTIMATE && newStage != STAGE_ARMOR) {
                return FALSE;
            }
            slot = 3;
            break;
        case STAGE_ULTIMATE:
        case STAGE_ARMOR:
            if (newStage != STAGE_MEGA) {
                return FALSE;
            }
            slot = 4;
            break;
        case STAGE_MEGA:
            return FALSE;
    }
    /* match depends on case 3/5 falling through into the empty case 4:
     * grouping cases 2, 3 and 5 would share one block instead. */
    switch (history->unk4E) {
        case 0:
            history->unk4E = newStage;
            history->unk0  = 0x18;
            break;
        case 1:
            history->unk4E = newStage;
            history->unk0  = 0x10;
            break;
        case 2:
            history->unk4E = newStage;
            history->unk0  = 0;
            break;
        case 3:
        case 5:
            history->unk4E = newStage;
            history->unk0  = 0;
        case 4:
            break;
    }
    if (slot == 0) {
        return FALSE;
    }
    setBit(species, (u16 *) history->unk18);
    history->forms[slot] = species;
    speciesData          = loadSpeciesData(species);
    next                 = (struct Digimon *) allocVramTransferData(sizeof(struct Digimon));
    memcpy(next, digimon, sizeof(struct Digimon));
    next->species                = species;
    next->unk1A                  = speciesData->unk3;
    next->expCurve               = speciesData->expCurve;
    next->growth                 = speciesData->growth;
    next->stage                  = getSpeciesStage(species);
    added                        = addDigivolutionSlot(next, speciesData->ability);
    *ability                     = speciesData->ability;
    next->skills[0]              = speciesData->skills[0];
    next->skills[1]              = speciesData->skills[1];
    next->skills[2]              = speciesData->skills[2];
    next->skills[3]              = speciesData->skills[3];
    next->skills[4]              = 0xFFFF;
    next->skills[5]              = 0xFFFF;
    next->skills[6]              = 0xFFFF;
    next->unk62[0]               = 0xFFFF;
    next->unk62[1]               = 0xFFFF;
    next->unk62[2]               = 0xFFFF;
    next->unk62[3]               = 0xFFFF;
    next->unk62[4]               = 0xFFFF;
    next->unk62[5]               = 0xFFFF;
    next->unk62[6]               = 0xFFFF;
    next->history.unk50          = speciesData->unk16;
    next->history.resistances[3] = speciesData->resistances[3];
    next->history.resistances[4] = speciesData->resistances[4];
    next->history.resistances[6] = speciesData->resistances[6];
    next->history.resistances[5] = speciesData->resistances[5];
    next->history.resistances[2] = speciesData->resistances[2];
    next->history.resistances[1] = speciesData->resistances[1];
    next->history.resistances[0] = speciesData->resistances[0];
    next->hp                     = speciesData->hp;
    next->maxHp                  = speciesData->hp;
    next->mp                     = speciesData->mp;
    next->maxMp                  = speciesData->mp;
    next->attack                 = speciesData->attack;
    next->defense                = speciesData->defense;
    next->spirit                 = speciesData->spirit;
    next->speed                  = speciesData->speed;
    next->unk50                  = speciesData->unk12;
    next->maxLevel               = speciesData->aptitude;
    next->unk72                  = 0;
    next->level                  = speciesData->level;

    row   = data_0210ae20[next->growth];
    value = digimon->attack * row[0] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->attack = value;
    value        = digimon->defense * row[1] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->defense = value;
    value         = digimon->spirit * row[2] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->spirit = value;
    value        = digimon->speed * row[3] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->speed = value;
    value       = digimon->maxHp * row[4] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    /* match depends on the s16 cast: maxHp is s32, so it sign-extends. */
    next->maxHp = (s16) value;
    next->hp    = next->maxHp;
    value       = digimon->maxMp * row[5] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    next->maxMp = value;
    next->mp    = next->maxMp;
    /* match depends on the comparison direction, old > new. */
    if (digimon->maxLevel > next->maxLevel) {
        next->maxLevel = digimon->maxLevel;
    }
    next->expToNext = getLevelUpExp(next, next->level);
    memcpy(digimon, next, sizeof(struct Digimon));
    return added;
}

/* Converts a Digimon to the species of the given id, replacing its history
 * from the new stage on and scaling its stats and max level by the stage
 * difference. */
BOOL convertDigimonSpecies(struct Digimon *digimon, s32 species, s16 *ability) {
    /* match depends on this declaration order: register allocation follows it. */
    u8 stage;
    u8 newStage;
    s32 oldRank;
    s32 newRank;
    struct DigimonHistory *history;
    struct SpeciesData *speciesData;
    struct Digimon *next;
    s16 *row;
    s32 slot;
    s32 adjust;
    s32 value;
    s32 delta;
    BOOL added;

    *ability = -1;
    if (species < 0 || species >= SPECIES_COUNT) {
        return FALSE;
    }
    history  = &digimon->history;
    stage    = getSpeciesStage(digimon->species);
    newStage = getSpeciesStage(species);
    oldRank  = getSpeciesEffectiveStage(stage);
    newRank  = getSpeciesEffectiveStage(newStage);
    slot     = -1;
    switch (newStage) {
        case STAGE_IN_TRAINING:
            slot = 0;
            break;
        case STAGE_ROOKIE:
            slot = 1;
            break;
        case STAGE_CHAMPION:
            slot = 2;
            break;
        case STAGE_ULTIMATE:
        case STAGE_ARMOR:
            slot = 3;
            break;
        case STAGE_MEGA:
            return FALSE;
    }
    if (slot == -1) {
        return FALSE;
    }
    history->forms[slot] = species;
    for (slot++; slot < 5; slot++) {
        history->forms[slot] = -1;
    }
    speciesData = loadSpeciesData(species);
    next        = (struct Digimon *) allocVramTransferData(sizeof(struct Digimon));
    memcpy(next, digimon, sizeof(struct Digimon));
    next->species                = species;
    next->unk1A                  = speciesData->unk3;
    next->expCurve               = speciesData->expCurve;
    next->growth                 = speciesData->growth;
    next->stage                  = getSpeciesStage(species);
    added                        = addDigivolutionSlot(next, speciesData->ability);
    *ability                     = speciesData->ability;
    next->skills[0]              = speciesData->skills[0];
    next->skills[1]              = speciesData->skills[1];
    next->skills[2]              = speciesData->skills[2];
    next->skills[3]              = speciesData->skills[3];
    next->skills[4]              = 0xFFFF;
    next->skills[5]              = 0xFFFF;
    next->skills[6]              = 0xFFFF;
    next->unk62[0]               = 0xFFFF;
    next->unk62[1]               = 0xFFFF;
    next->unk62[2]               = 0xFFFF;
    next->unk62[3]               = 0xFFFF;
    next->unk62[4]               = 0xFFFF;
    next->unk62[5]               = 0xFFFF;
    next->unk62[6]               = 0xFFFF;
    next->history.unk50          = speciesData->unk16;
    next->history.resistances[3] = speciesData->resistances[3];
    next->history.resistances[4] = speciesData->resistances[4];
    next->history.resistances[6] = speciesData->resistances[6];
    next->history.resistances[5] = speciesData->resistances[5];
    next->history.resistances[2] = speciesData->resistances[2];
    next->history.resistances[1] = speciesData->resistances[1];
    next->history.resistances[0] = speciesData->resistances[0];
    next->hp                     = speciesData->hp;
    next->maxHp                  = speciesData->hp;
    next->mp                     = speciesData->mp;
    next->maxMp                  = speciesData->mp;
    next->attack                 = speciesData->attack;
    next->defense                = speciesData->defense;
    next->spirit                 = speciesData->spirit;
    next->speed                  = speciesData->speed;
    next->unk50                  = speciesData->unk12;
    next->maxLevel               = speciesData->aptitude;
    next->unk72                  = 0;
    next->level                  = speciesData->level;

    row = data_0210ae74[next->growth];
    /* match depends on the (s16) cast: it makes the stage index a smlabb. */
    adjust = data_0210ae04[(s16) getSpeciesEffectiveStage(stage)][getSpeciesEffectiveStage(newStage)];
    delta  = (oldRank - newRank - 1) * 10;
    value  = digimon->attack * (row[0] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->attack = value;
    value        = digimon->defense * (row[1] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->defense = value;
    value         = digimon->spirit * (row[2] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->spirit = value;
    value        = digimon->speed * (row[3] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    next->speed = value;
    value       = digimon->maxHp * (row[4] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    /* match depends on the s16 cast: maxHp is s32, so it sign-extends. */
    next->maxHp = (s16) value;
    next->hp    = next->maxHp;
    value       = digimon->maxMp * (row[5] - delta) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    next->maxMp = value;
    next->mp    = next->maxMp;
    /* match depends on += and the old < new comparison order. */
    if (digimon->maxLevel < next->maxLevel) {
        next->maxLevel += adjust;
    } else {
        next->maxLevel = digimon->maxLevel + adjust;
    }
    if (next->maxLevel <= 0) {
        next->maxLevel = 1;
    } else if (next->maxLevel > 99) {
        next->maxLevel = 99;
    }
    next->expToNext = getLevelUpExp(next, next->level);
    memcpy(digimon, next, sizeof(struct Digimon));
    return added;
}

/* Rebuilds a Digimon from its species and scales its stats and max level by
 * its growth row and the species bonus count. */
void rebuildDigimonStats(struct Digimon *digimon, s32 species) {
    s16 *row;
    s32 value;
    s32 count;

    if (species < 0 || species >= SPECIES_COUNT) {
        return;
    }
    buildDigimonRecord(species, digimon);
    row   = data_0210aec8[digimon->growth];
    count = addSpeciesThirdCount(digimon->species, 0);
    /* match depends on reusing value for the conversion factor and the
     * result, and on the s16 casts: they truncate before clamping and
     * sign-extend maxHp when it is stored. */
    value = count * row[0] + 100000;
    value = (s16) (digimon->attack * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    digimon->attack = value;
    value           = count * row[1] + 100000;
    value           = (s16) (digimon->defense * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    digimon->defense = value;
    value            = count * row[2] + 100000;
    value            = (s16) (digimon->spirit * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    digimon->spirit = value;
    value           = count * row[3] + 100000;
    value           = (s16) (digimon->speed * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 999) {
        value = 999;
    }
    digimon->speed = value;
    value          = count * row[4] + 100000;
    value          = (s16) (digimon->maxHp * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    digimon->maxHp = (s16) value;
    digimon->hp    = digimon->maxHp;
    value          = count * row[5] + 100000;
    value          = (s16) (digimon->maxMp * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 9999) {
        value = 9999;
    }
    digimon->maxMp = value;
    digimon->mp    = digimon->maxMp;
    value          = count * row[6] + 100000;
    value          = (s16) (digimon->maxLevel * value / 100000);
    if (value <= 0) {
        value = 1;
    } else if (value > 99) {
        value = 99;
    }
    digimon->maxLevel  = value;
    digimon->expToNext = getLevelUpExp(digimon, digimon->level);
    setDigimonStatusBits(digimon, 0x40);
    clearDigimonFamilyTree(digimon);
}

/* Adds an id of data_0210c11c to one of a Digimon's 4 slots: the slot that
 * has it or the first free one, recording the Digimon's species with it.
 * Returns FALSE when all 4 are taken. */
BOOL addDigivolutionSlot(struct Digimon *digimon, s16 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (id == digimon->abilities[i] || digimon->abilities[i] == -1) {
            digimon->abilities[i] = id;
            digimon->unk2C[i]     = digimon->species;
            break;
        }
    }
    if (i == 4) {
        return FALSE;
    }
    return TRUE;
}
