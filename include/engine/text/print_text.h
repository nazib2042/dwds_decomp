#ifndef ENGINE_TEXT_PRINT_TEXT_H
#define ENGINE_TEXT_PRINT_TEXT_H

/* Printing texts into text canvases, the text flags, and setting up numbers drawn
 * with sprites. */

#include "engine/data.h"
#include "types.h"

extern s16 data_021e33c8;
extern u16 data_021e33cc;
extern u8 data_02127144[];
extern u8 data_02127164[];

void setTextUnkC8(s16 value);
void setTextFlags(s16 flags);
void clearTextFlag400(void);
void setTextFlag400(void);
void clearTextFlag80(void);
u16 printRawText(void *canvas, void *text);
u16 printWrappedText(void *canvas, void *text, s32 value);
u16 printExpandedTextClearFlags(void *canvas, void *text);
u16 printExpandedText(void *canvas, void *text);
s32 printTextToCanvas(void *canvas, void *text, u16 index, u16 limit);
void initNumberSpriteAlt(void *number); /* a struct NumberSprite */
void initNumberSprite(void *number); /* a struct NumberSprite */

#endif /* ENGINE_TEXT_PRINT_TEXT_H */
