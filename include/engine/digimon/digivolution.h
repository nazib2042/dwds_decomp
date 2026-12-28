#ifndef ENGINE_DIGIMON_DIGIVOLUTION_H
#define ENGINE_DIGIMON_DIGIVOLUTION_H

#include "engine/data.h"
#include "types.h"

/* The stat conversion tables the digivolution functions use. */
extern s8 data_0210ae04[5][5];
extern s16 data_0210ae20[][6];
extern s16 data_0210ae74[][6];
extern s16 data_0210aec8[][7];

BOOL digivolveDigimon(struct Digimon *digimon, s32 species, s16 *ability);
BOOL convertDigimonSpecies(struct Digimon *digimon, s32 species, s16 *ability);
void rebuildDigimonStats(struct Digimon *digimon, s32 species);
BOOL addDigivolutionSlot(struct Digimon *digimon, s16 id);

#endif /* ENGINE_DIGIMON_DIGIVOLUTION_H */
