#ifndef ENGINE_DIGIMON_GAME_DATA_H
#define ENGINE_DIGIMON_GAME_DATA_H

/* Loading the game's data files: species, enemy, skill, encounter, item and equipment records, and
 * the Digimon lookups. */

#include "engine/data.h"
#include "types.h"

extern u8 data_0210bc6c[50][0x18];
extern s32 data_0210c6a4;
extern u8 data_0210c11c[][8];
extern u8 data_02113698[][0x18];
extern u16 data_021da778;
extern u16 data_021da77c;
extern u16 data_021da780;
extern u16 data_021da784;
extern u16 data_021da788;
extern char data_02137658[];
extern char data_0213765c[];
extern char data_02137668[];
extern char data_0213766c[];
extern char data_02137678[];
extern char data_0213767c[];
extern char data_02137688[];
extern char data_0213768c[];
extern char data_02137698[];
extern char data_0213769c[];
extern u8 data_021da998[];
extern u8 data_021dac48[];
extern u8 data_021daf28[];
extern u8 data_021da798[];
extern u8 data_021db278[];

struct EnemyData;
struct EncounterRecord;
struct SkillData;
struct SpeciesData;

s32 *getPartySlots(void);
s32 *getSpeciesOrderTable(void);
s32 getItemCategory(u32 item);
void *getConsumableItemData(u32 item);
struct SpeciesData *loadSpeciesData(); /* (s32 id), left open for a caller that passes none */
void *getDigimonAt(s32 index);
void *getDigimon(s32 id);
s32 canDigivolveToSpecies();
s32 findFreeDigimonIndex(void);
void *getAbilityData(u32 index);
struct SkillData *getSkillData(u32 index);
s32 findDigimonIndex(s32 id);
s32 getActivePartyDigimonId(s16 index);
struct EncounterRecord *getEncounterData(u32 id);
u8 *loadDigivolutionData(s32 id);
u8 *getEquipmentData(u32 id);
struct EnemyData *getEnemyData(s32 id);

extern s32 data_ov005_022a1d14;

#endif /* ENGINE_DIGIMON_GAME_DATA_H */
