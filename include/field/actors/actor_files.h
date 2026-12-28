#ifndef FIELD_ACTORS_ACTOR_FILES_H
#define FIELD_ACTORS_ACTOR_FILES_H

/* The field's actors: finding them by index or by flags, loading their
 * characters' files from /dat/mchr/ and deleting them. */

#include "engine/data.h"
#include "types.h"

extern struct MapCharacter data_02107f34[];
extern char data_021382c8[];
extern char data_021382cc[];
extern s8 data_021ea308[615];
extern u8 data_021ea0a0[615];
extern s8 data_021ea570[641];
extern void *data_021eab20[615];
#define data_02107f36 ((u16(*)[4])(&data_02107f34[0].anim))
extern u16 data_02107f38[][4];
#define data_02107f3a (&data_02107f38[0][1])
extern struct MapPaletteFile data_021ed7f4[641]; /* the map characters' palette files */
extern s8 data_021382f8[];
extern s8 data_021382fc[];
extern char data_021382d8[];
extern char data_021382dc[];
extern char data_021382e8[];
extern char data_021382ec[];
extern char data_02138308[];
extern char data_0213830c[];
extern char data_02138318[];
extern char data_0213831c[];
extern s8 data_021e9e38[615];
extern void *data_021eb4bc[615];
extern void *data_021ebe58[615];

/* The bits of an actor's flags. */
enum ActorFlag {
    ACTOR_ACTIVE           = 0x1,
    ACTOR_MODE             = 0xF0,          /* one of ACTOR_MODE_* */
    ACTOR_SOLID            = 0x100,        /* it takes its place in the map's collision */
    ACTOR_PASS_THROUGH     = 0x400, /* it doesn't, a follower */
    ACTOR_HIDDEN           = 0x1000,
    ACTOR_CAMERA           = 0x2000,          /* the map scrolls with it, as with the leader */
    ACTOR_FIXED_FACING     = 0x4000,    /* its velocity doesn't turn it */
    ACTOR_PAUSED_ANIMATION = 0x8000,
    ACTOR_FROZEN           = 0x10000,         /* it stands, whatever its state */
    ACTOR_EXTRA_HIDDEN     = 0x40000    /* its second sprite isn't drawn */
};

/* What an actor is, in its flags' ACTOR_MODE bits. */
enum ActorMode {
    ACTOR_MODE_LEADER    = 0x10,    /* the party's leader, moved by the pad */
    ACTOR_MODE_FOLLOWER1 = 0x20, /* the followers, spacing[0-2] steps behind */
    ACTOR_MODE_FOLLOWER2 = 0x30,
    ACTOR_MODE_FOLLOWER3 = 0x40,
    ACTOR_MODE_WANDER    = 0x60
};

/* An actor's state, the index of its handler in ACTOR_STATE_HANDLERS. */
enum ActorState {
    ACTOR_STATE_STAND,
    ACTOR_STATE_LEAD,
    ACTOR_STATE_FOLLOW,
    ACTOR_STATE_ANIMATE,
    ACTOR_STATE_WANDER,
    ACTOR_STATE_WALK,
    ACTOR_STATE_ROUTE
};

/* The bits of an actor's direction. */
enum Direction {
    DIR_UP    = 0x1,
    DIR_LEFT  = 0x2,
    DIR_DOWN  = 0x4,
    DIR_RIGHT = 0x8
};

/* An actor's animations: standing facing each way, then walking. */
enum ActorAnimation {
    ACTOR_ANIM_UP,
    ACTOR_ANIM_UP_RIGHT,
    ACTOR_ANIM_RIGHT,
    ACTOR_ANIM_DOWN_RIGHT,
    ACTOR_ANIM_UP_LEFT,
    ACTOR_ANIM_LEFT,
    ACTOR_ANIM_DOWN_LEFT,
    ACTOR_ANIM_DOWN,
    ACTOR_ANIM_WALK /* added to a standing one */
};

#define ACTOR_COUNT 48

/* The actor VRAM managers of main: reserve blocks from a screen's actor pool
 * and drop what was in use past a point. */
s32 func_020c1fe0(s32 blocks);
s32 func_020c2034(s32 blocks);
void func_020c1fc8(s32 used);
void func_020c201c(s32 used);

void freeMapCharacterFiles(s32 character);
void endSubActor(u32 index);
void endMainActor(u32 index);
struct Actor *findSubActor(s32 flags);
struct Actor *findMainActor(s32 flags);
/* These two return a struct Actor *; engine/script/actor/move.c still takes it as a u8 *. */
void *getSubActor(u32 index);
void *getMainActor(u32 index);
void loadMapCharacterMask(s32 character);
void loadSubActorPalette(s32 character, s32 palette);
void loadMainActorPalette(s32 character, s32 palette);
void loadActorAnim(s32 character);
s16 loadSubActorGraphics(s32 character, s32 palette);
s16 loadMainActorGraphics(s32 character, s32 palette);

#endif /* FIELD_ACTORS_ACTOR_FILES_H */
