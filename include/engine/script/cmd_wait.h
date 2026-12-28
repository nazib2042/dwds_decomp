#ifndef ENGINE_SCRIPT_CMD_WAIT_H
#define ENGINE_SCRIPT_CMD_WAIT_H

/* The script engine's waits (buttons, flags, children), child threads'
 * variables and the thread's sprites. */

#include "types.h"

struct ScriptThread;

s32 cmdResumeSubPaletteEffects(struct ScriptThread *thread);
s32 cmdResumeMainPaletteEffects(struct ScriptThread *thread);
s32 cmdPauseSubPaletteEffects(struct ScriptThread *thread);
s32 cmdPauseMainPaletteEffects(struct ScriptThread *thread);
s32 cmdWakeChildThread(struct ScriptThread *thread);
s32 cmdSuspendChildThread(struct ScriptThread *thread);
s32 cmdWaitForButtons(struct ScriptThread *thread);
s32 cmdCopyChildVar(struct ScriptThread *thread);
s32 cmdSetChildVar(struct ScriptThread *thread);
s32 cmdWaitForEventFlag(struct ScriptThread *thread);
s32 cmdJumpIfGoodsFull(struct ScriptThread *thread);
s32 cmdSetThreadSpritePos(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_WAIT_H */
