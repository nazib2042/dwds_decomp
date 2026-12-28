#include "field/actors/actor_facing.h"
#include "engine/data.h"
#include "engine/system/system.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_clear.h"
#include "field/map/map_collision.h"
#include "nitro/pad.h"

/* Returns the frame of the actor's animation that shows frameTime frames into
 * it, update frameTime to 0 at its end. */
struct MapAnimFrame *getActorAnimationFrame(struct MapAnimFile *file, u16 animation, s16 *frameTime) {
    u16 skipped;
    u16 i;
    u16 total;
    struct MapAnimFrame *frame;
    s16 time;

    frame   = file->frames;
    total   = 0;
    skipped = 0;
    for (;;) {
        if (frame->cell == 0xFFFE && frame->duration == 0xFFFE) {
            return file->frames;
        }
        if (animation == skipped) {
            if (frame->cell == 0xFFFF && frame->duration == 0xFFFF) {
                return file->frames;
            }
            break;
        }
        if (frame->cell == 0xFFFF && frame->duration == 0xFFFF) {
            skipped++;
        }
        frame++;
    }
    time = *frameTime;
    i    = 0;
    for (;;) {
        total += frame[i].duration;
        if (total > time) {
            return &frame[i];
        }
        i++;
        if (frame[i].x == -1 && frame[i].y == -1 && frame[i].cell == 0xFFFF && frame[i].duration == 0xFFFF) {
            *frameTime = 0;
            return frame;
        }
    }
}

/* Moves a main screen actor by its velocity and puts it in the map's
 * collision: removes its old rectangle, finds it a new place and puts that
 * in. */
void moveMainActorToCollision(struct Actor *actor) {
    s32 rect[4];
    s32 pos[4];
    s32 moved;
    s32 flags;

    moved = 1;
    if (actor->prevX.value == 0 && actor->prevY.value == 0) {
        moved = 0;
    }
    actor->prevX.value = actor->xFixed;
    actor->prevY.value = actor->yFixed;
    actor->xFixed += actor->velX;
    actor->yFixed += actor->velY;
    if (moved && actor->xFixed == actor->prevX.value && actor->yFixed == actor->prevY.value) {
        return;
    }
    if (!(actor->flags & ACTOR_SOLID)) {
        return;
    }
    rect[0] = actor->unk18;
    rect[1] = actor->unk1A - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    flags   = actor->flags;
    if (!(flags & 0x20000) || actor->unk28 != 0) {
        if (!(flags & ACTOR_PASS_THROUGH)) {
            clearMainCollisionRectBits(rect);
        }
        actor->unk28 = 0;
    }
    pos[0]  = actor->prevX.part.whole;
    pos[1]  = actor->prevY.part.whole - actor->halfHeight;
    rect[0] = actor->x;
    rect[1] = actor->y - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    if (actor->flags & 0x20000) {
        return;
    }
    resolveMainActorCollision(rect, pos, actor);
    if (!(actor->flags & ACTOR_PASS_THROUGH)) {
        setMainCollisionRectBits(rect);
    }
    actor->x     = rect[0];
    actor->y     = rect[1] + actor->halfHeight;
    actor->unk18 = rect[0];
    actor->unk1A = rect[1] + actor->halfHeight;
}

/* Takes the main screen's actor out of the map's collision, from where it
 * was the frame before (clearMainCollisionRectBits). */
void removeMainActorCollision(struct Actor *actor) {
    s32 rect[4];
    s32 flags;

    rect[0] = actor->prevX.part.whole;
    rect[1] = actor->prevY.part.whole - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    flags   = actor->flags;
    if (!(flags & ACTOR_SOLID)) {
        return;
    }
    if ((flags & ACTOR_MODE) == 0x50) {
        clearMainActorCollision(actor->index);
        return;
    }
    if (flags & ACTOR_PASS_THROUGH) {
        return;
    }
    clearMainCollisionRectBits(rect);
}

/* Takes the sub screen's actor out of the map's collision, from where it
 * stands (clearSubCollisionRectBits). */
void removeSubActorCollision(struct Actor *actor) {
    s32 rect[4];
    s32 flags;

    rect[0] = actor->x;
    rect[1] = actor->y - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    flags   = actor->flags;
    if (!(flags & ACTOR_SOLID)) {
        return;
    }
    if ((flags & ACTOR_MODE) == 0x50) {
        clearSubActorCollision(actor->index);
        return;
    }
    if (flags & ACTOR_PASS_THROUGH) {
        return;
    }
    clearSubCollisionRectBits(rect);
}

/* Moves a sub screen actor by its velocity and puts it in the map's collision:
 * removes its old rectangle, finds it a new place and puts that in. */
void moveSubActorToCollision(struct Actor *actor) {
    s32 rect[4];
    s32 pos[4];
    s32 moved;
    s32 flags;

    moved = 1;
    if (actor->prevX.value == 0 && actor->prevY.value == 0) {
        moved = 0;
    }
    actor->prevX.value = actor->xFixed;
    actor->prevY.value = actor->yFixed;
    actor->xFixed += actor->velX;
    actor->yFixed += actor->velY;
    if (moved && actor->xFixed == actor->prevX.value && actor->yFixed == actor->prevY.value) {
        return;
    }
    if (!(actor->flags & ACTOR_SOLID)) {
        return;
    }
    rect[0] = actor->unk18;
    rect[1] = actor->unk1A - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    flags   = actor->flags;
    if (!(flags & 0x20000) || actor->unk28 != 0) {
        if (!(flags & ACTOR_PASS_THROUGH)) {
            clearSubCollisionRectBits(rect);
        }
        actor->unk28 = 0;
    }
    pos[0]  = actor->prevX.part.whole;
    pos[1]  = actor->prevY.part.whole - actor->halfHeight;
    rect[0] = actor->x;
    rect[1] = actor->y - actor->halfHeight;
    rect[2] = actor->halfWidth;
    rect[3] = actor->halfHeight;
    if (actor->flags & 0x20000) {
        return;
    }
    resolveSubActorCollision(rect, pos, actor);
    if (!(actor->flags & ACTOR_PASS_THROUGH)) {
        setSubCollisionRectBits(rect);
    }
    actor->x     = rect[0];
    actor->y     = rect[1] + actor->halfHeight;
    actor->unk18 = rect[0];
    actor->unk1A = rect[1] + actor->halfHeight;
}

/* Moves the actor's velocity by the pad's directions and its speed: twice the
 * speed on an axis, the speed on a diagonal. Returns whether a direction was
 * held. */
s32 moveActorVelocityByPad(struct Actor *actor) {
    s32 *velX = &actor->velX;
    s32 *velY = &actor->velY;
    s16 speed = actor->speed;

    if ((getPadHeld() & 0xF0) != 0) {
        if (getPadHeld() & PAD_KEY_RIGHT) {
            *velX += speed << 16;
            if (getPadHeld() & PAD_KEY_UP) {
                *velY -= speed << 15;
            } else if (getPadHeld() & PAD_KEY_DOWN) {
                *velY += speed << 15;
            }
            return 1;
        }
        if (getPadHeld() & PAD_KEY_LEFT) {
            *velX -= speed << 16;
            if (getPadHeld() & PAD_KEY_UP) {
                *velY -= speed << 15;
            } else if (getPadHeld() & PAD_KEY_DOWN) {
                *velY += speed << 15;
            }
            return 1;
        }
        if (getPadHeld() & PAD_KEY_UP) {
            *velY -= speed << 16;
        }
        if (getPadHeld() & PAD_KEY_DOWN) {
            *velY += speed << 16;
        }
        return 1;
    }
    return 0;
}

/* Lets the pad move the leader, at speed 2. */
void moveLeaderByPad(struct Actor *actor) {
    if ((actor->flags & ACTOR_MODE) != ACTOR_MODE_LEADER) {
        return;
    }
    actor->speed = 2;
    moveActorVelocityByPad(actor);
}

/* Turns the actor to the given directions (DIR_*): walking that way, or
 * standing that way when it doesn't move along both axes. */
void faceActor(struct Actor *actor, u8 direction) {
    s16 animation;
    u8 dir;

    if (!(actor->flags & ACTOR_ACTIVE)) {
        return;
    }
    actor->direction = direction;
    dir              = actor->direction;
    if (dir & DIR_DOWN) {
        if (dir & DIR_RIGHT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN_RIGHT;
        } else if (dir & DIR_LEFT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN_LEFT;
        } else {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN;
        }
    } else if (dir & DIR_UP) {
        if (dir & DIR_RIGHT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP_RIGHT;
        } else if (dir & DIR_LEFT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP_LEFT;
        } else {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP;
        }
    } else if (dir & DIR_RIGHT) {
        actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_RIGHT;
    } else if (dir & DIR_LEFT) {
        actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_LEFT;
    }
    if (actor->velX != 0 && actor->velY != 0) {
        return;
    }
    animation = actor->animation;
    if (animation >= ACTOR_ANIM_WALK) {
        actor->animation = animation - ACTOR_ANIM_WALK;
    }
}

/* Sets the actor's direction from its velocity, when it moves. */
void updateActorDirection(struct Actor *actor) {
    s32 velY;
    s32 velX;

    if (actor->velX == 0 && actor->velY == 0) {
        return;
    }
    actor->direction = 0;
    velY             = actor->velY;
    if (velY > 0) {
        actor->direction = actor->direction | DIR_DOWN;
    } else if (velY < 0) {
        actor->direction = actor->direction | DIR_UP;
    }
    velX = actor->velX;
    if (velX > 0) {
        actor->direction = actor->direction | DIR_RIGHT;
        return;
    }
    if (velX < 0) {
        actor->direction = actor->direction | DIR_LEFT;
    }
}

/* Sets the cell the actor shows. */
void setActorCell(struct Actor *actor, s16 cell) {
    if (actor->flags & ACTOR_ACTIVE) {
        actor->cell = cell;
    }
}

/* Starts one of the actor's animations (ACTOR_ANIM_*) from its first frame. */
void setActorAnimation(struct Actor *actor, s16 animation) {
    if (actor->flags & ACTOR_ACTIVE) {
        actor->animation = animation;
        actor->frameTime = 0;
    }
}

/* Turns the actor to where it moves and walks it, or stands it when it
 * doesn't move. */
void stepActorMovement(struct Actor *actor) {
    u8 dir;

    updateActorDirection(actor);
    if (actor->velX != 0 || actor->velY != 0) {
        dir = actor->direction;
        if (dir & DIR_DOWN) {
            if (dir & DIR_RIGHT) {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN_RIGHT;
            } else if (dir & DIR_LEFT) {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN_LEFT;
            } else {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_DOWN;
            }
        } else if (dir & DIR_UP) {
            if (dir & DIR_RIGHT) {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP_RIGHT;
            } else if (dir & DIR_LEFT) {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP_LEFT;
            } else {
                actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_UP;
            }
        } else if (dir & DIR_RIGHT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_RIGHT;
        } else if (dir & DIR_LEFT) {
            actor->animation = ACTOR_ANIM_WALK + ACTOR_ANIM_LEFT;
        }
    } else if (actor->animation >= ACTOR_ANIM_WALK) {
        actor->animation -= ACTOR_ANIM_WALK;
    }
}
