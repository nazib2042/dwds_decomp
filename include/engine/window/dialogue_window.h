#ifndef ENGINE_WINDOW_DIALOGUE_WINDOW_H
#define ENGINE_WINDOW_DIALOGUE_WINDOW_H

/* The dialogue windows' text boxes, their tasks and their rectangles. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e33d8;
extern s32 data_021e33dc;
extern s16 data_021270dc[][2];
#define data_021270de ((s16(*)[2])(&data_021270dc[0][1]))

struct Rect;

BOOL isMarkerTextBoxOpen(void);
void runMainTextBoxTask(void);
void startSubTextBox(u16 unk2E, u16 unk26);
void startMainTextBox(u16 unk2E, u16 unk26);
void convertSpriteRectForWindow(struct Rect *out, struct Rect rect, s32 mode);
void getMainTextSpriteRect(struct Rect *out, u16 sprite, s32 mode);
void getSubTextSpriteRect(struct Rect *out, u16 sprite, s32 mode);
void runMarkerTextBoxTask(void);

#endif /* ENGINE_WINDOW_DIALOGUE_WINDOW_H */
