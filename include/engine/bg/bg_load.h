#ifndef ENGINE_BG_BG_LOAD_H
#define ENGINE_BG_BG_LOAD_H

/* Loading and drawing background graphics and text, clearing areas, and the
 * deferred freeing of heap blocks. */

#include "engine/data.h"
#include "types.h"

extern s32 (*data_0210ad20[4])(void);
extern s32 (*data_0210ad50[4])(void);

/* The task of freeLater: frees its block of the heap and ends. */
struct FreeLaterTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ void *block;
};

void loadSubBgGraphicsEntry(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY,
                            s16 width, s16 height, s16 srcWidth, s16 srcHeight);
void loadMainBgGraphicsEntry(struct BgGraphics *gfx, s32 index, s32 bg, s32 paletteRow, s16 x, s16 y, s16 srcX, s16 srcY,
                             s16 width, s16 height, s16 srcWidth, s16 srcHeight);
void loadSubBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3);
s32 loadMainBgGraphicsDefault(void *unk0, s32 unk1, s32 unk2, s32 unk3);
void drawSubBgTextWidth(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width);
void drawMainBgTextWidth(s32 x, s32 y, void *text, s32 font, u16 tiles, u32 flags, s16 width);
void drawMainBgTextWithFlags(s32 x, s32 y, u16 *text, s32 font, u16 tiles, u32 flags);
void drawMainBgText(s32 x, s32 y, u16 *text, s32 font, u16 tiles);
void emptyBgLinkHook(void);
void clearSubBgArea(s16 x, s16 y, s16 width, s16 height);
void clearMainBgArea(s16 x, s16 y, s16 width, s16 height);
void emptyBgHook(void);
s8 getSubBgIndex(void);
s8 getMainBgIndex(void);
void freeLater(void *block);
void tickFreeLater(void);

#endif /* ENGINE_BG_BG_LOAD_H */
