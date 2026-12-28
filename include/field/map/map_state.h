#ifndef FIELD_MAP_MAP_STATE_H
#define FIELD_MAP_MAP_STATE_H

/* Stopping and restoring the screens' maps, and their tasks. */

#include "engine/data.h"
#include "field/map/data.h"
#include "types.h"

extern struct MapState MAIN_MAP_STATE; /* the main screen's */
extern struct MapState SUB_MAP_STATE; /* the sub screen's */
extern u8 data_021e0cc8[];
extern s32 data_021ab808[];
extern s32 data_021ab848[];
extern u8 data_021e31f8[];

struct ScriptThread;

void func_ov000_021fbd2c(void);
void func_ov000_021fbe30(s32 offset);
void stopSubMap(void);
void stopMainMap(void);
void func_ov000_021fc028(void);
void tickSubMap(void);
void func_ov000_021fbdf8(void);
void func_ov000_021fbef8(void);
void func_ov000_021fbb2c(s16 x, s16 y, s32 value);
void func_ov000_021fbcfc(s32 index, s16 value);
void func_ov000_021fbd14(s32 index, s16 value);
void func_ov000_021fbd40(struct ScriptThread *thread);
void restoreSubMap(void);
void func_ov000_021fbe88(void);
void func_ov000_021fbec0(void);

#define data_021abbee (SUB_MAP_STATE.x.part.whole)
#define data_021abbf2 (SUB_MAP_STATE.y.part.whole)
#define data_021abc02 (SUB_MAP_STATE.layerX[0].part.whole)
#define data_021abc06 (SUB_MAP_STATE.layerX[1].part.whole)
#define data_021abc0a (SUB_MAP_STATE.layerX[2].part.whole)
#define data_021abc0e (SUB_MAP_STATE.layerY[0].part.whole)
#define data_021abc12 (SUB_MAP_STATE.layerY[1].part.whole)
#define data_021abc16 (SUB_MAP_STATE.layerY[2].part.whole)

#endif /* FIELD_MAP_MAP_STATE_H */
