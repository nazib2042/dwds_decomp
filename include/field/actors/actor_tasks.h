#ifndef FIELD_ACTORS_ACTOR_TASKS_H
#define FIELD_ACTORS_ACTOR_TASKS_H

/* The main and sub screen actor tasks: starting and ending them and their actors. */

#include "engine/data.h"
#include "types.h"

extern u16 data_021e9c8c;
extern u16 data_021e9ca4;
extern struct Actor SUB_ACTORS[48];
extern struct Actor MAIN_ACTORS[48];
extern s16 data_021e9c90;
extern s16 data_021e9c94;
extern s16 data_021e9ca8;
extern s16 data_021e9cac;
extern s32 data_021e9cb0;
extern s32 data_021e9cb4;

void startSubActorTaskWithVram(s16 blocks);
void startMainActorTaskWithVram(s16 blocks);
s32 endSubActorTask(void);
s32 endMainActorTask(void);
void startSubActorTask(void);
void startMainActorTask(void);
s32 createMainActorInFreeSlot(s32 kind, s32 x, s32 y, s32 palette);
void clearActors(void);

#endif /* FIELD_ACTORS_ACTOR_TASKS_H */
