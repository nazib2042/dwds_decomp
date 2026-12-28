#ifndef ENGINE_SCRIPT_ACTOR_FLAGS_H
#define ENGINE_SCRIPT_ACTOR_FLAGS_H

/* The script engine's actor flag commands. Each comes in a pair: one for a
 * sub actor (getMainActor, MAIN_ACTORS) and one for a main actor
 * (getSubActor, SUB_ACTORS); the main one does nothing while event flag
 * 0x3E9 is set. The current actors are data_021e9c98 (main) and
 * data_021e9c9c (sub). */

#include "types.h"

struct ScriptThread;

s32 cmdAddMainRoutePauseAnimation(struct ScriptThread *thread);
s32 cmdAddMainRouteResumeAnimation(struct ScriptThread *thread);
s32 cmdAddMainRouteFixFacing(struct ScriptThread *thread);
s32 cmdAddMainRouteFreeFacing(struct ScriptThread *thread);
s32 cmdClearMainActorFlag20000(struct ScriptThread *thread);
s32 cmdHideMainActor(struct ScriptThread *thread);
s32 cmdShowMainActor(struct ScriptThread *thread);
s32 cmdFreezeMainActor(struct ScriptThread *thread);
s32 cmdUnfreezeMainActor(struct ScriptThread *thread);
s32 cmdPauseMainActorAnimation(struct ScriptThread *thread);
s32 cmdResumeMainActorAnimation(struct ScriptThread *thread);
s32 cmdFixMainActorFacing(struct ScriptThread *thread);
s32 cmdFreeMainActorFacing(struct ScriptThread *thread);
s32 cmdAddMainRouteCell(struct ScriptThread *thread);
s32 cmdAddMainRouteAnimation(struct ScriptThread *thread);
s32 cmdSetMainActorCell(struct ScriptThread *thread);
s32 cmdSetMainActorAnimation(struct ScriptThread *thread);
s32 cmdAddSubRouteCell(struct ScriptThread *thread);
s32 cmdAddSubRoutePauseAnimation(struct ScriptThread *thread);
s32 cmdAddSubRouteResumeAnimation(struct ScriptThread *thread);
s32 cmdAddSubRouteAnimation(struct ScriptThread *thread);
s32 cmdAddSubRouteFixFacing(struct ScriptThread *thread);
s32 cmdAddSubRouteFreeFacing(struct ScriptThread *thread);
s32 cmdClearSubActorFlag20000(struct ScriptThread *thread);
s32 cmdHideSubActor(struct ScriptThread *thread);
s32 cmdShowSubActor(struct ScriptThread *thread);
s32 cmdFreezeSubActor(struct ScriptThread *thread);
s32 cmdUnfreezeSubActor(struct ScriptThread *thread);
s32 cmdSetSubActorCell(struct ScriptThread *thread);
s32 cmdPauseSubActorAnimation(struct ScriptThread *thread);
s32 cmdResumeSubActorAnimation(struct ScriptThread *thread);
s32 cmdSetSubActorAnimation(struct ScriptThread *thread);
s32 cmdFixSubActorFacing(struct ScriptThread *thread);
s32 cmdFreeSubActorFacing(struct ScriptThread *thread);

#endif /* ENGINE_SCRIPT_ACTOR_FLAGS_H */
