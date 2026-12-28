#include "field/actors/route_run.h"
#include "engine/data.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_update.h"
#include "field/actors/actor_walk.h"
#include "field/actors/route_commands.h"
#include "field/map/data.h"

/* Moves the actor along its walk by its speed, stops it at the target, and
 * returns the axes it reached: 1 for y, 2 for x. A leader also keeps the
 * party's trail of its positions and animations. */
u8 advanceActorWalk(struct ActorWalk *walk) {
    u8 reached;
    struct Actor *actor;
    union Fixed16 dx;
    union Fixed16 dy;
    s32 velX;
    s32 velY;
    s32 i;

    actor        = walk->actor;
    reached      = 0;
    actor->speed = walk->speed;
    switch (walk->mode) {
        case 0:
            actor->velX = 0;
            actor->velY = 0;
            if (walk->targetY < actor->y) {
                if (walk->targetX < actor->x) {
                    actor->velX -= walk->speed << 16;
                    actor->velY -= walk->speed << 15;
                } else if (walk->targetX > actor->x) {
                    actor->velX += walk->speed << 16;
                    actor->velY -= walk->speed << 15;
                } else {
                    actor->velX = 0;
                    actor->velY -= walk->speed << 16;
                }
            } else if (walk->targetY > actor->y) {
                if (walk->targetX < actor->x) {
                    actor->velX -= walk->speed << 16;
                    actor->velY += walk->speed << 15;
                } else if (walk->targetX > actor->x) {
                    actor->velX += actor->speed << 16;
                    actor->velY += walk->speed << 15;
                } else {
                    actor->velX = 0;
                    actor->velY += walk->speed << 16;
                }
            } else {
                if (walk->targetX < actor->x) {
                    actor->velX -= walk->speed << 16;
                    actor->velY = 0;
                } else if (walk->targetX > actor->x) {
                    actor->velX += walk->speed << 16;
                    actor->velY = 0;
                } else {
                    actor->velX = 0;
                    actor->velY = 0;
                }
            }
            break;
        case 1:
            actor->velX = walk->velX * walk->speed;
            actor->velY = walk->velY * walk->speed;
            break;
    }
    if (walk->speed == -1) {
        actor->x = walk->targetX;
        actor->y = walk->targetY;
    }
    if (walk->stepY == -1) {
        if (walk->stepX == -1) {
            if (actor->y <= walk->targetY) {
                actor->y = walk->targetY;
                reached |= 1;
            }
            if (actor->x <= walk->targetX) {
                actor->x = walk->targetX;
                reached |= 2;
            }
        } else if (walk->stepX == 1) {
            if (actor->y <= walk->targetY) {
                actor->y = walk->targetY;
                reached |= 1;
            }
            if (actor->x >= walk->targetX) {
                actor->x = walk->targetX;
                reached |= 2;
            }
        } else if (actor->y <= walk->targetY) {
            actor->y = walk->targetY;
            actor->x = walk->targetX;
            reached |= 3;
        }
    } else if (walk->stepY == 1) {
        if (walk->stepX == -1) {
            if (actor->y >= walk->targetY) {
                actor->y = walk->targetY;
                reached |= 1;
            }
            if (actor->x <= walk->targetX) {
                actor->x = walk->targetX;
                reached |= 2;
            }
        } else if (walk->stepX == 1) {
            if (actor->y >= walk->targetY) {
                actor->y = walk->targetY;
                reached |= 1;
            }
            if (actor->x >= walk->targetX) {
                actor->x = walk->targetX;
                reached |= 2;
            }
        } else if (actor->y >= walk->targetY) {
            actor->y = walk->targetY;
            actor->x = walk->targetX;
            reached |= 3;
        }
    } else {
        if (walk->stepX == -1) {
            if (actor->x <= walk->targetX) {
                actor->y = walk->targetY;
                actor->x = walk->targetX;
                reached |= 3;
            }
        } else if (walk->stepX == 1) {
            if (actor->x >= walk->targetX) {
                actor->y = walk->targetY;
                actor->x = walk->targetX;
                reached |= 3;
            }
        } else {
            actor->y = walk->targetY;
            actor->x = walk->targetX;
            reached |= 3;
        }
    }
    if (reached == 3) {
        actor->velX = 0;
        actor->velY = 0;
    }
    if ((actor->flags & ACTOR_MODE) != ACTOR_MODE_LEADER) {
        return reached;
    }
    if (actor->speed == 1) {
        if (walk->trail->targetSpacing < 20) {
            walk->trail->targetSpacing++;
        } else {
            walk->trail->targetSpacing = 20;
        }
    } else if (actor->speed == 2) {
        if (walk->trail->targetSpacing < 10) {
            walk->trail->targetSpacing++;
        } else {
            walk->trail->targetSpacing = 10;
        }
    }
    dx.value = actor->xFixed - walk->trail->x[0];
    if (dx.value < 0) {
        dx.value *= -1;
    }
    dy.value = actor->yFixed - walk->trail->y[0];
    if (dy.value < 0) {
        dy.value *= -1;
    }
    velX = actor->velX;
    if (velX < 0) {
        velX *= -1;
    }
    velY = actor->velY;
    if (velY < 0) {
        velY *= -1;
    }
    if ((dx.part.whole != 0 || dy.part.whole != 0) && (velX != 0 || velY != 0)) {
        walk->trail->steps++;
        if (walk->trail->targetSpacing > walk->trail->spacing[0]) {
            walk->trail->spacing[0]++;
        } else if (walk->trail->targetSpacing < walk->trail->spacing[0]) {
            walk->trail->spacing[0]--;
        }
        if (walk->trail->targetSpacing * 2 > walk->trail->spacing[1]) {
            walk->trail->spacing[1]++;
        } else if (walk->trail->targetSpacing * 2 < walk->trail->spacing[1]) {
            walk->trail->spacing[1]--;
        }
        if (walk->trail->targetSpacing * 3 > walk->trail->spacing[2]) {
            walk->trail->spacing[2]++;
        } else if (walk->trail->targetSpacing * 3 < walk->trail->spacing[2]) {
            walk->trail->spacing[2]--;
        }
        for (i = 79; i > 0; i--) {
            walk->trail->x[i] = walk->trail->x[i - 1];
            walk->trail->y[i] = walk->trail->y[i - 1];
            /* match depends on copying the animation as u16: the header field is s16. */
            walk->trail->animation[i] = ((u16 *) walk->trail->animation)[i - 1];
        }
        walk->trail->x[0]         = actor->xFixed;
        walk->trail->y[0]         = actor->yFixed;
        walk->trail->animation[0] = actor->animation;
    }
    return reached;
}

/* The handler of ACTOR_STATE_WALK: moves the actor along its walk, steps its
 * animation, and goes back to the state the walk came from when it arrives. */
void tickActorWalk(struct Actor *actor) {
    s32 reached;

    reached = advanceActorWalk(&actor->work.walk);
    if (!(actor->flags & ACTOR_FIXED_FACING)) {
        stepActorMovement(actor);
    }
    if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
        actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
        actor->cell      = actor->animFrame->cell;
    }
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
    if (reached == 3) {
        actor->state = ACTOR_STATE_STAND;
        restoreActorWalkState(actor);
    }
}

/* Returns whether the main screen's actor isn't walking to a point. */
u8 isMainActorWalkDone(u16 id) {
    u8 done;
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor == NULL) {
        return TRUE;
    }
    if (actor->state != ACTOR_STATE_WALK) {
        done = TRUE;
    } else {
        done = FALSE;
    }
    return done;
}

/* Returns whether the sub screen's actor isn't walking to a point. */
u8 isSubActorWalkDone(u16 id) {
    u8 done;
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor == NULL) {
        return TRUE;
    }
    if (actor->state != ACTOR_STATE_WALK) {
        done = TRUE;
    } else {
        done = FALSE;
    }
    return done;
}

/* Goes back to the state a walk came from, when it was leading or following. */
void restoreActorWalkState(struct Actor *actor) {
    struct ActorWalk *walk;

    walk = &actor->work.walk;
    if (walk->prevState == ACTOR_STATE_LEAD) {
        startActorLeading(actor);
    }
    if (walk->prevState == ACTOR_STATE_FOLLOW) {
        startActorFollowing(actor);
    }
}

/* Stops the walk of the sub screen's actor: a leader or a follower goes back
 * to its state. */
void stopSubActorWalk(u16 id) {
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state != ACTOR_STATE_WALK) {
        return;
    }
    actor->state = ACTOR_STATE_STAND;
    restoreActorWalkState(actor);
}

/* Starts a route of ACTOR_ROUTES for the main screen's actor, played loops
 * times (-1 for ever), and makes it the actor whose route the next codes
 * write. */
void startMainActorRoute(u16 id, s32 loops, u8 index) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getMainActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_ROUTE) {
        return;
    }
    actor->work.route.actor = actor;
    route                   = &actor->work.route;
    route->loops            = loops;
    route->loopsDone        = 0;
    route->pc               = 0;
    route->length           = 0;
    route->route            = index;
    route->wait             = 0;
    actor->state            = ACTOR_STATE_ROUTE;
    data_021e9c9c           = id;
}

/* Starts a route of ACTOR_ROUTES for the sub screen's actor, played loops
 * times (-1 for ever), and makes it the actor whose route the next codes
 * write. */
void startSubActorRoute(u16 id, s32 loops, u8 index) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getSubActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_ROUTE) {
        return;
    }
    actor->work.route.actor = actor;
    route                   = &actor->work.route;
    route->loops            = loops;
    route->loopsDone        = 0;
    route->pc               = 0;
    route->length           = 0;
    route->route            = index;
    route->wait             = 0;
    actor->state            = ACTOR_STATE_ROUTE;
    data_021e9c98           = id;
}

/* The handler of ACTOR_STATE_ROUTE: plays the route's codes in ACTOR_ROUTES,
 * stepping the actor's animation every frame. */
void tickActorRoute(struct Actor *actor) {
    struct ActorRoute *route;
    s16 *codes;

    route = &actor->work.route;
    codes = ACTOR_ROUTES[route->route];
    switch (codes[route->pc]) {
        case ROUTE_WALK:
            setupActorWalk(&route->walk, actor, (u8) codes[route->pc + 1], codes[route->pc + 2], codes[route->pc + 3],
                           (s8) codes[route->pc + 4]);
            route->pc += 5;
            break;
        case ROUTE_WALK_1:
            setupActorWalk(&route->walk, actor, (u8) codes[route->pc + 1], codes[route->pc + 2], codes[route->pc + 3],
                           (s8) codes[route->pc + 4]);
            route->pc += 5;
            break;
        case ROUTE_WAIT_ARRIVAL:
            if (advanceActorWalk(&route->walk) == 3) {
                route->pc++;
            }
            break;
        case ROUTE_WAIT:
            route->wait++;
            if (route->wait >= codes[route->pc + 1]) {
                route->wait = 0;
                route->pc += 2;
            }
            break;
        case ROUTE_FACE:
            faceActor(actor, codes[route->pc + 1]);
            route->pc += 2;
            break;
        case ROUTE_FREE_FACING:
            if (actor->flags & ACTOR_ACTIVE) {
                actor->flags &= ~ACTOR_FIXED_FACING;
            }
            route->pc++;
            break;
        case ROUTE_FIX_FACING:
            if (actor->flags & ACTOR_ACTIVE) {
                actor->flags |= ACTOR_FIXED_FACING;
            }
            route->pc++;
            break;
        case ROUTE_SET_ANIMATION:
            setActorAnimation(actor, codes[route->pc + 1]);
            route->pc += 2;
            break;
        case ROUTE_RESUME_ANIMATION:
            if (actor->flags & ACTOR_ACTIVE) {
                actor->flags &= ~ACTOR_PAUSED_ANIMATION;
            }
            route->pc++;
            break;
        case ROUTE_PAUSE_ANIMATION:
            if (actor->flags & ACTOR_ACTIVE) {
                actor->flags |= ACTOR_PAUSED_ANIMATION;
            }
            route->pc++;
            break;
        case ROUTE_SET_CELL:
            setActorCell(actor, codes[route->pc + 1]);
            route->pc += 2;
            break;
        case ROUTE_END:
            route->loopsDone++;
            if (route->loops != -1) {
                if (route->loops >= route->loopsDone) {
                    actor->state = ACTOR_STATE_STAND;
                    return;
                }
            } else {
                route->pc        = 0;
                route->loopsDone = 0;
            }
            break;
    }
    if (!(actor->flags & ACTOR_FIXED_FACING)) {
        stepActorMovement(actor);
    }
    if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
        actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
        actor->cell      = actor->animFrame->cell;
    }
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
}
