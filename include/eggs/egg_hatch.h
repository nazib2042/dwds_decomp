#ifndef EGGS_EGG_HATCH_H
#define EGGS_EGG_HATCH_H

/* Hatching a DigiEgg, rolling its species and checking whether it is ready, and the farm-choice
 * helpers in the same unit. */

#include "types.h"

struct Digimon;
struct Farm;

s32 func_0209a38c(s32 place);
s16 func_0209a408(s32 id);
void func_0209a1b8(s32 id, s32 gfxSlot);
void func_0209a1f8(s32 id);
s16 *func_0209a3dc(s32 id);
s32 func_0209a2d8(void);
s16 rollEggSpecies(s16 kind);
BOOL isEggReadyToHatch(struct Digimon *egg);
struct Farm *func_0209a220(s32 place);
s8 func_0209a31c(s32 id);
s32 func_0209a270(s32 id);
void func_0209a420(s32 id, s16 x, s16 y);
void func_02099d70(struct Digimon *digimon, s32 rate);
void func_02099eec(struct Digimon *egg);
s32 func_02099fa4(struct Digimon *parentA, struct Digimon *parentB);

#endif /* EGGS_EGG_HATCH_H */
