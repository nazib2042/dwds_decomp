#ifndef ENGINE_DIGIMON_DIGIMON_RECORDS_H
#define ENGINE_DIGIMON_DIGIMON_RECORDS_H

/* The save's Digimon records: creating, copying and healing them, their flags, experience and
 * counts. */

#include "engine/data.h"
#include "types.h"

extern struct Digimon data_021db82c[40];

struct Digimon;
struct DigimonHistory;
struct SaveData;

void initDigimonHistory(struct DigimonHistory *history, s32 species);
void buildDigimonRecord(s32 species, struct Digimon *digimon);
void freeDigimonRecord(s32 id);
void clearDigimonStatusBits(void *record, u16 bits);
s32 removeDigimonFromPartyWithReserve(s32 id);
u16 getDigimonStatusBits(struct Digimon *digimon);
void setDigimonStatusBits(void *record, u16 bits);
void clearEquipmentAndItems(struct SaveData *save);
void initDigimonRecords(struct SaveData *save);
u16 getDigimonStatusBitsById(s32 id);
s32 getPartyDigimonId(s32 slot);
void setPartySlotDigimon(s32 slot, s32 id);
void clearDigimonStatusBitsById(s32 id, u16 bits);
void setDigimonStatusBitsById(s32 id, u16 bits);
s32 countPartyDigimon(void);
s32 getDigimonPartySlot(s32 id);
s32 removeDigimonFromParty(s32 id);
void clearPartySlots(void);
u8 pickRandomMaskBit(s32 mask);
s32 addDigimon(s32 species);

#endif /* ENGINE_DIGIMON_DIGIMON_RECORDS_H */
