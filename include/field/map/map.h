#ifndef FIELD_MAP_MAP_H
#define FIELD_MAP_MAP_H

/* The map of each screen: starting it, its task and clearing its state. */

#include "field/map/data.h"
#include "types.h"

void startSubMap(void);
void startMainMap(void);
void startSubMapTask(void);
void startMainMapTask(void);
void stopSubMapTask(void);
void stopMainMapTask(void);
void func_ov000_021ff4f4(u16 map, s16 x, s16 y);
void loadSubMap(u16 map, s16 x, s16 y);
void clearSubMapState(void);
void clearMainMapState(void);

extern struct MapActorSpawn *data_0212d2c0[];

#endif /* FIELD_MAP_MAP_H */
