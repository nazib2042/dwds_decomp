#ifndef FIELD_MAP_OV000_021FF94C_H
#define FIELD_MAP_OV000_021FF94C_H

/* Clearing each screen's VRAM, and the actors' bits in the collision
 * layers. */

#include "types.h"

void clearSubScreenAndBlending(void);
void clearMainScreenAndBlending(void);
void func_ov000_021ffa10(s32 index);
void func_ov000_021ffca4(s32 index);
void func_ov000_021fff38(s32 index);

#endif /* FIELD_MAP_OV000_021FF94C_H */
