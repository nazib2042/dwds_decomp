#ifndef FIELD_MAP_MAP_SPRITE_H
#define FIELD_MAP_MAP_SPRITE_H

/* The map sprites of each screen: getting them, ending them and loading their
 * characters' files. */

#include "types.h"

struct MapSprite;

void endAllSubMapSprites(void);
void endAllMainMapSprites(void);
void requestEndSubMapSprite(u32 index);
void requestEndMainMapSprite(u32 index);
struct MapSprite *getSubMapSprite(u32 index);
struct MapSprite *getMainMapSprite(u32 index);
void func_ov000_021fa444(s32 character);
void loadMapCharacterAnim(s32 character);
s16 func_ov000_021fa780(s32 character, u16 palette);
s16 func_ov000_021fa940(s32 character, u16 palette);
void func_ov000_021fa628(s32 character, u16 palette);
void endSubMapSprite(u32 index);
void endMainMapSprite(u32 index);
s32 func_ov000_021faccc(s32 character, s32 x, s32 y, s32 palette);
s32 func_ov000_021fafac(s32 character, s32 x, s32 y, s32 palette);

#endif /* FIELD_MAP_MAP_SPRITE_H */
