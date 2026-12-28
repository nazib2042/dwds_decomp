#ifndef ENGINE_DIGIMON_SPECIES_FLAGS_H
#define ENGINE_DIGIMON_SPECIES_FLAGS_H

/* The species' flags and records: the party, seen and obtained flags, stress and the Digimon list
 * lookups. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021db804[10];
extern u16 data_02126ff8[];
extern s16 data_02127008[];
extern u16 data_0212701c[];

void setSubDigimonIconAnim(u32 index, s32 id);
void setMainDigimonIconAnim(u32 index, s32 id);
s32 getFarmEventUnk0Step(s16 event);
void advanceSaveUnk3E34(void);
u8 getSaveUnk3E34(void);
s32 getSpeciesFlag4B0(s32 species);
s32 getSpeciesFlag7D0(s32 species);
void setSpeciesFlag7D0(s32 species);
s16 countSpeciesFlags7D0(void);
void setSpeciesFlags640And7D0(s32 species);
s32 addDigimonToParty(s32 id);
void copyPartyToSave(s32 *party);
void setSpeciesFlag4B0UnlessFlag640(s32 species);
s32 getSpeciesFlag640(s32 species);
s16 addDigimonUnk72(s32 id, s32 amount);
void swapPartyDigimon(s32 a, s32 b);
void changeSubSpriteToEquipIcon(u32 index, s32 id);
void changeMainSpriteToEquipIcon(u32 index, s32 id);
s32 createSubEquipIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s32 createMainEquipIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s32 createSubDigimonIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s32 createMainDigimonIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s32 createSubSkillIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s32 createMainSkillIconSprite(u32 index, s32 x, s32 y, s32 palette, u16 id);
s16 countListedSpeciesFlags640(void);
s32 findFreePartySlot(void);
s32 getReservePartyDigimonId(s16 index);

#endif /* ENGINE_DIGIMON_SPECIES_FLAGS_H */
