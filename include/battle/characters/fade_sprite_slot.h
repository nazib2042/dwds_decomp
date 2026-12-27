#ifndef BATTLE_CHARACTERS_FADE_SPRITE_SLOT_H
#define BATTLE_CHARACTERS_FADE_SPRITE_SLOT_H

/* The fade of a range of colours, the lists of effect sprites and the effects'
 * tasks. */

#include "battle/characters/data.h"
#include "types.h"

void initBgEffects(void);
void freeListSprites(void);
void endAllMainListSprites(void);
void clearListSprites(void);
u8 isFadeDone(void);
void clearFadeTask(void);
u8 isMoveScriptDone(void);
void stopMainBgEffectTask(void);
void startSubBgEffectTask(void);
void startMainBgEffectTask(void);
void stopListSpriteTask(void);
void startListSpriteTask(void);
void tickFadeTask(void);
void startFadeTask(s16 start, s16 count, s16 level);
BOOL runMoveScriptCommand(void);
u8 isMainListSpriteDone(u32 index);
void tickListSprites(void);
void startMainListSprite(s32 kind, s32 palette, s16 x, s16 y, u16 seq, u32 index);
void startSubListSprite(s32 kind, s32 palette, s16 x, s16 y, u16 seq, u32 index);
void endSubListSprite(s32 index);
void endMainListSprite(s32 index);

extern s16 data_ov001_0222b1fc;
extern s16 data_ov001_0222b200;
extern s16 data_ov001_0222b204;
extern s16 FADE_LEVEL;
extern s16 data_ov001_0222b20c;
extern struct FadeTask *FADE_TASK;
extern struct Task *MAIN_BG_EFFECT_TASK;
extern struct Task *SUB_BG_EFFECT_TASK;
extern s32 data_ov001_0222aff4;
extern struct Task *LIST_SPRITE_TASK;
extern struct ListSprite MAIN_LIST_SPRITES[LIST_SPRITE_COUNT];
extern struct ListSprite SUB_LIST_SPRITES[LIST_SPRITE_COUNT];

#endif /* BATTLE_CHARACTERS_FADE_SPRITE_SLOT_H */
