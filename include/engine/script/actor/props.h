#ifndef ENGINE_SCRIPT_ACTOR_PROPS_H
#define ENGINE_SCRIPT_ACTOR_PROPS_H

/* The script engine's actor commands (main and sub pairs, as in
 * engine/script/actor/flags.h), the map's colors and state, and the commands that give a
 * Digimon or an item. */

#include "engine/data.h"
#include "types.h"

extern u8 data_021ab9e0[];

struct ScriptThread;

s32 cmdUpdateQuestEventFlags(struct ScriptThread *thread);
s32 cmdClearInput(struct ScriptThread *thread);
s32 cmdGiveFarmItem(struct ScriptThread *thread);
s32 cmdGiveItem(struct ScriptThread *thread);
s32 cmdAddDigimonToParty(struct ScriptThread *thread);
s32 cmdSetMainActorUnk82(struct ScriptThread *thread);
s32 cmdSetMainActorOamPriority(struct ScriptThread *thread);
s32 cmdSetMainActorPriority(struct ScriptThread *thread);
s32 cmdSetMainMapStateValue(struct ScriptThread *thread);
s32 cmdSetMainMapColor(struct ScriptThread *thread);
s32 cmdHideMainActorExtra(struct ScriptThread *thread);
s32 cmdShowMainActorExtra(struct ScriptThread *thread);
s32 cmdEnableMainActorFlag20000(struct ScriptThread *thread);
s32 cmdSetSubMapStateValue(struct ScriptThread *thread);
s32 cmdSetSubActorUnk82(struct ScriptThread *thread);
s32 cmdSetSubActorOamPriority(struct ScriptThread *thread);
s32 cmdSetSubActorPriority(struct ScriptThread *thread);
s32 cmdSetSubMapColor(struct ScriptThread *thread);
s32 cmdHideSubActorExtra(struct ScriptThread *thread);
s32 cmdShowSubActorExtra(struct ScriptThread *thread);
s32 cmdEnableSubActorFlag20000(struct ScriptThread *thread);

extern const s32 data_ov005_022950f8[17];

#endif /* ENGINE_SCRIPT_ACTOR_PROPS_H */
