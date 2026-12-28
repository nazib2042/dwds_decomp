#ifndef FIELD_MAP_MAP_CLEAR_H
#define FIELD_MAP_MAP_CLEAR_H

/* Clearing each screen's VRAM, and the actors' bits in the collision
 * layers. */

#include "types.h"

void clearSubScreenAndBlending(void);
void clearMainScreenAndBlending(void);
void clearSubActorCollision(s32 index);
void clearMainActorCollision(s32 index);
void setSubActorCollision(s32 index);

#endif /* FIELD_MAP_MAP_CLEAR_H */
