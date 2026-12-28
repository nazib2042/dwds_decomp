#ifndef FARM_FARM_QUERIES_H
#define FARM_FARM_QUERIES_H

/* Farm queries: a farm's kind, layout, name and goods capacity, and the farm a
 * digimon lives in. */

#include "types.h"

struct Farm;
struct FarmKind;
struct FarmLayout;

u16 *getFarmName(s32 place);
void *getFarmLayout(s32 index);
struct FarmKind *getFarmKindById(s32 id);
s32 getFarmFoodProducedById(s32 id);
/* Takes a digimon id; isSaveDigimonInGroup is still written calling it with no
 * arguments (its binary passes data_021df5f8 + 0x43C). */
s32 getDigimonFarmId();
struct FarmKind *getFarmKind(s32 kind);
struct Farm *findFarmOfDigimonAt(s16 index);
s32 countFarmGoods(s32 id);
u16 getFarmLayoutIndex(s32 slot);
struct FarmLayout *getFarmLayoutById(s32 id);
struct FarmLayout *getFarmLayoutBySlot(s32 slot);
s16 getFarmGoodsCapacity(s32 id);
s32 makeTempFarm(s8 kind, struct Farm *farm);
void setFarmName(s32 id, u16 *name);
struct Farm *findDigimonFarm(s32 id);
s32 getDigimonFarmPlace(s32 id);
s32 countFarmDigimonWithStatusBit1(s32 id);
s32 countFarmDigimonWithSpecies(s32 id, s32 value);
s32 countFarms(void);
void countFarmDigimonByStage(s32 id, s32 *counts, s32 unk);

extern const struct FarmKind FARM_KINDS[10];
extern const struct FarmLayout FARM_LAYOUTS[35];

#endif /* FARM_FARM_QUERIES_H */
