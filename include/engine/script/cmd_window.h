#ifndef ENGINE_SCRIPT_CMD_WINDOW_H
#define ENGINE_SCRIPT_CMD_WINDOW_H

/* The script engine's window commands: windows that slide out, the entries
 * of data_021d8c98 and data_021d8cac, and programs. */

#include "types.h"

struct ScriptThread;
struct WindowSlideTask;

s32 cmdCreateSubScreenWindow(struct ScriptThread *thread);
s32 cmdCreateMainScreenWindow(struct ScriptThread *thread);
void slideOutWindowTask(struct WindowSlideTask *task, u8 *windowIndex, s8 *gfxSlot);
void slideOutSubScreenWindowTask(void);
void slideOutMainScreenWindowTask(void);
void slideInWindowTask(struct WindowSlideTask *task, u8 *windowIndex);
void slideInSubScreenWindowTask(void);
void slideInMainScreenWindowTask(void);
s32 cmdRunFadeScreenProgram(struct ScriptThread *thread);
s32 cmdStopSubPaletteFlash(struct ScriptThread *thread);
s32 cmdStartMainPaletteFlash(struct ScriptThread *thread);
s32 cmdStartSubPaletteFlash(struct ScriptThread *thread);
s32 cmdStopMainPaletteFlash(struct ScriptThread *thread);
s32 cmdSlideOutSubScreenWindow(struct ScriptThread *thread);
s32 cmdSlideOutMainScreenWindow(struct ScriptThread *thread);
void jumpToScriptOffset(struct ScriptThread *thread, s32 offset);

#endif /* ENGINE_SCRIPT_CMD_WINDOW_H */
