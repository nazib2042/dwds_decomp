#ifndef FIELD_ACTORS_ACTOR_COMMANDS_H
#define FIELD_ACTORS_ACTOR_COMMANDS_H

/* The script commands' work on the field's actors: their flags, priority and
 * the snapshot restored after a battle. */

#include "types.h"

void hideSubActorExtra(s32 index);
void hideMainActorExtra(s32 index);
void showSubActorExtra(s32 index);
void showMainActorExtra(s32 index);
void enableSubActorFlag20000(s32 index);
void enableMainActorFlag20000(s32 index);
void clearSubActorFlag20000(s32 index);
void clearMainActorFlag20000(s32 index);
void hideSubActor(s32 index);
void hideMainActor(s32 index);
void showSubActor(s32 index);
void showMainActor(s32 index);
void freezeSubActor(s32 index);
void freezeMainActor(s32 index);
void unfreezeSubActor(s32 index);
void unfreezeMainActor(s32 index);
void pauseSubActorAnimation(s32 index);
void pauseMainActorAnimation(s32 index);
void resumeSubActorAnimation(s32 index);
void resumeMainActorAnimation(s32 index);
void fixSubActorFacing(s32 index);
void fixMainActorFacing(s32 index);
void freeSubActorFacing(s32 index);
void freeMainActorFacing(s32 index);
void clearSubActorScroll(s32 index);
void clearMainActorScroll(s32 index);
void setMainActorUnk82(s32 index, u16 value);
void setMainActorPriority(s32 index, u16 priority);
void scrollMainMapToActor(s32 index, s32 value);
void setSubActorUnk82(s32 index, u16 value);
void setSubActorPriority(s32 index, u16 priority);
void restoreActorTrails();
void restoreSubActors();
void scrollSubMapToActor(s32 index, s32 value);

#endif /* FIELD_ACTORS_ACTOR_COMMANDS_H */
