#ifndef FIELD_ACTORS_ACTOR_FACING_H
#define FIELD_ACTORS_ACTOR_FACING_H

/* An actor's facing and animation, its move by its velocity and its place in
 * the map's collision. */

#include "types.h"

struct Actor;
struct MapAnimFile;
struct MapAnimFrame;

void setActorAnimation(struct Actor *actor, s16 animation);
void setActorCell(struct Actor *actor, s16 cell);
void updateActorDirection(struct Actor *actor);
void faceActor(struct Actor *actor, u8 direction);
void moveLeaderByPad(struct Actor *actor);
s32 moveActorVelocityByPad(struct Actor *actor);
struct MapAnimFrame *getActorAnimationFrame(struct MapAnimFile *file, u16 animation, s16 *frameTime);
void stepActorMovement(struct Actor *actor);
void removeSubActorCollision(struct Actor *actor);
void removeMainActorCollision(struct Actor *actor);
void moveSubActorToCollision(struct Actor *actor);
void moveMainActorToCollision(struct Actor *actor);

#endif /* FIELD_ACTORS_ACTOR_FACING_H */
