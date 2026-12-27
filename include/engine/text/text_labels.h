#ifndef ENGINE_TEXT_TEXT_LABELS_H
#define ENGINE_TEXT_TEXT_LABELS_H

/* Text labels: texts drawn as sprites and the text printer task. */

#include "engine/data.h"
#include "types.h"

extern u16 data_021da570[0x100]; /* the expanded text of func_0209e9cc */

struct WindowImage;

/* Callers were built against the old-style declarations below; the source
 * mode gives this file the exact signatures its functions match with. */
#ifdef ENGINE_TEXT_TEXT_LABELS_SOURCE
s32 func_0209dbc8(void *text, s16 x, s16 y, s32 palette, u16 key, u16 priority, s32 font, u16 mode);
s32 func_0209df00(void *text, s16 x, s16 y, s32 palette, u16 key, u16 priority, s32 font, u16 mode);
void func_0209e238(u16 *text, struct WindowImage *picture, s16 lineWidth);
s32 func_0209e9cc(void *text, u8 window, s32 x, s32 y, s16 width, s16 height, u16 font, u16 flags);
#else
s32 func_0209dbc8();
s32 func_0209df00(void *text, s16 x, s16 y, s32 palette, u16 key, u16 priority, s32 font, s32 mode);
void func_0209e238();
s32 func_0209e9cc();
#endif

#endif /* ENGINE_TEXT_TEXT_LABELS_H */
