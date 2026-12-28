#ifndef BATTLE_CHARACTERS_CHR_SYSTEM_H
#define BATTLE_CHARACTERS_CHR_SYSTEM_H

/* Starting each screen's battle characters, the tile offset of the main
 * screen's effects, and the effects' ends. */

#include "battle/characters/data.h"
#include "types.h"

void clearBattleChrState(void);
struct BgEffect;
struct BgEffectFrame;
struct BgEffectFrame *func_ov001_021fd2f8(struct BgEffect *effect);
void startMainBgEffect(s32 effect, s32 vramSlot, s16 x, s16 y, u16 limit, u32 slot);
void startSubBgEffect(s32 effect, s32 vramSlot, s16 x, s16 y, u16 limit, u32 slot);
void disableEffectTileOffset(void);
void enableEffectTileOffset(void);
void setEffectTileOffset(s16 x, s16 y);
void freeSubBgEffects(void);
void freeMainBgEffects(void);
void endAllSubBgEffects(void);
void endAllMainBgEffects(void);
void endSubBgEffect(u32 slot);
void endMainBgEffect(u32 slot);
void initMainBattleChrs(s32 size);
void initSubBattleChrs(s32 size);
void tickSubBgEffects(void);
void tickMainBgEffects(void);
u8 isSubBgEffectDone(s32 slot);
u8 isMainBgEffectDone(s32 slot);
void requestEndSubBgEffect(u32 slot);
void requestEndMainBgEffect(u32 slot);
u16 getSubBgEffectPalette(s32 effect);
u16 getMainBgEffectPalette(s32 effect);
void freeBgEffectFiles(s32 effect);

extern u8 EFFECT_TILE_OFFSET_OFF;
extern s16 EFFECT_TILE_OFFSET_Y;
extern s16 EFFECT_TILE_OFFSET_X;
extern struct BgEffect MAIN_BG_EFFECTS[BG_EFFECT_COUNT];
extern struct BgEffect SUB_BG_EFFECTS[BG_EFFECT_COUNT];
/* The VRAM base functions each background of either screen uses, indexed by
 * an effect's background: start and tick of the main and sub screens. */
extern s32 (*const data_ov001_02200524[4])(void);
extern s32 (*const data_ov001_02200534[4])(void);
extern s32 (*const data_ov001_02200544[4])(void);
extern s32 (*const data_ov001_02200554[4])(void);

#endif /* BATTLE_CHARACTERS_CHR_SYSTEM_H */
