#include "field/actors/route_commands.h"
#include "engine/data.h"
#include "field/actors/actor_files.h"

/* Returns whether the main screen's actor has no route playing. */
u8 isMainActorRouteDone(u16 id) {
    u8 done;
    struct Actor *actor;

    actor = getMainActor(id);
    if (actor == NULL) {
        return TRUE;
    }
    if (actor->state != ACTOR_STATE_ROUTE) {
        done = TRUE;
    } else {
        done = FALSE;
    }
    return done;
}

/* Returns whether the sub screen's actor has no route playing. */
u8 isSubActorRouteDone(u16 id) {
    u8 done;
    struct Actor *actor;

    actor = getSubActor(id);
    if (actor == NULL) {
        return TRUE;
    }
    if (actor->state != ACTOR_STATE_ROUTE) {
        done = TRUE;
    } else {
        done = FALSE;
    }
    return done;
}

/* Ends the route written for the main screen's actor. */
void endMainRoute(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_END;
    route->length++;
    data_021e9c9c = 0xFFFF;
}

/* Ends the route written for the sub screen's actor. */
void endSubRoute(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_END;
    route->length++;
    data_021e9c98 = 0xFFFF;
}

/* Adds to the main screen's actor's route: walk to (x, y) with the mode and
 * facing, then wait for arrival. */
void addMainRouteWalkTo(u8 mode, s32 x, s32 y, s8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WALK;
    codes[route->length + 1] = mode;
    codes[route->length + 2] = x;
    codes[route->length + 3] = y;
    codes[route->length + 4] = direction;
    codes[route->length + 5] = ROUTE_WAIT_ARRIVAL;
    route->length += 6;
}

/* Adds to the sub screen's actor's route: walk to (x, y) with the mode and
 * facing, then wait for arrival. */
void addSubRouteWalkTo(u8 mode, s32 x, s32 y, s8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WALK;
    codes[route->length + 1] = mode;
    codes[route->length + 2] = x;
    codes[route->length + 3] = y;
    codes[route->length + 4] = direction;
    codes[route->length + 5] = ROUTE_WAIT_ARRIVAL;
    route->length += 6;
}

/* Adds to the main screen's actor's route: walk by (dx, dy) with the mode
 * and facing, then wait for arrival. */
void addMainRouteWalkBy(u8 mode, s32 dx, s32 dy, s8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WALK_1;
    codes[route->length + 1] = mode;
    codes[route->length + 2] = actor->x + dx;
    codes[route->length + 3] = actor->y + dy;
    codes[route->length + 4] = direction;
    codes[route->length + 5] = ROUTE_WAIT_ARRIVAL;
    route->length += 6;
}

/* Adds to the sub screen's actor's route: walk by (dx, dy) with the mode
 * and facing, then wait for arrival. */
void addSubRouteWalkBy(u8 mode, s32 dx, s32 dy, s8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WALK_1;
    codes[route->length + 1] = mode;
    codes[route->length + 2] = actor->x + dx;
    codes[route->length + 3] = actor->y + dy;
    codes[route->length + 4] = direction;
    codes[route->length + 5] = ROUTE_WAIT_ARRIVAL;
    route->length += 6;
}

/* Adds to the main screen's actor's route: wait for the walk to end. */
void addMainRouteWaitArrival(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_WAIT_ARRIVAL;
    route->length++;
}

/* Adds to the sub screen's actor's route: wait for the walk to end. */
void addSubRouteWaitArrival(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_WAIT_ARRIVAL;
    route->length++;
}

/* Adds to the main screen's actor's route: wait the given frames. */
void addMainRouteWait(s16 frames) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WAIT;
    codes[route->length + 1] = frames;
    route->length += 2;
}

/* Adds to the sub screen's actor's route: wait the given frames. */
void addSubRouteWait(s16 frames) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_WAIT;
    codes[route->length + 1] = frames;
    route->length += 2;
}

/* Adds to the main screen's actor's route: face the given direction. */
void addMainRouteFace(u8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_FACE;
    codes[route->length + 1] = direction;
    route->length += 2;
}

/* Adds to the sub screen's actor's route: face the given direction. */
void addSubRouteFace(u8 direction) {
    struct Actor *actor;
    struct ActorRoute *route;
    s16 *codes;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                    = &actor->work.route;
    codes                    = ACTOR_ROUTES[route->route];
    codes[route->length]     = ROUTE_FACE;
    codes[route->length + 1] = direction;
    route->length += 2;
}

/* Adds to the main screen's actor's route: turn to where it moves again. */
void addMainRouteFreeFacing(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_FREE_FACING;
    route->length++;
}

/* Adds to the sub screen's actor's route: turn to where it moves again. */
void addSubRouteFreeFacing(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_FREE_FACING;
    route->length++;
}

/* Adds to the main screen's actor's route: keep facing the same way. */
void addMainRouteFixFacing(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getMainActor(data_021e9c9c);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_FIX_FACING;
    route->length++;
}

/* Adds to the sub screen's actor's route: keep facing the same way. */
void addSubRouteFixFacing(void) {
    struct Actor *actor;
    struct ActorRoute *route;

    actor = getSubActor(data_021e9c98);
    if (actor == NULL) {
        return;
    }
    route                                     = &actor->work.route;
    ACTOR_ROUTES[route->route][route->length] = ROUTE_FIX_FACING;
    route->length++;
}
