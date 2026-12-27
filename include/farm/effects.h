#ifndef FARM_EFFECTS_H
#define FARM_EFFECTS_H

/* Putting the effects of goods and events on a digimon, and the goods' icon. */

#include "types.h"

struct Digimon;
struct FarmEffect;

u16 func_ov005_0228f924(void);
void func_ov005_0228f954(s32 kind, s16 x, s16 y);
void applyFarmEffect(struct Digimon *digimon, s32 *after, s32 *before, struct FarmEffect *effect);
void applyEventEffect(struct Digimon *digimon, s32 *after, s32 *before, u16 event, u16 n);
void applyGoodsEffect(struct Digimon *digimon, s32 *after, s32 *before, u32 id);
void tickFarmEventTask(void);
void func_ov005_0228f8a8(void);

extern s32 data_ov005_022a1ddc[]; /* the farm's daily EXP by type */
extern s16 data_ov005_022a1c3a[]; /* the events' sounds, every 4 bytes from 0x022a1c3a */
extern u16 data_ov005_022a1c38[]; /* the events' sprites, every 4 bytes */
extern s32 data_02118538[];       /* the farm effects' texts */

#endif /* FARM_EFFECTS_H */
