#ifndef ENGINE_PALETTE_PALETTE_FADE_H
#define ENGINE_PALETTE_PALETTE_FADE_H

/* The palette effects and fades: loading and marking palettes dirty, starting, pausing, resuming
 * and stopping them. */

#include "engine/data.h"
#include "types.h"

extern struct PaletteEffect SUB_PALETTE_EFFECTS[PALETTE_EFFECT_COUNT];
extern struct PaletteEffect MAIN_PALETTE_EFFECTS[PALETTE_EFFECT_COUNT];

void resumePaletteEffects(s32 index, struct PaletteEffect *effects);
void resumeSubPaletteEffects(s32 index);
void resumeMainPaletteEffects(s32 index);
void pausePaletteEffects(s32 index, struct PaletteEffect *effects);
void pauseSubPaletteEffects(s32 index);
void pauseMainPaletteEffects(s32 index);
void stopPaletteEffects(s32 index, struct PaletteEffect *effects);
void stopSubPaletteEffects(s32 index);
s32 isPaletteEffectRunning(s32 index, struct PaletteEffect *effects);
s32 isSubPaletteEffectRunning(s32 index);
s32 isMainPaletteEffectRunning(s32 index);
s32 startPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step, struct PaletteEffect *effects);
void startSubPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step);
void startMainPaletteFade(s32 start, s32 count, u16 *colors, s32 interval, s16 step);
s32 fadeInSubPalette(s16 start, s16 count, u16 color, s16 interval, s16 step);
s32 fadeInMainPalette(s16 start, s16 count, u16 color, s16 interval, s16 step);
void markPaletteDirty(s32 index, struct PaletteSet *palettes);
void loadPalette(s32 index, s32 count, s32 src, struct PaletteSet *palettes);
void loadSubPalette(s32 index, s32 count, s32 src);
void loadMainPalette(s32 index, s32 count, s32 src);
void blendColorsToward(s32 color, s32 count, s32 step, u16 *colors);
void stopMainPaletteEffects(s32 index);
s32 fadeOutSubPalette(s16 start, s16 count, u16 color, s16 interval, s16 step);
s32 fadeOutMainPalette(s16 start, s16 count, u16 color, s16 interval, s16 step);
void shiftMainPalette(s16 start, s16 count, s16 delta);
void shiftSubPalette(s16 start, s32 count, s32 delta);

#endif /* ENGINE_PALETTE_PALETTE_FADE_H */
