#include "field/actors/actor_update.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/script/interpreter.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/ui/captions.h"
#include "engine/ui/gauge.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_walk.h"
#include "field/map/data.h"
#include "field/map/map_collision.h"
#include "field/map/map_files.h"
#include "field/map/map_state.h"
#include "nitro/g2.h"

/* The task of the main screen's actors: runs each actor's state, updates it,
 * draws its sprite and its extra sprite. */
void tickMainActors(void) {
    u32 effect = GX_OAM_EFFECT_NONE;
    /* match depends on keeping the VRAM base in a u32 initialized from a
     * local destination pointer: it stays in r11 across the sort call. */
    u8 *dest             = (u8 *) 0x06400000;
    u32 vramBase         = (u32) dest;
    struct VramCopy copy = {0};
    struct Actor *actor;
    union OamAttr attr;
    u8 *expanded;
    s32 i;
    s16 x;
    s16 y;
    u16 character;

    sortMainActors();
    for (i = 0; i < ACTOR_COUNT; i++) {
        actor = data_021e9d78[i];
        if (!(actor->flags & ACTOR_ACTIVE)) {
            return;
        }
        character        = actor->kind;
        actor->graphics  = data_021ebe58[data_02107f34[character].graphics];
        actor->animFile  = data_021eb4bc[data_02107f34[character].anim];
        actor->animFrame = actor->animFile->frames;
        if ((actor->flags & ACTOR_MODE) == ACTOR_MODE_WANDER ||
            ((actor->flags & ACTOR_MODE) == 0x50 && !(actor->flags & 0x80000))) {
            x = actor->x - MAIN_MAP_STATE.x.part.whole - actor->animFrame->x;
            y = actor->y - MAIN_MAP_STATE.y.part.whole - actor->animFrame->y;
            if (x < -64 || x > 256 || y < -64 || y > 192) {
                continue;
            }
        }
        tickCaptionResources((struct Resource *) actor->updates);
        if (!(actor->flags & ACTOR_FROZEN)) {
            if (actor->state != -1) {
                ACTOR_STATE_HANDLERS[actor->state](actor);
            }
        } else {
            tickActorStand(actor);
        }
        if ((actor->flags & ACTOR_CAMERA) || (actor->flags & ACTOR_MODE) == ACTOR_MODE_LEADER) {
            placeMainActorOnMap(actor);
        }
        moveMainActorToCollision(actor);
        if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
            actor->frameTime++;
        }
        x = actor->x - MAIN_MAP_STATE.x.part.whole - actor->animFrame->x;
        y = actor->y - MAIN_MAP_STATE.y.part.whole - actor->animFrame->y;
        if (x < -64 || x > 256 || y < -64 || y > 192) {
            continue;
        }
        if (actor->cell != actor->drawnCell) {
            expanded = (u8 *) allocVramTransferData(((struct MapGraphics *) actor->graphics)->height * 2);
            expandPixels(((struct MapGraphics *) actor->graphics)->height * actor->cell +
                             ((struct MapGraphics *) actor->graphics)->pixels,
                         expanded, (u8) (actor->palette << 4), ((struct MapGraphics *) actor->graphics)->height);
            copy.src  = expanded;
            copy.dest = (void *) (vramBase + (actor->vramBlock << 7));
            copy.size = ((struct MapGraphics *) actor->graphics)->height * 2;
            queueVramTransfer(&copy);
        }
        if (actor->flags & ACTOR_HIDDEN) {
            continue;
        }
        switch (actor->animFrame->flip) {
            case 0:
                effect = GX_OAM_EFFECT_NONE;
                break;
            case 1:
                effect = GX_OAM_EFFECT_FLIP_H;
                break;
            case 2:
                effect = GX_OAM_EFFECT_FLIP_V;
                break;
            case 3:
                effect = GX_OAM_EFFECT_FLIP_HV;
                break;
        }
        G2_SetOBJAttr(&attr, x, y, actor->unk80, GX_OAM_MODE_NORMAL, FALSE, effect, actor->shapeSize, GX_OAM_COLORMODE_256,
                      actor->vramBlock, actor->palette >> 4, 0);
        addMainOamEntry(&attr, actor->unk82);
        actor->drawnCell = actor->cell;
        if (actor->flags & ACTOR_EXTRA_HIDDEN) {
            continue;
        }
        if (actor->extra.kind == 0xFFFF) {
            continue;
        }
        actor->extra.frameTime++;
        actor->extra.x.part.whole = actor->x;
        actor->extra.y.part.whole = actor->y;
        x                         = actor->extra.x.part.whole - MAIN_MAP_STATE.x.part.whole - actor->extra.animFrame->x;
        y                         = actor->extra.y.part.whole - MAIN_MAP_STATE.y.part.whole - actor->extra.animFrame->y;
        if (x < -64 || x > 256 || y < -64 || y > 192) {
            continue;
        }
        if (actor->extra.cell != actor->extra.drawnCell) {
            expanded = (u8 *) allocVramTransferData(((struct MapGraphics *) actor->extra.graphics)->height * 2);
            expandPixels(((struct MapGraphics *) actor->extra.graphics)->height * actor->extra.cell +
                             ((struct MapGraphics *) actor->extra.graphics)->pixels,
                         expanded, (u8) (actor->extra.palette << 4), ((struct MapGraphics *) actor->extra.graphics)->height);
            copy.src  = expanded;
            copy.dest = (void *) (vramBase + (actor->extra.vramBlock << 7));
            copy.size = ((struct MapGraphics *) actor->extra.graphics)->height * 2;
            queueVramTransfer(&copy);
        }
        switch (actor->extra.animFrame->flip) {
            case 0:
                effect = GX_OAM_EFFECT_NONE;
                break;
            case 1:
                effect = GX_OAM_EFFECT_FLIP_H;
                break;
            case 2:
                effect = GX_OAM_EFFECT_FLIP_V;
                break;
            case 3:
                effect = GX_OAM_EFFECT_FLIP_HV;
                break;
        }
        G2_SetOBJAttr(&attr, x, y, actor->extra.priority, GX_OAM_MODE_NORMAL, FALSE, effect, actor->extra.shapeSize,
                      GX_OAM_COLORMODE_256, actor->extra.vramBlock, actor->extra.palette >> 4, 0);
        addMainOamEntry(&attr, actor->extra.unk2A);
        actor->extra.drawnCell = actor->extra.cell;
    }
}

/* The task of the sub screen's actors: runs each actor's state, updates it,
 * draws its sprite and its extra sprite. */
void tickSubActors(void) {
    u32 effect = GX_OAM_EFFECT_NONE;
    /* match depends on keeping the VRAM base in a u32 initialized from a
     * local destination pointer: it stays in r11 across the sort call. */
    u8 *dest             = (u8 *) 0x06600000;
    u32 vramBase         = (u32) dest;
    struct VramCopy copy = {0};
    struct Actor *actor;
    union OamAttr attr;
    u8 *expanded;
    s32 i;
    s16 x;
    s16 y;
    u16 character;

    sortSubActors();
    for (i = 0; i < ACTOR_COUNT; i++) {
        actor = data_021e9cb8[i];
        if (!(actor->flags & ACTOR_ACTIVE)) {
            return;
        }
        character        = actor->kind;
        actor->graphics  = data_021ebe58[data_02107f34[character].graphics];
        actor->animFile  = data_021eb4bc[data_02107f34[character].anim];
        actor->animFrame = actor->animFile->frames;
        if ((actor->flags & ACTOR_MODE) == ACTOR_MODE_WANDER ||
            ((actor->flags & ACTOR_MODE) == 0x50 && !(actor->flags & 0x80000))) {
            x = actor->x - SUB_MAP_STATE.x.part.whole - actor->animFrame->x;
            y = actor->y - SUB_MAP_STATE.y.part.whole - actor->animFrame->y;
            if (x < -64 || x > 256 || y < -64 || y > 192) {
                continue;
            }
        }
        tickCaptionResources((struct Resource *) actor->updates);
        if (!(actor->flags & ACTOR_FROZEN)) {
            if (actor->state != -1) {
                ACTOR_STATE_HANDLERS[actor->state](actor);
            }
        } else {
            tickActorStand(actor);
        }
        if ((actor->flags & ACTOR_CAMERA) || (actor->flags & ACTOR_MODE) == ACTOR_MODE_LEADER) {
            placeSubActorOnMap(actor);
        }
        moveSubActorToCollision(actor);
        if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
            actor->frameTime++;
        }
        x = actor->x - SUB_MAP_STATE.x.part.whole - actor->animFrame->x;
        y = actor->y - SUB_MAP_STATE.y.part.whole - actor->animFrame->y;
        if (x < -64 || x > 256 || y < -64 || y > 192) {
            continue;
        }
        if (actor->cell != actor->drawnCell) {
            expanded = (u8 *) allocVramTransferData(((struct MapGraphics *) actor->graphics)->height * 2);
            expandPixels(((struct MapGraphics *) actor->graphics)->height * actor->cell +
                             ((struct MapGraphics *) actor->graphics)->pixels,
                         expanded, (u8) (actor->palette << 4), ((struct MapGraphics *) actor->graphics)->height);
            copy.src  = expanded;
            copy.dest = (void *) (vramBase + (actor->vramBlock << 7));
            copy.size = ((struct MapGraphics *) actor->graphics)->height * 2;
            queueVramTransfer(&copy);
        }
        if (actor->flags & ACTOR_HIDDEN) {
            continue;
        }
        switch (actor->animFrame->flip) {
            case 0:
                effect = GX_OAM_EFFECT_NONE;
                break;
            case 1:
                effect = GX_OAM_EFFECT_FLIP_H;
                break;
            case 2:
                effect = GX_OAM_EFFECT_FLIP_V;
                break;
            case 3:
                effect = GX_OAM_EFFECT_FLIP_HV;
                break;
        }
        G2_SetOBJAttr(&attr, x, y, actor->unk80, GX_OAM_MODE_NORMAL, FALSE, effect, actor->shapeSize, GX_OAM_COLORMODE_256,
                      actor->vramBlock, actor->palette >> 4, 0);
        addSubOamEntry(&attr, actor->unk82);
        actor->drawnCell = actor->cell;
        if (actor->flags & ACTOR_EXTRA_HIDDEN) {
            continue;
        }
        if (actor->extra.kind == 0xFFFF) {
            continue;
        }
        actor->extra.frameTime++;
        actor->extra.x.part.whole = actor->x;
        actor->extra.y.part.whole = actor->y;
        x                         = actor->extra.x.part.whole - SUB_MAP_STATE.x.part.whole - actor->extra.animFrame->x;
        y                         = actor->extra.y.part.whole - SUB_MAP_STATE.y.part.whole - actor->extra.animFrame->y;
        if (x < -64 || x > 256 || y < -64 || y > 192) {
            continue;
        }
        if (actor->extra.cell != actor->extra.drawnCell) {
            expanded = (u8 *) allocVramTransferData(((struct MapGraphics *) actor->extra.graphics)->height * 2);
            expandPixels(((struct MapGraphics *) actor->extra.graphics)->height * actor->extra.cell +
                             ((struct MapGraphics *) actor->extra.graphics)->pixels,
                         expanded, (u8) (actor->extra.palette << 4), ((struct MapGraphics *) actor->extra.graphics)->height);
            copy.src  = expanded;
            copy.dest = (void *) (vramBase + (actor->extra.vramBlock << 7));
            copy.size = ((struct MapGraphics *) actor->extra.graphics)->height * 2;
            queueVramTransfer(&copy);
        }
        switch (actor->extra.animFrame->flip) {
            case 0:
                effect = GX_OAM_EFFECT_NONE;
                break;
            case 1:
                effect = GX_OAM_EFFECT_FLIP_H;
                break;
            case 2:
                effect = GX_OAM_EFFECT_FLIP_V;
                break;
            case 3:
                effect = GX_OAM_EFFECT_FLIP_HV;
                break;
        }
        G2_SetOBJAttr(&attr, x, y, actor->extra.priority, GX_OAM_MODE_NORMAL, FALSE, effect, actor->extra.shapeSize,
                      GX_OAM_COLORMODE_256, actor->extra.vramBlock, actor->extra.palette >> 4, 0);
        addSubOamEntry(&attr, actor->extra.unk2A);
        actor->extra.drawnCell = actor->extra.cell;
    }
}

/* Sorts the main screen's actors for drawing: those in use first, by y. */
void sortMainActors(void) {
    s16 i;
    s16 j;
    BOOL swap;
    struct Actor *other;
    struct Actor *actor;

    for (i = 0; i < ACTOR_COUNT - 1; i++) {
        for (j = ACTOR_COUNT - 1; j > i; j--) {
            swap  = FALSE;
            actor = data_021e9d78[j - 1];
            other = data_021e9d78[j];
            if (!(actor->flags & ACTOR_ACTIVE)) {
                swap = TRUE;
            } else if ((other->flags & ACTOR_ACTIVE) && other->y < actor->y) {
                swap = TRUE;
            }
            if (swap) {
                data_021e9d78[j]     = actor;
                data_021e9d78[j - 1] = other;
            }
        }
    }
}

/* Sorts the sub screen's actors for drawing: those in use first, by y. */
void sortSubActors(void) {
    s16 i;
    s16 j;
    BOOL swap;
    struct Actor *actor;

    for (i = 0; i < ACTOR_COUNT - 1; i++) {
        for (j = ACTOR_COUNT - 1; j > i; j--) {
            swap = FALSE;
            if (!(data_021e9cb8[j - 1]->flags & ACTOR_ACTIVE)) {
                swap = TRUE;
            } else if ((data_021e9cb8[j]->flags & ACTOR_ACTIVE) && data_021e9cb8[j]->y < data_021e9cb8[j - 1]->y) {
                swap = TRUE;
            }
            if (swap) {
                actor                = data_021e9cb8[j];
                data_021e9cb8[j]     = data_021e9cb8[j - 1];
                data_021e9cb8[j - 1] = actor;
            }
        }
    }
}

/* The handler of ACTOR_STATE_STAND: the actor stops, turns to stand and
 * steps its animation. */
void tickActorStand(struct Actor *actor) {
    actor->velX = 0;
    actor->velY = 0;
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

/* Makes the actor the party's leader: fills the trail with where it stands,
 * spaces the three followers 8, 16 and 24 steps behind it and starts
 * ACTOR_STATE_LEAD. */
void startActorLeading(struct Actor *actor) {
    s32 i;
    struct ActorFollow *follow;

    for (i = 0; i < 80; i++) {
        FOLLOW_TRAIL.x[i]         = actor->xFixed;
        FOLLOW_TRAIL.y[i]         = actor->yFixed;
        FOLLOW_TRAIL.animation[i] = actor->animation;
    }
    for (i = 0; i < 3; i++) {
        FOLLOW_TRAIL.spacing[i] = (i + 1) * 8;
    }
    FOLLOW_TRAIL.targetSpacing = 8;
    FOLLOW_TRAIL.steps         = 0;
    actor->state               = ACTOR_STATE_LEAD;
    follow                     = &actor->work.follow;
    follow->actor              = actor;
    follow->trail              = &FOLLOW_TRAIL;
}

/* The handler of ACTOR_STATE_LEAD: moves the leader by the pad, keeps the
 * followers' trail and looks for a sub screen actor to talk to with A. */
void tickActorLead(struct Actor *actor) {
    struct ActorFollow *follow;
    struct MapAnimFrame *frame;
    union Fixed16 dx;
    union Fixed16 dy;
    s32 velX;
    s32 velY;
    s32 i;
    s16 x;
    s16 y;
    s16 subX;
    s16 subY;
    s16 width;
    s16 height;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;
    u8 direction;
    struct Actor *sub;
    u8 actorDirection;

    follow        = &actor->work.follow;
    follow->trail = &FOLLOW_TRAIL;
    actor->velX   = 0;
    actor->velY   = 0;
    if (getGameFlag(0x3F8) == 0 && getGameFlag(0x5F) == 0) {
        moveLeaderByPad(actor);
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
    if (actor->speed == 1) {
        if (follow->trail->targetSpacing < 20) {
            follow->trail->targetSpacing++;
        } else {
            follow->trail->targetSpacing = 20;
        }
    } else if (actor->speed == 2) {
        if (follow->trail->targetSpacing < 10) {
            follow->trail->targetSpacing++;
        } else {
            follow->trail->targetSpacing = 10;
        }
    }
    dx.value = actor->xFixed - follow->trail->x[0];
    if (dx.value < 0) {
        dx.value *= -1;
    }
    dy.value = actor->yFixed - follow->trail->y[0];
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
        follow->trail->steps++;
        if (follow->trail->targetSpacing > follow->trail->spacing[0]) {
            follow->trail->spacing[0]++;
        } else if (follow->trail->targetSpacing < follow->trail->spacing[0]) {
            follow->trail->spacing[0]--;
        }
        if (follow->trail->targetSpacing * 2 > follow->trail->spacing[1]) {
            follow->trail->spacing[1]++;
        } else if (follow->trail->targetSpacing * 2 < follow->trail->spacing[1]) {
            follow->trail->spacing[1]--;
        }
        if (follow->trail->targetSpacing * 3 > follow->trail->spacing[2]) {
            follow->trail->spacing[2]++;
        } else if (follow->trail->targetSpacing * 3 < follow->trail->spacing[2]) {
            follow->trail->spacing[2]--;
        }
        for (i = 79; i > 0; i--) {
            follow->trail->x[i] = follow->trail->x[i - 1];
            follow->trail->y[i] = follow->trail->y[i - 1];
            /* match depends on copying the animation as u16: the header field is s16. */
            follow->trail->animation[i] = ((u16 *) follow->trail->animation)[i - 1];
        }
        follow->trail->x[0]         = actor->xFixed;
        follow->trail->y[0]         = actor->yFixed;
        follow->trail->animation[0] = actor->animation;
    }
    if ((u8) data_ov000_0220d954 == 0) {
        return;
    }
    if ((getPadPressed() & 1) == 0) {
        return;
    }
    x         = actor->x;
    y         = actor->y;
    direction = 0;
    sub       = SUB_ACTORS;
    for (i = 0; i < ACTOR_COUNT; i++, sub++) {
        if (!(sub->flags & ACTOR_ACTIVE)) {
            continue;
        }
        if ((sub->flags & ACTOR_MODE) == ACTOR_MODE_LEADER || (sub->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER1 ||
            (sub->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER2 || (sub->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER3) {
            continue;
        }
        subX   = sub->x;
        subY   = sub->y;
        frame  = sub->animFrame;
        width  = frame->width * 2 + 0x10;
        height = frame->height * 2 + 0xA;
        left   = subX - width / 2;
        top    = subY - height / 2;
        right  = left + width;
        bottom = top + height;
        if (x < left || x > right || y < top || y > bottom) {
            continue;
        }
        actorDirection = 0;
        if (y > subY) {
            actorDirection |= DIR_UP;
            direction |= DIR_DOWN;
        } else {
            actorDirection |= DIR_DOWN;
            direction |= DIR_UP;
        }
        if (x > subX) {
            actorDirection |= DIR_LEFT;
            direction |= DIR_RIGHT;
        } else {
            actorDirection |= DIR_RIGHT;
            direction |= DIR_LEFT;
        }
        if ((actor->direction & actorDirection) == 0) {
            return;
        }
        setScriptGlobal(0xFFFF800B, (s16) (i + 0x64));
        data_021e9ca0 = i;
        if ((sub->flags & ACTOR_MODE) == 0x50) {
            return;
        }
        faceActor(sub, direction);
        return;
    }
}

/* Makes the actor follow the leader along the trail (ACTOR_STATE_FOLLOW). */
void startActorFollowing(struct Actor *actor) {
    struct ActorFollow *follow;

    actor->state  = ACTOR_STATE_FOLLOW;
    follow        = &actor->work.follow;
    follow->actor = actor;
    follow->trail = &FOLLOW_TRAIL;
}

/* The handler of ACTOR_STATE_FOLLOW: every frame it walks to a point earlier
 * in the leader's trail, spaced by the follow trail's spacing. */
void tickActorFollow(struct Actor *actor) {
    struct ActorFollow *follow;
    s32 index;

    follow        = &actor->work.follow;
    follow->trail = &FOLLOW_TRAIL;
    if (getGameFlag(0x3F9) == 0) {
        if ((actor->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER1) {
            index = follow->trail->spacing[0] - 1;
        } else if ((actor->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER2) {
            index = follow->trail->spacing[1] - 1;
        } else if ((actor->flags & ACTOR_MODE) == ACTOR_MODE_FOLLOWER3) {
            index = follow->trail->spacing[2] - 1;
        }
        actor->velX = follow->trail->x[index] - actor->xFixed;
        actor->velY = follow->trail->y[index] - actor->yFixed;
        /* match depends on reading the animation as u16: the header field is s16. */
        actor->animation = ((u16 *) follow->trail->animation)[index];
        if (!(actor->flags & ACTOR_FIXED_FACING)) {
            if (actor->xFixed == actor->prevX.value && actor->yFixed == actor->prevY.value) {
                actor->animation -= ACTOR_ANIM_WALK;
            }
            if (actor->animation < 0) {
                actor->animation += ACTOR_ANIM_WALK;
            }
        }
    }
    if (!(actor->flags & ACTOR_PAUSED_ANIMATION)) {
        actor->animFrame = getActorAnimationFrame(actor->animFile, actor->animation, &actor->frameTime);
        actor->cell      = actor->animFrame->cell;
    }
    actor->halfWidth  = actor->animFrame->width >> 1;
    actor->halfHeight = actor->animFrame->height >> 1;
}

/* Starts a main screen actor's mode 0x50: loads its character files and
 * switches it to ACTOR_STATE_ANIMATE. */
void startMainActorAnimate(u32 index) {
    struct Actor *actor = getMainActor(index);

    actor->flags &= ~ACTOR_MODE;
    actor->flags |= 0x50;
    actor->graphics  = data_021ebe58[data_02107f34[actor->kind].graphics];
    actor->animFile  = data_021eb4bc[data_02107f36[actor->kind][0]];
    actor->animFrame = actor->animFile->frames;
    setMainActorCollision(index);
    actor->state             = ACTOR_STATE_ANIMATE;
    actor->work.follow.actor = actor;
}
