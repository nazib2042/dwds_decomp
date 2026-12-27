#ifndef ENGINE_SPRITE_SPRITE_RESOURCES_H
#define ENGINE_SPRITE_SPRITE_RESOURCES_H

#include "engine/data.h"
#include "types.h"

extern struct SpritePalette SPRITE_PALETTES[SPRITE_RESOURCE_COUNT];
extern struct SpriteCells SPRITE_CELLS[SPRITE_RESOURCE_COUNT];
extern struct SpriteChars SPRITE_CHARS[SPRITE_RESOURCE_COUNT];
extern char *data_02130ea0[]; /* the sprite palette files' names */
extern char data_0212f030[];
extern char data_0212f03c[];
extern char data_0212f048[];
extern char data_0212f054[];
extern char data_0212f060[];
extern char data_0212f064[];
extern char data_0212f070[];
extern char data_0212f074[];
extern char data_0212f080[];
extern char data_0212f084[];

/* The lookup of the sprite resources: palettes, cells and characters. */

struct Sprite;

s16 findSpriteChars(s16 id);
s16 func_02040bfc(void);
s16 func_02040b88(void);
s16 findSpriteCells(s16 id);
s16 findFreeSpritePalette(void);
s16 findSpritePalette(s16 id);
s32 func_02040928(struct Sprite *sprite, s32 kind, u16 arg);
s32 func_02040774(struct Sprite *sprite, s32 kind, u16 arg);
s32 func_020405d8(struct Sprite *sprite, s32 kind);
u16 func_02040580(u16 *palette);
s32 func_02040468(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
s32 func_02040350(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
s32 func_02040224(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);
s32 func_020400f8(struct Sprite *sprite, s32 kind, s32 palette, u16 arg);

#endif /* ENGINE_SPRITE_SPRITE_RESOURCES_H */
