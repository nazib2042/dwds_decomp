#ifndef ENGINE_SPRITE_SPRITE_RESOURCES_H
#define ENGINE_SPRITE_SPRITE_RESOURCES_H

#include "types.h"

/* The lookup of the sprite resources: palettes, cells and characters. */

struct Sprite;

s16 findSpritePalette(s16 id);
s16 findFreeSpritePalette(void);
s16 findSpriteCells(s16 id);
s16 findSpriteChars(s16 id);
void func_020400f8(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
void func_02040224(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
void func_02040350(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
void func_02040468(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
void func_020405d8(struct Sprite *sprite, s32 kind);
void func_02040774(struct Sprite *sprite, s32 kind, u16 arg);
void func_02040928(struct Sprite *sprite, s32 kind, u16 arg);

#endif /* ENGINE_SPRITE_SPRITE_RESOURCES_H */
