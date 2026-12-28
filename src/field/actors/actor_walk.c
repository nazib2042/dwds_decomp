#include "field/actors/actor_walk.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/system.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_update.h"
#include "field/map/data.h"
#include "field/map/map_clear.h"

/* Starts a sub screen actor's mode 0x50: loads its character files and
 * switches it to ACTOR_STATE_ANIMATE. */
void startSubActorAnimate(u32 index) {
    struct Actor *actor = getSubActor(index);

    actor->flags &= ~ACTOR_MODE;
    actor->flags |= 0x50;
    actor->graphics  = data_021ebe58[data_02107f34[actor->kind].graphics];
    actor->animFile  = data_021eb4bc[data_02107f36[actor->kind][0]];
    actor->animFrame = actor->animFile->frames;
    setSubActorCollision(index);
    actor->state             = ACTOR_STATE_ANIMATE;
    actor->work.follow.actor = actor;
}

/* The handler of ACTOR_STATE_ANIMATE: the actor only steps its animation. */
void tickActorAnimate(struct Actor *actor) {
    if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
        actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
        actor->cell      = actor->animFrame->cell;
    }
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
}

/* Makes the main screen's actor wander at random in a rectangle of the
 * given size around where it stands (ACTOR_STATE_WANDER). */
void startMainActorWander(u16 id, s32 width, s32 height) {
    struct Actor *actor;
    struct ActorWander *wander;

    actor = getMainActor(id);
    actor->flags &= ~ACTOR_MODE;
    actor->flags |= ACTOR_MODE_WANDER;
    actor->state   = ACTOR_STATE_WANDER;
    wander         = &actor->work.wander;
    wander->actor  = actor;
    wander->timer  = 0;
    wander->left   = actor->x - (width >> 1);
    wander->top    = actor->y - (height >> 1);
    wander->right  = wander->left + width;
    wander->bottom = wander->top + height;
    wander->paused = 0;
}

/* Makes the sub screen's actor wander at random in a rectangle of the
 * given size around where it stands (ACTOR_STATE_WANDER). */
void startSubActorWander(u16 id, s32 width, s32 height) {
    struct Actor *actor;
    struct ActorWander *wander;

    actor = getSubActor(id);
    actor->flags &= ~ACTOR_MODE;
    actor->flags |= ACTOR_MODE_WANDER;
    actor->state   = ACTOR_STATE_WANDER;
    wander         = &actor->work.wander;
    wander->actor  = actor;
    wander->timer  = 0;
    wander->left   = actor->x - (width >> 1);
    wander->top    = actor->y - (height >> 1);
    wander->right  = wander->left + width;
    wander->bottom = wander->top + height;
    wander->paused = 0;
}

/* Stops the wandering of the main screen's actor. */
void pauseMainActorWander(u16 id) {
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor != NULL) {
        actor->work.wander.paused = 1;
    }
}

/* Stops the wandering of the sub screen's actor. */
void pauseSubActorWander(u16 id) {
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor != NULL) {
        actor->work.wander.paused = 1;
    }
}

/* Lets the main screen's actor wander again. */
void resumeMainActorWander(u16 id) {
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor != NULL) {
        actor->work.wander.paused = 0;
    }
}

/* Lets the sub screen's actor wander again. */
void resumeSubActorWander(u16 id) {
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor != NULL) {
        actor->work.wander.paused = 0;
    }
}

/* Makes the main screen's actor stand (ACTOR_STATE_STAND). */
void standMainActor(u16 id) {
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor != NULL) {
        actor->state = ACTOR_STATE_STAND;
    }
}

/* Makes the sub screen's actor stand (ACTOR_STATE_STAND). */
void standSubActor(u16 id) {
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor != NULL) {
        actor->state = ACTOR_STATE_STAND;
    }
}

/* The handler of ACTOR_STATE_WANDER: every 16 frames it picks a random
 * direction and velocity within the wander rectangle, then turns the actor
 * to its velocity and steps its animation. */
void tickActorWander(struct Actor *actor) {
    /* match depends on the declaration order: it gives the original's
     * callee-saved registers. */
    s32 *velX;
    s32 *velY;
    struct ActorWander *wander = &actor->work.wander;
    s16 x;
    s16 y;
    s32 random;

    if (wander->paused != 0) {
        actor->velX = 0;
        actor->velY = 0;
    } else {
        wander->timer++;
        if (wander->timer >= 16) {
            x             = actor->x;
            y             = actor->y;
            wander->timer = 0;
            random        = getRandom(0xFFFF);
            actor->velX   = 0;
            actor->velY   = 0;
            velX          = &actor->velX;
            velY          = &actor->velY;
            if (random % 2 == 1) {
                random = getRandom(0xFFFF);
                if (random % 3 == 0 && x < wander->right) {
                    *velX += 0x10000;
                    if (random < 0x5555 && y > wander->top) {
                        *velY -= 0x8000;
                    } else if (random < 0xAAAA && y < wander->bottom) {
                        *velY += 0x8000;
                    }
                } else if (random % 3 == 1 && x > wander->left) {
                    *velX -= 0x10000;
                    if (random < 0x5555 && y > wander->top) {
                        *velY -= 0x8000;
                    } else if (random < 0xAAAA && y < wander->bottom) {
                        *velY += 0x8000;
                    }
                } else {
                    if (random < 0x5555 && y > wander->top) {
                        *velY -= 0x10000;
                    } else if (random < 0xAAAA && y < wander->bottom) {
                        *velY += 0x10000;
                    }
                }
            }
        }
        if (!(actor->flags & ACTOR_FIXED_FACING)) {
            stepActorMovement(actor);
        }
    }
    if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
        actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
        actor->cell      = actor->animFrame->cell;
    }
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
}

/* Sets a walk up from actor's place to (x, y). In mode 1 the walk goes in a
 * straight line, computed here; its steps are along the axes. */
void setupActorWalk(struct ActorWalk *walk, struct Actor *actor, s32 mode, s16 x, s16 y, s8 speed) {
    /* match depends on the three local Fixed16s being zeroed and on computing
     * the distance from the ends rather than from their whole parts: they
     * give the original's zero stores and kept differences. */
    union Fixed16 dx;
    union Fixed16 dy;
    union Fixed16 length;

    dx.value      = 0;
    dy.value      = 0;
    length.value  = 0;
    walk->actor   = actor;
    walk->mode    = mode;
    walk->startX  = actor->x;
    walk->startY  = actor->y;
    walk->targetX = x;
    walk->targetY = y;
    walk->speed   = speed;
    if (walk->mode == 1) {
        dx.part.whole     = walk->targetX - walk->startX;
        dy.part.whole     = walk->targetY - walk->startY;
        length.part.whole = func_0202d600((walk->targetX - walk->startX) * (walk->targetX - walk->startX) +
                                          (walk->targetY - walk->startY) * (walk->targetY - walk->startY));
        if (length.part.whole == 0) {
            length.part.whole = 1;
        }
        walk->velX = _s32_div_f(dx.value, length.part.whole);
        walk->velY = _s32_div_f(dy.value, length.part.whole);
    }
    walk->stepX = 0;
    walk->stepY = 0;
    if (walk->targetX < walk->startX) {
        walk->stepX = -1;
    } else if (walk->targetX > walk->startX) {
        walk->stepX = 1;
    }
    if (walk->targetY < walk->startY) {
        walk->stepY = -1;
    } else if (walk->targetY > walk->startY) {
        walk->stepY = 1;
    }
    walk->trail = &FOLLOW_TRAIL;
}

/* Makes the main screen's actor at id walk to (x, y). */
void walkMainActorTo(u16 id, s32 mode, s16 x, s16 y, s8 speed) {
    struct Actor *actor;
    struct ActorWalk *walk;
    s32 state;

    actor = getMainActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_WALK) {
        return;
    }
    walk            = &actor->work.walk;
    walk->prevState = -1;
    state           = actor->state;
    if (state == ACTOR_STATE_LEAD || state == ACTOR_STATE_FOLLOW) {
        walk->prevState = state;
    }
    actor->state = ACTOR_STATE_WALK;
    setupActorWalk(walk, actor, mode, x, y, speed);
}

/* Makes the sub screen's actor walk to (x, y) (ACTOR_STATE_WALK). A leader
 * or a follower goes back to its state once there. */
void walkSubActorTo(u16 id, s32 mode, s16 x, s16 y, s8 speed) {
    struct Actor *actor;
    struct ActorWalk *walk;
    s32 state;

    actor = getSubActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_WALK) {
        return;
    }
    walk            = &actor->work.walk;
    walk->prevState = -1;
    state           = actor->state;
    if (state == ACTOR_STATE_LEAD || state == ACTOR_STATE_FOLLOW) {
        walk->prevState = state;
    }
    actor->state = ACTOR_STATE_WALK;
    setupActorWalk(walk, actor, mode, x, y, speed);
}

/* Makes the main screen's actor at id walk by (dx, dy). */
void walkMainActorBy(u16 id, s32 mode, s16 dx, s16 dy, s8 speed) {
    struct Actor *actor;
    struct ActorWalk *walk;
    s32 state;

    actor = getMainActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_WALK) {
        return;
    }
    walk            = &actor->work.walk;
    walk->prevState = -1;
    state           = actor->state;
    if (state == ACTOR_STATE_LEAD || state == ACTOR_STATE_FOLLOW) {
        walk->prevState = state;
    }
    actor->state = ACTOR_STATE_WALK;
    setupActorWalk(walk, actor, mode, actor->x + dx, actor->y + dy, speed);
}

/* Makes the sub screen's actor at id walk by (dx, dy). */
void walkSubActorBy(u16 id, s32 mode, s16 dx, s16 dy, s8 speed) {
    struct Actor *actor;
    struct ActorWalk *walk;
    s32 state;

    actor = getSubActor(id);
    if (actor == NULL) {
        return;
    }
    if (actor->state == ACTOR_STATE_WALK) {
        return;
    }
    walk            = &actor->work.walk;
    walk->prevState = -1;
    state           = actor->state;
    if (state == ACTOR_STATE_LEAD || state == ACTOR_STATE_FOLLOW) {
        walk->prevState = state;
    }
    actor->state = ACTOR_STATE_WALK;
    setupActorWalk(walk, actor, mode, actor->x + dx, actor->y + dy, speed);
}
