#ifndef ENGINE_SCRIPT_ACTOR_SPAWN_H
#define ENGINE_SCRIPT_ACTOR_SPAWN_H

/* The script engine's commands that create and place actors (main and sub
 * pairs, as in engine/script/actor/flags.h), and the jumps that start a map's scripts. */

#include "types.h"

struct ScriptThread;

s32 cmdStopSubMap(struct ScriptThread *thread);
s32 cmdCreatePartySubActors(struct ScriptThread *thread);
s32 cmdCreatePartyMainActors(struct ScriptThread *thread);
s32 cmdCreateSubActorAt(struct ScriptThread *thread);
s32 cmdStopMainMap(struct ScriptThread *thread);
s32 cmdAlignPartySubActors(struct ScriptThread *thread);
s32 cmdAlignPartyMainActors(struct ScriptThread *thread);
s32 cmdStartMainActorWander(struct ScriptThread *thread);
s32 cmdResumeSubActorWander(struct ScriptThread *thread);
s32 cmdResumeMainActorWander(struct ScriptThread *thread);
s32 cmdPauseSubActorWander(struct ScriptThread *thread);
s32 cmdPauseMainActorWander(struct ScriptThread *thread);
s32 cmdStartSubActorWander(struct ScriptThread *thread);
s32 cmdJumpEventScriptAndRemember(struct ScriptThread *thread);
s32 cmdJumpEventScript(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_ACTOR_SPAWN_H */
