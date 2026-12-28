#ifndef ENGINE_UI_CAPTIONS_H
#define ENGINE_UI_CAPTIONS_H

#include "engine/data.h"
#include "types.h"

extern s16 data_021b4978;
extern s32 CAPTION_TASK_IDS[4]; /* the captions' task ids, -1 for none */

/* The OAM's setup, the captions' slots and the lists of resources that the
 * field's characters keep. */

struct Resource;
typedef void (*ResourceCallback)(struct Resource *resource, void *data);

/* An entry of a list of resources: an id and, if it asked for one, a block
 * of the heap, freed with the entry after its onFree is called. */
struct Resource {
    /* 0x00 */ s32 id; /* RESOURCE_FREE, RESOURCE_END or the owner's */
    /* 0x04 */ ResourceCallback onFree;
    /* 0x08 */ void *data;
    /* 0x0C */ s32 unkC;
};

#define RESOURCE_FREE -1
#define RESOURCE_END 0

/* A caption's task, run by tickCaption. */
struct CaptionTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ u16 state;
    u8 unk1E[2];
    /* 0x20 */ s32 text; /* freeMainSpriteText frees it */
    /* 0x24 */ s16 y;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ union Fixed16 x;
    /* 0x30 */ s32 frame;
    /* 0x34 */ u8 direction;
    /* 0x35 */ u8 waitInput;
    /* 0x36 */ s16 timer;
};

void setupOam(void);
void setupOamTasks(void);
s32 tickCaptionResources(struct Resource *resource);
void tickCaption(void);
s32 startCaption(void *text, s16 x, s16 y, s16 unkC, s16 unk10, u8 unk11);
void freeResource(struct Resource *resource);
s32 findCaption(s32 id);
u8 isCaptionClosed(s32 id);
s32 freeResources(struct Resource *resource);
void initResources(struct Resource *resource, u32 count);
s32 addResource(struct Resource *resource, s32 id, struct Resource **added, void **data, s32 size, ResourceCallback onFree);
void closeCaption(s32 handle);

#endif /* ENGINE_UI_CAPTIONS_H */
