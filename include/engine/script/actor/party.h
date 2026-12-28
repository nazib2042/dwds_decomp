#ifndef ENGINE_SCRIPT_ACTOR_PARTY_H
#define ENGINE_SCRIPT_ACTOR_PARTY_H

/* The script engine's commands that make actors, also for the party's
 * Digimon (main and sub pairs, as in engine/script/actor/flags.h), and a few map
 * switches. */

#include "types.h"

struct ScriptThread;

s32 cmdCreateMainActorAt(struct ScriptThread *thread);
s32 cmdClearSubMapFlag954(struct ScriptThread *thread);
s32 cmdCreateMainActor(struct ScriptThread *thread);
s32 cmdSetSubMapRect(struct ScriptThread *thread);
s32 cmdClearMainMapFlag950(struct ScriptThread *thread);
s32 cmdSetSubMapFlag954(struct ScriptThread *thread);
s32 cmdSetMainMapFlag950(struct ScriptThread *thread);
s32 cmdSetMainMapRect(struct ScriptThread *thread);
s32 cmdStartMainActorTask(struct ScriptThread *thread);
s32 cmdEndMainActor(struct ScriptThread *thread);
s32 cmdCreateMainActorInFreeSlot(struct ScriptThread *thread);
s32 cmdStartSubActorTask(struct ScriptThread *thread);
s32 cmdEndSubActor(struct ScriptThread *thread);
s32 cmdCreateSubActor(struct ScriptThread *thread);
s32 cmdCreateSubActorInFreeSlot(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_ACTOR_PARTY_H */
