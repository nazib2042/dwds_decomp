#ifndef ENGINE_SCRIPT_ACTOR_MOVE_H
#define ENGINE_SCRIPT_ACTOR_MOVE_H

/* The script engine's commands that move actors (main and sub pairs, as in
 * engine/script/actor/flags.h) and wait for them. */

#include "types.h"

struct ScriptThread;

s32 cmdWalkSubActorToActorOffset(struct ScriptThread *thread);
s32 cmdWalkSubActorToRectY(struct ScriptThread *thread);
s32 cmdWalkMainActorToRectY(struct ScriptThread *thread);
s32 cmdWalkSubActorToRectX(struct ScriptThread *thread);
s32 cmdScrollMainMapToActor(struct ScriptThread *thread);
s32 cmdScrollMainMapTo(struct ScriptThread *thread);
s32 cmdClearMainActorScroll(struct ScriptThread *thread);
s32 cmdWaitForMainActorWalk(struct ScriptThread *thread);
s32 cmdWalkMainActorToActorOffset(struct ScriptThread *thread);
s32 cmdClearSubActorScroll(struct ScriptThread *thread);
s32 cmdScrollSubMapToActor(struct ScriptThread *thread);
s32 cmdWaitForSubActorWalk(struct ScriptThread *thread);
#endif /* ENGINE_SCRIPT_ACTOR_MOVE_H */
