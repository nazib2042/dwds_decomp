#include "field/actors/actor_save_flash.h"
#include "engine/data.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/ui/captions.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_update.h"
#include "field/actors/route_commands.h"

/* Adds to the main screen's actor's route: set its animation. */
void addMainRouteAnimation(s32 animation) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_SET_ANIMATION;
    codes[route->length + 1] = animation;
    route->length += 2;
}

/* Adds to the sub screen's actor's route: set its animation. */
void addSubRouteAnimation(s32 animation) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_SET_ANIMATION;
    codes[route->length + 1] = animation;
    route->length += 2;
}

/* Adds to the main screen's actor's route: resume the animation. */
void addMainRouteResumeAnimation(void) {
    struct Actor *actor = getMainActor(data_021e9c9c);
    struct ActorRoute *route;

    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_RESUME_ANIMATION;
    route->length++;
}

/* Adds to the sub screen's actor's route: resume the animation. */
void addSubRouteResumeAnimation(void) {
    struct Actor *actor = getSubActor(data_021e9c98);
    struct ActorRoute *route;

    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_RESUME_ANIMATION;
    route->length++;
}

/* Adds to the main screen's actor's route: pause the animation. */
void addMainRoutePauseAnimation(void) {
    struct Actor *actor = getMainActor(data_021e9c9c);
    struct ActorRoute *route;

    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_PAUSE_ANIMATION;
    route->length++;
}

/* Adds to the sub screen's actor's route: pause the animation. */
void addSubRoutePauseAnimation(void) {
    struct Actor *actor = getSubActor(data_021e9c98);
    struct ActorRoute *route;

    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_PAUSE_ANIMATION;
    route->length++;
}

/* Adds to the main screen's actor's route: set its cell. */
void addMainRouteCell(s32 cell) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_SET_CELL;
    codes[route->length + 1] = cell;
    route->length += 2;
}

/* Adds to the sub screen's actor's route: set its cell. */
void addSubRouteCell(s32 cell) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_SET_CELL;
    codes[route->length + 1] = cell;
    route->length += 2;
}

/* Stops the route of the main screen's actor: it stands. */
void stopMainActorRoute(u16 id) {
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor->state == ACTOR_STATE_ROUTE) {
        actor->state = ACTOR_STATE_STAND;
    }
}

/* Stops the route of the sub screen's actor: it stands. */
void stopSubActorRoute(u16 id) {
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor->state == ACTOR_STATE_ROUTE) {
        actor->state = ACTOR_STATE_STAND;
    }
}

/* Starts a palette flash of the given step on the main screen's actor,
 * replacing any current one, with the actor's colors. */
void startMainActorFlash(s32 index, u16 step) {
    struct Actor *actor;
    struct Resource *added;
    struct ActorFlash *flash;

    clearMainActorFlash(index);
    actor = getMainActor(index);
    addResource((struct Resource *) actor->updates, (s32) updateMainActorFlash, &added, (void **) &flash,
                sizeof(struct ActorFlash), NULL);
    flash->actor = actor;
    memcpy(flash->palette, actor->unk98->file, sizeof(flash->palette));
    flash->step   = step;
    flash->offset = step;
    flash->level  = 0;
    flash->delta  = 1;
}

/* The same for the sub screen's actor. */
void startSubActorFlash(s32 index, u16 step) {
    struct Actor *actor;
    struct Resource *added;
    struct ActorFlash *flash;

    clearSubActorFlash(index);
    actor = getSubActor(index);
    addResource((struct Resource *) actor->updates, (s32) updateSubActorFlash, &added, (void **) &flash,
                sizeof(struct ActorFlash), NULL);
    flash->actor = actor;
    memcpy(flash->palette, actor->unk98->file, sizeof(flash->palette));
    flash->step   = step;
    flash->offset = step;
    flash->level  = 0;
    flash->delta  = 1;
}

/* Removes the main screen's actor's palette flash, loading its palette back. */
void clearMainActorFlash(s32 index) {
    struct Actor *actor;
    s32 i;

    actor = getMainActor(index);
    if (actor == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((void *) ((struct Resource *) actor->updates)[i].id == (void *) updateMainActorFlash) {
            break;
        }
    }
    if (i == 3) {
        return;
    }
    loadMainPalette((u16) (actor->palette * 16 + 0xA00), 16,
                    (s32) ((struct ActorFlash *) ((struct Resource *) actor->updates)[i].data)->palette);
    freeResource(&((struct Resource *) actor->updates)[i]);
}

/* Removes the sub screen's actor's palette flash, loading its palette back. */
void clearSubActorFlash(s32 index) {
    struct Actor *actor;
    s32 i;

    actor = getSubActor(index);
    if (actor == NULL) {
        return;
    }
    for (i = 0; i < 3; i++) {
        if ((void *) ((struct Resource *) actor->updates)[i].id == (void *) updateSubActorFlash) {
            break;
        }
    }
    if (i == 3) {
        return;
    }
    loadSubPalette((u16) (actor->palette * 16 + 0xA00), 16,
                   (s32) ((struct ActorFlash *) ((struct Resource *) actor->updates)[i].data)->palette);
    freeResource(&((struct Resource *) actor->updates)[i]);
}

/* The palette flash of a main screen's actor, one of its updates: each frame
 * the offset grows by a step for 16 frames, then shrinks back, and the actor's
 * colors plus the offset are loaded into its palette slot. */
void updateMainActorFlash(s32 param, struct ActorFlash *flash) {
    struct Actor *actor = flash->actor;

    memcpy(flash->colors, flash->palette, sizeof(flash->colors));
    if (flash->delta > 0) {
        addColorToRange(&flash->offset, 0, 0, flash->step);
        addColorToRange(flash->colors, 0, 15, flash->offset);
    } else {
        subtractColorFromRange(&flash->offset, 0, 0, flash->step);
        addColorToRange(flash->colors, 0, 15, flash->offset);
    }
    loadMainPalette((u16) (actor->palette * 16 + 0xA00), 16, (s32) flash->colors);
    flash->level += flash->delta;
    if (flash->level >= 16 || flash->level <= 0) {
        flash->delta *= -1;
    }
}

/* The palette flash of a sub screen's actor, one of its updates: each frame
 * the offset grows by a step for 16 frames, then shrinks back, and the actor's
 * colors plus the offset are loaded into its palette slot. */
void updateSubActorFlash(s32 param, struct ActorFlash *flash) {
    struct Actor *actor = flash->actor;

    memcpy(flash->colors, flash->palette, sizeof(flash->colors));
    if (flash->delta > 0) {
        addColorToRange(&flash->offset, 0, 0, flash->step);
        addColorToRange(flash->colors, 0, 15, flash->offset);
    } else {
        subtractColorFromRange(&flash->offset, 0, 0, flash->step);
        addColorToRange(flash->colors, 0, 15, flash->offset);
    }
    loadSubPalette((u16) (actor->palette * 16 + 0xA00), 16, (s32) flash->colors);
    flash->level += flash->delta;
    if (flash->level >= 16 || flash->level <= 0) {
        flash->delta *= -1;
    }
}

/* Saves the sub screen's actors into data_021e0ccc: each active actor's
 * fields, state and work; inactive records are filled with 0xFF. FOLLOW_TRAIL
 * and ACTOR_ROUTES are copied after the records. */
void saveSubActors(void) {
    s32 i;
    u8 *base;
    struct Actor *actor;
    struct SavedActor *saved;

    base  = data_021e0ccc;
    saved = (struct SavedActor *) data_021e0ccc;
    actor = SUB_ACTORS;
    for (i = 0; i < ACTOR_COUNT; i++, actor++, saved++) {
        if (!(actor->flags & ACTOR_ACTIVE)) {
            memset(saved, -1, sizeof(struct SavedActor));
            continue;
        }
        saved->x                                  = actor->x;
        saved->y                                  = actor->y;
        saved->kind                               = actor->kind;
        saved->index                              = actor->index;
        saved->flags                              = actor->flags;
        saved->unk29                              = actor->unk29;
        saved->animation                          = actor->animation;
        saved->unk80                              = actor->unk80;
        saved->unk82                              = actor->unk82;
        saved->palette                            = actor->palette;
        *(struct ActorStateBlock *) &saved->state = *(struct ActorStateBlock *) &actor->state;
    }
    memcpy((void *) ((s32) base + 0x1200), &FOLLOW_TRAIL, 0x32c);
    memcpy((void *) ((s32) base + 0x152c), ACTOR_ROUTES, 0x1000);
}
