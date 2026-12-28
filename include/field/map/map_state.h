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

void clearEventFlag3E9(void);
void storeEventScriptOffset(s32 offset);
void stopSubMap(void);
void stopMainMap(void);
void startMainMapScrollEffects(void);
void tickSubMap(void);
void saveSubMapState(void);
void startSubMapScrollEffects(void);
void scrollMainMapTo(s16 x, s16 y, s32 value);
void setSubMapExtraValue(s32 index, s16 value);
void setMainMapExtraValue(s32 index, s16 value);
void restoreSubMapForThread(struct ScriptThread *thread);
void restoreSubMap(void);
void stopSubMapScrollEffects(void);
void stopMainMapScrollEffects(void);

#define data_021abbee (SUB_MAP_STATE.x.part.whole)
#define data_021abbf2 (SUB_MAP_STATE.y.part.whole)
#define data_021abc02 (SUB_MAP_STATE.layerX[0].part.whole)
#define data_021abc06 (SUB_MAP_STATE.layerX[1].part.whole)
#define data_021abc0a (SUB_MAP_STATE.layerX[2].part.whole)
#define data_021abc0e (SUB_MAP_STATE.layerY[0].part.whole)
#define data_021abc12 (SUB_MAP_STATE.layerY[1].part.whole)
#define data_021abc16 (SUB_MAP_STATE.layerY[2].part.whole)

#endif /* FIELD_MAP_MAP_STATE_H */
