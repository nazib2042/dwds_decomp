#ifndef FIELD_MAP_MAP_STATE_H
#define FIELD_MAP_MAP_STATE_H

/* Stopping and restoring the screens' maps, and their tasks. */

#include "field/map/data.h"
#include "types.h"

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

extern s16 data_021abbee;
extern s16 data_021abbf2;
extern s16 data_021abc02;
extern s16 data_021abc06;
extern s16 data_021abc0a;
extern s16 data_021abc0e;
extern s16 data_021abc12;
extern s16 data_021abc16;

#endif /* FIELD_MAP_MAP_STATE_H */
