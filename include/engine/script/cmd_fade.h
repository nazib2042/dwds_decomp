#ifndef ENGINE_SCRIPT_CMD_FADE_H
#define ENGINE_SCRIPT_CMD_FADE_H

/* The script engine's palette fade out and map fade commands, and the
 * commands that show and close messages. */

#include "types.h"

struct ScriptThread;

s32 cmdFadeSubScreenPalettesOut(struct ScriptThread *thread);
s32 cmdFadeMainScreenPalettesOut(struct ScriptThread *thread);
s32 cmdCloseSubMessage(struct ScriptThread *thread);
s32 cmdCloseMainMessage(struct ScriptThread *thread);
s32 cmdShiftSubScreenPaletteDown(struct ScriptThread *thread);
s32 cmdShiftMainScreenPaletteDown(struct ScriptThread *thread);
s32 cmdShiftSubScreenPaletteUp(struct ScriptThread *thread);
s32 cmdShiftMainScreenPaletteUp(struct ScriptThread *thread);
void waitSubTextBoxCloseTask(void);
void waitMainTextBoxCloseTask(void);
void fadeSubScreenPalettesOut(s16 interval, s16 step);
void fadeMainScreenPalettesOut(s16 interval, s16 step);
s32 cmdShowSubMessage(struct ScriptThread *thread);
s32 cmdShowMainMessage(struct ScriptThread *thread);
void openBankedMessageWindow(struct ScriptThread *thread, s16 bank, s16 text);
s32 cmdFadeSubScreenPaletteToColorOut(struct ScriptThread *thread);
s32 cmdFadeMainScreenPaletteToColorOut(struct ScriptThread *thread);
s32 cmdFadeSubPaletteOutPaced(struct ScriptThread *thread);
s32 cmdFadeMainPaletteOutPaced(struct ScriptThread *thread);
void waitSubMessageCloseTask(void);
void waitMainMessageCloseTask(void);
s32 cmdWaitForSubScreenPaletteFade(struct ScriptThread *thread);
s32 cmdWaitForMainScreenPaletteFade(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_FADE_H */
