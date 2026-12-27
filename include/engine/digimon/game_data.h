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

s32 *func_020a1238(void);
s32 *func_020a1244(void);
s32 func_020a1318(u32 item);
void *func_020a1410(u32 item);
struct SpeciesData *loadSpeciesData(); /* (s32 id), left open for a caller that passes none */
void *getDigimonAt(s32 index);
void *getDigimon(s32 id);
s32 func_020a1bac();
s32 findFreeDigimonIndex(void);
void *func_020a1250(u32 index);
struct SkillData *func_020a1268(u32 index);
s32 findDigimonIndex(s32 id);
s32 func_020a11e0(s16 index);
struct EncounterRecord *func_020a128c(u32 id);
u8 *func_020a137c(s32 id);
u8 *func_020a142c(u32 id);
struct EnemyData *func_020a14e8(s32 id);

extern s32 data_ov005_022a1d14;

#endif /* ENGINE_DIGIMON_GAME_DATA_H */
