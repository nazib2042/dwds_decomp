#include "eggs/egg_hatch.h"
#include "battle/exp_level_up.h"
#include "eggs/egg_breeding.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/species_flags.h"
#include "engine/system/system.h"
#include "farm/data.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/goods_panel.h"
#include "field/map/map.h"
#include "field/map/map_character.h"
#include "field/map/map_state.h"
#include "link/exchange_data.h"
#include "link/farm_visit.h"

/* Puts a farm of the other DS on the sub screen at (x, y), loads its map and
 * shuffles the places of its digimon. */
void placeOtherDsFarmOnSubScreen(s32 id, s16 x, s16 y) {
    struct FarmKind *kind;
    struct Farm *farm;
    s32 i;
    u16 indexA;
    u16 indexB;
    s8 temp;

    data_ov005_022a1d00 = 1;
    data_ov005_022a1d0c = id;
    loadSubMap((u16) getOtherDsFarmLayoutIndex(id), x, y);
    scrollSubMapTo(x, y, -1);
    startSubMapScrollEffects();
    farm = getPartnerFarm(id);
    kind = getFarmKind(farm->kind);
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

/* Returns the index of the layout of a farm of the other DS. */
s16 getOtherDsFarmLayoutIndex(s32 id) {
    return *getOtherDsFarmLayout(id);
}

/* Returns the layout of a farm of the other DS, by its kind and its layout
 * level. */
s16 *getOtherDsFarmLayout(s32 id) {
    struct Farm *group;

    group = getPartnerFarm(id);
    return getFarmLayout(getFarmKind(group->kind)->layouts[group->layoutLevel - 1]);
}

/* Returns the id of the other DS's farm at a place of its order, or 0. */
s32 getOtherDsFarmIdAtPlace(s32 place) {
    s8 slot;

    if (place < 0 || place >= 4) {
        return 0;
    }
    slot = data_021da40c->farmOrder.slots[place];
    if (slot == -1) {
        return 0;
    }
    return data_021da40c->farms[slot].id;
}

/* Returns the place of a farm of the other DS in its order, or -1. */
s8 getOtherDsFarmPlace(s32 id) {
    s32 slot;
    s32 place;

    for (slot = 0; slot < 4; slot++) {
        if (id == data_021da40c->farms[slot].id) {
            for (place = 0; place < 4; place++) {
                if (slot == data_021da40c->farmOrder.slots[place]) {
                    return place;
                }
            }
        }
    }
    return -1;
}

/* Returns how many farms the other DS has. */
s32 countOtherDsFarms(void) {
    s32 count;

    for (count = 0; count < 4 && data_021da40c->farmOrder.slots[count] != -1; count++) {
    }
    if (count > 4) {
        count = 0;
    }
    return count;
}

/* Returns the id of the farm of the other DS that holds a Digimon, or 0. */
s32 findOtherDsFarmWithDigimon(s32 id) {
    struct Farm *farm;
    s32 place;
    s32 i;

    for (place = 0; place < 4; place++) {
        farm = getOtherDsFarmAtPlace(place);
        if (farm == NULL) {
            return 0;
        }
        for (i = 0; i < 8 && farm->digimon[i] != 0; i++) {
            if (farm->digimon[i] == id) {
                return farm->id;
            }
        }
    }
    return 0;
}

/* Returns the farm of the other DS at a place of its order, or NULL. */
struct Farm *getOtherDsFarmAtPlace(s32 place) {
    struct ExchangeData *data;
    s8 slot;

    data = data_021da40c;
    slot = data->farmOrder.slots[place];
    if (slot == -1) {
        return NULL;
    }
    if (data->farms[slot].id == 0) {
        return NULL;
    }
    return &data->farms[slot];
}

/* Shows the goods of a farm of the other DS through drawFarmStatus, as
 * the farm of id -2. */
void drawOtherDsFarmStatus(s32 id) {
    /* declared an s32 in farm/data.h */
    TEMP_FARM = (s32) getPartnerFarm(id);
    drawFarmStatus(-2);
}

/* Shows a farm of the other DS through openFarmStatus, as the farm of id
 * -2. */
void openOtherDsFarmStatus(s32 id, s32 gfxSlot) {
    /* declared an s32 in farm/data.h */
    TEMP_FARM = (s32) getPartnerFarm(id);
    openFarmStatus(0, -2, gfxSlot, 0, 3);
}

/* Picks the kind of egg two parents get: the lowest-ranked kind whose
 * conditions either pair meets, or a random one of the lowest. */
s32 pickEggKindFromParents(struct Digimon *parentA, struct Digimon *parentB) {
    /* match depends on the declaration order of i and kind: the loop counter
     * takes r8 and the egg kind r7. */
    s16 ranks[48];
    s16 matches[48];
    s16 result;
    u32 i;
    struct DigiEgg *kind;
    s32 count;
    s32 minRank;

    for (i = 0; i < 48; i++) {
        ranks[i] = 9999;
        kind     = getDigiEgg(i);
        if (matchesBreedingCondition(kind->conditionA, 0, parentA, parentB) == 1 &&
            matchesBreedingCondition(kind->conditionA2, kind->valueA2, parentA, parentB) == 1 &&
            matchesBreedingCondition(kind->conditionB, 0, parentB, parentA) == 1 &&
            matchesBreedingCondition(kind->conditionB2, kind->valueB2, parentB, parentA) == 1) {
            ranks[i] = kind->rank;
        }
        if (matchesBreedingCondition(kind->conditionA, 0, parentB, parentA) == 1 &&
            matchesBreedingCondition(kind->conditionA2, kind->valueA2, parentB, parentA) == 1 &&
            matchesBreedingCondition(kind->conditionB, 0, parentA, parentB) == 1 &&
            matchesBreedingCondition(kind->conditionB2, kind->valueB2, parentA, parentB) == 1) {
            ranks[i] = kind->rank;
        }
    }
    minRank = 9999;
    for (i = 0; i < 48; i++) {
        if (ranks[i] < minRank) {
            minRank = ranks[i];
        }
    }
    count = 0;
    for (i = 0; i < 48; i++) {
        if (ranks[i] == minRank) {
            matches[count] = i;
            count++;
        }
        if (ranks[i] == 100) {
            result = i;
        }
    }
    /* match depends on the s32 cast: it makes getRandom's u16 result compare
     * signed. */
    if (minRank != 99 || (s32) getRandom(10000) >= 40) {
        result = matches[getRandom((u16) (count * 100)) / 100];
    }
    return result;
}

/* Hatches an egg: records the species in the gallery, builds its record,
 * grows its stats and clears its egg flag. */
void hatchEgg(struct Digimon *egg) {
    struct DigiEgg *kind;
    s32 species;
    struct EggRecord *record;

    kind    = getDigiEgg(egg->eggKind);
    record  = &EGG_GALLERY[egg->eggKind];
    species = rollEggSpecies(egg->eggKind);
    if (kind->species[0] == species) {
        record->hatched |= 1;
    } else if (kind->species[1] == species) {
        record->hatched |= 2;
    } else if (kind->species[2] == species) {
        record->hatched |= 4;
    }
    buildDigimonRecord(species, egg);
    growHatchedEggStats(egg, egg->eggSize);
    egg->expToNext = getLevelUpExpById(egg->id, egg->level);
    clearDigimonStatusBits(egg, 0x10);
    setSpeciesFlags640And7D0(species);
}

/* Grows a hatched egg's stats by its size, up to their limits. */
void growHatchedEggStats(struct Digimon *digimon, s32 rate) {
    digimon->maxHp += digimon->maxHp * rate * 4 / 100000;
    if (digimon->maxHp > 9999) {
        digimon->maxHp = 9999;
    }
    digimon->hp = digimon->maxHp;
    digimon->maxMp += digimon->maxMp * rate * 4 / 100000;
    if (digimon->maxMp > 9999) {
        digimon->maxMp = 9999;
    }
    digimon->mp = digimon->maxMp;
    digimon->attack += digimon->attack * rate * 4 / 100000;
    if (digimon->attack > 999) {
        digimon->attack = 999;
    }
    digimon->defense += digimon->defense * rate * 4 / 100000;
    if (digimon->defense > 999) {
        digimon->defense = 999;
    }
    digimon->spirit += digimon->spirit * rate * 4 / 100000;
    if (digimon->spirit > 999) {
        digimon->spirit = 999;
    }
    digimon->maxLevel += digimon->maxLevel * rate * 4 / 100000;
    if (digimon->maxLevel > 99) {
        digimon->maxLevel = 99;
    }
}

/* Returns whether an egg meets the three conditions of its kind to hatch. */
BOOL isEggReadyToHatch(struct Digimon *egg) {
    BOOL ready;
    s32 i;
    struct DigiEgg *kind;

    kind  = getDigiEgg(egg->eggKind);
    ready = TRUE;
    for (i = 0; i < 3; i++) {
        if (matchesBreedingCondition(kind->conditions[i], kind->values[i], egg, 0) == 0) {
            ready = FALSE;
            break;
        }
    }
    return ready;
}

/* Rolls the species that an egg of a kind hatches into, or -1. */
s16 rollEggSpecies(s16 kind) {
    s32 roll;
    s32 species = -1;
    struct DigiEgg *egg;
    s32 i;

    roll = getRandom(10000) / 100;
    egg  = getDigiEgg(kind);
    for (i = 0; i < 3; i++) {
        if (roll < egg->chance[i]) {
            species = egg->species[i];
            break;
        }
    }
    return species;
}
