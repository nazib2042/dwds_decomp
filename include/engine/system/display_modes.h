#ifndef ENGINE_SYSTEM_DISPLAY_MODES_H
#define ENGINE_SYSTEM_DISPLAY_MODES_H

/* Species and where the Digimon kept are: the species table data_02111bf8,
 * the stages, and counts of the Digimon kept. */

#include "engine/data.h"
#include "types.h"

extern s32 data_02111c00[][4];
extern u16 data_02111c04[];
#define data_02111c06 (&data_02111c04[1])
extern s32 data_02111bf8[][4];
extern s32 data_02111bfc[][4];

/* The stages, as the texts 32 to 37 of data_0210b7f0 name them. */
#define STAGE_IN_TRAINING 0
#define STAGE_ROOKIE 1
#define STAGE_CHAMPION 2
#define STAGE_ULTIMATE 3
#define STAGE_MEGA 4
#define STAGE_ARMOR 5

/* Where a Digimon is (getDigimonPlace). */
#define PLACE_GROUP 0
#define PLACE_PARTY 1
#define PLACE_ELSEWHERE 2

s32 getSpeciesEffectiveStage(s32 stage);
s32 getSpeciesStage(s32 species);
s32 findSpeciesByKey(s32 key);
s32 countDigimonOfSpecies(s32 species);
s32 countKeptDigimon(void);
void setupDisplayModeScreens(s32 mode);
s32 getDigimonSortPlace(s32 id);
s32 getDigimonPlace(s32 id);
s32 getSpeciesRecordByte3(s32 species);
u16 getSpeciesUnkE(s32 species);
s32 getSpeciesUnkC(s32 species);
s32 getSpeciesFormNumber(s32 species);
s32 getSpeciesKey(s32 species);
s32 countDigimonAtStage(u8 stage);
s32 countDigimonWithUnk1A(s32 value);
s32 countDigimonWithUnk1D(s32 value);

#endif /* ENGINE_SYSTEM_DISPLAY_MODES_H */
