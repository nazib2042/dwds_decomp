#ifndef ENGINE_WINDOW_MESSAGE_BOX_H
#define ENGINE_WINDOW_MESSAGE_BOX_H

/* The message window (struct Menu), opening the title menu, and clearing a
 * screen's graphics. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e5ae0;

void clearSubScreenGraphics(void);
void clearMainScreenGraphics(void);
void clearSubScreenPalettesAndGraphics(void);
void clearMainScreenPalettesAndGraphics(void);
void closeMessageWindow(void);
void openTitleMenu(void);
void printMessageWindowTexts(void *text0, void *text1);
void showMessageWindowText(void *text, s32 cursor, s32 flags);
void showFarmMessageWindowText(s32 index, s32 value, s32 value2);
s32 isMessageWindowFlag200Set(void);
s32 getMessageWindowResult(void);

#endif /* ENGINE_WINDOW_MESSAGE_BOX_H */
