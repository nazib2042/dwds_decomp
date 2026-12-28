#ifndef FIELD_ACTORS_ACTOR_UPDATE_H
#define FIELD_ACTORS_ACTOR_UPDATE_H

/* The actors' states that follow the party's leader, and the screens' tasks
 * that run and draw the actors. */

#include "engine/data.h"
#include "types.h"

extern struct Actor *data_021e9cb8[48];
extern struct Actor *data_021e9d78[48];
extern struct FollowTrail FOLLOW_TRAIL;

struct Actor;

void tickMainActors(void);
void tickSubActors(void);
void sortMainActors(void);
void sortSubActors(void);
void tickActorStand(struct Actor *actor);
void startActorLeading(struct Actor *actor);
void tickActorLead(struct Actor *actor);
void startActorFollowing(struct Actor *actor);
void tickActorFollow(struct Actor *actor);
void startMainActorAnimate(u32 index);
extern s16 data_021e9ca0;
extern void (*ACTOR_STATE_HANDLERS[])(struct Actor *actor);

#endif /* FIELD_ACTORS_ACTOR_UPDATE_H */
