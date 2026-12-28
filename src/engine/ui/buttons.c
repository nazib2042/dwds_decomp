#define addRectButton addRectButton_oldproto
#define removeGroupButton func_020b1168_oldproto
#define loadOverlay loadOverlay_oldproto
#define getSubSpriteRect getSubSpriteRect_oldproto
#define getMainSpriteRect getMainSpriteRect_oldproto
#include "engine/ui/buttons.h"
#undef addRectButton
#undef removeGroupButton
#undef loadOverlay
#undef getSubSpriteRect
#undef getMainSpriteRect
#include "battle/battle_state.h"
#include "battle/characters/data.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/ui/dial.h"
#include "engine/ui/gauge.h"
#include "farm/farms.h"
#include "field/actors/actor_files.h"
#include "field/map/data.h"
#include "field/map/map_character.h"
#include "nitro/gx.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* These definitions' real signatures are kept out of buttons.h's old-style
 * declarations, which callers use. */
void loadOverlay(s32 mode);
void getSubSpriteRect(struct Rect *rect, u32 sprite);
void getMainSpriteRect(struct Rect *rect, u32 sprite);

/* A button in the list moveButtonGroupCursor picks from, relative to the cursor. */
struct ButtonChoice {
    s32 dx;
    s32 dy;
    s32 distance;
    s32 valid;
};

/* What buildButtonGroupPositions builds: a count, then the buttons' x and y. */
struct ButtonList {
    s16 count;
    s16 coords[BUTTON_COUNT * 2];
};

/* Sets the game up at boot (main calls it): a cleared save (resetSaveNewGame),
 * no buttons, the UI (startWindowSystem), the play-time task and resetBattleEncounterState's
 * state. */
void initGameData(void) {
    resetSaveNewGame(SAVE);
    clearButtons();
    startWindowSystem(0, 1);
    startPlayTimeClock();
    resetBattleEncounterState();
}

/* A friend code to show in a text, 1122-3344-5566: a placeholder. */
u64 getFriendCode(void) {
    return 112233445566ULL;
}

/* Forgets the overlays loaded and loads the field's: the map, the event
 * scripts and the farm. */
void loadFieldOverlays(void) {
    data_021e5ad8 = OVERLAY_MODE_NONE;
    data_021e5ae4 = OVERLAY_MODE_NONE;
    data_021e5ae8 = OVERLAY_MODE_NONE;
    loadOverlay(OVERLAY_MODE_FIELD);
    loadOverlay(OVERLAY_MODE_SCRIPTS);
    loadOverlay(OVERLAY_MODE_FARM);
}

/* Whether the field map's overlay is loaded. */
BOOL isFieldOverlayLoaded(void) {
    if (data_021e5ad8 == OVERLAY_MODE_FIELD) {
        return TRUE;
    }
    return FALSE;
}

/* Loads the overlay for mode, unloading the one in its slot first. The field
 * slot also sets up the map sprites, and the farm slot clears the farm
 * screen. */
void loadOverlay(s32 mode) {
    if (mode == OVERLAY_MODE_FIELD || mode == OVERLAY_MODE_BATTLE_CHARS) {
        if (data_021e5ad8 == mode) {
            return;
        }
        if (data_021e5ad8 != OVERLAY_MODE_NONE) {
            FS_UnloadOverlay(0, OVERLAY_IDS[data_021e5ad8]);
        }
        FS_LoadOverlay(0, OVERLAY_IDS[mode]);
        data_021e5ad8 = mode;
        if (mode == OVERLAY_MODE_FIELD) {
            initMapSprites();
        }
    } else if (mode == OVERLAY_MODE_BATTLE || mode == OVERLAY_MODE_SCRIPTS || mode == OVERLAY_MODE_WIFI) {
        if (data_021e5ae4 == mode) {
            return;
        }
        if (data_021e5ae4 != OVERLAY_MODE_NONE) {
            FS_UnloadOverlay(0, OVERLAY_IDS[data_021e5ae4]);
        }
        FS_LoadOverlay(0, OVERLAY_IDS[mode]);
        data_021e5ae4 = mode;
    } else if (mode == OVERLAY_MODE_FARM || mode == OVERLAY_MODE_DIGIMON_MENU) {
        if (data_021e5ae8 == mode) {
            return;
        }
        if (data_021e5ae8 != OVERLAY_MODE_NONE) {
            FS_UnloadOverlay(0, OVERLAY_IDS[data_021e5ae8]);
        }
        FS_LoadOverlay(0, OVERLAY_IDS[mode]);
        data_021e5ae8 = mode;
        if (mode == OVERLAY_MODE_FARM) {
            clearFarmScreenGlobals();
        }
    }
}

/* Frees every button. */
void clearButtons(void) {
    s32 i;

    for (i = 0; i < BUTTON_COUNT; i++) {
        BUTTONS[i].flags = 0;
    }
}

/* Starts a touch button group task with flags, cursor and callback, and
 * returns its task id. */
s32 createButtonGroup(int flags, int cursor, void (*callback)(s16 touched, s16 cursor, struct ButtonGroup *group)) {
    struct ButtonGroup *group;
    s32 i;

    group              = createTask(tickButtonGroup, 0x118);
    group->unk1C       = 0;
    group->flags       = flags;
    group->count       = 0;
    group->touched     = -1;
    group->cursor      = cursor;
    group->touchFrames = 0;
    group->callback    = callback;
    group->wait        = 1;
    for (i = 0; i < BUTTON_COUNT; i++) {
        group->buttons[i] = BUTTON_NONE;
    }
    for (i = 0; i < 8; i++) {
        group->work[i] = 0;
    }
    clearTouch();
    return getTaskId(group);
}

/* Runs a button group once a frame, after it has waited its first frames and
 * while it isn't paused. */
void tickButtonGroup(void) {
    struct ButtonGroup *group = (struct ButtonGroup *) getCurrentTask();

    if (group->wait > 0) {
        group->wait--;
        return;
    }
    if (group->flags & BUTTON_GROUP_PAUSED) {
        return;
    }
    updateButtonGroupRects(group);
    if (group->callback != NULL) {
        group->callback(group->touched, group->cursor, group);
    }
    handleButtonGroupTouch(group);
}

/* Handles the touch screen for the group: finds the button under the touch,
 * or moves the cursor with the pad when it isn't touched. */
void handleButtonGroupTouch(struct ButtonGroup *group) {
    enum GXDispSelect disp = GX_GetDispSelect();
    s32 found              = -1;
    struct Button *button;
    struct Sprite *sprite;
    struct CellData *cell;
    s32 left;
    s32 size;
    s32 attr1;
    s32 touchX;
    u16 width;
    s32 j;
    s32 touchY;
    u16 height;
    s32 shape;
    s32 top;
    s32 attr0;
    s32 i;

    /* match depends on the order of the locals: it gives them the original's registers. */
    if (getTouchHeld() != 0) {
        touchX = getTouchX();
        touchY = getTouchY();
        for (i = 0; i < BUTTON_COUNT; i++) {
            if (group->buttons[i] == BUTTON_NONE) {
                continue;
            }
            button = &BUTTONS[group->buttons[i]];
            if (button->flags & BUTTON_DISABLED) {
                continue;
            }
            if (button->flags & BUTTON_RECT) {
                if (touchX >= button->rect.x && touchY >= button->rect.y && touchX < button->rect.x + button->rect.width &&
                    touchY < button->rect.y + button->rect.height) {
                    found = i;
                    break;
                }
            } else if (button->flags & BUTTON_SPRITE) {
                if (disp == GX_DISP_SELECT_MAIN_SUB) {
                    sprite = getSubSprite(button->sprite);
                } else {
                    sprite = getMainSprite(button->sprite);
                }
                cell = sprite->cellAnim->cell;
                j    = 0;
                for (j = 0; j < cell->numOAMAttrs; j++) {
                    attr0 = cell->oamAttrs[j].attr0;
                    attr1 = cell->oamAttrs[j].attr1;
                    top   = attr0;
                    top &= 0xFF;
                    if (top & 0xFF80) {
                        top |= ~0x7F;
                    }
                    top += sprite->y;
                    left = attr1;
                    left &= 0x1FF;
                    if (left & 0xFF00) {
                        left |= ~0xFF;
                    }
                    shape = attr0 >> 14;
                    left += sprite->x;
                    size   = attr1 >> 14;
                    width  = data_021271f4[shape][size];
                    height = data_0212720c[shape][size];
                    if (touchX >= left && touchY >= top && touchX < left + width && touchY < top + height) {
                        found = i;
                    }
                }
            } else if (!(button->flags & 0x4) && (button->flags & BUTTON_OBJECT)) {
                if (touchX >= button->rect.x && touchY >= button->rect.y && touchX < button->rect.x + button->rect.width &&
                    touchY < button->rect.y + button->rect.height) {
                    found = i;
                    break;
                }
            }
            if (found != -1) {
                break;
            }
        }
        if (group->touched != found) {
            if (found != -1 && !(group->flags & BUTTON_GROUP_SILENT)) {
                playSound(0);
            }
        } else {
            group->touchFrames++;
        }
        group->touched = found;
        if (found != -1 && !(BUTTONS[group->buttons[found]].flags & BUTTON_NO_CURSOR)) {
            group->cursor = found;
        }
    } else {
        group->touched     = -1;
        group->touchFrames = 0;
        moveButtonGroupCursor(group);
    }
}

/* Updates the rectangles of the group's sprite and object buttons. */
void updateButtonGroupRects(struct ButtonGroup *group) {
    s32 i;
    struct Button *button;
    struct Rect rect;
    enum GXDispSelect disp = GX_GetDispSelect();

    for (i = 0; i < BUTTON_COUNT; i++) {
        if (group->buttons[i] == BUTTON_NONE) {
            continue;
        }
        button = &BUTTONS[group->buttons[i]];
        if (button->flags & BUTTON_SPRITE) {
            if (disp == GX_DISP_SELECT_MAIN_SUB) {
                getSubSpriteRect(&rect, button->sprite);
            } else {
                getMainSpriteRect(&rect, button->sprite);
            }
            button->rect.x      = rect.x;
            button->rect.y      = rect.y;
            button->rect.width  = rect.width;
            button->rect.height = rect.height;
        } else if (button->flags & BUTTON_OBJECT) {
            if (disp == GX_DISP_SELECT_MAIN_SUB) {
                getSubActorRect(&rect, button->sprite);
            } else {
                getMainActorRect(&rect, button->sprite);
            }
            button->rect.x      = rect.x;
            button->rect.y      = rect.y;
            button->rect.width  = rect.width;
            button->rect.height = rect.height;
        }
    }
}

/* Moves the group's cursor to the nearest button in the direction the pad
 * points, wrapping to the other side when the group allows it. */
void moveButtonGroupCursor(struct ButtonGroup *group) {
    struct ButtonChoice choices[BUTTON_COUNT];
    struct ButtonList *list;
    s32 cursorX;
    s32 cursorY;
    s32 count;
    s32 selected;
    s32 best;
    s32 i;
    s32 dx;

    /* match depends on the locals' declaration order: they get the original's registers. */
    selected = -1;
    list     = (struct ButtonList *) buildButtonGroupPositions(group);
    count    = list->count;
    if (count == 0) {
        group->cursor  = 0;
        group->touched = -1;
        return;
    }
    cursorX = list->coords[group->cursor * 2];
    cursorY = list->coords[group->cursor * 2 + 1];
    for (i = 0; i < count; i++) {
        if (list->coords[i * 2] == -1) {
            choices[i].valid = FALSE;
        } else {
            choices[i].dx       = list->coords[i * 2] - cursorX;
            choices[i].dy       = list->coords[i * 2 + 1] - cursorY;
            choices[i].distance = choices[i].dx * choices[i].dx + choices[i].dy * choices[i].dy;
            choices[i].valid    = TRUE;
        }
    }
    if (getPadRepeat() & PAD_KEY_RIGHT) {
        best     = 100000;
        selected = -1;
        for (i = 0; i < count; i++) {
            if (!choices[i].valid) {
                continue;
            }
            if (choices[i].dx <= 0) {
                continue;
            }
            if ((group->flags & 0x2) && cursorY != list->coords[i * 2 + 1]) {
                continue;
            }
            if (choices[i].distance < best) {
                best     = choices[i].distance;
                selected = i;
            }
        }
        if (selected == -1 && !(group->flags & 0x11)) {
            for (i = 0, best = 0; i < count; i++) {
                if (!choices[i].valid) {
                    continue;
                }
                if (choices[i].dx >= 0) {
                    continue;
                }
                if ((group->flags & 0x2) && cursorY != list->coords[i * 2 + 1]) {
                    continue;
                }
                if (choices[i].distance > best) {
                    best     = choices[i].distance;
                    selected = i;
                }
            }
        }
    } else if (getPadRepeat() & PAD_KEY_LEFT) {
        best     = 100000;
        selected = -1;
        for (i = 0; i < count; i++) {
            if (!choices[i].valid) {
                continue;
            }
            if (choices[i].dx >= 0) {
                continue;
            }
            if ((group->flags & 0x2) && cursorY != list->coords[i * 2 + 1]) {
                continue;
            }
            if (choices[i].distance < best) {
                best     = choices[i].distance;
                selected = i;
            }
        }
        if (selected == -1 && !(group->flags & 0x11)) {
            for (i = 0, best = 0; i < count; i++) {
                if (!choices[i].valid) {
                    continue;
                }
                if (choices[i].dx <= 0) {
                    continue;
                }
                if ((group->flags & 0x2) && cursorY != list->coords[i * 2 + 1]) {
                    continue;
                }
                if (choices[i].distance > best) {
                    best     = choices[i].distance;
                    selected = i;
                }
            }
        }
    } else if (getPadRepeat() & PAD_KEY_DOWN) {
        best     = 100000;
        selected = -1;
        for (i = 0; i < count; i++) {
            if (!choices[i].valid) {
                continue;
            }
            if (choices[i].dy <= 0) {
                continue;
            }
            dx = cursorX - list->coords[i * 2];
            if ((group->flags & 0x4) && dx) {
                continue;
            }
            if (choices[i].distance < best) {
                best     = choices[i].distance;
                selected = i;
            }
        }
        if (selected == -1 && !(group->flags & 0x21)) {
            for (i = 0, best = 0; i < count; i++) {
                if (!choices[i].valid) {
                    continue;
                }
                if (choices[i].dy >= 0) {
                    continue;
                }
                dx = list->coords[i * 2] - cursorX;
                if ((group->flags & 0x4) && dx) {
                    continue;
                }
                if (choices[i].distance > best) {
                    best     = choices[i].distance;
                    selected = i;
                }
            }
        }
    } else if (getPadRepeat() & PAD_KEY_UP) {
        best     = 100000;
        selected = -1;
        for (i = 0; i < count; i++) {
            if (!choices[i].valid) {
                continue;
            }
            if (choices[i].dy >= 0) {
                continue;
            }
            dx = list->coords[i * 2] - cursorX;
            if ((group->flags & 0x4) && dx) {
                continue;
            }
            if (choices[i].distance < best) {
                best     = choices[i].distance;
                selected = i;
            }
        }
        if (selected == -1 && !(group->flags & 0x21)) {
            for (i = 0, best = 0; i < count; i++) {
                if (!choices[i].valid) {
                    continue;
                }
                if (choices[i].dy <= 0) {
                    continue;
                }
                dx = cursorX - list->coords[i * 2];
                if ((group->flags & 0x4) && dx) {
                    continue;
                }
                if (choices[i].distance > best) {
                    best     = choices[i].distance;
                    selected = i;
                }
            }
        }
    }
    if (selected != -1) {
        group->cursor  = selected;
        group->touched = selected;
        if (!(group->flags & BUTTON_GROUP_SILENT)) {
            playSound(0);
        }
    }
}

/* Builds the list of the group's enabled buttons' positions for moveButtonGroupCursor:
 * a count, then each button's x and y. Object buttons use their actor's
 * position relative to the map; given rectangles use their centre when
 * flagged. */
s16 *buildButtonGroupPositions(struct ButtonGroup *group) {
    s16 *buffer;
    struct Button *button;
    union Fixed16 mapX;
    union Fixed16 mapY;
    struct Actor *actor;
    s32 i;

    buffer    = (s16 *) allocVramTransferData(0x81);
    buffer[0] = 0;
    for (i = 0; i < BUTTON_COUNT && group->buttons[i] != BUTTON_NONE; i++) {
        buffer[1 + 2 * i] = -1;
        buffer[2 + 2 * i] = -1;
        button            = &BUTTONS[group->buttons[i]];
        if (button->flags == 0 || (button->flags & (BUTTON_DISABLED | BUTTON_NO_CURSOR))) {
            continue;
        }
        buffer[0] = i + 1;
        if ((button->flags & BUTTON_OBJECT) && (button->flags & 0x40)) {
            if (GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB) {
                actor = getSubActor(button->sprite);
            } else {
                actor = getMainActor(button->sprite);
            }
            getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
            buffer[1 + 2 * i] = actor->x - mapX.part.whole;
            buffer[2 + 2 * i] = actor->y - mapY.part.whole;
        } else {
            buffer[1 + 2 * i] = button->rect.x;
            buffer[2 + 2 * i] = button->rect.y;
            if (group->flags & 0x40) {
                buffer[1 + 2 * i] += button->rect.width / 2;
                buffer[2 + 2 * i] += button->rect.height / 2;
            }
        }
    }
    return buffer;
}

/* Frees the group's buttons and ends its task. */
s32 closeButtonGroup(s32 id) {
    s32 i;

    for (i = 0; i < BUTTON_COUNT; i++) {
        removeGroupButton((s16) i, id);
    }
    endTaskById(id);
}

/* The rectangle of the main screen sprite's cell, in pixels. */
void getMainSpriteRect(struct Rect *rect, u32 sprite) {
    getSpriteCellRect(rect, getMainSprite(sprite));
}

/* The rectangle of the sub screen sprite's cell, in pixels. */
void getSubSpriteRect(struct Rect *rect, u32 sprite) {
    getSpriteCellRect(rect, getSubSprite(sprite));
}

/* The rectangle of the sprite's cell, from its OAM entries. */
void getSpriteCellRect(struct Rect *rect, struct Sprite *sprite) {
    struct CellData *cell;
    s32 i;
    struct Rect bounds;
    s32 minX = 0x270F;
    s32 minY = 0x270F;
    s32 maxX = 0;
    s32 maxY = 0;
    s32 attr1;
    s32 attr0;
    s32 left;
    s32 top;
    s32 shape;
    s32 size;
    u16 width;
    u16 height;
    struct CellOamAttr *oam;

    /* match depends on clearing top and left after copying the attributes:
     * it keeps the mask checks the original has. */
    cell = ((struct BtchrCellBank *) sprite->unk44)->cell;
    for (i = 0; i < cell->numOAMAttrs; i++) {
        oam   = &cell->oamAttrs[i];
        attr0 = oam->attr0;
        attr1 = oam->attr1;
        top   = attr0;
        top &= 0xFF;
        if (top & 0xFF80) {
            top |= ~0x7F;
        }
        top += sprite->y;
        left = attr1;
        left &= 0x1FF;
        if (left & 0xFF00) {
            left |= ~0xFF;
        }
        left += sprite->x;
        shape  = attr0 >> 14;
        size   = attr1 >> 14;
        width  = data_021271f4[shape][size];
        height = data_0212720c[shape][size];
        if (left < minX) {
            minX = left;
        }
        if (top < minY) {
            minY = top;
        }
        if (left + width > minX + maxX) {
            maxX = left + width;
        }
        if (top + height > minY + maxY) {
            maxY = top + height;
        }
    }
    bounds.x      = minX;
    bounds.y      = minY;
    bounds.width  = maxX - minX;
    bounds.height = maxY - minY;
    *rect         = bounds;
}

/* The rectangle of the main screen actor at index, or a default one when
 * there's no actor. */
void getMainActorRect(struct Rect *rect, s32 index) {
    struct Actor *actor = getMainActor(index);
    struct Rect bounds;
    union Fixed16 mapX;
    union Fixed16 mapY;

    if (actor == NULL) {
        bounds.x      = 0x78;
        bounds.y      = 0x58;
        bounds.width  = 0x10;
        bounds.height = 0x10;
    } else {
        getMainMapView(&mapX.value, &mapY.value, NULL, NULL);
        bounds.width  = actor->animFile->width * 2;
        bounds.height = actor->animFile->height;
        if (bounds.height < 1) {
            bounds.height = 0x40;
        }
        bounds.x = actor->x - mapX.part.whole - bounds.width / 2;
        bounds.y = actor->y - mapY.part.whole - bounds.height;
    }
    *rect = bounds;
}

/* The rectangle of the sub screen actor at index, or a default one when
 * there's no actor. */
void getSubActorRect(struct Rect *rect, s32 index) {
    struct Actor *actor = getSubActor(index);
    struct Rect bounds;
    union Fixed16 mapX;
    union Fixed16 mapY;

    if (actor == NULL) {
        bounds.x      = 0x78;
        bounds.y      = 0x58;
        bounds.width  = 0x10;
        bounds.height = 0x10;
    } else {
        getSubMapView(&mapX.value, &mapY.value, NULL, NULL);
        bounds.width  = actor->animFile->width * 2;
        bounds.height = actor->animFile->height;
        if (bounds.height < 1) {
            bounds.height = 0x40;
        }
        bounds.x = actor->x - mapX.part.whole - bounds.width / 2;
        bounds.y = actor->y - mapY.part.whole - bounds.height;
    }
    *rect = bounds;
}

/* Pauses the group: its task stops testing the buttons. */
void pauseButtonGroup(s32 id) {
    struct ButtonGroup *group = findTask(id);

    if (group != NULL) {
        group->flags |= BUTTON_GROUP_PAUSED;
    }
}

/* Lets a paused group run again. */
void resumeButtonGroup(s32 id) {
    struct ButtonGroup *group = findTask(id);

    if (group != NULL) {
        group->flags &= ~BUTTON_GROUP_PAUSED;
    }
}

/* Puts the group's cursor on the button, as if it were touched. */
void setButtonGroupCursor(s32 button, s32 id) {
    struct ButtonGroup *group = findTask(id);

    if (group != NULL) {
        group->touched = button;
        group->cursor  = button;
    }
}

/* The button of the group's cursor, 0 when there's no group. */
s16 getButtonGroupCursor(s32 id) {
    struct ButtonGroup *group = findTask(id);

    if (group == NULL) {
        return 0;
    }
    return group->cursor;
}

/* Whether a button of the group was tapped, which uses up the tap. */
BOOL takeButtonGroupTap(s32 id) {
    BOOL tapped;
    struct ButtonGroup *group;

    group  = findTask(id);
    tapped = FALSE;
    if (group != NULL && getTouchTap() == 1 && group->touched != -1) {
        clearTouch();
        tapped = TRUE;
    }
    return tapped;
}

/* Whether a button of the group was tapped, leaving the tap for others. */
BOOL isButtonGroupTapped(s32 id) {
    BOOL tapped;
    struct ButtonGroup *group;

    group  = findTask(id);
    tapped = FALSE;
    if (group != NULL && getTouchTap() == 1 && group->touched != -1) {
        tapped = TRUE;
    }
    return tapped;
}

/* The button tapped, or -1, using up the tap. */
s16 getGroupTappedButton(struct ButtonGroup *group) {
    s16 button = -1;

    if (group != NULL && getTouchTap() == 1 && group->touched != -1) {
        clearTouch();
        button = group->touched;
    }
    return button;
}

/* getGroupChosenButton for the group with the task id. */
s16 getChosenButton(s32 id) {
    return getGroupChosenButton(findTask(id));
}

/* The button chosen: the cursor's when A is pressed, or the one tapped, or -1. */
s16 getGroupChosenButton(struct ButtonGroup *group) {
    s16 button = -1;

    if (group != NULL) {
        if (getPadPressed() & PAD_BUTTON_A) {
            button = group->cursor;
        } else if (getTouchTap() == 1 && group->touched != -1) {
            clearTouch();
            button = group->touched;
        }
    }
    return button;
}

/* The group's index-th button, NULL if there's none. */
struct Button *getButton(s32 index, s32 id) {
    struct ButtonGroup *group;
    u8 button;

    group = findTask(id);
    if (group == NULL) {
        return NULL;
    }
    button = group->buttons[index];
    if (button == BUTTON_NONE) {
        return NULL;
    }
    return &BUTTONS[button];
}

/* Adds a button with the given rectangle and returns its index in the group. */
s32 addRectButton(s16 x, s16 y, s16 width, s16 height, u16 flags, s32 id) {
    struct ButtonGroup *group = findTask(id);
    struct Button *button;
    s32 free;
    s32 i;

    if (group == NULL) {
        return 0;
    }
    for (free = 0, button = BUTTONS; free < BUTTON_COUNT && button->flags != 0; button++, free++) {
    }
    for (i = 0; i < BUTTON_COUNT; i++) {
        if (group->buttons[i] == BUTTON_NONE) {
            group->buttons[i]         = free;
            BUTTONS[free].flags       = flags | BUTTON_RECT;
            BUTTONS[free].rect.x      = x;
            BUTTONS[free].rect.y      = y;
            BUTTONS[free].rect.width  = width;
            BUTTONS[free].rect.height = height;
            group->count++;
            break;
        }
    }
    return i;
}

/* Adds a button from the given sprite's cell's rectangle and returns its
 * index in the group. */
s32 addSpriteButton(s16 sprite, u16 flags, s32 id) {
    enum GXDispSelect dispSelect = GX_GetDispSelect();
    s32 free;
    s32 i;
    struct ButtonGroup *group;
    struct Rect rect;

    group = findTask(id);
    if (group == NULL) {
        return 0;
    }
    for (free = 0; free < BUTTON_COUNT && BUTTONS[free].flags != 0; free++) {
    }
    if (free == BUTTON_COUNT) {
        OS_Terminate();
    }
    for (i = 0; i < BUTTON_COUNT; i++) {
        if (group->buttons[i] == BUTTON_NONE) {
            group->buttons[i]    = free;
            BUTTONS[free].flags  = flags | BUTTON_SPRITE;
            BUTTONS[free].sprite = sprite;
            if (dispSelect == GX_DISP_SELECT_MAIN_SUB) {
                getSubSpriteRect(&rect, sprite);
            } else {
                getMainSpriteRect(&rect, sprite);
            }
            BUTTONS[free].rect.x      = rect.x;
            BUTTONS[free].rect.y      = rect.y;
            BUTTONS[free].rect.width  = rect.width;
            BUTTONS[free].rect.height = rect.height;
            group->count++;
            break;
        }
    }
    return i;
}

/* Sets the sprite of the group's index-th button and updates its rectangle
 * from the sprite's cell. */
void setGroupButtonSprite(s32 index, u16 sprite, s32 id) {
    struct ButtonGroup *group = findTask(id);
    u8 button;
    struct Rect rect;

    if (group == NULL) {
        return;
    }
    button                 = group->buttons[index];
    BUTTONS[button].sprite = sprite;
    if (GX_GetDispSelect() == GX_DISP_SELECT_MAIN_SUB) {
        getSubSpriteRect(&rect, sprite);
    } else {
        getMainSpriteRect(&rect, sprite);
    }
    BUTTONS[button].rect.x      = rect.x;
    BUTTONS[button].rect.y      = rect.y;
    BUTTONS[button].rect.width  = rect.width;
    BUTTONS[button].rect.height = rect.height;
}

/* Adds a button that takes its rectangle from the object getSubActor or
 * getMainActor returns for sprite, and returns its index in the group. */
s32 addObjectButton(s16 sprite, u16 flags, s32 id) {
    struct ButtonGroup *group = findTask(id);
    struct Button *button;
    s32 free;
    s32 i;

    if (group == NULL) {
        return 0;
    }
    for (free = 0, button = BUTTONS; free < BUTTON_COUNT && button->flags != 0; button++, free++) {
    }
    for (i = 0; i < BUTTON_COUNT; i++) {
        if (group->buttons[i] == BUTTON_NONE) {
            group->buttons[i]    = free;
            BUTTONS[free].flags  = flags | BUTTON_OBJECT;
            BUTTONS[free].sprite = sprite;
            group->count++;
            break;
        }
    }
    return i;
}

/* Removes the group's index-th button, or every button when index is -1,
 * and returns how many are left. */
s32 removeGroupButton(int index, int id) {
    struct ButtonGroup *group = findTask(id);
    s32 i;
    u8 button;

    if (group == NULL) {
        return 0;
    }
    if (index == -1) {
        for (i = 0; i < BUTTON_COUNT; i++) {
            button = group->buttons[i];
            if (button != BUTTON_NONE) {
                BUTTONS[button].flags = 0;
                group->buttons[i]     = BUTTON_NONE;
                group->count--;
            }
        }
    } else {
        button = group->buttons[index];
        if (button != BUTTON_NONE) {
            BUTTONS[button].flags = 0;
            group->buttons[index] = BUTTON_NONE;
            group->count--;
        }
    }
    return group->count;
}

/* Switches off the group's index-th button. */
void disableButton(s32 index, s32 id) {
    struct ButtonGroup *group;
    u8 button;

    group = findTask(id);
    if (group == NULL) {
        return;
    }
    button = group->buttons[index];
    if (button == BUTTON_NONE) {
        return;
    }
    BUTTONS[button].flags |= BUTTON_DISABLED;
}

/* Switches the group's index-th button back on. */
void enableButton(s32 index, s32 id) {
    struct ButtonGroup *group;
    u8 button;

    group = findTask(id);
    if (group == NULL) {
        return;
    }
    button = group->buttons[index];
    if (button == BUTTON_NONE) {
        return;
    }
    BUTTONS[button].flags &= ~BUTTON_DISABLED;
}
