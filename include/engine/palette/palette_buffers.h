#ifndef ENGINE_PALETTE_PALETTE_BUFFERS_H
#define ENGINE_PALETTE_PALETTE_BUFFERS_H

/* The two screens' palette buffers. */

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
#define MAIN_PALETTES ((struct PaletteSet *) MAIN_PALETTE_COLORS)
#define SUB_PALETTES ((struct PaletteSet *) SUB_PALETTE_COLORS)

void setNameEntryDigimon(s32 id);
s32 getNameEntryDigimon(void);
void setNameEntryValues(s8 firstValue, s8 secondValue);
u8 getNameEntrySecondValue(void);
u8 getNameEntryFirstValue(void);
void setNameEntry(s8 mode, s8 value, s8 maxLength, void *name);
void *getNameEntryName(void);
u8 getNameEntryMaxLength(void);
u8 getNameEntryMode(void);
void setNameEntryFlag(void);
u8 getNameEntryFlag(void);
void setNameEntryScriptValue(s8 value);
void restoreSubPalette(s32 index, s32 count);
s32 findFreePaletteEffect(struct PaletteEffect *effects);
s32 countPaletteEffects(struct PaletteEffect *effects);
s32 startSubPaletteBlink(s32 start, s32 count, s32 color, s32 amount, s16 interval, s16 times, s16 step);
void stopPaletteEffectsButFades(s32 index, struct PaletteEffect *effects);
void stopSubPaletteEffectsButFades(s32 index);
void stopMainPaletteEffectsButFades(s32 index);
s32 startSubPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s16 times);
s32 startMainPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s16 times);
void runNameEntryScriptTask(void);
void startNameEntryTask(void);
void startNameEntryScriptTask(void);
s32 isNameEntryArg2Two(void);
s32 startPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects);
s32 startSubPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s16 times);
s32 startMainPaletteFlashLike(s32 start, s32 count, s32 interval, s32 step, s16 times);
void reversePaletteBlink(struct PaletteSet *palettes, struct PaletteEffect *effect);
s32 startPaletteFlash(s32 start, s32 count, s32 interval, s32 step, s32 times, struct PaletteEffect *effects);
void rotatePaletteEffectDown(struct PaletteSet *palettes, struct PaletteEffect *effect);
void rotatePaletteEffectUp(struct PaletteSet *palettes, struct PaletteEffect *effect);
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
