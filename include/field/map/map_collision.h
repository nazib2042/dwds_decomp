#ifndef FIELD_MAP_MAP_COLLISION_H
#define FIELD_MAP_MAP_COLLISION_H

/* Buffers of each screen's map, and hit tests against the map (not decompiled
 * yet). */

#include "field/map/data.h"
#include "types.h"

struct Actor;

s32 resolveMapCollision(s32 *rect, s32 *pos, struct Actor *actor, s32 offset, u8 mode);
void setMainActorCollision(u32 index);
void clearSubCollisionRectBits(s32 *rect);
void clearMainCollisionRectBits(s32 *rect);
void setSubCollisionRectBits(s32 *rect);
void setMainCollisionRectBits(s32 *rect);
void freeSubMapCollisionBuffers(void);
void freeMainMapCollisionBuffers(void);
void resolveSubActorCollision(s32 *rect, s32 *pos, struct Actor *actor);
void resolveMainActorCollision(s32 *rect, s32 *pos, struct Actor *actor);

extern s32 data_ov000_0220d900;
extern s32 data_ov000_0220d904;
extern void *data_ov000_0220d908;
extern void *data_ov000_0220d90c;
extern void *data_ov000_0220d910[8];
extern void *data_ov000_0220d930[8];

#endif /* FIELD_MAP_MAP_COLLISION_H */
