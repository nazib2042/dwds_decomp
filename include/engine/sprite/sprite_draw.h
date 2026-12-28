#ifndef ENGINE_SPRITE_SPRITE_DRAW_H
#define ENGINE_SPRITE_SPRITE_DRAW_H

#include "types.h"

/* The sprites' drawing: the OAM of both screens built from their sprites,
 * and the sprites' BG priorities. */

void setSubSpritesBgPriority(u8 priority);
void setMainSpritesBgPriority(u8 priority);
void setSubSpriteBgPriority(u32 index, s32 priority);
void setMainSpriteBgPriority(u32 index, s32 priority);
s32 readMovieFile(void *dest, const char *path);
/* Callers must keep the old-style declarations: call sites in the target pass
 * the value promoted to u32 instead of truncating it to u8. */
#ifdef ENGINE_SPRITE_SPRITE_DRAW_SOURCE
void setSubSpriteUnk1D(u32 index, u8 value); /* sets the sub sprite's unk1D */
void setMainSpriteUnk1D(u32 index, u8 value); /* sets the main sprite's unk1D */
#else
void setSubSpriteUnk1D(); /* (u32 index, u8 value) */
void setMainSpriteUnk1D(); /* (u32 index, u8 value) */
#endif
s32 isMainSpriteAnimDone(u32 index);
void addPaletteToChars(u8 *data, u32 palette, u32 size);
void drawMainSprites(void);
void drawSubSprites(void);

#endif /* ENGINE_SPRITE_SPRITE_DRAW_H */
