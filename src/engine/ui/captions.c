#include "engine/ui/captions.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/ui/buttons.h"

/* Makes a caption at x, y that moves to unk10 and returns its task id, or -1
 * if all four captions are in use. */
s32 startCaption(void *text, s16 x, s16 y, s16 unkC, s16 unk10, u8 unk11) {
    /* match depends on the declaration order: it gives the original's
     * register allocation. */
    s32 i;
    struct CaptionTask *task;
    union Fixed16 step;
    s32 distance;
    union Fixed16 offset;
    s32 frame;
    s32 delta;
    union Fixed16 pos;
    struct SpriteText *spriteText;

    for (i = 0; i < 4; i++) {
        if (CAPTION_TASK_IDS[i] == -1) {
            break;
        }
    }
    if (i == 4) {
        return -1;
    }
    task                = createTask(&tickCaption, 0x120);
    CAPTION_TASK_IDS[i] = getTaskId(task);
    task->text          = startMainSpriteTextTask(text, x, x, (u16) data_021b4978, 0, 0, 6, 0);
    task->x.value       = 0;
    task->x.part.whole  = x;
    task->y             = y;
    task->unk26         = unkC;
    task->unk28         = unk10;
    distance            = unkC - x;
    if (distance < 0) {
        distance *= -1;
        task->direction = 1;
    } else {
        task->direction = 0;
    }
    if (task->direction == 0) {
        spriteText = findTask(task->text);
        task->x.part.whole -= spriteText->unk3C;
        task->unk26 -= spriteText->unk3C;
        task->unk28 -= spriteText->unk3C;
        pos.value      = 0;
        pos.part.whole = y;
        setSpriteTextPosition(task->text, task->x, pos);
    }
    offset.value = 0;
    for (frame = 0; frame >= -30000; frame--) {
        step.value      = 0;
        step.part.whole = frame * frame;
        offset.value += step.value / 16;
        if (distance <= offset.part.whole) {
            if (task->direction != 0) {
                delta = -offset.part.whole;
            } else {
                delta = offset.part.whole + spriteText->unk3C;
            }
            task->x.part.whole = unkC - delta;
            break;
        }
    }
    task->frame     = frame;
    task->waitInput = unk11;
    task->timer     = 0;
    return CAPTION_TASK_IDS[i];
}

/* Closes a caption: frees its text and ends its task. */
void closeCaption(s32 id) {
    s32 slot;
    struct CaptionTask *task;

    slot = findCaption(id);
    if (slot == -1) {
        return;
    }
    task = findTask(id);
    freeMainSpriteText(task->text);
    endTaskById(id);
    CAPTION_TASK_IDS[slot] = -1;
}

/* Whether a caption is closed. */
u8 isCaptionClosed(s32 id) {
    u8 closed;

    if (findCaption(id) == -1) {
        closed = TRUE;
    } else {
        closed = FALSE;
    }
    return closed;
}

/* The slot of the caption with task id, or -1. */
s32 findCaption(s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (CAPTION_TASK_IDS[i] == id) {
            return i;
        }
    }
    return -1;
}

/* Runs a caption: moves it, waits, moves it to its end and then closes it. */
void tickCaption(void) {
    struct CaptionTask *task;
    union Fixed16 step;
    union Fixed16 y;
    s32 delta;

    task    = (struct CaptionTask *) getCurrentTask();
    y.value = 0;
    switch (task->state) {
        case 0:
            step.value      = 0;
            step.part.whole = task->frame * task->frame;
            if (task->direction != 0) {
                delta = -(step.value / 16);
            } else {
                delta = step.value / 16;
            }
            task->x.value += delta;
            if (task->frame == 0 && task->direction != 0) {
                task->state++;
            } else if (task->frame == 0 && task->direction == 0) {
                task->state++;
            }
            y.part.whole = task->y;
            setSpriteTextPosition(task->text, task->x, y);
            task->frame++;
            return;
        case 1:
            if (task->waitInput != 0) {
                if (getPadPressed() & 1) {
                    task->state++;
                }
                return;
            }
            if (task->timer++ >= 60) {
                task->timer = 0;
                task->state++;
            }
            return;
        case 2:
            step.value      = 0;
            step.part.whole = task->frame * task->frame;
            if (task->direction != 0) {
                delta = -(step.value / 16);
            } else {
                delta = step.value / 16;
            }
            task->x.value += delta;
            if (task->direction != 0 && task->x.part.whole <= task->unk28) {
                task->x.part.whole = task->unk28;
                task->state++;
            } else if (task->direction == 0 && task->x.part.whole >= task->unk28) {
                task->x.part.whole = task->unk28;
                task->state++;
            }
            y.part.whole = task->y;
            setSpriteTextPosition(task->text, task->x, y);
            task->frame++;
            return;
        case 3:
            if (task->timer++ < 60) {
                return;
            }
            closeCaption(getTaskId(task));
            return;
    }
}

/* Empties a list of count resources and ends it. */
void initResources(struct Resource *resource, u32 count) {
    u32 i;

    if (resource == NULL) {
        return;
    }
    for (i = 0; i < count; i++) {
        resource->onFree = NULL;
        resource->data   = NULL;
        resource->id     = RESOURCE_FREE;
        resource->unkC   = 0;
        resource++;
    }
    resource->id     = RESOURCE_END;
    resource->onFree = NULL;
    resource->data   = NULL;
    resource->unkC   = 0;
}

/* Adds a resource to the first free entry of a list, with a block of the heap
 * of size bytes if it asks for one. FALSE if the list is full or the heap is. */
s32 addResource(struct Resource *resource, s32 id, struct Resource **added, void **data, s32 size, ResourceCallback onFree) {
    void *block;

    if (resource != NULL) {
        while (resource->id != RESOURCE_FREE) {
            if (resource->id == RESOURCE_END) {
                return FALSE;
            }
            resource++;
        }
        if (data != NULL && size != 0) {
            block = heapAlloc(size, 4);
            if (block == NULL) {
                return FALSE;
            }
            resource->data = block;
            *data          = resource->data;
        } else {
            resource->data = NULL;
        }
        resource->id     = id;
        resource->onFree = onFree;
        if (added != NULL) {
            *added = resource;
        }
    }
    return TRUE;
}

/* Frees every resource of a list: calls its onFree, then frees its block. */
s32 freeResources(struct Resource *resource) {
    ResourceCallback onFree;
    void *data;

    if (resource != NULL) {
        while (resource->id != RESOURCE_END) {
            if (resource->id != RESOURCE_FREE) {
                onFree = resource->onFree;
                if (onFree != NULL) {
                    onFree(resource, resource->data);
                    resource->onFree = NULL;
                }
                data = resource->data;
                if (data != NULL) {
                    heapFree(data);
                }
                resource->data = NULL;
                resource->id   = RESOURCE_FREE;
            }
            resource++;
        }
    }
    return TRUE;
}

/* Calls the updaters of the resources in a list that are in use and are not
 * marked as skipped (unkC bit 0). */
s32 tickCaptionResources(struct Resource *resource) {
    if (resource != NULL && resource->id != 0) {
        do {
            if (resource->id != RESOURCE_FREE && !(resource->unkC & 1)) {
                ((ResourceCallback) resource->id)(resource, resource->data);
            }
            resource++;
        } while (resource->id != 0);
    }
    return TRUE;
}

/* Frees a resource: calls its onFree, then frees its block. */
void freeResource(struct Resource *resource) {
    ResourceCallback onFree;
    void *data;

    if (resource == NULL) {
        return;
    }
    onFree = resource->onFree;
    if (onFree != NULL) {
        onFree(resource, resource->data);
        resource->onFree = NULL;
    }
    data = resource->data;
    if (data != NULL) {
        heapFree(data);
    }
    resource->data = NULL;
    resource->id   = RESOURCE_FREE;
}

/* Starts the tasks that flush both screens' OAM, clears the OAM shadows and
 * affine parameters and sets their free counters. */
void setupOamTasks(void) {
    struct Task *task;

    task                 = createTask(&flushMainOam, 0xF001);
    task->onEnd          = NULL;
    task                 = createTask(&flushSubOam, 0xF001);
    task->onEnd          = NULL;
    task                 = createTask(&setupOam, 0x101);
    task->onEnd          = NULL;
    data_021b3d74        = 0x7F;
    MAIN_OAM_AFFINE_NEXT = 0x1F;
    CLEAR(MAIN_OAM, sizeof(MAIN_OAM));
    memset(MAIN_OAM_AFFINE, 0, sizeof(MAIN_OAM_AFFINE));
    MIi_CpuClear16(0xFF, MAIN_OAM_KEYS, sizeof(MAIN_OAM_KEYS));
    data_021b3d6c       = 0x7F;
    SUB_OAM_AFFINE_NEXT = 0x1F;
    CLEAR(SUB_OAM, sizeof(SUB_OAM));
    memset(SUB_OAM_AFFINE, 0, sizeof(SUB_OAM_AFFINE));
    MIi_CpuClear16(0xFF, SUB_OAM_KEYS, sizeof(SUB_OAM_KEYS));
}

/* Sets up both screens' OAM shadows, keys and affine parameters. */
void setupOam(void) {
    MIi_CpuClear32(0xC0, MAIN_OAM, sizeof(MAIN_OAM));
    MIi_CpuClear16(0xFF, MAIN_OAM_KEYS, sizeof(MAIN_OAM_KEYS));
    memset(MAIN_OAM_AFFINE, 0, sizeof(MAIN_OAM_AFFINE));
    data_021b3d74        = 0x7F;
    MAIN_OAM_AFFINE_NEXT = 0x1F;
    MIi_CpuClear32(0xC0, SUB_OAM, sizeof(SUB_OAM));
    MIi_CpuClear16(0xFF, SUB_OAM_KEYS, sizeof(SUB_OAM_KEYS));
    memset(SUB_OAM_AFFINE, 0, sizeof(SUB_OAM_AFFINE));
    data_021b3d6c       = 0x7F;
    SUB_OAM_AFFINE_NEXT = 0x1F;
}
