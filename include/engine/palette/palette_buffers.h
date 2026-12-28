#ifndef ENGINE_PALETTE_PALETTE_BUFFERS_H
#define ENGINE_PALETTE_PALETTE_BUFFERS_H

#include "engine/data.h"
#include "types.h"

extern s8 NAME_ENTRY_MAX_LENGTH;
extern s8 NAME_ENTRY_MODE;
extern s8 data_021bc69c;
extern s8 data_021bc6a0;
extern s8 data_021bc6a4;
extern s8 data_021bc6a8;
extern s8 data_021bc6ac;
extern void *NAME_ENTRY_NAME;
extern s32 NAME_ENTRY_DIGIMON;
extern u16 SUB_PALETTE_COLORS[PALETTE_COLOR_COUNT];
extern u16 MAIN_PALETTE_COLORS[PALETTE_COLOR_COUNT];
extern u16 SUB_PALETTE_TARGET[PALETTE_COLOR_COUNT];
extern u16 SUB_PALETTE_BASE[PALETTE_COLOR_COUNT];
extern u16 MAIN_PALETTE_TARGET[PALETTE_COLOR_COUNT];
extern u16 MAIN_PALETTE_BASE[PALETTE_COLOR_COUNT];
#define data_021bd688 ((u8 *) &SUB_PALETTE_COLORS[PALETTE_BG_EXT])
#define data_021be688 ((u8 *) &SUB_PALETTE_COLORS[PALETTE_OBJ])
#define data_021be888 ((u8 *) &SUB_PALETTE_COLORS[PALETTE_OBJ_EXT])
#define data_021c428c ((u8 *) &MAIN_PALETTE_COLORS[PALETTE_BG_EXT])
#define data_021c528c ((u8 *) &MAIN_PALETTE_COLORS[PALETTE_OBJ])
#define data_021c548c ((u8 *) &MAIN_PALETTE_COLORS[PALETTE_OBJ_EXT])

/* The two screens' palette buffers. */
#define MAIN_PALETTES ((struct PaletteSet *) MAIN_PALETTE_COLORS)
#define SUB_PALETTES ((struct PaletteSet *) SUB_PALETTE_COLORS)

void setNameEntryDigimon(s32 id);
s32 getNameEntryDigimon(void);
void func_0208357c(s8 arg0, s8 arg1);
u8 func_02083598(void);
u8 func_020835a8(void);
void setNameEntry(s8 mode, s8 arg1, s8 maxLength, void *name);
void *getNameEntryName(void);
u8 getNameEntryMaxLength(void);
u8 getNameEntryMode(void);
void func_02083628(void);
u8 func_0208363c(void);
void func_0208364c(s8 value);
void restoreSubPalette(s32 index, s32 count);
s32 findFreePaletteEffect(struct PaletteEffect *effects);
s32 countPaletteEffects(struct PaletteEffect *effects);
s32 func_020839c8(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 times, s16 step);
void stopPaletteEffectsButFades(s32 index, struct PaletteEffect *effects);
void stopSubPaletteEffectsButFades(s32 index);
void stopMainPaletteEffectsButFades(s32 index);
s32 func_02083e78(s32 start, s32 count, s32 interval, s32 step, s16 times);
s32 func_02083ea8(s32 start, s32 count, s32 interval, s32 step, s16 times);
void func_0208365c(void);
void func_020833ec(void);
void func_02083754(void);
s32 func_02083738(void);
s32 func_02083a50(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects);
s32 func_02083b3c(s32 start, s32 count, s32 interval, s32 step, s16 times);
s32 func_02083b6c(s32 start, s32 count, s32 interval, s32 step, s16 times);
void reversePaletteBlink(struct PaletteSet *palettes, struct PaletteEffect *effect);
s32 func_02083d9c(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects);
void func_02083c0c(struct PaletteSet *palettes, struct PaletteEffect *effect);
void func_02083cd0(struct PaletteSet *palettes, struct PaletteEffect *effect);
u16 *getSubPaletteBase(s32 index);
u16 *getMainPaletteBase(s32 index);
u16 *getSubPaletteTarget(s32 index);
u16 *getMainPaletteTarget(s32 index);
u16 *getSubPaletteColor(s32 index);
u16 *getMainPaletteColor(s32 index);
void restoreMainPalette(s32 index, s32 count);
s32 startPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 step, s16 times,
                      struct PaletteSet *palettes, struct PaletteEffect *effects);
void startMainPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 step, s16 times);

#endif /* ENGINE_PALETTE_PALETTE_BUFFERS_H */
