#include "engine/digimon/digimon_records.h"
#include "battle/exp_level_up.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/save/progress.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "farm/farms.h"
#include "items/inventory.h"

/* The first 0x10 bytes of a name; buildDigimonRecord copies them from the short
 * name table before ending the name with 0xFFFF. */
struct ShortName {
    u8 bytes[0x10];
};

/* The fields of a species' digivolution record (loadDigivolutionData) that
 * initDigimonHistory reads. */
struct DigivolutionRecord {
    u8 unk0[0x54];
    /* 0x54 */ s32 prevSpecies;
};

/* Initializes the 40 Digimon records' species fields to -1. */
void initDigimonRecords(struct SaveData *save) {
    struct Digimon *digimon = save->digimon;
    s32 i;

    for (i = 0; i < 40; i++) {
        digimon[i].species = -1;
    }
}

/* Empties the equipment and item stocks and the key items. */
void clearEquipmentAndItems(struct SaveData *save) {
    /* match depends on the declaration order: it gives the original's
     * registers for the loops. */
    s32 i;
    struct EquipSlot *weapon    = save->weaponStock;
    struct EquipSlot *armor     = save->armorStock;
    struct EquipSlot *accessory = save->accessoryStock;
    struct ItemSlot *items      = save->itemStock;
    u16 *keyItems               = save->keyItems;

    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        weapon[i].item = 0xFFFF;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        armor[i].item = 0xFFFF;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        accessory[i].item = 0xFFFF;
    }
    for (i = 0; i < EQUIP_STOCK_SIZE; i++) {
        items[i].item = 0xFFFF;
    }
    for (i = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        keyItems[i] = 0xFFFF;
    }
}

/* Picks one of the bits set in mask at random and returns its number. */
u8 pickRandomMaskBit(s32 mask) {
    u8 bits[8];
    u16 count;
    s32 i;

    count = 0;
    for (i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            bits[count] = i;
            count++;
        }
    }
    return bits[(u8) (getRandom(0xFFFF) % count)];
}

/* Empties the 10 party slots. */
void clearPartySlots(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        SAVE->party[i] = 0;
    }
}

/* Puts a Digimon in a party slot. */
void setPartySlotDigimon(s32 slot, s32 id) {
    data_021db804[slot] = id;
}

/* Takes a Digimon out of the party, frees what it has equipped and, if it
 * was in the first 5 slots, moves a reserve Digimon up when fewer than 3
 * remain there. Returns its slot, or -1. */
s32 removeDigimonFromPartyWithReserve(s32 id) {
    /* match depends on the declaration order: it gives the original's
     * registers for the loops. */
    s32 *party = data_021db804;
    s32 i;
    s32 count;
    s32 j;
    s32 empty;

    for (i = 0; i < 10; i++) {
        if (id == party[i]) {
            party[i] = 0;
            break;
        }
    }
    if (i == 10) {
        return -1;
    }
    unequipWeapon(id);
    unequipArmor(id);
    unequipAccessory(id);
    if (i < 5) {
        count = 0;
        for (j = 0; j < 5; j++) {
            if (party[j] != 0) {
                count++;
            }
        }
        if (count < 3) {
            for (j = 0; j < 5; j++) {
                if (party[j + 5] != 0) {
                    empty = 0;
                    while (party[empty] != 0) {
                        empty++;
                    }
                    party[empty] = party[j + 5];
                    party[j + 5] = 0;
                    break;
                }
            }
        }
    }
    return i == 10 ? -1 : i;
}

/* Takes a Digimon out of the party and frees what it has equipped
 * (unequipWeapon, unequipArmor, unequipAccessory). Returns its slot, or -1. */
s32 removeDigimonFromParty(s32 id) {
    s32 *party;
    s32 i;

    party = data_021db804;
    for (i = 0; i < 10; i++) {
        if (id == party[i]) {
            party[i] = 0;
            break;
        }
    }
    if (i == 10) {
        return -1;
    }
    unequipWeapon(id);
    unequipArmor(id);
    unequipAccessory(id);
    return i;
}

/* Returns the id of the Digimon in a party slot. */
s32 getPartyDigimonId(s32 slot) {
    return data_021db804[slot];
}

/* Returns the party slot of a Digimon, or -1. */
s32 getDigimonPartySlot(s32 id) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (id == SAVE->party[i]) {
            break;
        }
    }
    if (i == 10) {
        i = -1;
    }
    return i;
}

/* Sets status bits (unk108) of a Digimon by its id. */
void setDigimonStatusBitsById(s32 id, u16 bits) {
    setDigimonStatusBits(getDigimon(id), bits);
}

/* Sets status bits (unk108) of a Digimon. record is a void * for the callers
 * that still hold a Digimon as an s32 *. */
void setDigimonStatusBits(void *record, u16 bits) {
    struct Digimon *digimon = record;

    digimon->unk108 |= bits;
}

/* Clears status bits (unk108) of a Digimon by its id. */
void clearDigimonStatusBitsById(s32 id, u16 bits) {
    clearDigimonStatusBits(getDigimon(id), bits);
}

/* Clears status bits (unk108) of a Digimon, or of every Digimon kept when
 * record is NULL. */
void clearDigimonStatusBits(void *record, u16 bits) {
    struct Digimon *digimon = record;
    s32 i;

    if (digimon == NULL) {
        for (i = 0; i < 40; i++) {
            if (SAVE->digimon[i].id != 0) {
                SAVE->digimon[i].unk108 &= ~bits;
            }
        }
        return;
    }
    digimon->unk108 &= ~bits;
}

/* Returns the status bits (unk108) of a Digimon by its id. */
u16 getDigimonStatusBitsById(s32 id) {
    return getDigimonStatusBits(getDigimon(id));
}

/* Returns the status bits (unk108) of a Digimon: 0x10 for an egg, 0x20 for
 * one of the other DS's. */
u16 getDigimonStatusBits(struct Digimon *digimon) {
    return digimon->unk108;
}

/* Counts the Digimon in the party. */
s32 countPartyDigimon(void) {
    s32 i;
    s32 count;

    i     = 0;
    count = 0;
    do {
        if (SAVE->party[i] != 0) {
            count++;
        }
        i++;
    } while (i < 10);
    return count;
}

/* Adds a Digimon of a species in the first free record, with a new id, and
 * returns its index, or -1 when the 40 are in use. */
s32 addDigimon(s32 species) {
    s32 i;
    struct Digimon *records = data_021db82c;
    struct Digimon *digimon;

    for (i = 0; i < 40; i++) {
        if (records[i].id == 0) {
            digimon = &records[i];
            MI_CpuFill8(digimon, 0, sizeof(struct Digimon));
            digimon->id = takeNextId();
            buildDigimonRecord(species, digimon);
            records[i].expToNext = getLevelUpExpById(records[i].id, records[i].level);
            setSpeciesFlags640And7D0(species);
            clearDigimonParents(digimon->parents);
            recordDigimonRecordCount();
            return i;
        }
    }
    return -1;
}

/* Frees a Digimon's record by its id, taking it out of the party and the farm
 * first. */
void freeDigimonRecord(s32 id) {
    struct Digimon *digimon = getDigimon(id);

    if (digimon == NULL) {
        return;
    }
    removeDigimonFromPartyWithReserve(id);
    removeFarmDigimon(id);
    digimon->id = 0;
}

/* Builds a new Digimon's record from its species' record. */
void buildDigimonRecord(s32 species, struct Digimon *digimon) {
    struct SpeciesData *speciesData;
    u8 *name;
    s32 i;

    speciesData      = loadSpeciesData(species);
    name             = getSpeciesShortName(species);
    digimon->species = species;
    /* match depends on copying the name as a 16-byte struct: it gives the
     * original's two-byte copy loop. */
    *(struct ShortName *) digimon->name = *(struct ShortName *) name;
    ((s16 *) digimon->name)[8]          = -1;
    digimon->unk1A                      = speciesData->unk3;
    digimon->expCurve                   = speciesData->expCurve;
    digimon->growth                     = speciesData->growth;
    digimon->unk1D                      = pickRandomMaskBit(speciesData->unk26);
    digimon->stage                      = getSpeciesStage(species);
    digimon->abilities[0]               = speciesData->ability;
    digimon->abilities[1]               = -1;
    digimon->abilities[2]               = -1;
    digimon->abilities[3]               = -1;
    digimon->unk2C[0]                   = species;
    digimon->unk2C[1]                   = -1;
    digimon->unk2C[2]                   = -1;
    digimon->unk2C[3]                   = -1;
    digimon->skills[0]                  = speciesData->skills[0];
    digimon->skills[1]                  = speciesData->skills[1];
    digimon->skills[2]                  = speciesData->skills[2];
    digimon->skills[3]                  = speciesData->skills[3];
    digimon->skills[4]                  = 0xFFFF;
    digimon->skills[5]                  = 0xFFFF;
    digimon->skills[6]                  = 0xFFFF;
    digimon->unk62[0]                   = 0xFFFF;
    digimon->unk62[1]                   = 0xFFFF;
    digimon->unk62[2]                   = 0xFFFF;
    digimon->unk62[3]                   = 0xFFFF;
    digimon->unk62[4]                   = 0xFFFF;
    digimon->unk62[5]                   = 0xFFFF;
    digimon->unk62[6]                   = 0xFFFF;
    digimon->history.unk50              = speciesData->unk16;
    digimon->history.resistances[3]     = speciesData->resistances[3];
    digimon->history.resistances[4]     = speciesData->resistances[4];
    digimon->history.resistances[6]     = speciesData->resistances[6];
    digimon->history.resistances[5]     = speciesData->resistances[5];
    digimon->history.resistances[2]     = speciesData->resistances[2];
    digimon->history.resistances[1]     = speciesData->resistances[1];
    digimon->history.resistances[0]     = speciesData->resistances[0];
    digimon->hp                         = speciesData->hp;
    digimon->maxHp                      = speciesData->hp;
    digimon->mp                         = speciesData->mp;
    digimon->maxMp                      = speciesData->mp;
    digimon->attack                     = speciesData->attack;
    digimon->defense                    = speciesData->defense;
    digimon->spirit                     = speciesData->spirit;
    digimon->speed                      = speciesData->speed;
    digimon->unk50                      = speciesData->unk12;
    digimon->maxLevel                   = speciesData->aptitude;
    digimon->unk70                      = 0x21;
    digimon->unk72                      = 0;
    digimon->level                      = speciesData->level;
    digimon->unk10C                     = 0;
    digimon->unk108                     = 0;
    for (i = 0; i < 9; i++) {
        ((s32 *) digimon->exp)[i] = 0;
    }
    initDigimonHistory(&digimon->history, species);
}

/* Fills a new Digimon's history: its stage's bits, the species' forms up to
 * its stage and the species' fight record's set of seen forms. */
void initDigimonHistory(struct DigimonHistory *history, s32 species) {
    /* match depends on the declaration order: it gives the original's
     * registers for count and the record. */
    s32 count;
    s32 i;
    s32 stage;
    struct DigivolutionRecord *record;

    stage         = getSpeciesStage(species);
    history->unk0 = 0;
    switch (stage) {
        case 0:
            history->unk0 |= 0x1C;
            history->unk4E = 0;
            count          = 1;
            break;
        case 1:
            history->unk0 |= 0x18;
            history->unk4E = 1;
            count          = 2;
            break;
        case 2:
            history->unk0 |= 0x10;
            history->unk4E = 2;
            count          = 3;
            break;
        case 3:
        case 5:
            history->unk4E = 3;
            count          = 4;
            break;
        case 4:
            history->unk4E = 4;
            count          = 5;
            break;
    }
    setBit(species, (u16 *) history->unk18);
    memset(history->forms, -1, sizeof(history->forms));
    record            = (struct DigivolutionRecord *) loadDigivolutionData(species);
    i                 = count - 1;
    history->forms[i] = species;
    for (; i >= 1; i--) {
        if (record->prevSpecies == -1) {
            return;
        }
        setBit(record->prevSpecies, (u16 *) history->unk18);
        history->forms[i - 1] = record->prevSpecies;
        record                = (struct DigivolutionRecord *) loadDigivolutionData(record->prevSpecies);
    }
}
