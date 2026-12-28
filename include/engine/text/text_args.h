#ifndef ENGINE_TEXT_TEXT_ARGS_H
#define ENGINE_TEXT_TEXT_ARGS_H

/* Texts: the names of stages, exp curves, tamer ranks and areas, the text
 * arguments, and the start of the link exchange. */

#include "engine/data.h"
#include "types.h"

extern s32 data_0210b014[];
extern s32 data_0210e960[];
extern u16 TEXT_ARGS[8][21];
extern s32 data_0210b7f0[];
extern s16 data_02117b58[3];
extern s16 data_02117b60[6];
extern s16 data_02117b6c[6];
extern s16 data_02117b78[7];
extern s16 data_02117b88[8];
extern s16 data_02117b98[11];
extern u64 data_02117bd0[14];

struct WindowImage;

s32 measureTextWidth(u16 *text, struct WindowImage *picture, s32 flags);
void *getAreaName(s32 index);
void *setNumberTextArgFlags(s16 index, s32 value, s32 digits, s32 flags);
void *setNumberTextArg(s16 index, s32 value, s32 digits);
void *setTextArg(s16 index, void *text);
void measureTextWidthFlagged(void *text, void *picture);
/* Writes a 64-bit number as text in digits digits; flags: 1 leading zeros,
 * 2, 4 and 8 add the characters 0xC, 0x35 and 0x34 after it. */
u16 *formatNumber64(u64 value, s32 digits, u16 *buffer, s32 flags);
void startExchangeTask(void);
void startFarmVisitExchangeTask(void);
void *getMenuHelpText(s32 index);
void *getTextArg(s16 index);
void clearTextArgs(void);
s32 countTextLines(u16 *text);
void *getTamerRankName(u32 index);
void *getExpCurveName(u32 index);
void *getGrowthName(u32 index);
void *getPersonalityName(u32 index);
void *getTypeName(u32 index);
void *getStageName(u32 index);
s32 countTextLineChars(u16 *text);
u16 *formatSignedNumberText(s32 value, s32 digits, u16 *buffer);

#endif /* ENGINE_TEXT_TEXT_ARGS_H */
