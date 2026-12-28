#include "engine/digimon/species_flags.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/ui/gauge.h"
#include "farm/data.h"
#include "farm/events.h"

/* Returns the id of the index-th (0 to 2) Digimon of party slots 5 to 7, or
 * 0. */
s32 getReservePartyDigimonId(s16 index) {
    s32 i;
    s16 count;
    s32 id;

    if (index > 2) {
        return 0;
    }
    for (i = 5, count = 0; i < 8; i++) {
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

/* Copies ten party slots into the save's party (data_021db804). */
void copyPartyToSave(s32 *party) {
    s32 i;

    for (i = 0; i < 10; i++) {
        SAVE->party[i] = party[i];
    }
}

/* Returns a free party slot, or -1: one of 0 to 4 while fewer than 3 of them
 * are in use, else one of 5 to 7. */
s32 findFreePartySlot(void) {
    s32 used;
    s32 i;

    for (i = 0, used = 0; i < 5; i++) {
        if (SAVE->party[i] != 0) {
            used++;
        }
    }
    if (used >= 3) {
        for (; i < 8; i++) {
            if (SAVE->party[i] == 0) {
                return i;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (SAVE->party[i] == 0) {
                return i;
            }
        }
    }
    return -1;
}

/* Puts a Digimon in a free party slot (findFreePartySlot) and returns the slot,
 * or -1. */
s32 addDigimonToParty(s32 id) {
    s32 slot;

    slot = findFreePartySlot();
    if (slot == -1) {
        return -1;
    }
    data_021db804[slot] = id;
    return slot;
}

/* Swaps the Digimon of two of party slots 0 to 7. */
void swapPartyDigimon(s32 a, s32 b) {
    s32 id;

    if (a < 0 || a > 7 || b < 0 || b > 7) {
        return;
    }
    id               = data_021db804[a];
    data_021db804[a] = data_021db804[b];
    data_021db804[b] = id;
}

/* Counts the listed species whose flag of the 0x640 range is set. */
s16 countListedSpeciesFlags640(void) {
    s32 flag;
    s16 count;

    for (flag = 0x640, count = 0; flag < 0x640 + 426; flag++) {
        if (((struct SpeciesData *) loadSpeciesData(flag - 0x640))->listed != 0 && getGameFlag(flag) != 0) {
            count++;
        }
    }
    return count;
}

/* Sets the flags of the 0x640 and 0x7D0 ranges of the first species with a
 * species' getSpeciesKey key; never for the DigiEggs (378 to 425). */
void setSpeciesFlags640And7D0(s32 species) {
    s32 kind;

    kind = findSpeciesByKey(getSpeciesKey(species));
    if (species >= 378 && species <= 425) {
        return;
    }
    setGameFlag(kind + 0x640);
    setSpeciesFlag7D0(species);
}

/* Whether the 0x640 flag of a species is set, by findSpeciesByKey's species of
 * its getSpeciesKey key; 0 for the DigiEggs (378 to 425). */
s32 getSpeciesFlag640(s32 species) {
    s32 kind;

    kind = findSpeciesByKey(getSpeciesKey(species));
    if (species >= 378 && species <= 425) {
        return 0;
    }
    return getGameFlag(kind + 0x640);
}

/* Counts the set flags of the 0x7D0 range of the 426 species. */
s16 countSpeciesFlags7D0(void) {
    s32 flag;
    s16 count;

    for (flag = 0x7D0, count = 0; flag < 0x97A; flag++) {
        if (getGameFlag(flag) != 0) {
            count++;
        }
    }
    return count;
}

/* Sets the flag of the 0x7D0 range of the first species with a species'
 * getSpeciesKey key; never for the DigiEggs. */
void setSpeciesFlag7D0(s32 species) {
    s32 kind;

    kind = findSpeciesByKey(getSpeciesKey(species));
    if (species >= 378 && species <= 425) {
        return;
    }
    setGameFlag(kind + 0x7D0);
}

/* Returns the flag of the 0x7D0 range of a species. */
s32 getSpeciesFlag7D0(s32 species) {
    return getGameFlag(species + 0x7D0);
}

/* Sets the flag of the 0x4B0 range of a species unless getSpeciesFlag640 says
 * it is set. */
void setSpeciesFlag4B0UnlessFlag640(s32 species) {
    if (getSpeciesFlag640(species) != 0) {
        return;
    }
    setGameFlag(findSpeciesByKey(getSpeciesKey(species)) + 0x4B0);
}

/* Returns the flag of the 0x4B0 range of a species, by the first species
 * with the same getSpeciesKey key. */
s32 getSpeciesFlag4B0(s32 species) {
    return getGameFlag(findSpeciesByKey(getSpeciesKey(species)) + 0x4B0);
}

/* Returns the save's unk3E34. */
u8 getSaveUnk3E34(void) {
    return SAVE->unk3E34;
}

/* Advances the save's unk3E34 (0 to 5) by one up to 5. */
void advanceSaveUnk3E34(void) {
    switch (SAVE->unk3E34) {
        case 0:
            SAVE->unk3E34 = 1;
            break;
        case 1:
            SAVE->unk3E34 = 2;
            break;
        case 2:
            SAVE->unk3E34 = 3;
            break;
        case 3:
            SAVE->unk3E34 = 4;
            break;
        case 4:
            SAVE->unk3E34 = 5;
            break;
        case 5:
            break;
    }
}

/* Returns a farm event's unk0 in steps of 3, adding a step for any
 * remainder. */
s32 getFarmEventUnk0Step(s16 event) {
    s8 value = FARM_EVENTS[event].unk0;
    s32 q;

    q = value / 3;
    if (value % 3 != 0) {
        q++;
    }
    return q;
}

/* Shows icon index (0 to 7) of data_02126ff8 as a sub-screen sprite through
 * createMainSprite, or moves sprite id to it. */
s32 createMainSkillIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle;

    if (index >= 8) {
        return -1;
    }
    handle = id;
    if (handle == 0xFFFF) {
        handle = createMainSprite(data_02126ff8[index], x, y, palette, 0);
    } else {
        createMainSpriteAt(data_02126ff8[index], x, y, palette, 0, handle);
    }
    return handle;
}

/* The same as createMainSkillIconSprite through createSubSprite. */
s32 createSubSkillIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle;

    if (index >= 8) {
        return -1;
    }
    handle = id;
    if (handle == 0xFFFF) {
        handle = createSubSprite(data_02126ff8[index], x, y, palette, 0);
    } else {
        createSubSpriteAt(data_02126ff8[index], x, y, palette, 0, handle);
    }
    return handle;
}

/* Shows sprite kind 0x157 at animation index (0 to 8) of data_02127008,
 * through createMainSprite. */
s32 createMainDigimonIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle;

    if (index >= 9) {
        return -1;
    }
    handle = id;
    if (handle == 0xFFFF) {
        handle = createMainSprite(0x157, x, y, palette, 0);
    } else {
        createMainSpriteAt(0x157, x, y, palette, 0, handle);
    }
    setMainSpriteAnim(handle, data_02127008[index], -1);
    return handle;
}

/* The same as createMainDigimonIconSprite through createSubSprite. */
s32 createSubDigimonIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle;

    if (index >= 9) {
        return -1;
    }
    handle = id;
    if (handle == 0xFFFF) {
        handle = createSubSprite(0x157, x, y, palette, 0);
    } else {
        createSubSpriteAt(0x157, x, y, palette, 0, handle);
    }
    setSubSpriteAnim(handle, data_02127008[index], -1);
    return handle;
}

/* Sets the animation of sprite id to the animation index of
 * data_02127008, on the main screen. */
void setMainDigimonIconAnim(u32 index, s32 id) {
    if (index >= 9) {
        return;
    }
    setMainSpriteAnim(id, data_02127008[index], -1);
}

/* Sets the animation of sprite id to the animation index of
 * data_02127008, on the sub screen. */
void setSubDigimonIconAnim(u32 index, s32 id) {
    if (index >= 9) {
        return;
    }
    setSubSpriteAnim(id, data_02127008[index], -1);
}

/* Shows icon index (0 to 9) of data_0212701c through createMainSprite. */
s32 createMainEquipIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle = id;

    if (index >= 9) {
        index = 9;
    }
    if (handle == 0xFFFF) {
        handle = createMainSprite(data_0212701c[index], x, y, palette, 0);
    } else {
        createMainSpriteAt(data_0212701c[index], x, y, palette, 0, handle);
    }
    return handle;
}

/* The same as createMainEquipIconSprite through createSubSprite. */
s32 createSubEquipIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id) {
    s32 handle = id;

    if (index >= 9) {
        index = 9;
    }
    if (handle == 0xFFFF) {
        handle = createSubSprite(data_0212701c[index], x, y, palette, 0);
    } else {
        createSubSpriteAt(data_0212701c[index], x, y, palette, 0, handle);
    }
    return handle;
}

/* Changes sprite id to icon index of data_0212701c, in its place. */
void changeMainSpriteToEquipIcon(u32 index, s32 id) {
    struct Sprite *sprite = getMainSprite(id);

    if (index >= 9) {
        index = 9;
    }
    createMainSpriteAt(data_0212701c[index], sprite->x, sprite->y, sprite->palette, 0, id);
}

/* The same as changeMainSpriteToEquipIcon on the other screen. */
void changeSubSpriteToEquipIcon(u32 index, s32 id) {
    struct Sprite *sprite = getSubSprite(id);

    if (index >= 9) {
        index = 9;
    }
    createSubSpriteAt(data_0212701c[index], sprite->x, sprite->y, sprite->palette, 0, id);
}

/* Adds to a Digimon's unk72, kept within 0 to 100. */
s16 addDigimonUnk72(s32 id, s32 amount) {
    struct Digimon *digimon;

    digimon = getDigimon(id);
    digimon->unk72 += amount;
    if (digimon->unk72 > 100) {
        digimon->unk72 = 100;
    }
    if (digimon->unk72 < 0) {
        digimon->unk72 = 0;
    }
    return digimon->unk72;
}
