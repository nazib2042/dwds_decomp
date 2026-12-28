#ifndef FARM_GOODS_PLACING_H
#define FARM_GOODS_PLACING_H

/* Placing goods on a spot of the farm's layout, and opening the goods panel. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e5cb4;
extern s32 data_021e5cc4;

struct ButtonGroup;
struct FarmTaskState;
struct GoodsPlacement;
struct Task0228e23c;

void freeGoodsPlacementActors(struct GoodsPlacement *placement);
void onGoodsPlacementButton(s16 touched, s16 cursor, struct ButtonGroup *buttons);
void openGoodsPanel(s32 goodsId, s8 view, s8 palette);
void onGoodsListButton(s16 touched, s16 selected, struct ButtonGroup *buttons);
void tickFarmGoodsListTask(void);
void tickGoodsPlacementTask(void);
void createGoodsPlacementActors(s16 x, s16 y, struct GoodsPlacement *task, struct FarmTaskState *farm);
s32 findNearestFreeGoodsSpot(s16 (*positions)[2], s32 count, struct GoodsPlacement *task, struct Task0228e23c *list,
                             struct FarmTaskState *farm);

extern s8 data_ov005_022a1ba4[6];
extern s16 data_ov005_022a1bac[3];

#endif /* FARM_GOODS_PLACING_H */
