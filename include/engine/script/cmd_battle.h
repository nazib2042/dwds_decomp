#ifndef ENGINE_SCRIPT_CMD_BATTLE_H
#define ENGINE_SCRIPT_CMD_BATTLE_H

/* The script engine's battle commands, the BGM kept across them, and the
 * tasks that leave the field and come back to it. */

#include "types.h"

struct ScriptThread;

s32 cmdRestoreBgm(struct ScriptThread *thread);
s32 cmdSaveBgm(struct ScriptThread *thread);
s32 cmdHealParty(struct ScriptThread *thread);
s32 cmdSetGlobal9And27To4(struct ScriptThread *thread);
s32 cmdSetGlobal9And27To1(struct ScriptThread *thread);
s32 cmdNoopFC(struct ScriptThread *thread);
s32 cmdSetGlobal9And27To13(struct ScriptThread *thread);
s32 cmdSetGlobal9And27To3(struct ScriptThread *thread);
s32 cmdStartBattle(struct ScriptThread *thread);
s32 cmdStartTradeExchange(struct ScriptThread *thread);
s32 cmdStartLinkBattle(struct ScriptThread *thread);
s32 cmdSetBattleMusic(struct ScriptThread *thread);
s32 cmdSetBattleParameters(struct ScriptThread *thread);
void runTradeExchangeTask(void);
void runReturnToFieldTask(void);
s32 cmdJumpUnlessGlobal22One(struct ScriptThread *thread);
s32 cmdJumpUnlessGlobal22Zero(struct ScriptThread *thread);
s32 cmdSetBattleBackground(struct ScriptThread *thread);
s32 cmdSetBattleFlags(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_CMD_BATTLE_H */
