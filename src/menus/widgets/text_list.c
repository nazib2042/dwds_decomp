#include "menus/widgets/text_list.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_object.h"

/* Searches a text for a 0xFFFE or 0xFFFF terminator in its first 0x20
 * characters, returning its index, or 0 for none. */
s8 findTextTerminator(u16 *text) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if ((u16) (text[i] + 2) <= 1) {
            return (s8) i;
        }
    }
    return 0;
}

/* The same in the first 0x10 characters, counting the non-zero characters
 * and returning that count. */
s8 countTextLengthUpTo16(u16 *text) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 0x10; i++) {
        if (text[i] != 0) {
            count++;
            if ((u16) (text[i] + 2) <= 1) {
                return (s8) count;
            }
        }
    }
    return 0;
}

/* Sets preset `index` of the text lists' creation (createTextList). */
void setTextListPreset(s32 index, s16 *value, s16 x, s16 y) {
    data_021b53fc[index] = value;
    data_021b53dc[index] = x;
    data_021b53ec[index] = y;
}

/* Advances preset `index`'s value by its step and clamps it to its target:
 * FALSE while it is short, TRUE once it gets there. */
s32 advanceTextListPreset(s32 index) {
    data_021b53fc[index][0] += data_021b53ec[index];
    if (data_021b53ec[index] > 0) {
        if (data_021b53fc[index][0] >= data_021b53dc[index]) {
            data_021b53fc[index][0] = data_021b53dc[index];
            return TRUE;
        }
    } else if (data_021b53ec[index] < 0) {
        if (data_021b53fc[index][0] <= data_021b53dc[index]) {
            data_021b53fc[index][0] = data_021b53dc[index];
            return TRUE;
        }
    } else {
        data_021b53fc[index][0] = data_021b53dc[index];
        return TRUE;
    }
    return FALSE;
}

/* Sets the text drawing flag of a kind: 0x80, 0x20 or 0x40 of data_021e33cc
 * (0x80 for an unknown kind). */
void setTextKindFlag(s32 kind) {
    switch (kind) {                                 /* irregular */
        case 0:
            setTextFlag80();
            return;
        case 1:
            setTextFlag20();
            return;
        case 2:
            setTextFlag40();
            return;
        default:
            setTextFlag80();
            return;
    }
}

/* Clears it. */
void clearTextKindFlag(s32 kind) {
    switch (kind) {                                 /* irregular */
        case 0:
            clearTextFlag80();
            return;
        case 1:
            clearTextFlag20();
            return;
        case 2:
            clearTextFlag40();
            return;
        default:
            clearTextFlag80();
            return;
    }
}

/* Empties the text lists' slots. */
void initTextLists(void) {
    s32 i;

    for (i = 0; i < TEXT_LIST_COUNT; i++) {
        TEXT_LIST_IDS[i] = -1;
    }
}

/* Makes a text list task in the first empty slot out of params, and draws it.
 * Returns the task id, or -1 when all four slots are taken. */
s32 createTextList(struct TextListParams *params) {
    struct TextListTask *task;
    s32 *slot;
    s32 i;

    slot = NULL;
    for (i = 0; i < TEXT_LIST_COUNT; i++) {
        if (TEXT_LIST_IDS[i] == -1) {
            slot = &TEXT_LIST_IDS[i];
            break;
        }
    }
    if (slot == NULL) {
        return -1;
    }
    task                = createTask(&tickTextList, 0x11C);
    *slot               = getTaskId(task);
    task->task.onEnd    = NULL;
    task->state         = TEXT_LIST_ACTIVE;
    task->unk1E         = params->unk8;
    task->unk1F         = params->unk9;
    task->unk20         = params->unkA;
    task->unk22         = params->unkC;
    task->unk24         = (s32) params->unk0;
    task->unk28         = (s32) params->unk4;
    task->unk2C         = params->unkE;
    task->imageCount    = params->unk10;
    task->unk30         = params->unk12;
    task->unk34         = (s32) params->unk14;
    task->position      = params->unk1C;
    task->drawnPosition = -1;
    task->unk40         = params->unk12 - params->unk10;
    task->redraw        = FALSE;
    task->unk48         = params->unk24;
    task->unk38         = params->unk18;
    task->unk3A         = params->unk1A;
    task->images        = params->unk20;
    for (i = 0; i < TEXT_LIST_ROWS; i++) {
        task->unk4A[i] = params->unk25[i];
    }
    drawTextList(task);
    return *slot;
}

/* Ends a text list task and empties its slot. */
void closeTextList(s32 id) {
    struct TextListTask *task;
    s32 i;

    task = findTextList(id);
    if (task == NULL) {
        return;
    }
    freeTextListImages(task);
    endTask(task);
    for (i = 0; i < TEXT_LIST_COUNT; i++) {
        if (TEXT_LIST_IDS[i] == id) {
            TEXT_LIST_IDS[i] = -1;
            return;
        }
    }
}

/* A text list's task: when its position has moved, frees the rows' images,
 * then draws it. */
void tickTextList(void) {
    struct TextListTask *task;

    task = (struct TextListTask *) getCurrentTask();
    switch (task->state) {
        case TEXT_LIST_ACTIVE:
            if (task->position != task->drawnPosition) {
                freeTextListImages(task);
            }
            drawTextList(task);
            break;
        case TEXT_LIST_PAUSED:
            break;
    }
}

/* Frees the images of a text list's rows and empties them. */
void freeTextListImages(struct TextListTask *task) {
    s32 i;

    for (i = 0; i < task->imageCount; i++) {
        if (task->images[i].width != 0 && task->images[i].height != 0) {
            freeWindowImage(&task->images[i]);
            memset(&task->images[i], 0, sizeof(struct WindowImage));
        }
    }
}

/* Draws the rows of a text list into its images: each row's text, background,
 * width, font and flags, then puts the images into their window or draws
 * them on the sub screen. */
void drawTextList(struct TextListTask *task) {
    s32 i;
    s16 row;
    struct WindowImage *image;
    s32 j;

    if (task->position == task->drawnPosition && task->redraw == 0) {
        return;
    }
    task->redraw        = FALSE;
    task->drawnPosition = task->position;
    for (i = 0; i < task->imageCount; i++) {
        row           = ((s16 *) task->unk28)[task->position + i];
        image         = &task->images[i];
        image->bg     = task->unk1E;
        image->tiles  = task->unk20 + i * (task->unk1F * 2);
        image->file   = task->unk22;
        image->width  = task->unk1F;
        image->height = 2;
        image->pixels = allocVramTransferData(task->unk1F * 0x40);
        image->map    = allocVramTransferData(task->unk1F * 4);
        image->flags  = task->unk38;
        initTextCanvas(image);
        if (task->unk4A[i] != 0) {
            if (task->unk4A[i] == 1) {
                setTextFlag40();
            }
        } else if (row == -3) {
            setTextFlag40();
        } else if (task->unk3A == 1) {
            setTextFlag80();
        }
        if (row == -1) {
            printTextToCanvas(image, data_021167d4, 0, 0x270F);
        } else if (row == -2) {
            u16 *text = (u16 *) allocVramTransferData((task->unk1F + 1) * 2);
            for (j = 0; j < task->unk1F; j++) {
                text[j] = 0x18;
            }
            text[task->unk1F] = 0xFFFF;
            printTextToCanvas(image, text, 0, 0x270F);
        } else {
            printTextToCanvas(image, ((void **) task->unk24)[row], 0, 0x270F);
        }
        if (task->unk48 == 0xFF) {
            drawWindowImage(((s16 *) task->unk34)[i * 2], ((s16 *) task->unk34)[i * 2 + 1], image);
        } else {
            drawWindowPictureBg2(image, ((s16 *) task->unk34)[i * 2], ((s16 *) task->unk34)[i * 2 + 1], task->unk48);
        }
        if (task->unk4A[i] != 0) {
            if (task->unk4A[i] == 1) {
                clearTextFlag40();
            }
        } else if (row == -3) {
            clearTextFlag40();
        } else if (task->unk3A == 1) {
            clearTextFlag80();
        }
    }
}

/* Sets a text list's position. */
void setTextListPos(s32 id, s16 position) {
    struct TextListTask *task = findTextList(id);

    if (task != NULL) {
        task->position = position;
    }
}

/* Has a text list drawn again. */
void redrawTextList(s32 id) {
    struct TextListTask *task;

    task = findTextList(id);
    if (task != NULL) {
        task->redraw = TRUE;
    }
}

/* Sets unk4A of a row of a text list. */
void setTextListRowFlag(s32 id, s32 row, s8 value) {
    struct TextListTask *task;

    task = findTextList(id);
    if (task == NULL) {
        return;
    }
    if (row < 0 || row >= TEXT_LIST_ROWS) {
        return;
    }
    task->unk4A[row] = value;
}

/* Sets a text list's unk28 and has it drawn again. */
void setTextListRowData(s32 id, s32 value) {
    struct TextListTask *task = findTextList(id);

    if (task != NULL) {
        task->unk28  = value;
        task->redraw = TRUE;
    }
}

/* Returns the text list task with task id id, or NULL for -1 or none. */
struct TextListTask *findTextList(s32 id) {
    s32 i;

    if (id == -1) {
        return NULL;
    }
    for (i = 0; i < TEXT_LIST_COUNT; i++) {
        if (TEXT_LIST_IDS[i] == id) {
            return findTask(id);
        }
    }
    return NULL;
}
