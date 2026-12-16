#include "field/actors/actor_commands.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/libs.h"
#include "engine/system/display_modes.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_files.h"
#include "field/map/ov000_021ff94c.h"
#include "m2c_macros.h"

/* Restores the sub screen's actors from the snapshot data_021e0ccc: brings
 * back every record that isn't empty and whose actor is gone, reconstitutes
 * party Digimon actors from the party, restores the actors' fields, state and
 * work, and points the work at the actor and, for the walking states, at
 * FOLLOW_TRAIL. */
void func_020c26f8(void) {
    struct SavedActor *saved = (struct SavedActor *) data_021e0ccc;
    s32 i;

    for (i = 0; i < ACTOR_COUNT; i++) {
        struct SavedActor *record = &saved[i];
        struct Actor *actor;
        struct ActorFollow *follow;
        struct ActorWalk *walk;
        s32 id;
        u16 kind;

        if (record->kind == 0xFFFF) {
            continue;
        }
        if (getSubActor(record->index) != NULL) {
            continue;
        }
        if (record->index >= 1 && record->index <= 3) {
            id = func_020a11e0((s16) (record->index - 1));
            if (id == 0) {
                continue;
            }
            kind         = (u16) func_020a3224(((struct Digimon *) getDigimon(id))->unk4);
            record->kind = kind;
            func_020c7520(kind, record->x, record->y, record->palette, record->index);
        } else {
            func_020c7520(record->kind, record->x, record->y, record->palette, record->index);
        }
        actor            = getSubActor(record->index);
        actor->flags     = record->flags;
        actor->animation = record->animation;
        actor->unk80     = record->unk80;
        actor->unk82     = record->unk82;
        if ((record->flags & ACTOR_MODE) == 0x50) {
            func_ov000_021fff38(record->index);
        }
        *(struct ActorStateBlock *) &actor->state = *(struct ActorStateBlock *) &record->state;
        if (record->state == ACTOR_STATE_STAND) {
            actor->state             = ACTOR_STATE_STAND;
            actor->work.follow.actor = actor;
        } else if (record->state == ACTOR_STATE_FOLLOW) {
            follow        = &actor->work.follow;
            follow->actor = actor;
            follow->trail = &FOLLOW_TRAIL;
        } else if (record->state == ACTOR_STATE_LEAD) {
            follow        = &actor->work.follow;
            follow->actor = actor;
            follow->trail = &FOLLOW_TRAIL;
        } else if (record->state == ACTOR_STATE_ANIMATE) {
            actor->work.follow.actor = actor;
        } else if (record->state == ACTOR_STATE_WANDER) {
            actor->work.wander.actor = actor;
        } else if (record->state == ACTOR_STATE_WALK) {
            walk        = &actor->work.walk;
            walk->actor = actor;
            walk->trail = &FOLLOW_TRAIL;
        }
        if (record->state == ACTOR_STATE_ROUTE) {
            actor->work.route.actor = actor;
        }
    }
}

/* Copies FOLLOW_TRAIL and ACTOR_ROUTES back from the snapshot data_021e0ccc. */
void func_020c26b8(void) {
    func_02030f78(&FOLLOW_TRAIL, (void *) ((s32) data_021e0ccc + 0x1200), 0x32c);
    func_02030f78(ACTOR_ROUTES, (void *) ((s32) data_021e0ccc + 0x152c), 0x1000);
}

/* Scrolls the main screen's map so the actor sits at screen centre (0x80,
 * 0x60) over value frames; -1 stops it, and in either case the actor gets
 * flag 2. */
void func_020c257c(s32 index, s32 value) {
    struct Actor *actor;
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;
    s32 x;
    s32 y;

    actor = getMainActor(index);
    if (value != -1) {
        x             = actor->x - MAIN_MAP_STATE.layerX[0].part.whole;
        dx.part.whole = x - 0x80;
        y             = actor->y - MAIN_MAP_STATE.layerY[0].part.whole;
        dy.part.whole = y - 0x60;
        length        = func_0202d600(x * x + y * y);
        if (length == 0) {
            length = 1;
        }
        MAIN_MAP_STATE.stepX      = value * func_0202de00(dx.value, length);
        MAIN_MAP_STATE.stepY      = value * func_0202de00(dy.value, length);
        MAIN_MAP_STATE.distanceX  = dx.value;
        MAIN_MAP_STATE.distanceY  = dy.value;
        MAIN_MAP_STATE.directionX = 0;
        MAIN_MAP_STATE.directionY = 0;
        if (dx.part.whole > 0) {
            MAIN_MAP_STATE.directionX = -1;
        } else if (dx.part.whole < 0) {
            MAIN_MAP_STATE.directionX = 1;
        }
        if (dy.part.whole > 0) {
            MAIN_MAP_STATE.directionY = -1;
        } else if (dy.part.whole < 0) {
            MAIN_MAP_STATE.directionY = 1;
        }
    } else {
        MAIN_MAP_STATE.distanceX  = 0;
        MAIN_MAP_STATE.distanceY  = 0;
        MAIN_MAP_STATE.stepX      = 0;
        MAIN_MAP_STATE.stepY      = 0;
        MAIN_MAP_STATE.directionX = 0;
        MAIN_MAP_STATE.directionY = 0;
    }
    addMainActorFlags(index, 2);
}

/* The same for the sub screen's map and actor. */
void func_020c2440(s32 index, s32 value) {
    struct Actor *actor;
    union Fixed16 dx;
    union Fixed16 dy;
    s16 length;
    s32 x;
    s32 y;

    actor = getSubActor(index);
    if (value != -1) {
        x             = actor->x - SUB_MAP_STATE.layerX[0].part.whole;
        dx.part.whole = x - 0x80;
        y             = actor->y - SUB_MAP_STATE.layerY[0].part.whole;
        dy.part.whole = y - 0x60;
        length        = func_0202d600(x * x + y * y);
        if (length == 0) {
            length = 1;
        }
        SUB_MAP_STATE.stepX      = value * func_0202de00(dx.value, length);
        SUB_MAP_STATE.stepY      = value * func_0202de00(dy.value, length);
        SUB_MAP_STATE.distanceX  = dx.value;
        SUB_MAP_STATE.distanceY  = dy.value;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
        if (dx.part.whole > 0) {
            SUB_MAP_STATE.directionX = -1;
        } else if (dx.part.whole < 0) {
            SUB_MAP_STATE.directionX = 1;
        }
        if (dy.part.whole > 0) {
            SUB_MAP_STATE.directionY = -1;
        } else if (dy.part.whole < 0) {
            SUB_MAP_STATE.directionY = 1;
        }
    } else {
        SUB_MAP_STATE.distanceX  = 0;
        SUB_MAP_STATE.distanceY  = 0;
        SUB_MAP_STATE.stepX      = 0;
        SUB_MAP_STATE.stepY      = 0;
        SUB_MAP_STATE.directionX = 0;
        SUB_MAP_STATE.directionY = 0;
    }
    addSubActorFlags(index, 2);
}

/* Clears the 0x2 flag of the main screen's actor and zeroes fields 0x3C-0x4E
 * of the main screen's map scroll, MAIN_MAP_STATE. */
void func_020c2404(s32 index) {
    clearMainActorFlags(index, 2);
    M2C_FIELD(&MAIN_MAP_STATE, s32 *, 0x3C) = 0;
    M2C_FIELD(&MAIN_MAP_STATE, s32 *, 0x40) = 0;
    M2C_FIELD(&MAIN_MAP_STATE, s32 *, 0x44) = 0;
    M2C_FIELD(&MAIN_MAP_STATE, s32 *, 0x48) = 0;
    M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x4C) = 0;
    M2C_FIELD(&MAIN_MAP_STATE, s16 *, 0x4E) = 0;
}

/* The same for the sub screen's actor and SUB_MAP_STATE. */
void func_020c23c8(s32 index) {
    clearSubActorFlags(index, 2);
    M2C_FIELD(&SUB_MAP_STATE, s32 *, 0x3C) = 0;
    M2C_FIELD(&SUB_MAP_STATE, s32 *, 0x40) = 0;
    M2C_FIELD(&SUB_MAP_STATE, s32 *, 0x44) = 0;
    M2C_FIELD(&SUB_MAP_STATE, s32 *, 0x48) = 0;
    M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x4C) = 0;
    M2C_FIELD(&SUB_MAP_STATE, s16 *, 0x4E) = 0;
}

/* Lets the main screen's actor turn to where it moves again. */
void freeMainActorFacing(s32 index) {
    clearMainActorFlags(index, ACTOR_FIXED_FACING);
}

/* Lets the sub screen's actor turn to where it moves again. */
void freeSubActorFacing(s32 index) {
    clearSubActorFlags(index, ACTOR_FIXED_FACING);
}

/* Keeps the main screen's actor facing the way it faces as it moves. */
void fixMainActorFacing(s32 index) {
    addMainActorFlags(index, ACTOR_FIXED_FACING);
}

/* Keeps the sub screen's actor facing the way it faces as it moves. */
void fixSubActorFacing(s32 index) {
    addSubActorFlags(index, ACTOR_FIXED_FACING);
}

/* Resumes the animation of the main screen's actor. */
void resumeMainActorAnimation(s32 index) {
    clearMainActorFlags(index, ACTOR_PAUSED_ANIMATION);
}

/* Resumes the animation of the sub screen's actor. */
void resumeSubActorAnimation(s32 index) {
    clearSubActorFlags(index, ACTOR_PAUSED_ANIMATION);
}

/* Pauses the animation of the main screen's actor. */
void pauseMainActorAnimation(s32 index) {
    addMainActorFlags(index, ACTOR_PAUSED_ANIMATION);
}

/* Pauses the animation of the sub screen's actor. */
void pauseSubActorAnimation(s32 index) {
    addSubActorFlags(index, ACTOR_PAUSED_ANIMATION);
}

/* Lets the main screen's actor go on with its state. */
void unfreezeMainActor(s32 index) {
    clearMainActorFlags(index, ACTOR_FROZEN);
}

/* Lets the sub screen's actor go on with its state. */
void unfreezeSubActor(s32 index) {
    clearSubActorFlags(index, ACTOR_FROZEN);
}

/* Freezes the main screen's actor: it stands whatever its state. */
void freezeMainActor(s32 index) {
    addMainActorFlags(index, ACTOR_FROZEN);
}

/* Freezes the sub screen's actor: it stands whatever its state. */
void freezeSubActor(s32 index) {
    addSubActorFlags(index, ACTOR_FROZEN);
}

/* Shows the main screen's actor again. */
void showMainActor(s32 index) {
    clearMainActorFlags(index, ACTOR_HIDDEN);
}

/* Shows the sub screen's actor again. */
void showSubActor(s32 index) {
    clearSubActorFlags(index, ACTOR_HIDDEN);
}

/* Hides the main screen's actor. */
void hideMainActor(s32 index) {
    addMainActorFlags(index, ACTOR_HIDDEN);
}

/* Hides the sub screen's actor. */
void hideSubActor(s32 index) {
    addSubActorFlags(index, ACTOR_HIDDEN);
}

/* Clears the 0x20000 flag of the main screen's actor. */
void func_020c22b8(s32 index) {
    clearMainActorFlags(index, 0x20000);
}

/* Clears the 0x20000 flag of the sub screen's actor. */
void func_020c22a8(s32 index) {
    clearSubActorFlags(index, 0x20000);
}

/* Sets the 0x20000 flag of the main screen's actor, with its unk28. */
void func_020c227c(s32 index) {
    struct Actor *actor;

    actor = getMainActor(index);
    if (actor == NULL) {
        return;
    }
    actor->unk28 = 1;
    addMainActorFlags(index, 0x20000);
}

/* Sets the 0x20000 flag of the sub screen's actor, with its unk28. */
void func_020c2250(s32 index) {
    struct Actor *actor;

    actor = getSubActor(index);
    if (actor == NULL) {
        return;
    }
    actor->unk28 = 1;
    addSubActorFlags(index, 0x20000);
}

/* Shows the second sprite of the main screen's actor again. */
void showMainActorExtra(s32 index) {
    clearMainActorFlags(index, ACTOR_EXTRA_HIDDEN);
}

/* Shows the second sprite of the sub screen's actor again. */
void showSubActorExtra(s32 index) {
    clearSubActorFlags(index, ACTOR_EXTRA_HIDDEN);
}

/* Hides the second sprite of the main screen's actor. */
void hideMainActorExtra(s32 index) {
    addMainActorFlags(index, ACTOR_EXTRA_HIDDEN);
}

/* Hides the second sprite of the sub screen's actor. */
void hideSubActorExtra(s32 index) {
    addSubActorFlags(index, ACTOR_EXTRA_HIDDEN);
}

/* Sets the OAM priority of the main screen's actor and of its second sprite:
 * with a map shown, 2, 3 and 4 put it behind, at or before the map's priority.
 * It is never more than 3. */
void func_020c2158(s32 index, u16 priority) {
    struct Actor *actor;

    actor = getMainActor(index);
    if (actor == NULL) {
        return;
    }
    if (data_021ab7b0 != NULL) {
        switch (priority) {
            case 4:
                actor->unk80          = M2C_FIELD(data_021ab7b0, u16 *, 0x28) + 1;
                actor->extra.priority = M2C_FIELD(data_021ab7b0, u16 *, 0x28) + 1;
                break;
            case 3:
                actor->unk80          = M2C_FIELD(data_021ab7b0, u16 *, 0x28);
                actor->extra.priority = M2C_FIELD(data_021ab7b0, u16 *, 0x28);
                break;
            case 2:
                actor->unk80          = M2C_FIELD(data_021ab7b0, u16 *, 0x28) - 1;
                actor->extra.priority = M2C_FIELD(data_021ab7b0, u16 *, 0x28) - 1;
                break;
        }
    } else {
        actor->unk80          = priority;
        actor->extra.priority = priority;
    }
    if (actor->unk80 > 3) {
        actor->unk80          = 3;
        actor->extra.priority = 3;
    }
}

/* Sets the OAM priority of the sub screen's actor and of its second sprite:
 * with a map shown, 2, 3 and 4 put it behind, at or before the map's priority.
 * It is never more than 3. */
void setSubActorPriority(s32 index, u16 priority) {
    struct Actor *actor;

    actor = getSubActor(index);
    if (actor == NULL) {
        return;
    }
    if (data_021ab7a8 != NULL) {
        switch (priority) {
            case 4:
                actor->unk80          = M2C_FIELD(data_021ab7a8, u16 *, 0x28) + 1;
                actor->extra.priority = M2C_FIELD(data_021ab7a8, u16 *, 0x28) + 1;
                break;
            case 3:
                actor->unk80          = M2C_FIELD(data_021ab7a8, u16 *, 0x28);
                actor->extra.priority = M2C_FIELD(data_021ab7a8, u16 *, 0x28);
                break;
            case 2:
                actor->unk80          = M2C_FIELD(data_021ab7a8, u16 *, 0x28) - 1;
                actor->extra.priority = M2C_FIELD(data_021ab7a8, u16 *, 0x28) - 1;
                break;
        }
    } else {
        actor->unk80          = priority;
        actor->extra.priority = priority;
    }
    if (actor->unk80 > 3) {
        actor->unk80          = 3;
        actor->extra.priority = 3;
    }
}

/* Sets unk82 of the main screen's actor, the second argument of its sprite's
 * addMainOamEntry. */
void func_020c2088(u16 index, u16 value) {
    struct Actor *actor;

    actor = getMainActor(index);
    if (actor != NULL) {
        actor->unk82 = value;
    }
}

/* Sets unk82 of the sub screen's actor, the second argument of its sprite's
 * addSubOamEntry. */
void func_020c2070(u16 index, u16 value) {
    struct Actor *actor;

    actor = getSubActor(index);
    if (actor != NULL) {
        actor->unk82 = value;
    }
}
