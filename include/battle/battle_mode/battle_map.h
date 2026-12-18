#ifndef BATTLE_BATTLE_MODE_BATTLE_MAP_H
#define BATTLE_BATTLE_MODE_BATTLE_MAP_H

/* The battle map: its files in /dat/btmap/, its scroll and the task that
 * scrolls it. */

#include "types.h"

void startMapScrollTask(void);
void loadBattleMap(s32 map, s16 x, s16 y);
void func_ov002_0222c318(void);
void func_ov002_0222be1c(s32 map);
void func_ov002_0222bac8(void);

#endif /* BATTLE_BATTLE_MODE_BATTLE_MAP_H */
