#ifndef BATTLE_BATTLE_MODE_MAP_SCROLL_H
#define BATTLE_BATTLE_MODE_MAP_SCROLL_H

/* The scroll of the battle map: the stylus near an edge of the screen scrolls
 * it, and a task runs it every frame. */

#include "engine/data.h"
#include "types.h"

extern u8 TOUCH_SCROLL_ENABLED;
extern struct MapScroll BATTLE_MAP_SCROLL;

void setMapScroll(s16 x, s16 y);
void enableTouchScroll(void);
void disableTouchScroll(void);
void scrollMapByTouch(void);
void tickMapScrollTask(void);
void updateBattleMapScroll(void);
void freeBattleMap(void);
struct BattleMapLayerAnim;
u16 findMapLayerAnimStep(struct BattleMapLayerAnim *anim, u16 frame);
void updateMapLayerAnims(void);
void scrollMapBy(union Fixed16 dx, union Fixed16 dy);

extern s32 data_ov002_0225a770;

#endif /* BATTLE_BATTLE_MODE_MAP_SCROLL_H */
