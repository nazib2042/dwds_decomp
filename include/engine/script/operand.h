#ifndef ENGINE_SCRIPT_OPERAND_H
#define ENGINE_SCRIPT_OPERAND_H

/* The script engine's operand readers, and the commands that read actors'
 * positions and Digimon into variables, show a Digimon's message and reload
 * the field. */

#include "types.h"

struct ScriptThread;

s32 cmdBeginSubScreenEvent(struct ScriptThread *thread);
s32 cmdBeginMainScreenEvent(struct ScriptThread *thread);
s32 cmdOpenShop(struct ScriptThread *thread);
s32 cmdSetShopMode(struct ScriptThread *thread);
s32 cmdReloadField(struct ScriptThread *thread);
s16 readOperand(struct ScriptThread *thread);
s32 cmdShowSubDigimonMessage(struct ScriptThread *thread);
s32 cmdShowMainDigimonMessage(struct ScriptThread *thread);
s32 readScriptWord(struct ScriptThread *thread);
s32 cmdGetDigimonUnk1D(struct ScriptThread *thread);
s32 cmdGetSubActorPosition(struct ScriptThread *thread);
s32 cmdGetMainActorPosition(struct ScriptThread *thread);
void runFieldReloadTask(void);
s32 peekScriptWord(struct ScriptThread *thread, s32 index);
s16 resolveOperand(struct ScriptThread *thread, s16 value);

#endif /* ENGINE_SCRIPT_OPERAND_H */
