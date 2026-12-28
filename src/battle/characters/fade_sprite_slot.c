#include "battle/characters/fade_sprite_slot.h"
#include "battle/characters/bg_effect_files.h"
#include "battle/characters/chr_system.h"
#include "battle/characters/data.h"
#include "battle/characters/move_script.h"
#include "engine/bg/bg_layers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/system.h"
#include "engine/ui/gauge.h"

/* Runs the move script's next command: 0 loads a main effect, 1 a sub
 * effect, 2 and 3 unload one, 4 and 5 start one, 6 and 7 start a list sprite,
 * 8 to 10 wait for one to end, 11 waits its delay, 12 sets the fade level, 13
 * starts a fade, 14 waits for it, 15 to 20 play sound and set the tile offset,
 * 21 to 24 move the background offsets, 25 and 26 reset them, 27 re-enables
 * the tile offset and ends the script, 28 and 30 jump, 29 skips, and 30 jumps
 * if a game flag has the wanted value. Returns whether to wait a frame. */
BOOL runMoveScriptCommand(void) {
    struct MoveScriptTask *task;

    task = (struct MoveScriptTask *) getCurrentTask();
    switch (task->script[task->pc]) {
        case 0:
            loadMainBgEffect((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                             (u16) task->script[task->pc + 3]);
            task->pc += 4;
            return 0;
        case 1:
            loadSubBgEffect((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                            (u16) task->script[task->pc + 3]);
            task->pc += 4;
            return 0;
        case 2:
            func_ov001_021fe44c((u16) task->script[task->pc + 1]);
            task->pc += 2;
            return 0;
        case 3:
            func_ov001_021fe408((u16) task->script[task->pc + 1]);
            task->pc += 2;
            return 0;
        case 4:
            startMainBgEffect((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                              (s16) (u16) task->script[task->pc + 3], (s16) (u16) task->script[task->pc + 4],
                              (u16) task->script[task->pc + 5], (u16) task->script[task->pc + 6]);
            task->pc += 7;
            return 0;
        case 5:
            startSubBgEffect((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                             (s16) (u16) task->script[task->pc + 3], (s16) (u16) task->script[task->pc + 4],
                             (u16) task->script[task->pc + 5], (u16) task->script[task->pc + 6]);
            task->pc += 7;
            return 0;
        case 6:
            startMainListSprite((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                                (s16) (u16) task->script[task->pc + 3], (s16) (u16) task->script[task->pc + 4],
                                task->script[task->pc + 5], (u16) task->script[task->pc + 6]);
            task->pc += 7;
            return 0;
        case 7:
            startSubListSprite((u16) task->script[task->pc + 1], (u16) task->script[task->pc + 2],
                               (s16) (u16) task->script[task->pc + 3], (s16) (u16) task->script[task->pc + 4],
                               task->script[task->pc + 5], (u16) task->script[task->pc + 6]);
            task->pc += 7;
            return 0;
        case 8:
            if (isMainBgEffectDone((s16) task->script[task->pc + 1]) != 0) {
                task->pc += 2;
            }
            return 1;
        case 9:
            if (isSubBgEffectDone((s16) task->script[task->pc + 1]) != 0) {
                task->pc += 2;
            }
            return 1;
        case 10:
            if (isMainListSpriteDone(task->script[task->pc + 1]) != 0) {
                task->pc += 2;
            }
            return 1;
        case 11:
            task->wait++;
            if (task->wait > task->script[task->pc + 1]) {
                task->pc += 2;
                task->wait = 0;
            }
            return 1;
        case 12:
            func_020846bc(0, 0x80, task->script[task->pc + 1]);
            markMainPalettesDirty();
            FADE_LEVEL = task->script[task->pc + 1];
            task->pc += 2;
            return 1;
        case 13:
            startFadeTask(0, 0x80, task->script[task->pc + 1]);
            task->pc += 2;
            return 1;
        case 14:
            if (isFadeDone() != 0) {
                task->pc++;
            }
            return 1;
        case 15:
            playBgm(task->script[task->pc + 1]);
            task->pc += 2;
            return 0;
        case 16:
            stopBgm();
            task->pc++;
            return 0;
        case 17:
            playSound(task->script[task->pc + 1]);
            task->pc += 2;
            return 0;
        case 18:
            stopSound();
            task->pc++;
            return 0;
        case 19:
            enableEffectTileOffset();
            task->pc++;
            return 0;
        case 20:
            disableEffectTileOffset();
            task->pc++;
            return 0;
        case 21:
            data_ov001_0222b204 = task->script[task->pc + 1];
            data_ov001_0222b20c = task->script[task->pc + 2];
            setMainBgOffset(0, data_ov001_0222b204, data_ov001_0222b20c);
            task->pc += 3;
            return 1;
        case 22:
            data_ov001_0222b200 = task->script[task->pc + 1];
            data_ov001_0222b1fc = task->script[task->pc + 2];
            /* The original passes the main screen's offsets here. */
            setSubBgOffset(0, data_ov001_0222b204, data_ov001_0222b20c);
            task->pc += 3;
            return 1;
        case 23:
            data_ov001_0222b204 -= task->script[task->pc + 1];
            data_ov001_0222b20c -= task->script[task->pc + 2];
            setMainBgOffset(0, data_ov001_0222b204, data_ov001_0222b20c);
            task->pc += 3;
            return 1;
        case 24:
            data_ov001_0222b200 -= task->script[task->pc + 1];
            data_ov001_0222b1fc -= task->script[task->pc + 2];
            setSubBgOffset(0, data_ov001_0222b200, data_ov001_0222b1fc);
            task->pc += 3;
            return 1;
        case 25:
            data_ov001_0222b204 = 0;
            data_ov001_0222b20c = 0;
            setMainBgOffset(0, 0, 0);
            task->pc++;
            return 0;
        case 26:
            data_ov001_0222b200 = 0;
            data_ov001_0222b1fc = 0;
            /* The original calls setMainBgOffset here too. */
            setMainBgOffset(0, 0, 0);
            task->pc++;
            return 0;
        case 27:
            task->wait++;
            if (task->wait > 1) {
                enableEffectTileOffset();
                task->wait = 0;
                task->pc++;
                stopMoveScriptTask();
            }
            return 1;
        case 28:
            task->pc += ((u32) (task->script[task->pc + 1] | (task->script[task->pc + 2] << 16)) >> 1) + 1;
            return 0;
        case 29:
            task->pc++;
            return 0;
        case 30: {
            BOOL take;
            s32 offset;

            if ((u16) task->script[task->pc + 2] != 0) {
                take = getGameFlag(task->script[task->pc + 1]) != 0;
            } else if (getGameFlag(task->script[task->pc + 1]) != 0) {
                /* match depends on the if/else form: the ternary emits the
                 * two conditional moves in reverse. */
                take = FALSE;
            } else {
                take = TRUE;
            }
            if (take) {
                offset = 5;
            } else {
                offset = ((u32) (task->script[task->pc + 3] | (task->script[task->pc + 4] << 16)) >> 1) + 3;
            }
            task->pc += offset;
            return 0;
        }
    }
    return 0;
}

/* Whether no move script runs. */
u8 isMoveScriptDone(void) {
    return MOVE_SCRIPT_TASK == NULL;
}

/* Fades the count colours from start a step a frame to level, unless a fade
 * is already running. */
void startFadeTask(s16 start, s16 count, s16 level) {
    struct FadeTask *fade;

    if (FADE_TASK != NULL) {
        return;
    }
    fade             = createTask(tickFadeTask, EFFECT_TASK_PRIORITY);
    FADE_TASK        = fade;
    fade->level      = level;
    fade->start      = start;
    fade->count      = count;
    fade->step       = level < 0 ? -1 : 1;
    fade->task.onEnd = clearFadeTask;
}

/* The fade task. It ends only once the level has gone past its target. */
void tickFadeTask(void) {
    struct FadeTask *fade;

    fade = (struct FadeTask *) getCurrentTask();
    FADE_LEVEL += fade->step;
    if ((FADE_LEVEL < fade->level && fade->step < 0) || (FADE_LEVEL > fade->level && fade->step > 0)) {
        FADE_LEVEL = fade->level;
        func_020846bc(fade->start, fade->count, FADE_LEVEL);
        markMainPalettesDirty();
        endTask(fade);
    } else {
        func_020846bc(fade->start, fade->count, FADE_LEVEL);
        markMainPalettesDirty();
    }
}

/* The fade task's end: forgets the task. */
void clearFadeTask(void) {
    FADE_TASK = NULL;
}

/* Whether no fade runs. */
u8 isFadeDone(void) {
    return FADE_TASK == NULL;
}

/* Clears both screens' list sprites and forgets the list task. */
void clearListSprites(void) {
    CLEAR(MAIN_LIST_SPRITES, sizeof(MAIN_LIST_SPRITES));
    CLEAR(SUB_LIST_SPRITES, sizeof(SUB_LIST_SPRITES));
    LIST_SPRITE_TASK    = NULL;
    data_ov001_0222aff4 = 0;
}

/* Starts the list task, with the lists cleared. */
void startListSpriteTask(void) {
    struct Task *task;

    clearListSprites();
    task             = createTask(tickListSprites, EFFECT_TASK_PRIORITY);
    LIST_SPRITE_TASK = task;
    task->onEnd      = freeListSprites;
}

/* Ends the list task. */
void stopListSpriteTask(void) {
    endTask(LIST_SPRITE_TASK);
}

/* Puts a sprite of the given kind, its colours in palette, in slot index of
 * the main screen's list, playing sequence seq at x, y. The move script's
 * command 6. */
void startMainListSprite(s32 kind, s32 palette, s16 x, s16 y, u16 seq, u32 index) {
    struct ListSprite *slot;

    if (index >= LIST_SPRITE_COUNT) {
        return;
    }
    if (MAIN_LIST_SPRITES[index].flags & EFFECT_IN_USE) {
        endMainListSprite(index);
    }
    slot         = &MAIN_LIST_SPRITES[index];
    slot->sprite = createMainSprite(kind, x, y, palette, 0);
    slot->flags |= EFFECT_IN_USE;
    slot->slot = index;
    slot->x    = x;
    slot->y    = y;
    restartMainSpriteAnim(slot->sprite, seq);
    setMainSpritePos(slot->sprite, slot->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X * 8),
                     slot->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y * 8));
}

/* Puts a sprite of the given kind, its colours in palette, in slot index of
 * the sub screen's list, playing sequence seq at x, y. The move script's
 * command 7. */
void startSubListSprite(s32 kind, s32 palette, s16 x, s16 y, u16 seq, u32 index) {
    struct ListSprite *slot;

    if (index >= LIST_SPRITE_COUNT) {
        return;
    }
    if (SUB_LIST_SPRITES[index].flags & EFFECT_IN_USE) {
        endSubListSprite(index);
    }
    slot         = &SUB_LIST_SPRITES[index];
    slot->sprite = createSubSprite(kind, x, y, palette, 0);
    slot->flags |= EFFECT_IN_USE;
    slot->slot = index;
    slot->x    = x;
    slot->y    = y;
    restartSubSpriteAnim(slot->sprite, seq);
    setSubSpritePos(slot->sprite, slot->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X * 8),
                    slot->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y * 8));
}

/* Ends the sprite in slot index of the main screen's list. */
void endMainListSprite(s32 index) {
    if (!(MAIN_LIST_SPRITES[index].flags & EFFECT_IN_USE)) {
        return;
    }
    freeMainSprite(MAIN_LIST_SPRITES[index].sprite);
    CLEAR(&MAIN_LIST_SPRITES[index], sizeof(struct ListSprite));
}

/* Ends the sprite in slot index of the sub screen's list. */
void endSubListSprite(s32 index) {
    if (!(SUB_LIST_SPRITES[index].flags & EFFECT_IN_USE)) {
        return;
    }
    freeSubSprite(SUB_LIST_SPRITES[index].sprite);
    CLEAR(&SUB_LIST_SPRITES[index], sizeof(struct ListSprite));
}

/* Ends all the main screen list's sprites. */
void endAllMainListSprites(void) {
    s32 index;

    index = 0;
    do {
        endMainListSprite(index);
        index++;
    } while (index < LIST_SPRITE_COUNT);
}

/* The list task's end: ends all the main screen list's sprites. */
void freeListSprites(void) {
    endAllMainListSprites();
}

/* The list task: ends the main screen list's sprites asked to end or done
 * playing, and moves the others with the tile offset. */
void tickListSprites(void) {
    s32 i;
    struct ListSprite *slot;

    slot = MAIN_LIST_SPRITES;
    for (i = 0; i < LIST_SPRITE_COUNT; i++, slot++) {
        if (!(slot->flags & EFFECT_IN_USE)) {
            continue;
        }
        if (slot->flags & EFFECT_ENDING) {
            endMainListSprite(slot->slot);
        } else if (isMainSpriteAnimDone(slot->sprite) != 0) {
            endMainListSprite(slot->slot);
        } else {
            setMainSpritePos(slot->sprite, slot->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X * 8),
                             slot->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y * 8));
        }
    }
}

/* Whether the sprite in slot index of the main screen's list is done, or there
 * is none. */
u8 isMainListSpriteDone(u32 index) {
    struct ListSprite *slot;

    if (index >= LIST_SPRITE_COUNT) {
        return 1;
    }
    slot = &MAIN_LIST_SPRITES[index];
    if (!(slot->flags & EFFECT_IN_USE)) {
        return 1;
    }
    return isMainSpriteAnimDone(slot->sprite) != 0 ? 1 : 0;
}

/* Sets up the effects on both screens once: clears them and their lists'
 * tables, marks the palette slots and files absent, and clears the tile
 * offset. Called by startMainBgEffectTask and startSubBgEffectTask. */
void initBgEffects(void) {
    if (isSystemSetUp(6) != 0) {
        return;
    }
    setSystemSetUp(6);
    CLEAR(MAIN_BG_EFFECTS, sizeof(MAIN_BG_EFFECTS));
    CLEAR(SUB_BG_EFFECTS, sizeof(SUB_BG_EFFECTS));
    CLEAR(data_ov001_0221a0b4, sizeof(data_ov001_0221a0b4));
    CLEAR(data_ov001_02216a74, sizeof(data_ov001_02216a74));
    func_02030f18(MAIN_BG_EFFECT_VRAM, -1, sizeof(MAIN_BG_EFFECT_VRAM));
    func_02030f18(SUB_BG_EFFECT_VRAM, -1, sizeof(SUB_BG_EFFECT_VRAM));
    func_02030f18(BG_EFFECT_CHAR_USERS, 0, sizeof(BG_EFFECT_CHAR_USERS));
    func_02030f18(data_ov001_02211c14, -1, sizeof(data_ov001_02211c14));
    func_02030f18(data_ov001_02211b38, -1, sizeof(data_ov001_02211b38));
    CLEAR(data_ov001_0221d6f4, sizeof(data_ov001_0221d6f4));
    CLEAR(data_ov001_02224374, sizeof(data_ov001_02224374));
    func_02030f18(data_ov001_02212574, 0, sizeof(data_ov001_02212574));
    CLEAR(data_ov001_02212df0, sizeof(data_ov001_02212df0));
    func_02030f18(data_ov001_022123c0, 0, sizeof(data_ov001_022123c0));
    CLEAR(data_ov001_02212728, sizeof(data_ov001_02212728));
    /* match depends on clearing the palette table twice, as the original does. */
    CLEAR(data_ov001_02212728, sizeof(data_ov001_02212728));
    func_02030f18(MAIN_BG_EFFECT_PALETTES, 0xFF, sizeof(MAIN_BG_EFFECT_PALETTES));
    func_02030f18(SUB_BG_EFFECT_PALETTES, 0xFF, sizeof(SUB_BG_EFFECT_PALETTES));
    func_02030f18(BG_EFFECT_PALETTE_USERS, 0, sizeof(BG_EFFECT_PALETTE_USERS));
    MAIN_BG_EFFECT_TASK    = NULL;
    SUB_BG_EFFECT_TASK     = NULL;
    EFFECT_TILE_OFFSET_X   = 0;
    EFFECT_TILE_OFFSET_Y   = 0;
    EFFECT_TILE_OFFSET_OFF = 0;
}

/* Starts the main screen's effects task, setting the effects up first, and the
 * list task. */
void startMainBgEffectTask(void) {
    struct Task *task;

    initBgEffects();
    task                = createTask(tickMainBgEffects, EFFECT_TASK_PRIORITY);
    MAIN_BG_EFFECT_TASK = task;
    task->onEnd         = freeMainBgEffects;
    startListSpriteTask();
}

/* Starts the sub screen's effects task, setting the effects up first. */
void startSubBgEffectTask(void) {
    struct Task *task;

    initBgEffects();
    task               = createTask(tickSubBgEffects, EFFECT_TASK_PRIORITY);
    SUB_BG_EFFECT_TASK = task;
    task->onEnd        = freeSubBgEffects;
}

/* Ends the main screen's effects task and the list task. */
void stopMainBgEffectTask(void) {
    endTask(MAIN_BG_EFFECT_TASK);
    stopListSpriteTask();
}

/* Overlay 1's data object sections, in mwccarm's section order. */
s32 data_ov001_0222aff4;
struct Task *LIST_SPRITE_TASK;
struct ListSprite SUB_LIST_SPRITES[LIST_SPRITE_COUNT];
struct ListSprite MAIN_LIST_SPRITES[LIST_SPRITE_COUNT];
