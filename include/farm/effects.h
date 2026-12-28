#ifndef FARM_EFFECTS_H
#define FARM_EFFECTS_H

/* Putting the effects of goods and events on a digimon, and the goods' icon. */

#include "types.h"

struct Digimon;
struct FarmEffect;

u16 getFarmGoodsIcon(void);
void createFarmGoodsIcon(s32 kind, s16 x, s16 y);
void applyFarmEffect(struct Digimon *digimon, s32 *after, s32 *before, struct FarmEffect *effect);
void applyEventEffect(struct Digimon *digimon, s32 *after, s32 *before, u16 event, u16 n);
void applyGoodsEffect(struct Digimon *digimon, s32 *after, s32 *before, u32 id);
void tickFarmEventTask(void);
void freeFarmGoodsIcon(void);

extern s32 data_ov005_022a1ddc[9]; /* the farm's daily EXP by type */
extern struct FarmEventGraphic data_ov005_022a1c38[50]; /* the events' sprites and sounds */
extern s32 data_02118538[]; /* the farm effects' texts */

#endif /* FARM_EFFECTS_H */
