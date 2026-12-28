#ifndef ENGINE_SCRIPT_CMD_VAR_H
#define ENGINE_SCRIPT_CMD_VAR_H

/* The script engine's commands on global variables and items. */

#include "engine/data.h"
#include "types.h"

/* The task of command 0x169, run by runSubScreenSaveTask. */
struct Task020903f4 {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 wait;
    /* 0x24 */ u8 unk24[0x40];
    /* 0x64 */ s16 value;
    /* 0x66 */ s8 thread; /* woken when done */
    /* 0x68 */ s16 sprite;
};

s32 cmdSetGlobal(struct ScriptThread *thread);
void runSubScreenSaveTask(void);
s32 cmdSaveGame(struct ScriptThread *thread);
s32 cmdJumpUnlessItemState(struct ScriptThread *thread);
s32 cmdJumpUnlessCanAddItem(struct ScriptThread *thread);
s32 cmdRemoveItemAndSetName(struct ScriptThread *thread);
s32 cmdWaitForGlobal(struct ScriptThread *thread);
s32 cmdCopyGlobalToVar(struct ScriptThread *thread);
s32 cmdSubtractFromGlobal(struct ScriptThread *thread);
s32 cmdAddToGlobal(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_VAR_H */
