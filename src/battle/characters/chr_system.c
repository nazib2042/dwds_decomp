#include "battle/characters/chr_system.h"
#include "battle/characters/bg_effect_files.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/libs.h"
#include "engine/system/display.h"
#include "engine/system/setup.h"
#include "engine/system/system.h"
#include "nitro/g2.h"

/* The palette a main screen effect's colours were loaded to, 0xFFFF before. */
u16 getMainBgEffectPalette(s32 effect) {
    return MAIN_BG_EFFECT_PALETTES[effect];
}

/* The palette a sub screen effect's colours were loaded to, 0xFFFF before. */
u16 getSubBgEffectPalette(s32 effect) {
    return SUB_BG_EFFECT_PALETTES[effect];
}

/* Unloads an effect's files whichever screen asked for it last: gives
 * back its characters, its screen cells, its "<n>d" file and its palette
 * when no user is left, and marks its VRAM slots and palettes unused. */
void freeBgEffectFiles(s32 effect) {
    void *file;
    s32 i;

    BG_EFFECT_CHAR_USERS[effect]--;
    if (BG_EFFECT_CHAR_USERS[effect] <= 0) {
        BG_EFFECT_CHAR_USERS[effect] = 0;
        for (i = 0; i < 16; i++) {
            if (data_ov001_02216a74[effect][i] == NULL) {
                continue;
            }
            file = data_ov001_0221a0b4[effect][i];
            heapFree(file);
            data_ov001_0221a0b4[effect][i] = NULL;
            data_ov001_02216a74[effect][i] = NULL;
        }
        if (data_ov001_02216a74[effect][0] == NULL) {
            for (i = 0; i < 8; i++) {
                func_0208577c(0, (u16) MAIN_BG_EFFECT_VRAM[effect][i]);
                func_02085710(0, (u16) SUB_BG_EFFECT_VRAM[effect][i]);
                MAIN_BG_EFFECT_VRAM[effect][i] = -1;
                SUB_BG_EFFECT_VRAM[effect][i]  = -1;
            }
            data_ov001_02211c14[effect] = -1;
            data_ov001_02211b38[effect] = -1;
        }
    }
    data_ov001_02212574[effect]--;
    if (data_ov001_02212574[effect] <= 0) {
        data_ov001_02212574[effect] = 0;
        for (i = 0; i < 32; i++) {
            if (data_ov001_02224374[effect][i] == NULL) {
                continue;
            }
            file = data_ov001_0221d6f4[effect][i];
            heapFree(file);
            data_ov001_0221d6f4[effect][i] = NULL;
            data_ov001_02224374[effect][i] = NULL;
        }
    }
    data_ov001_022123c0[effect]--;
    if (data_ov001_022123c0[effect] <= 0) {
        data_ov001_022123c0[effect] = 0;
        if (data_ov001_02212df0[effect] != NULL) {
            heapFree(data_ov001_02212df0[effect]);
            data_ov001_02212df0[effect] = NULL;
        }
    }
    BG_EFFECT_PALETTE_USERS[effect]--;
    if (BG_EFFECT_PALETTE_USERS[effect] <= 0) {
        BG_EFFECT_PALETTE_USERS[effect] = 0;
        if (data_ov001_02212728[effect] != NULL) {
            heapFree(data_ov001_02212a8c[effect]);
            data_ov001_02212a8c[effect]     = NULL;
            data_ov001_02212728[effect]     = NULL;
            MAIN_BG_EFFECT_PALETTES[effect] = 0xFFFF;
            SUB_BG_EFFECT_PALETTES[effect]  = 0xFFFF;
        }
    }
}

/* Starts a main screen effect in slot: ends the one there, sets it up from
 * the effect's files and tables, draws its first cell and copies its first
 * characters into sprite VRAM. The move script's command 4. */
void startMainBgEffect(s32 effect, s32 vramSlot, s16 x, s16 y, u16 limit, u32 slot) {
    struct ScreenCopy screen;
    struct VramCopy copy = {0};
    struct BgEffect *bgEffect;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    if (MAIN_BG_EFFECTS[slot].flags & EFFECT_IN_USE) {
        endMainBgEffect(slot);
    }
    bgEffect = &MAIN_BG_EFFECTS[slot];
    bgEffect->flags |= EFFECT_IN_USE;
    bgEffect->effect = (u16) effect;
    bgEffect->slot   = slot;
    bgEffect->x      = x;
    bgEffect->y      = y;
    bgEffect->unk04  = x;
    bgEffect->unk06  = y;
    bgEffect->unk14  = 0;
    bgEffect->unk16  = 0;
    bgEffect->unk18  = 0;
    bgEffect->unk1A  = limit;
    bgEffect->unk1C  = 0;
    bgEffect->unk1E  = data_ov001_02211c14[bgEffect->effect];
    bgEffect->unk20  = getMainBgEffectVram(bgEffect->effect, vramSlot);
    bgEffect->unk22  = getMainBgEffectPalette(bgEffect->effect);
    func_02030f78(bgEffect->chars, data_ov001_02216a74[bgEffect->effect], sizeof(bgEffect->chars));
    func_02030f78(bgEffect->screens, data_ov001_02224374[bgEffect->effect], sizeof(bgEffect->screens));
    bgEffect->file        = data_ov001_02212df0[bgEffect->effect];
    bgEffect->frames      = bgEffect->file->frames;
    bgEffect->paletteData = data_ov001_02212728[bgEffect->effect];
    screen.bg             = 0;
    screen.unk2           = bgEffect->unk20;
    screen.unk4           = bgEffect->unk22;
    screen.x              = bgEffect->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X);
    screen.y              = bgEffect->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y);
    screen.srcX           = 0;
    screen.srcY           = 0;
    screen.width          = bgEffect->file->width;
    screen.height         = bgEffect->file->height;
    /* The original indexes the first screen cell by the argument effect. */
    screen.src       = data_ov001_02224374[effect][0]->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copyMainBgScreenAndFlush((u8 *) &screen);
    copy.src  = data_ov001_02216a74[bgEffect->effect][0]->data;
    copy.dest = (void *) (data_ov001_02200524[bgEffect->unk1E]() + (bgEffect->unk20 << 5));
    copy.size = data_ov001_02216a74[bgEffect->effect][0]->size;
    queueVramTransfer(&copy);
}

/* Starts a sub screen effect in slot. The move script's command 5. */
void startSubBgEffect(s32 effect, s32 vramSlot, s16 x, s16 y, u16 limit, u32 slot) {
    struct ScreenCopy screen;
    struct VramCopy copy = {0};
    struct BgEffect *bgEffect;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    if (SUB_BG_EFFECTS[slot].flags & EFFECT_IN_USE) {
        endSubBgEffect(slot);
    }
    bgEffect = &SUB_BG_EFFECTS[slot];
    bgEffect->flags |= EFFECT_IN_USE;
    bgEffect->effect = (u16) effect;
    bgEffect->slot   = slot;
    bgEffect->x      = x;
    bgEffect->y      = y;
    bgEffect->unk04  = x;
    bgEffect->unk06  = y;
    bgEffect->unk14  = 0;
    bgEffect->unk16  = 0;
    bgEffect->unk18  = 0;
    bgEffect->unk1A  = limit;
    bgEffect->unk1C  = 0;
    bgEffect->unk1E  = data_ov001_02211b38[bgEffect->effect];
    bgEffect->unk20  = getSubBgEffectVram(bgEffect->effect, vramSlot);
    bgEffect->unk22  = getSubBgEffectPalette(bgEffect->effect);
    func_02030f78(bgEffect->chars, data_ov001_02216a74[bgEffect->effect], sizeof(bgEffect->chars));
    func_02030f78(bgEffect->screens, data_ov001_02224374[bgEffect->effect], sizeof(bgEffect->screens));
    bgEffect->file        = data_ov001_02212df0[bgEffect->effect];
    bgEffect->frames      = bgEffect->file->frames;
    bgEffect->paletteData = data_ov001_02212728[bgEffect->effect];
    screen.bg             = bgEffect->unk1E;
    screen.unk2           = bgEffect->unk20;
    screen.unk4           = bgEffect->unk22;
    screen.x              = bgEffect->x;
    screen.y              = bgEffect->y;
    screen.srcX           = 0;
    screen.srcY           = 0;
    screen.width          = bgEffect->file->width;
    screen.height         = bgEffect->file->height;
    /* The original indexes the first screen cell by the argument effect. */
    screen.src       = data_ov001_02224374[effect][0]->data;
    screen.srcWidth  = 0x20;
    screen.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &screen);
    copy.src  = data_ov001_02216a74[bgEffect->effect][0]->data;
    copy.dest = (void *) (data_ov001_02200544[bgEffect->unk1E]() + (bgEffect->unk20 << 5));
    copy.size = data_ov001_02216a74[bgEffect->effect][0]->size;
    queueVramTransfer(&copy);
}

/* Ends a main screen effect in slot: clears its cell from the screen and
 * marks its record unused, then turns the main screen's blending off. */
void endMainBgEffect(u32 slot) {
    struct BgEffect *effect;
    struct ScreenCopy screen;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    effect = &MAIN_BG_EFFECTS[slot];
    if (effect->flags & EFFECT_IN_USE) {
        screen.bg        = 0;
        screen.unk2      = 0;
        screen.unk4      = 0;
        screen.x         = effect->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X);
        screen.y         = effect->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y);
        screen.srcX      = 0;
        screen.srcY      = 0;
        screen.width     = effect->file->width;
        screen.height    = effect->file->height;
        screen.src       = NULL;
        screen.srcWidth  = 0x20;
        screen.srcHeight = 0x20;
        copyMainBgScreenAndFlush((u8 *) &screen);
        func_02030f18(effect, 0, sizeof(struct BgEffect));
    }
    G2_SetBlendAlpha(1, 0x3E, 0x10, 0);
}

/* Ends a sub screen effect in slot on the sub screen. */
void endSubBgEffect(u32 slot) {
    struct BgEffect *effect;
    struct ScreenCopy screen;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    effect = &SUB_BG_EFFECTS[slot];
    if (effect->flags & EFFECT_IN_USE) {
        screen.bg        = 0;
        screen.unk2      = 0;
        screen.unk4      = 0;
        screen.x         = effect->x;
        screen.y         = effect->y;
        screen.srcX      = 0;
        screen.srcY      = 0;
        screen.width     = effect->file->width;
        screen.height    = effect->file->height;
        screen.src       = NULL;
        screen.srcWidth  = 0x20;
        screen.srcHeight = 0x20;
        copySubBgScreenAndFlush((u8 *) &screen);
        func_02030f18(effect, 0, sizeof(struct BgEffect));
    }
    G2S_SetBlendAlpha(1, 0x3E, 0x10, 0);
}

/* Asks a main screen effect in use to end; its task ends it. */
void requestEndMainBgEffect(u32 slot) {
    struct BgEffect *effect;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    effect = &MAIN_BG_EFFECTS[slot];
    if (effect->flags & EFFECT_IN_USE) {
        effect->flags |= EFFECT_ENDING;
    }
}

/* Asks a sub screen effect in use to end; its task ends it. */
void requestEndSubBgEffect(u32 slot) {
    struct BgEffect *effect;

    if (slot >= BG_EFFECT_COUNT) {
        return;
    }
    effect = &SUB_BG_EFFECTS[slot];
    if (effect->flags & EFFECT_IN_USE) {
        effect->flags |= EFFECT_ENDING;
    }
}

/* Ends all the main screen's effects. */
void endAllMainBgEffects(void) {
    s32 slot;

    slot = 0;
    do {
        endMainBgEffect(slot);
        slot++;
    } while (slot < BG_EFFECT_COUNT);
}

/* Ends all the sub screen's effects. */
void endAllSubBgEffects(void) {
    s32 slot;

    slot = 0;
    do {
        endSubBgEffect(slot);
        slot++;
    } while (slot < BG_EFFECT_COUNT);
}

/* The main screen effects task's end: ends its effects and clears the flag 6
 * that initBgEffects sets. */
void freeMainBgEffects(void) {
    endAllMainBgEffects();
    clearSystemSetUp(6);
}

/* The sub screen effects task's end: ends its effects and clears the flag 6
 * that initBgEffects sets. */
void freeSubBgEffects(void) {
    endAllSubBgEffects();
    clearSystemSetUp(6);
}

/* The frame of an effect's "<n>d" file that shows at its unk18 time, or NULL
 * once the list ends. */
/* match depends on the order of the locals: it sets the registers of the
 * frame pointer, index and time. */
struct BgEffectFrame *func_ov001_021fd2f8(struct BgEffect *effect) {
    s16 target;
    u16 index;
    u16 time;
    struct BgEffectFrame *frames;

    target = effect->unk18;
    frames = effect->frames;
    for (index = 0, time = 0;; index++) {
        if (frames[index].duration == 0xFFFF) {
            return NULL;
        }
        time += frames[index].duration;
        if (time >= target) {
            return &frames[index];
        }
    }
}

/* The main screen's effect task: for each effect in use, steps its frame,
 * sets its blend and copies its current cell or characters to the screen,
 * ending it when its loop count runs out. */
void tickMainBgEffects(void) {
    struct VramCopy copy = {0};
    struct ScreenCopy screen;
    s32 i;
    struct BgEffectFrame *frame;
    u8 *base;
    struct BgEffect *effect;

    effect = MAIN_BG_EFFECTS;
    /* match depends on incrementing effect before i. */
    for (i = 0; i < BG_EFFECT_COUNT; effect++, i++) {
        if (!(effect->flags & EFFECT_IN_USE)) {
            continue;
        }
        if (effect->flags & EFFECT_ENDING) {
            endMainBgEffect(effect->slot);
            continue;
        }
        base = (u8 *) data_ov001_02200554[effect->unk1E]();
        effect->unk18++;
        frame = func_ov001_021fd2f8(effect);
        if (frame == NULL) {
            effect->unk1C++;
            effect->unk18 = 0;
            frame         = func_ov001_021fd2f8(effect);
            if (effect->unk1A != 0xFFFF && effect->unk1A == effect->unk1C) {
                requestEndMainBgEffect(effect->slot);
                continue;
            }
        }
        effect->unk14 = frame->cell;
        if (effect->unk14 != effect->unk16) {
            G2_SetBlendAlpha(1, 0x3E, frame->ev1, frame->ev2);
            switch (effect->file->unk2) {
                case 0:
                    screen.bg        = 0;
                    screen.unk2      = effect->unk20;
                    screen.unk4      = effect->unk22;
                    screen.x         = effect->x + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_X);
                    screen.y         = effect->y + (EFFECT_TILE_OFFSET_OFF ? 0 : EFFECT_TILE_OFFSET_Y);
                    screen.srcX      = 0;
                    screen.srcY      = 0;
                    screen.width     = effect->file->width;
                    screen.height    = effect->file->height;
                    screen.src       = effect->screens[effect->unk14]->data;
                    screen.srcWidth  = 0x20;
                    screen.srcHeight = 0x20;
                    copyMainBgScreenAndFlush((u8 *) &screen);
                    break;
                case 1:
                    copy.src  = effect->chars[effect->unk14]->data;
                    copy.dest = (void *) (base + (effect->unk20 << 5));
                    copy.size = effect->chars[effect->unk14]->size;
                    queueVramTransfer(&copy);
                    break;
            }
        }
        effect->unk16 = effect->unk14;
    }
}

/* The same for the sub screen. */
void tickSubBgEffects(void) {
    struct VramCopy copy = {0};
    struct ScreenCopy screen;
    s32 i;
    struct BgEffectFrame *frame;
    u8 *base;
    struct BgEffect *effect;

    effect = SUB_BG_EFFECTS;
    for (i = 0; i < BG_EFFECT_COUNT; i++, effect++) {
        if (!(effect->flags & EFFECT_IN_USE)) {
            continue;
        }
        if (effect->flags & EFFECT_ENDING) {
            endSubBgEffect(effect->slot);
            continue;
        }
        base = (u8 *) data_ov001_02200534[effect->unk1E]();
        effect->unk18++;
        frame = func_ov001_021fd2f8(effect);
        if (frame == NULL) {
            effect->unk1C++;
            effect->unk18 = 0;
            frame         = func_ov001_021fd2f8(effect);
            if (effect->unk1A != 0xFFFF && effect->unk1A == effect->unk1C) {
                requestEndSubBgEffect(effect->slot);
                continue;
            }
        }
        effect->unk14 = frame->cell;
        if (effect->unk14 != effect->unk16) {
            G2S_SetBlendAlpha(1, 0x3E, frame->ev1, frame->ev2);
            switch (effect->file->unk2) {
                case 0:
                    screen.bg        = 0;
                    screen.unk2      = effect->unk20;
                    screen.unk4      = effect->unk22;
                    screen.x         = effect->x;
                    screen.y         = effect->y;
                    screen.srcX      = 0;
                    screen.srcY      = 0;
                    screen.width     = effect->file->width;
                    screen.height    = effect->file->height;
                    screen.src       = effect->screens[effect->unk14]->data;
                    screen.srcWidth  = 0x20;
                    screen.srcHeight = 0x20;
                    copySubBgScreenAndFlush((u8 *) &screen);
                    break;
                case 1:
                    copy.src  = effect->chars[effect->unk14]->data;
                    copy.dest = (void *) (base + (effect->unk20 << 5));
                    copy.size = effect->chars[effect->unk14]->size;
                    queueVramTransfer(&copy);
                    break;
            }
        }
        effect->unk16 = effect->unk14;
    }
}

/* Whether a main screen effect is over; BG_EFFECT_COUNT stands for no effect. */
u8 isMainBgEffectDone(s32 slot) {
    if (slot == BG_EFFECT_COUNT) {
        return 1;
    }
    return !(MAIN_BG_EFFECTS[slot].flags & EFFECT_IN_USE);
}

/* Whether a sub screen effect is over; BG_EFFECT_COUNT stands for no effect. */
u8 isSubBgEffectDone(s32 slot) {
    if (slot == BG_EFFECT_COUNT) {
        return 1;
    }
    return !(SUB_BG_EFFECTS[slot].flags & EFFECT_IN_USE);
}

/* Sets the offset, in tiles, by which the main screen's effects and list
 * sprites are drawn. */
void setEffectTileOffset(s16 x, s16 y) {
    EFFECT_TILE_OFFSET_X = x;
    EFFECT_TILE_OFFSET_Y = y;
}

/* Draws the main screen's effects and list sprites at the tile offset. */
void enableEffectTileOffset(void) {
    EFFECT_TILE_OFFSET_OFF = 0;
}

/* Draws the main screen's effects and list sprites without the tile offset. */
void disableEffectTileOffset(void) {
    EFFECT_TILE_OFFSET_OFF = 1;
}

/* Clears both screens' battle character records, order lists, file
 * caches and user counts, the tile pools, VRAM and placing tasks, and marks
 * the characters set up. */
void clearBattleChrState(void) {
    s32 i;

    CLEAR(MAIN_BATTLE_CHRS, sizeof(MAIN_BATTLE_CHRS));
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        MAIN_BATTLE_CHR_ORDER[i] = &MAIN_BATTLE_CHRS[i];
    }
    CLEAR(SUB_BATTLE_CHRS, sizeof(SUB_BATTLE_CHRS));
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        SUB_BATTLE_CHR_ORDER[i] = &SUB_BATTLE_CHRS[i];
    }
    CLEAR(BTCHR_C_FILES, sizeof(BTCHR_C_FILES));
    CLEAR(BTCHR_P_FILES, sizeof(BTCHR_P_FILES));
    CLEAR(data_ov001_022098d4, sizeof(data_ov001_022098d4));
    CLEAR(data_ov001_0220b2e4, sizeof(data_ov001_0220b2e4));
    CLEAR(BTCHR_CHAR_DATA, sizeof(BTCHR_CHAR_DATA));
    CLEAR(BTCHR_PALETTES, sizeof(BTCHR_PALETTES));
    CLEAR(data_ov001_0220b73c, sizeof(data_ov001_0220b73c));
    CLEAR(data_ov001_0220ae8c, sizeof(data_ov001_0220ae8c));
    CLEAR(data_ov001_0220bfec, sizeof(data_ov001_0220bfec));
    func_02030f18(MAIN_BATTLE_CHR_RELOAD, 0, sizeof(MAIN_BATTLE_CHR_RELOAD));
    func_02030f18(SUB_BATTLE_CHR_RELOAD, 0, sizeof(SUB_BATTLE_CHR_RELOAD));
    func_02030f18(BTCHR_C_USERS, 0, sizeof(BTCHR_C_USERS));
    func_02030f18(BTCHR_P_USERS, 0, sizeof(BTCHR_P_USERS));
    func_02030f18(data_ov001_022093d4, 0, sizeof(data_ov001_022093d4));
    func_02030f18(data_ov001_022091a4, 0, sizeof(data_ov001_022091a4));
    CLEAR(BTCHR_A_FILES, sizeof(BTCHR_A_FILES));
    func_02030f18(BTCHR_A_USERS, 0, sizeof(BTCHR_A_USERS));
    CLEAR(MAIN_BATTLE_CHR_PLACE_TASKS, sizeof(MAIN_BATTLE_CHR_PLACE_TASKS));
    CLEAR(SUB_BATTLE_CHR_PLACE_TASKS, sizeof(SUB_BATTLE_CHR_PLACE_TASKS));
    data_ov001_02208ce0        = 1;
    MAIN_BATTLE_CHR_TILES_USED = 0;
    SUB_BATTLE_CHR_TILES_USED  = 0;
    MAIN_BATTLE_CHR_VRAM       = 0;
    SUB_BATTLE_CHR_VRAM        = 0;
}

/* Starts the main screen's characters: clears the state of both screens,
 * starts the draw task, reserves sprite VRAM (BATTLE_CHR_POOL_TILES for a size
 * of 0) and creates the sprites 0x80 to 0x82. */
void initMainBattleChrs(s32 size) {
    struct Task *task;

    clearBattleChrState();
    task        = createTask(tickMainBattleChrs, BATTLE_CHR_TASK_PRIORITY);
    task->onEnd = NULL;
    if (size == 0) {
        MAIN_BATTLE_CHR_VRAM = allocMainVram(4, BATTLE_CHR_POOL_TILES);
    } else {
        MAIN_BATTLE_CHR_VRAM = allocMainVram(4, size);
    }
    createMainSpriteAt(0, 0x130, 0xC0, 0xF, 0, 0x80);
    createMainSpriteAt(1, 0x130, 0xC0, 0xF, 0, 0x81);
    createMainSpriteAt(2, 0x130, 0xC0, 0xF, 0, 0x82);
}

/* The same for the sub screen's characters. */
void initSubBattleChrs(s32 size) {
    struct Task *task;

    clearBattleChrState();
    task        = createTask(tickSubBattleChrs, BATTLE_CHR_TASK_PRIORITY);
    task->onEnd = NULL;
    if (size == 0) {
        SUB_BATTLE_CHR_VRAM = allocSubVram(4, BATTLE_CHR_POOL_TILES);
    } else {
        SUB_BATTLE_CHR_VRAM = allocSubVram(4, size);
    }
    createSubSpriteAt(0, 0x130, 0xC0, 0xF, 0, 0x80);
    createSubSpriteAt(1, 0x130, 0xC0, 0xF, 0, 0x81);
    createSubSpriteAt(2, 0x130, 0xC0, 0xF, 0, 0x82);
}

/* Overlay 1's data object sections, in mwccarm's section order. */
u8 EFFECT_TILE_OFFSET_OFF;
s16 EFFECT_TILE_OFFSET_Y;
s16 EFFECT_TILE_OFFSET_X;
struct Task *MAIN_BG_EFFECT_TASK;
struct Task *SUB_BG_EFFECT_TASK;
s8 data_ov001_02211c14[BG_EFFECT_FILE_COUNT];
s8 data_ov001_02211b38[BG_EFFECT_FILE_COUNT];
s16 data_ov001_02212574[BG_EFFECT_FILE_COUNT];
s16 data_ov001_022123c0[BG_EFFECT_FILE_COUNT];
u16 MAIN_BG_EFFECT_PALETTES[BG_EFFECT_FILE_COUNT];
u16 SUB_BG_EFFECT_PALETTES[BG_EFFECT_FILE_COUNT];
s16 BG_EFFECT_CHAR_USERS[BG_EFFECT_FILE_COUNT];
s16 BG_EFFECT_PALETTE_USERS[BG_EFFECT_FILE_COUNT];
void *data_ov001_02212a8c[BG_EFFECT_FILE_COUNT];
struct NNSG2dPaletteData *data_ov001_02212728[BG_EFFECT_FILE_COUNT];
struct BgEffectFile *data_ov001_02212df0[BG_EFFECT_FILE_COUNT];
s16 MAIN_BG_EFFECT_VRAM[BG_EFFECT_FILE_COUNT][8];
s16 SUB_BG_EFFECT_VRAM[BG_EFFECT_FILE_COUNT][8];
struct BgEffect SUB_BG_EFFECTS[BG_EFFECT_COUNT];
struct BgEffect MAIN_BG_EFFECTS[BG_EFFECT_COUNT];
void *data_ov001_0221a0b4[BG_EFFECT_FILE_COUNT][16];
struct CharacterData *data_ov001_02216a74[BG_EFFECT_FILE_COUNT][16];
struct ScreenData *data_ov001_02224374[BG_EFFECT_FILE_COUNT][32];
void *data_ov001_0221d6f4[BG_EFFECT_FILE_COUNT][32];

char data_ov001_02201328[] = "%d.l";
char data_ov001_02201330[] = "/dat/btchr/";
