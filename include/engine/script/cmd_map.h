#ifndef ENGINE_SCRIPT_CMD_MAP_H
#define ENGINE_SCRIPT_CMD_MAP_H

/* The script engine's flow and map commands: local variable compares, button
 * jumps, the end of a thread, the map's start and end, and a reset of the
 * screens. */

#include "types.h"

struct ScriptThread;

/* Command 0x16's comparisons, in its operand's high byte. */
enum ScriptCompare {
    SCRIPT_COMPARE_EQUAL,
    SCRIPT_COMPARE_LESS,
    SCRIPT_COMPARE_GREATER,
    SCRIPT_COMPARE_LESS_EQUAL,
    SCRIPT_COMPARE_GREATER_EQUAL,
    SCRIPT_COMPARE_NOT_EQUAL,
};

/* Command 0x17's tests, in its operand's top bits; the buttons are its low
 * bits. */
enum ScriptButtonTest {
    SCRIPT_BUTTONS_HELD        = 0x0000,
    SCRIPT_BUTTONS_PRESSED     = 0x1000,
    SCRIPT_BUTTONS_FAST_REPEAT = 0x2000,
    SCRIPT_BUTTONS_DOUBLE_TAP  = 0x3000,
    SCRIPT_BUTTONS_RELEASED    = 0x4000,
    SCRIPT_BUTTONS_EXACTLY     = 0x8000, /* jumps unless only these are held */
};

s32 cmdStartMainMapSpriteTask(struct ScriptThread *thread);
s32 cmdStartMainMap(struct ScriptThread *thread);
s32 cmdStartMainMapScrolling(struct ScriptThread *thread);
s32 cmdClearMapEventFlags(struct ScriptThread *thread);
s32 cmdRunSaveTaskWithResult(struct ScriptThread *thread);
s32 cmdSaveThenRestoreSubMap(struct ScriptThread *thread);
s32 cmdCloseMessagesAndFadeIn(struct ScriptThread *thread);
s32 cmdStopSubMapTask(struct ScriptThread *thread);
s32 cmdStopMainMapTask(struct ScriptThread *thread);
s32 cmdEndThread(struct ScriptThread *thread);
s32 cmdJumpUnlessButtons(struct ScriptThread *thread);
s32 cmdLoadMainMap(struct ScriptThread *thread);
s32 cmdCallOv003Handler(struct ScriptThread *thread);
s32 cmdFinishChildThreadAfterCurve(struct ScriptThread *thread);
s32 cmdSetVar(struct ScriptThread *thread);
s32 cmdDecrementVar(struct ScriptThread *thread);
s32 cmdStartSubMapSpriteTask(struct ScriptThread *thread);
s32 cmdStartSubMap(struct ScriptThread *thread);
s32 cmdStartSubMapScrolling(struct ScriptThread *thread);
s32 cmdJumpUnlessVarCompares(struct ScriptThread *thread);
s32 cmdLoadSubMap(struct ScriptThread *thread);

/* Overlay 3's table of commands that take the script thread (data). */
extern void (*data_ov003_0227b460[])(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_MAP_H */
