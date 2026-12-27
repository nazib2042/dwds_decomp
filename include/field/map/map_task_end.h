#ifndef FIELD_MAP_MAP_TASK_END_H
#define FIELD_MAP_MAP_TASK_END_H

/* What each screen's map task frees when it ends. */

#include "engine/data.h"
#include "field/map/data.h"
#include "types.h"

extern struct MapFileData *data_021ab7a8;
extern struct MapFileData *data_021ab7b0;
extern u16 data_021abd68[];
extern u16 data_021acd68[];
extern u16 data_021add68[];
extern u16 data_021afd68[];
extern u16 data_021b0d68[];
extern u16 data_021b1d68[];

void func_ov000_021fdee0(void);
void func_ov000_021fe23c(void);
void freeSubMap(void);
void freeMainMap(void);

extern struct MapScreen *data_ov000_0220d870;
extern struct MapScreen *data_ov000_0220d878;
extern struct MapScreen *data_ov000_0220d884;
extern struct MapScreen *data_ov000_0220d89c;
extern struct MapScreen *data_ov000_0220d8a8;
extern struct MapScreen *data_ov000_0220d8b4;
extern struct MapFileBlock *data_ov000_0220d874;
extern struct MapFileBlock *data_ov000_0220d87c;
extern struct MapFileBlock *data_ov000_0220d880;
extern struct MapFileBlock *data_ov000_0220d888;
extern struct MapFileBlock *data_ov000_0220d88c;
extern struct MapFileBlock *data_ov000_0220d890;
extern struct MapFileBlock *data_ov000_0220d894;
extern struct MapFileBlock *data_ov000_0220d898;
extern struct MapFileBlock *data_ov000_0220d8a0;
extern struct MapFileBlock *data_ov000_0220d8a4;
extern struct MapFileBlock *data_ov000_0220d8ac;
extern struct MapFileBlock *data_ov000_0220d8b0;
extern struct MapLayerFiles data_ov000_0220d8b8;
extern struct MapLayerFiles data_ov000_0220d8c4;
extern struct MapLayerFiles data_ov000_0220d8d0;
extern struct MapLayerFiles data_ov000_0220d8dc;
extern struct MapLayerFiles data_ov000_0220d8e8;
extern struct MapLayerFiles data_ov000_0220d8f4;

#endif /* FIELD_MAP_MAP_TASK_END_H */
