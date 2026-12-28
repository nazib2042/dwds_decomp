#ifndef ENGINE_SCRIPT_CMD_MESSAGE_H
#define ENGINE_SCRIPT_CMD_MESSAGE_H

/* The script engine's window commands: windows that slide in, texts in the
 * message windows, and the farm results. */

#include "engine/data.h"
#include "types.h"

struct ScriptThread;

/* runFarmResultsTask's task, started by command 0x113. */
struct FarmResultsTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ u8 unk24[0x40];
    /* 0x64 */ s16 unk64; /* global variable 10: runFarmDayResults instead
                           * of the results screen */
};

s32 cmdResetSubMapHitTracker(struct ScriptThread *thread);
s32 cmdResetMainMapHitTracker(struct ScriptThread *thread);
s32 cmdPrintSubMessageText(struct ScriptThread *thread);
s32 cmdPrintMainMessageConditional(struct ScriptThread *thread);
s32 cmdPrintSubMessageConditional(struct ScriptThread *thread);
s32 cmdPrintMainMessageText(struct ScriptThread *thread);
s32 cmdShowFarmResults(struct ScriptThread *thread);
void runFarmResultsTask(void);
s32 cmdSlideInSubScreenWindow(struct ScriptThread *thread);
s32 cmdSlideInMainScreenWindow(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_MESSAGE_H */
