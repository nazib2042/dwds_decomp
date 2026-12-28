#ifndef ENGINE_SCRIPT_ACTOR_ANIM_H
#define ENGINE_SCRIPT_ACTOR_ANIM_H

/* The script engine's commands on the actors' state (main and
 * sub pairs, as in engine/script/actor/flags.h) and the map's scroll. */

#include "types.h"

struct ScriptThread;

s32 cmdAddMainRouteWaitArrival(struct ScriptThread *thread);
s32 cmdEndMainRoute(struct ScriptThread *thread);
s32 cmdAddMainRouteFace(struct ScriptThread *thread);
s32 cmdAddSubRouteWait(struct ScriptThread *thread);
s32 cmdAddMainRouteWait(struct ScriptThread *thread);
s32 cmdAddSubRouteFace(struct ScriptThread *thread);
s32 cmdWaitForMainMapScroll(struct ScriptThread *thread);
s32 cmdScrollMainMapBy(struct ScriptThread *thread);
s32 cmdAddSubRouteWaitArrival(struct ScriptThread *thread);
s32 cmdAddMainRouteWalkBy(struct ScriptThread *thread);
s32 cmdAddMainRouteWalkTo(struct ScriptThread *thread);
s32 cmdEndSubRoute(struct ScriptThread *thread);
s32 cmdWaitForMainActorRoute(struct ScriptThread *thread);
s32 cmdStopSubActorRoute(struct ScriptThread *thread);
s32 cmdStopMainActorRoute(struct ScriptThread *thread);
s32 cmdStartMainActorRoute(struct ScriptThread *thread);
s32 cmdWaitForSubMapScroll(struct ScriptThread *thread);
s32 cmdWaitForSubActorRoute(struct ScriptThread *thread);
s32 cmdAddSubRouteWalkBy(struct ScriptThread *thread);
s32 cmdAddSubRouteWalkTo(struct ScriptThread *thread);
s32 cmdStartSubActorRoute(struct ScriptThread *thread);
s32 cmdScrollSubMapBy(struct ScriptThread *thread);
s32 cmdScrollSubMapTo(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_ACTOR_ANIM_H */
