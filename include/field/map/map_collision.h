#ifndef FIELD_MAP_MAP_COLLISION_H
#define FIELD_MAP_MAP_COLLISION_H

/* Buffers of each screen's map, and hit tests against the map (not decompiled
 * yet). */

#include "field/map/data.h"
#include "types.h"

struct Actor;

s32 func_ov000_022008c8(s32 *rect, s32 *pos, struct Actor *actor, s32 offset, u8 mode);
void func_ov000_022001c4(u32 index);
void func_ov000_02200450(s32 *rect);
void func_ov000_02200528(s32 *rect);
void func_ov000_02200600(s32 *rect);
void func_ov000_022006d4(s32 *rect);
void func_ov000_022007a8(void);
void func_ov000_02200838(void);
void func_ov000_022011cc(s32 *rect, s32 *pos, struct Actor *actor);
void func_ov000_0220126c(s32 *rect, s32 *pos, struct Actor *actor);

extern s32 data_ov000_0220d900;
extern s32 data_ov000_0220d904;
extern void *data_ov000_0220d908;
extern void *data_ov000_0220d90c;
extern void *data_ov000_0220d910[8];
extern void *data_ov000_0220d930[8];

#endif /* FIELD_MAP_MAP_COLLISION_H */
