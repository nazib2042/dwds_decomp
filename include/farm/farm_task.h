#ifndef FARM_FARM_TASK_H
#define FARM_FARM_TASK_H

/* The farm's task, tickFarmTask, and the game's small helpers before it in
 * the same object: the farms' group ids, zeroed blocks of the main heap,
 * the buffer the link's received data goes into, the Shift JIS names and
 * the sub screen sprite handles. The link code (link/wifi.c) calls the heap
 * and receive helpers. */

#include "engine/data.h"
#include "types.h"

extern u8 data_021e5c70;
extern struct RecvBuffer RECEIVE_BUFFER;
extern u16 data_021e5c9c;
extern s32 FARM_TASK_ID;
extern s32 data_021e5cac;
extern s8 data_021e5c80;
extern u8 data_021e5c88;
extern u8 data_021e5c90;
extern u8 data_021e5c94;
extern s8 data_021e5c98;
extern s32 data_021e5cc0;

void setReceiveBuffer(void *dest, u32 size);
BOOL consumeReceivedData(void);
BOOL takeSendCompleteFlag(void);
void copyReceivedData(void *data, u32 size);
void raiseSendCompleteFlag(void);
void convertUnicodeStringToSjis(char *dest, const u16 *src, u16 length);
void heapFreeBlock(void *block);
void tickFarmTask(void);
void freeSubSpriteHandle(u16 *handle);
s32 getFarmId(s32 slot);
void *heapAllocZeroed(u32 size, s32 align);

extern u16 data_021e5ca0; /* the farm task's window flags: 0x8000 while it opens */
extern u16 data_021e5cc8[4]; /* the farm task's four sub screen sprites, 0xFFFF for none */

#endif /* FARM_FARM_TASK_H */
