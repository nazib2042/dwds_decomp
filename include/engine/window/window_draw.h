#ifndef ENGINE_WINDOW_WINDOW_DRAW_H
#define ENGINE_WINDOW_WINDOW_DRAW_H

/* Drawing windows and the sprites and tiles in them. */

#include "types.h"

struct Rect;

s32 getChoiceDialogResult(void);
void fillWindowMap24(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color);
void drawWindowFrame24(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y);
void drawWindowFrame20(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y);
void redrawWindow(u32 index);
s32 openChoiceDialog(u16 kind, void *text, void *text2);
void setWindowSpriteAnim(u32 index, s32 slot, s16 anim);
void freeWindowSprite(u32 index, s32 slot);
void fillWindowMap20(u32 window, s16 x, s16 y, s16 width, s16 height, u16 color);
void setWindowRelativeRedrawRect(u32 index, s32 x, s32 y);
void copyTilesToWindowMap24(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles);
void copyTilesToWindowMap20(u32 window, s16 x, s16 y, s16 width, s16 height, void *tiles);
void drawWindowFrame(u8 window, s32 gfxSlot, struct Rect rect, s16 x, s16 y, void *map);
s32 createWindowSprite(s32 kind, s32 x, s32 y, s32 palette, u16 arg, s32 unk1D, u16 priority, s16 anim, u8 window, s32 slot);
void setWindowSpritePosition(u32 index, s32 slot, s32 x, s32 y);

#endif /* ENGINE_WINDOW_WINDOW_DRAW_H */
