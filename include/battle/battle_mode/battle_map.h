#ifndef BATTLE_BATTLE_MODE_BATTLE_MAP_H
#define BATTLE_BATTLE_MODE_BATTLE_MAP_H

/* The battle map: its files in /dat/btmap/, its scroll and the task that
 * scrolls it. */

#include "battle/battle_mode/data.h"
#include "types.h"

void startMapScrollTask(void);
void loadBattleMap(s32 map, s16 x, s16 y);
void startBattleMapScroll(void);
void loadBattleMapData(s32 map);
void uploadBattleMapGraphics(void);

extern const struct BattleMapFiles *data_ov002_022587b0[]; /* the layers' "%sa..." files */
extern const struct BattleMapFiles *data_ov002_022588c4[]; /* the second layers' "%sb..." files */
extern const struct BattleMapLayerFile *data_ov002_02258588[]; /* the layers' file names */
extern const struct BattleMapLayerFile *data_ov002_0225869c[]; /* the second layers' file names */
extern char data_ov002_02256f80[];
extern char data_ov002_02256f8c[];
extern char data_ov002_02256f98[];
extern char data_ov002_02256fa4[];
extern char data_ov002_02256fb0[];
extern char data_ov002_02256fbc[];
extern char data_ov002_02256fc8[];
extern char data_ov002_02256fd4[];
extern char data_ov002_02256fe0[];
extern char data_ov002_02256fec[];
extern struct BattleMapLayer data_021ab8e8[8];
extern struct BattleMapLayer data_021ab868[8];
extern u16 data_ov002_02256f60[]; /* the 16 white colors of the map palette's top row */
extern u16 data_ov002_0225a760;   /* frames the layers have animated */
extern struct CharacterData *data_ov002_0225a764;
extern struct ScreenData *data_ov002_0225a768;
extern struct NNSG2dPaletteData *data_ov002_0225a76c;
extern struct ScreenData *data_ov002_0225a774;
extern struct NNSG2dPaletteData *data_ov002_0225a778;
extern struct CharacterData *data_ov002_0225a77c;
extern struct BgGraphics data_ov002_0225a780;
extern struct BgGraphics data_ov002_0225a798;
extern u16 data_021b2d68[];

#endif /* BATTLE_BATTLE_MODE_BATTLE_MAP_H */
