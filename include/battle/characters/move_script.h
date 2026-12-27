#ifndef BATTLE_CHARACTERS_MOVE_SCRIPT_H
#define BATTLE_CHARACTERS_MOVE_SCRIPT_H

/* The move scripts of /dat/wz/: the task that runs their commands. */

#include "battle/characters/data.h"
#include "types.h"

void freeMoveScript(void);
void runMoveScript(s32 id);
void initMoveScripts(void);
void tickMoveScriptTask(void);
void stopMoveScriptTask(void);
void startMoveScriptTask(s16 *script, u16 length);

extern void *MOVE_SCRIPT_FILE;
extern s16 *data_ov001_0222b218;
extern struct MoveScriptTask *MOVE_SCRIPT_TASK;
extern s32 MOVE_SCRIPT_TASK_ID;
extern char data_ov001_02208cc0[];
extern char data_ov001_02208cc4[];

#endif /* BATTLE_CHARACTERS_MOVE_SCRIPT_H */
