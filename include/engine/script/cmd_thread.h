#ifndef ENGINE_SCRIPT_CMD_THREAD_H
#define ENGINE_SCRIPT_CMD_THREAD_H

/* The script engine's thread commands (start, children, waits), palette fade
 * ins, random numbers and global variable tests. */

#include "engine/data.h"
#include "types.h"

/* A task that wakes a script thread once something is over. */
struct ThreadWaitTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ s16 thread;
};

/* runTimedMainSpriteTask's and runTimedSubSpriteTask's task: shows a sprite for some frames,
 * then frees it and wakes its thread. */
struct TimedSpriteTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ s16 thread;
    /* 0x26 */ s16 frames;
    /* 0x28 */ s16 sprite;
};

void fadeSubScreenPalettesIn(s16 interval, s16 step);
void fadeMainScreenPalettesIn(s16 interval, s16 step);
s32 cmdFadeSubScreenPalettesIn(struct ScriptThread *thread);
s32 cmdFadeMainScreenPalettesIn(struct ScriptThread *thread);
s32 cmdStartSubActorTimedSprite(struct ScriptThread *thread);
s32 cmdStartMainActorTimedSprite(struct ScriptThread *thread);
s32 cmdWaitForChildSlot(struct ScriptThread *thread);
s32 cmdStartChildThreadWithSprites(struct ScriptThread *thread);
s32 cmdStartThreadFromOperand(struct ScriptThread *thread);
void runTimedSubSpriteTask(void);
void runTimedMainSpriteTask(void);
void waitForMarkerTextBoxTask(void);
s32 cmdFadeSubPaletteInPaced(struct ScriptThread *thread);
s32 cmdFadeMainPaletteInPaced(struct ScriptThread *thread);
s32 cmdWaitForScriptThreadUsed(struct ScriptThread *thread);
s32 cmdRandomToVar(struct ScriptThread *thread);
s32 cmdStartChildThread(struct ScriptThread *thread);
s32 cmdStartThread(struct ScriptThread *thread);
s32 cmdJumpUnlessGlobalOrValueSet(struct ScriptThread *thread);
s32 cmdJumpUnlessGlobalSharesBit(struct ScriptThread *thread);
s32 cmdOpenMarkerTextBoxWithMode(struct ScriptThread *thread);
s32 cmdOpenMarkerTextBox(struct ScriptThread *thread);
s32 cmdJumpIfGlobalEqualsAndWait(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_THREAD_H */
