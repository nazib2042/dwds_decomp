#include "menus/widgets/scroll_bar.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "menus/field_menu/field_menu.h"
#include "menus/field_menu/party_panel.h"
#include "menus/widgets/menu_displays.h"
#include "title/title_menu.h"

/* The short name of each species, 426 entries. */
void **collectSpeciesShortNames(void) {
    void **names;
    s32 i;

    names = heapAlloc(SPECIES_COUNT * 4, -16);
    for (i = 0; i < SPECIES_COUNT; i++) {
        names[i] = getSpeciesShortName((s16) i);
    }
    return names;
}

/* Maps each species with a short name to its place among them, 426 entries;
 * the entries of species without a name are left unset. */
s16 *buildSpeciesNamePlaces(void **names) {
    s16 *places;
    s32 i;
    s32 count;

    places = heapAlloc(SPECIES_COUNT * 2, -16);
    for (i = 0, count = 0; i < SPECIES_COUNT; i++) {
        if (*(u16 *) names[i] != 0) {
            places[i] = count;
            count++;
        }
    }
    return places;
}

/* Empties the scroll bars' slots. */
void initScrollBars(void) {
    s32 i;

    for (i = 0; i < SCROLL_BAR_COUNT; i++) {
        SCROLL_BAR_IDS[i] = -1;
    }
}

/* Creates a scroll bar's task and places its sprite; returns the task's id,
 * -1 if no slot is free. */
s32 createScrollBar(void (*callback)(struct ScrollBarTask *), void *paramsArg) {
    struct ScrollBarTask *task;
    struct ScrollBarParams *params;
    s16 range;
    s16 value;
    s32 *slot;
    s32 i;

    params = paramsArg;
    slot   = NULL;
    for (i = 0; i < SCROLL_BAR_COUNT; i++) {
        if (SCROLL_BAR_IDS[i] == -1) {
            slot = &SCROLL_BAR_IDS[i];
            break;
        }
    }
    if (slot == NULL) {
        return -1;
    }
    task             = createTask(tickScrollBar, SCROLL_BAR_TASK_PRIORITY);
    task->task.onEnd = NULL;
    task->id         = getTaskId(task);
    *slot            = task->id;
    task->state      = 0;
    task->unk22      = 0;
    task->unk24      = 0;
    range            = params->count - params->rows;
    if (range < 0) {
        range = 0;
    }
    task->unk28[0] = range;
    value          = params->value;
    if (value > range) {
        value = range;
    } else if (value < 0) {
        value = 0;
    }
    task->position = value;
    task->unk28[1] = params->x;
    task->unk28[2] = params->y;
    task->unk28[3] = params->x + params->width;
    task->unk28[4] = params->y + params->height;
    task->unk28[5] = params->width;
    task->unk28[6] = params->height;
    task->unk36    = 0;
    task->unk37    = 0;
    if (task->position > task->unk28[0]) {
        task->unk36 = 1;
    }
    if (task->position < task->unk28[0]) {
        task->unk37 = 1;
    }
    task->sprite    = getMainSprite(params->sprite);
    task->sprite->x = task->unk28[1] + params->spriteX;
    task->sprite->y =
        task->unk28[2] + task->unk28[6] * _s32_div_f(task->position * 100, task->unk28[0]) / 100 + params->spriteY;
    task->unk3C    = params->spriteX;
    task->unk3E    = params->spriteY;
    task->callback = callback;
    task->unk44    = 0;
    return *slot;
}

/* Ends a scroll bar's task and frees its slot. */
void closeScrollBar(s32 id) {
    s32 i;

    if (id == -1) {
        return;
    }
    for (i = 0; i < SCROLL_BAR_COUNT; i++) {
        if (id == SCROLL_BAR_IDS[i]) {
            endTaskById(id);
            SCROLL_BAR_IDS[i] = -1;
            return;
        }
    }
}

/* A scroll bar's task: unless it is paused, calls its callback and has the
 * touch (or none, at -1) move it. */
void tickScrollBar(void) {
    struct ScrollBarTask *task;
    s16 x;
    s16 y;
    void (*callback)(struct ScrollBarTask *);

    task = (struct ScrollBarTask *) getCurrentTask();
    x    = -1;
    y    = -1;
    if (getTouchHeld() != 0) {
        x = getTouchX();
        y = getTouchY();
    }
    switch (task->state) {
        case SCROLL_BAR_PAUSED:
            return;
        case SCROLL_BAR_RESUMED:
            task->state = SCROLL_BAR_ACTIVE;
        case SCROLL_BAR_ACTIVE:
            callback = task->callback;
            if (callback != NULL) {
                callback(task);
            }
            updateScrollBar(task, x, y);
            return;
    }
}

/* Moves a scroll bar's handle to its position and, while it is dragged, the
 * handle to the touch and the position to what the touch is over. */
void updateScrollBar(struct ScrollBarTask *task, s16 touchX, s16 touchY) {
    s32 hit;
    s16 pos;
    s32 i;
    s32 thousand;
    s32 count;

    hit             = 0;
    task->sprite->y = (s16) (task->unk28[2] + _s32_div_f(task->position * task->unk28[6], task->unk28[0]) + task->unk3E);
    if (getTouchReleased() != 0) {
        task->unk45 = 0;
    }
    if (task->unk28[1] <= touchX && task->unk28[3] >= touchX && task->unk28[2] <= touchY && task->unk28[4] >= touchY) {
        hit = 1;
    }
    if (hit == 0) {
        if (getTouchPressed() != 0) {
            task->unk45 = 1;
        }
        return;
    }
    if (task->unk45 == 1) {
        return;
    }
    pos             = (s16) (touchY - task->unk28[2]);
    pos             = (s16) (pos * 1000 / task->unk28[6]);
    task->sprite->y = (s16) (touchY + task->unk3E);
    if (pos == 1000) {
        task->position = task->unk28[0];
        return;
    }
    i     = 0;
    count = task->unk28[0] + 1;
    if (count <= 0) {
        return;
    }
    thousand = 0;
    do {
        if (pos <= _s32_div_f(thousand, count)) {
            task->position = (s16) i;
            return;
        }
        i++;
        thousand += 1000;
    } while (i < count);
}

/* Pauses a scroll bar and hides its sprite. */
void pauseScrollBar(s32 id) {
    struct ScrollBarTask *task;
    struct Sprite *sprite;

    task = findScrollBar(id);
    if (task == NULL) {
        return;
    }
    task->state   = SCROLL_BAR_PAUSED;
    sprite        = task->sprite;
    sprite->flags = (u16) (sprite->flags | SPRITE_HIDDEN);
}

/* Resumes a scroll bar and shows its sprite. */
void resumeScrollBar(s32 id) {
    struct ScrollBarTask *task;
    struct Sprite *sprite;

    task = findScrollBar(id);
    if (task == NULL) {
        return;
    }
    task->state   = SCROLL_BAR_RESUMED;
    sprite        = task->sprite;
    sprite->flags = (u16) (sprite->flags & ~SPRITE_HIDDEN);
}

/* A scroll bar's position, 0 for none. */
s16 getScrollBarPos(s32 id) {
    struct ScrollBarTask *task;

    task = findScrollBar(id);
    if (task != NULL) {
        return task->position;
    }
    return 0;
}

/* Sets a scroll bar's position. */
void setScrollBarPos(s32 id, s16 position) {
    struct ScrollBarTask *task;

    task = findScrollBar(id);
    if (task != NULL) {
        task->position = position;
    }
}

/* A scroll bar's task by its id, NULL if no slot has it. */
struct ScrollBarTask *findScrollBar(s32 id) {
    s32 i;

    if (id == -1) {
        return NULL;
    }
    for (i = 0; i < SCROLL_BAR_COUNT; i++) {
        if (id == SCROLL_BAR_IDS[i]) {
            return findTask(id);
        }
    }
    return NULL;
}

/* Opens the field menu. */
void openFieldMenu(void) {
    startFieldMenuTask();
}

/* Whether the field menu is open. */
s32 isFieldMenuOpen(void) {
    if (FIELD_MENU_TASK != NULL) {
        return 1;
    }
    return 0;
}

/* Opens the field menu: loads ov006 (loadOverlay(5)), sets display mode 9
 * (setupDisplayModeScreens) and starts its task. */
void startFieldMenuTask(void) {
    struct FieldMenuTask *task;
    void *work;

    loadOverlay(5);
    setupDisplayModeScreens(9);
    task             = createTask(tickFieldMenu, FIELD_MENU_TASK_PRIORITY);
    task->task.onEnd = NULL;
    FIELD_MENU_TASK  = task;
    work             = heapAlloc(sizeof(struct FieldMenuWork), 4);
    task->work       = work;
    memset(task->work, 0, sizeof(struct FieldMenuWork));
    work        = heapAlloc(FIELD_MENU_UNK20_SIZE, 4);
    task->unk20 = work;
    CLEAR(task->unk20, FIELD_MENU_UNK20_SIZE);
    task->state = 0;
    task->unk26 = 0;
    task->unk28 = 0xFF;
    setSubWindowBackgrounds(2, 1);
    setMainWindowBackgrounds(2, 1);
    loadFieldMenuWindowGfx(0, 2);
    loadFieldMenuBgs(task);
    initFieldMenuText(task);
    startMenuDisplaysTask();
}

/* Brings the field menu back, after one of its screens: display mode 9 and
 * its backgrounds and text slots again. */
void reopenFieldMenu(void) {
    struct FieldMenuTask *task;

    setupDisplayModeScreens(9);
    task        = FIELD_MENU_TASK;
    task->state = 0;
    task->unk26 = 0;
    task->unk28 = 0xFF;
    setSubWindowBackgrounds(2, 1);
    setMainWindowBackgrounds(2, 1);
    loadFieldMenuWindowGfx(0, 2);
    loadFieldMenuBgs(task);
    initFieldMenuText(task);
}
