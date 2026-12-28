#ifndef ENGINE_WINDOW_CHOICE_DIALOG_H
#define ENGINE_WINDOW_CHOICE_DIALOG_H

/* The Yes/No choice dialogs: drawing them, their buttons and their task. */

#include "engine/data.h"
#include "types.h"

extern s16 data_021e33d0;
extern s32 data_021e33e0;

struct ButtonGroup;

void openMarkerTextBox(u16 unk28, u16 unk2C, u16 unk2A, u16 unk2E, u16 unk26);
void revealTileMap(u16 *map, s32 width, s32 height, u16 color, s32 value);
void choiceDialogButtonCallback(s16 touched, s16 cursor, struct ButtonGroup *group);
void printChoiceTexts(s32 index, void *text0, void *text1);
void runChoiceDialogTask(void);

#endif /* ENGINE_WINDOW_CHOICE_DIALOG_H */
