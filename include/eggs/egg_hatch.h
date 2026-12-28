#ifndef EGGS_EGG_HATCH_H
#define EGGS_EGG_HATCH_H

/* Hatching a DigiEgg, rolling its species and checking whether it is ready, and the farm-choice
 * helpers in the same unit. */

#include "types.h"

struct Digimon;
struct Farm;

s32 getOtherDsFarmIdAtPlace(s32 place);
s16 getOtherDsFarmLayoutIndex(s32 id);
void openOtherDsFarmStatus(s32 id, s32 gfxSlot);
void drawOtherDsFarmStatus(s32 id);
s16 *getOtherDsFarmLayout(s32 id);
s32 countOtherDsFarms(void);
s16 rollEggSpecies(s16 kind);
BOOL isEggReadyToHatch(struct Digimon *egg);
struct Farm *getOtherDsFarmAtPlace(s32 place);
s8 getOtherDsFarmPlace(s32 id);
s32 findOtherDsFarmWithDigimon(s32 id);
void placeOtherDsFarmOnSubScreen(s32 id, s16 x, s16 y);
void growHatchedEggStats(struct Digimon *digimon, s32 rate);
void hatchEgg(struct Digimon *egg);
s32 pickEggKindFromParents(struct Digimon *parentA, struct Digimon *parentB);

#endif /* EGGS_EGG_HATCH_H */
