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

extern u16 data_ov000_02204de8[];
extern struct MapActorSpawn *data_0212d2c0[];
extern s16 data_ov000_0220d860;
extern s16 data_ov000_0220d864;
extern s16 data_ov000_0220d868;
extern s16 data_ov000_0220d86c;

#endif /* FIELD_MAP_MAP_H */
