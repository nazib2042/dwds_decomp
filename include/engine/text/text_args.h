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

s32 func_0209caf0(u16 *text, struct WindowImage *picture, s32 flags);
void *getAreaName(s32 index);
void *func_0209cf94(s16 index, s32 value, s32 digits, s32 flags);
void *func_0209cfc4(s16 index, s32 value, s32 digits);
void *setTextArg(s16 index, void *text);
void func_0209d080(void *text, void *picture);
/* Writes a 64-bit number as text in digits digits; flags: 1 leading zeros,
 * 2, 4 and 8 add the characters 0xC, 0x35 and 0x34 after it. */
u16 *func_0209d168(u64 value, s32 digits, u16 *buffer, s32 flags);
void func_0209ca70(void);
void func_0209cab0(void);
void *func_0209cd08(s32 index);
void *getTextArg(s16 index);
void func_0209d004(void);
s32 func_0209d02c(u16 *text);
void *getTamerRankName(u32 index);
void *getExpCurveName(u32 index);
void *func_0209cdf0(u32 index);
void *func_0209cec0(u32 index);
void *func_0209cf1c(u32 index);
void *getStageName(u32 index);
s32 func_0209d090(u16 *text);
u16 *func_0209d0ec(s32 value, s32 digits, u16 *buffer);

#endif /* ENGINE_TEXT_TEXT_ARGS_H */
