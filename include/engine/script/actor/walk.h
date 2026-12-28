#ifndef ENGINE_SCRIPT_ACTOR_WALK_H
#define ENGINE_SCRIPT_ACTOR_WALK_H

/* The script engine's commands that move actors to points, to other actors
 * and to the map's rectangles (main and sub pairs, as in engine/script/actor/flags.h). */

#include "types.h"

struct ScriptThread;

s32 cmdWalkSubActorToRectCenter(struct ScriptThread *thread);
s32 cmdWalkSubActorBy(struct ScriptThread *thread);
s32 cmdWalkMainActorBy(struct ScriptThread *thread);
s32 cmdWalkSubActorToPoint(struct ScriptThread *thread);
s32 cmdWalkMainActorToPoint(struct ScriptThread *thread);
s32 cmdStandSubActor(struct ScriptThread *thread);
s32 cmdStandMainActor(struct ScriptThread *thread);
s32 cmdWalkMainActorToActor(struct ScriptThread *thread);
s32 cmdWalkMainActorAcrossToRect(struct ScriptThread *thread);
s32 cmdWalkMainActorToRectCenter(struct ScriptThread *thread);
s32 cmdWalkSubActorToActor(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_ACTOR_WALK_H */
