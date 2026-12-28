#include "battle/characters/chr.h"
#include "battle/battle_mode/battle_map.h"
#include "battle/battle_mode/data.h"
#include "battle/characters/chr_draw.h"
#include "battle/characters/data.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/gfx/gfx_files.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"

/* The same for the main screen. */
void placeMainBattleChr(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite) {
    struct BattleChr *chrPtr;
    struct Sprite *sprite;
    s32 value;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chrPtr = &MAIN_BATTLE_CHRS[slot];
    if (!(chrPtr->flags & BATTLE_CHR_IN_USE) || chrPtr->chr != chr) {
        removeMainBattleChr(slot);
        chrPtr->chr = chr;
        chrPtr->seq = 0;
        chrPtr->flags |= BATTLE_CHR_IN_USE | BATTLE_CHR_HIDDEN;
        loadBattleChrChars(chr);
        loadBattleChrAnim(chr);
        loadBattleChrCellAnim(chr);
        loadMainBattleChrPalette(chr, palette);
        chrPtr->tileOffset =
            allocMainBattleChrTiles(((struct BtchrAnim *) BTCHR_A_FILES[BATTLE_CHR_FILES[chrPtr->chr].aFile])->size >> 1);
        if (chrPtr->tileOffset == BATTLE_CHR_NO_TILES) {
            removeMainBattleChr(slot);
            return;
        }
    }
    chrPtr->slot     = slot;
    chrPtr->priority = 2;
    if (x == -1 && y == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y - 0x60;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y - 0x60;
        } else {
            chrPtr->x = 0;
            chrPtr->y = 0;
        }
    } else if (y == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y - 0x60;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y - 0x60;
        } else {
            chrPtr->x = x;
            chrPtr->y = 0;
        }
    } else if (x == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            chrPtr->y = y;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            chrPtr->y = y;
        } else {
            chrPtr->x = 0;
            chrPtr->y = y;
        }
    } else {
        chrPtr->x = x;
        chrPtr->y = y - 0x60;
    }
    if (unk2E) {
        chrPtr->time = 0;
    } else {
        chrPtr->time = slot * 3;
    }
    chrPtr->loops       = 0;
    chrPtr->loopLimit   = -1;
    chrPtr->animDone    = 0;
    chrPtr->chrData     = BTCHR_CHAR_DATA[BATTLE_CHR_FILES[chrPtr->chr].cFile];
    chrPtr->anim        = (struct BtchrAnim *) BTCHR_A_FILES[BATTLE_CHR_FILES[chrPtr->chr].aFile];
    chrPtr->frames      = chrPtr->anim->frames;
    chrPtr->unk18       = chrPtr->anim->unk4;
    chrPtr->unk1A       = chrPtr->anim->unk6;
    chrPtr->unk1C       = chrPtr->anim->unk8;
    chrPtr->unk1E       = chrPtr->anim->unkA;
    chrPtr->place       = place;
    chrPtr->unk48       = data_ov001_0220b73c[BATTLE_CHR_FILES[chrPtr->chr].lFile];
    chrPtr->paletteData = BTCHR_PALETTES[BATTLE_CHR_FILES[chrPtr->chr].pFile];
    chrPtr->unk4C       = &data_ov001_0220bfec[BATTLE_CHR_FILES[chrPtr->chr].nFile];
    chrPtr->unk50       = data_ov001_0220ae8c[BATTLE_CHR_FILES[chrPtr->chr].nFile];
    /* engine/data.h keeps the character data's unk8 as bytes; the loader reads
     * the word at 0x8. */
    value = *(s32 *) chrPtr->chrData->unk8;
    switch (value) {
        case 0x10:
            chrPtr->unk40 = 0x20;
            break;
        case 0x100010:
            chrPtr->unk40 = 0x40;
            break;
        case 0x200010:
            chrPtr->unk40 = 0x80;
            break;
        case 0x300010:
            chrPtr->unk40 = 0x100;
            break;
    }
    chrPtr->sprite = BATTLE_CHR_NO_SPRITE;
    if (withSprite) {
        chrPtr->sprite = 0x7f - slot;
        createMainSpriteAt(chrPtr->anim->unk2, 0, 0, 0xF, 0, chrPtr->sprite);
        sprite        = getMainSprite(chrPtr->sprite);
        sprite->unk1C = 2;
        sprite->unk1D = 9;
    }
    chrPtr->cell     = getBattleChrCell(chrPtr);
    chrPtr->prevCell = -1;
    chrPtr->frame    = 0;
    chrPtr->palette  = palette;
}

/* Puts a character in a slot of the sub screen: loads its files, takes its
 * tiles, sets its position by x, y (-1 stands for the map's place table),
 * and makes its sprite unless withSprite is 0. */
void placeSubBattleChr(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite) {
    struct BattleChr *chrPtr;
    struct Sprite *sprite;
    s32 value;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chrPtr = &SUB_BATTLE_CHRS[slot];
    if (!(chrPtr->flags & BATTLE_CHR_IN_USE) || chrPtr->chr != chr) {
        removeSubBattleChr(slot);
        chrPtr->chr = chr;
        chrPtr->seq = 0;
        chrPtr->flags |= BATTLE_CHR_IN_USE | BATTLE_CHR_HIDDEN;
        loadBattleChrChars(chr);
        loadBattleChrAnim(chr);
        loadBattleChrCellAnim(chr);
        loadSubBattleChrPalette(chr, palette);
        chrPtr->tileOffset =
            allocSubBattleChrTiles(((struct BtchrAnim *) BTCHR_A_FILES[BATTLE_CHR_FILES[chrPtr->chr].aFile])->size >> 1);
        if (chrPtr->tileOffset == BATTLE_CHR_NO_TILES) {
            removeSubBattleChr(slot);
            return;
        }
    }
    chrPtr->slot     = slot;
    chrPtr->priority = 2;
    if (x == -1 && y == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y - 0x60;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y - 0x60;
        } else {
            chrPtr->x = 0;
            chrPtr->y = 0;
        }
    } else if (y == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].y - 0x60;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = x;
            chrPtr->y = ((struct BattleChrPos *) data_021ab868[0].anim)[place].y - 0x60;
        } else {
            chrPtr->x = x;
            chrPtr->y = 0;
        }
    } else if (x == -1) {
        if (data_021ab8e8[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab8e8[0].anim)[place].x;
            chrPtr->y = y;
        } else if (data_021ab868[0].anim != NULL) {
            chrPtr->x = ((struct BattleChrPos *) data_021ab868[0].anim)[place].x;
            chrPtr->y = y;
        } else {
            chrPtr->x = 0;
            chrPtr->y = y;
        }
    } else {
        chrPtr->x = x;
        chrPtr->y = y - 0x60;
    }
    if (unk2E) {
        chrPtr->time = 0;
    } else {
        chrPtr->time = slot * 3;
    }
    chrPtr->loops       = 0;
    chrPtr->loopLimit   = -1;
    chrPtr->animDone    = 0;
    chrPtr->chrData     = BTCHR_CHAR_DATA[BATTLE_CHR_FILES[chrPtr->chr].cFile];
    chrPtr->anim        = (struct BtchrAnim *) BTCHR_A_FILES[BATTLE_CHR_FILES[chrPtr->chr].aFile];
    chrPtr->frames      = chrPtr->anim->frames;
    chrPtr->unk18       = chrPtr->anim->unk4;
    chrPtr->unk1A       = chrPtr->anim->unk6;
    chrPtr->unk1C       = chrPtr->anim->unk8;
    chrPtr->unk1E       = chrPtr->anim->unkA;
    chrPtr->place       = place;
    chrPtr->unk48       = data_ov001_0220b73c[BATTLE_CHR_FILES[chrPtr->chr].lFile];
    chrPtr->paletteData = BTCHR_PALETTES[BATTLE_CHR_FILES[chrPtr->chr].pFile];
    chrPtr->unk4C       = &data_ov001_0220bfec[BATTLE_CHR_FILES[chrPtr->chr].nFile];
    chrPtr->unk50       = data_ov001_0220ae8c[BATTLE_CHR_FILES[chrPtr->chr].nFile];
    /* engine/data.h keeps the character data's unk8 as bytes; the loader reads
     * the word at 0x8. */
    value = *(s32 *) chrPtr->chrData->unk8;
    switch (value) {
        case 0x10:
            chrPtr->unk40 = 0x20;
            break;
        case 0x100010:
            chrPtr->unk40 = 0x40;
            break;
        case 0x200010:
            chrPtr->unk40 = 0x80;
            break;
        case 0x300010:
            chrPtr->unk40 = 0x100;
            break;
    }
    chrPtr->sprite = BATTLE_CHR_NO_SPRITE;
    if (withSprite) {
        chrPtr->sprite = 0x7f - slot;
        createSubSpriteAt(chrPtr->anim->unk2, 0, 0, 0xF, 0, chrPtr->sprite);
        sprite        = getSubSprite(chrPtr->sprite);
        sprite->unk1C = 2;
        sprite->unk1D = 9;
    }
    chrPtr->cell     = getBattleChrCell(chrPtr);
    chrPtr->prevCell = -1;
    chrPtr->frame    = 0;
    chrPtr->palette  = palette;
}

/* Puts a character in a slot of the main screen after delay frames, by
 * placeMainBattleChr, and shows it. A different character in the slot is
 * removed at once. */
void startMainBattleChrPlaceTask(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite, s32 delay,
                                 u16 priority) {
    struct BattleChr *placed;
    struct ChrPlaceTask *task;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    if (MAIN_BATTLE_CHR_PLACE_TASKS[slot] != NULL) {
        endTask(MAIN_BATTLE_CHR_PLACE_TASKS[slot]);
        MAIN_BATTLE_CHR_PLACE_TASKS[slot] = NULL;
    }
    placed = &MAIN_BATTLE_CHRS[slot];
    if (!(placed->flags & BATTLE_CHR_IN_USE) || placed->chr != chr) {
        removeMainBattleChr(slot);
    }
    task                              = createTask(tickMainBattleChrPlaceTask, priority);
    task->task.onEnd                  = NULL;
    MAIN_BATTLE_CHR_PLACE_TASKS[slot] = task;
    task->state                       = CHR_PLACE_TASK_NEW;
    task->timer                       = 0;
    task->chr                         = chr;
    task->x                           = x;
    task->y                           = y;
    task->palette                     = palette;
    task->slot                        = slot;
    task->place                       = place;
    task->unk2E                       = unk2E;
    task->withSprite                  = withSprite;
    task->delay                       = delay;
}

/* The same on the sub screen, by placeSubBattleChr, showing the character
 * only if show is set. */
void startSubBattleChrPlaceTask(u16 chr, s16 x, s16 y, u16 palette, u32 slot, u16 place, u8 unk2E, u8 withSprite, s32 delay,
                                u16 priority, u8 show) {
    struct BattleChr *placed;
    struct ChrPlaceTask *task;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    if (SUB_BATTLE_CHR_PLACE_TASKS[slot] != NULL) {
        endTask(SUB_BATTLE_CHR_PLACE_TASKS[slot]);
        SUB_BATTLE_CHR_PLACE_TASKS[slot] = NULL;
    }
    placed = &SUB_BATTLE_CHRS[slot];
    if (!(placed->flags & BATTLE_CHR_IN_USE) || placed->chr != chr) {
        removeSubBattleChr(slot);
    }
    task                             = createTask(tickSubBattleChrPlaceTask, priority);
    task->task.onEnd                 = NULL;
    SUB_BATTLE_CHR_PLACE_TASKS[slot] = task;
    task->state                      = CHR_PLACE_TASK_NEW;
    task->timer                      = 0;
    task->chr                        = chr;
    task->x                          = x;
    task->y                          = y;
    task->palette                    = palette;
    task->slot                       = slot;
    task->place                      = place;
    task->unk2E                      = unk2E;
    task->withSprite                 = withSprite;
    task->delay                      = delay;
    task->show                       = show;
}

/* The main screen's placing task: waits its delay, places and shows the
 * character, then ends itself. */
void tickMainBattleChrPlaceTask(void) {
    struct ChrPlaceTask *task;

    task = (struct ChrPlaceTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            task->timer++;
            if (task->delay > task->timer) {
                break;
            }
            task->timer = 0;
            task->state++;
            break;
        case 1:
            placeMainBattleChr(task->chr, task->x, task->y, task->palette, task->slot, task->place, task->unk2E,
                               task->withSprite);
            clearMainBattleChrFlags(task->slot, BATTLE_CHR_HIDDEN);
            task->state++;
            break;
        case 2:
            endTask(MAIN_BATTLE_CHR_PLACE_TASKS[task->slot]);
            MAIN_BATTLE_CHR_PLACE_TASKS[task->slot] = NULL;
            break;
        case CHR_PLACE_TASK_NEW:
            task->state = 0;
            break;
    }
}

/* The sub screen's placing task: waits its delay, places the character, shows
 * it if asked, then ends itself. */
void tickSubBattleChrPlaceTask(void) {
    struct ChrPlaceTask *task;

    task = (struct ChrPlaceTask *) getCurrentTask();
    switch (task->state) {
        case 0:
            task->timer++;
            if (task->delay > task->timer) {
                break;
            }
            task->timer = 0;
            task->state++;
            break;
        case 1:
            placeSubBattleChr(task->chr, task->x, task->y, task->palette, task->slot, task->place, task->unk2E,
                              task->withSprite);
            if (task->show) {
                clearSubBattleChrFlags(task->slot, BATTLE_CHR_HIDDEN);
            }
            task->state++;
            break;
        case 2:
            endTask(SUB_BATTLE_CHR_PLACE_TASKS[task->slot]);
            SUB_BATTLE_CHR_PLACE_TASKS[task->slot] = NULL;
            break;
        case CHR_PLACE_TASK_NEW:
            task->state = 0;
            break;
    }
}

/* Removes all the main screen's characters. */
void removeAllMainBattleChrs(void) {
    s32 slot;

    slot = 0;
    do {
        removeMainBattleChr(slot);
        slot++;
    } while (slot < BATTLE_CHR_COUNT);
}

/* Removes all the sub screen's characters. */
void removeAllSubBattleChrs(void) {
    s32 slot;

    slot = 0;
    do {
        removeSubBattleChr(slot);
        slot++;
    } while (slot < BATTLE_CHR_COUNT);
}

/* Takes the tiles of the main screen's characters above offset again, once a
 * character below them has given its own back, and marks them to be loaded
 * again. */
void reallocMainBattleChrTiles(u32 offset) {
    s32 i;
    struct BattleChr *chr;
    u8 *reload;

    chr    = MAIN_BATTLE_CHRS;
    reload = MAIN_BATTLE_CHR_RELOAD;
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        if ((chr->flags & BATTLE_CHR_IN_USE) && chr->tileOffset > offset) {
            chr->tileOffset = allocMainBattleChrTiles(chr->anim->size >> 1);
            *reload         = 1;
        }
        chr++;
        reload++;
    }
}

/* The same for the sub screen's characters. */
void reallocSubBattleChrTiles(u32 offset) {
    s32 i;
    struct BattleChr *chr;
    u8 *reload;

    chr    = SUB_BATTLE_CHRS;
    reload = SUB_BATTLE_CHR_RELOAD;
    for (i = 0; i < BATTLE_CHR_COUNT; i++) {
        if ((chr->flags & BATTLE_CHR_IN_USE) && chr->tileOffset > offset) {
            chr->tileOffset = allocSubBattleChrTiles(chr->anim->size >> 1);
            *reload         = 1;
        }
        chr++;
        reload++;
    }
}

/* Ends the characters of both screens: their draw tasks, their sprite VRAM and
 * the sprites 0x80 to 0x82. */
void endBattleChrs(void) {
    endTasksOfPriority(BATTLE_CHR_TASK_PRIORITY);
    popMainVramToMark(4, 1);
    popSubVramToMark(4, 1);
    MAIN_BATTLE_CHR_VRAM = 0;
    SUB_BATTLE_CHR_VRAM  = 0;
    freeSubSprite(0x80);
    freeSubSprite(0x81);
    freeSubSprite(0x82);
    freeMainSprite(0x80);
    freeMainSprite(0x81);
    freeMainSprite(0x82);
}

/* Removes a main screen character: gives back its tiles, its files and its
 * sprite. */
void removeMainBattleChr(u32 slot) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &MAIN_BATTLE_CHRS[slot];
    if (!(chr->flags & BATTLE_CHR_IN_USE)) {
        return;
    }
    if (chr->tileOffset != BATTLE_CHR_NO_TILES) {
        freeMainBattleChrTiles(chr->tileOffset);
    }
    reallocMainBattleChrTiles(chr->tileOffset);
    freeBattleChrFiles(chr->chr);
    freeMainSprite(chr->sprite);
    memset(chr, 0, sizeof(struct BattleChr));
}

/* Removes a sub screen character: gives back its tiles, its files and its
 * sprite. */
void removeSubBattleChr(u32 slot) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &SUB_BATTLE_CHRS[slot];
    if (!(chr->flags & BATTLE_CHR_IN_USE)) {
        return;
    }
    if (chr->tileOffset != BATTLE_CHR_NO_TILES) {
        freeSubBattleChrTiles(chr->tileOffset);
    }
    reallocSubBattleChrTiles(chr->tileOffset);
    freeBattleChrFiles(chr->chr);
    freeSubSprite(chr->sprite);
    memset(chr, 0, sizeof(struct BattleChr));
}

/* Loads a character's "%d.c" file, its characters, unless it is in, and counts
 * one more user. */
void loadBattleChrChars(s32 chr) {
    char name[8];
    char path[64];
    u16 file;

    file = BATTLE_CHR_FILES[chr].cFile;
    if (BTCHR_CHAR_DATA[file] == NULL && BTCHR_C_USERS[file] == 0) {
        OS_SPrintf(name, data_ov001_02201364, file);
        joinPath(path, data_ov001_0220136c, name);
        loadCompressedGfxAtFront(&BTCHR_C_FILES[file], path);
        NNS_G2dGetUnpackedCharacterData(BTCHR_C_FILES[file], &BTCHR_CHAR_DATA[file]);
    }
    BTCHR_C_USERS[file]++;
}

/* Loads a character's "%d.a" file, its sequences, unless it is in, and counts
 * one more user. */
void loadBattleChrAnim(s32 chr) {
    char name[8];
    char path[64];
    u16 file;

    file = BATTLE_CHR_FILES[chr].aFile;
    if (BTCHR_A_FILES[file] == NULL && BTCHR_A_USERS[file] == 0) {
        OS_SPrintf(name, data_ov001_02201350, file);
        joinPath(path, data_ov001_02201358, name);
        loadCompressedGfxAtFront(&BTCHR_A_FILES[file], path);
    }
    BTCHR_A_USERS[file]++;
}

/* Loads a character's "%d.l" and "%d.n" files unless they are in, counting one
 * more user of each, and sets the cell animation up for the character. */
void loadBattleChrCellAnim(s32 chr) {
    char name[8];
    char path[68];
    u16 lFile;
    u16 nFile;

    lFile = BATTLE_CHR_FILES[chr].lFile;
    nFile = BATTLE_CHR_FILES[chr].nFile;
    if (data_ov001_0220b73c[lFile] == NULL && data_ov001_022093d4[lFile] == 0) {
        OS_SPrintf(name, data_ov001_02201328, lFile);
        joinPath(path, data_ov001_02201330, name);
        loadCompressedGfxAtFront(&data_ov001_022098d4[lFile], path);
        NNS_G2dGetUnpackedCellBank(data_ov001_022098d4[lFile], &data_ov001_0220b73c[lFile]);
    }
    data_ov001_022093d4[lFile]++;
    if (data_ov001_0220ae8c[nFile] == NULL && data_ov001_022091a4[nFile] == 0) {
        OS_SPrintf(name, data_ov001_0220133c, nFile);
        joinPath(path, data_ov001_02201344, name);
        loadCompressedGfxAtFront(&data_ov001_0220b2e4[nFile], path);
        NNS_G2dGetUnpackedAnimBank(data_ov001_0220b2e4[nFile], &data_ov001_0220ae8c[nFile]);
        NNS_G2dInitCellAnimation(&data_ov001_0220bfec[nFile], data_ov001_0220ae8c[nFile]->entries, data_ov001_0220b73c[lFile]);
    }
    data_ov001_022091a4[nFile]++;
}

/* Loads a character's "%d.p" file unless it is in, counts one more user, and
 * copies its 256 colours to the main screen's sprite palette. */
void loadMainBattleChrPalette(s32 chr, s32 palette) {
    char name[8];
    char path[68];
    u16 file;

    file = BATTLE_CHR_FILES[chr].pFile;
    if (BTCHR_PALETTES[file] == NULL && BTCHR_P_USERS[file] == 0) {
        OS_SPrintf(name, data_ov001_02201314, file);
        joinPath(path, data_ov001_0220131c, name);
        loadCompressedGfxAtFront(&BTCHR_P_FILES[file], path);
        NNS_G2dGetUnpackedPaletteData(BTCHR_P_FILES[file], &BTCHR_PALETTES[file]);
    }
    loadMainPalette((u16) ((palette << 8) + 0xA00), 0x100, (s32) BTCHR_PALETTES[file]->pRawData);
    BTCHR_P_USERS[file]++;
}

/* The same for the sub screen's sprite palette. */
void loadSubBattleChrPalette(s32 chr, s32 palette) {
    char name[8];
    char path[68];
    u16 file;

    file = BATTLE_CHR_FILES[chr].pFile;
    if (BTCHR_PALETTES[file] == NULL && BTCHR_P_USERS[file] == 0) {
        OS_SPrintf(name, data_ov001_02201300, file);
        joinPath(path, data_ov001_02201308, name);
        loadCompressedGfxAtFront(&BTCHR_P_FILES[file], path);
        NNS_G2dGetUnpackedPaletteData(BTCHR_P_FILES[file], &BTCHR_PALETTES[file]);
    }
    loadSubPalette((u16) ((palette << 8) + 0xA00), 0x100, (s32) BTCHR_PALETTES[file]->pRawData);
    BTCHR_P_USERS[file]++;
}

/* Releases a character's character, layout, screen, animation and palette files: counts each one's
 * users down and frees it when the last user goes. */
void freeBattleChrFiles(s32 chr) {
    /* match depends on the declaration order: it sets the file ids' registers. */
    u16 cFile;
    u16 aFile;
    u16 lFile;
    u16 nFile;
    u16 pFile;

    cFile = BATTLE_CHR_FILES[chr].cFile;
    lFile = BATTLE_CHR_FILES[chr].lFile;
    nFile = BATTLE_CHR_FILES[chr].nFile;
    aFile = BATTLE_CHR_FILES[chr].aFile;
    pFile = BATTLE_CHR_FILES[chr].pFile;
    BTCHR_C_USERS[cFile]--;
    if (BTCHR_C_USERS[cFile] <= 0) {
        BTCHR_C_USERS[cFile] = 0;
        if (BTCHR_C_FILES[cFile] != NULL) {
            heapFree(BTCHR_C_FILES[cFile]);
            BTCHR_C_FILES[cFile]   = NULL;
            BTCHR_CHAR_DATA[cFile] = NULL;
        }
    }
    data_ov001_022093d4[lFile]--;
    if (data_ov001_022093d4[lFile] <= 0) {
        data_ov001_022093d4[lFile] = 0;
        if (data_ov001_022098d4[lFile] != NULL) {
            heapFree(data_ov001_022098d4[lFile]);
            data_ov001_022098d4[lFile] = NULL;
            data_ov001_0220b73c[lFile] = NULL;
        }
    }
    data_ov001_022091a4[nFile]--;
    if (data_ov001_022091a4[nFile] <= 0) {
        data_ov001_022091a4[nFile] = 0;
        if (data_ov001_0220b2e4[nFile] != NULL) {
            heapFree(data_ov001_0220b2e4[nFile]);
            data_ov001_0220b2e4[nFile] = NULL;
            data_ov001_0220ae8c[nFile] = NULL;
        }
    }
    BTCHR_A_USERS[aFile]--;
    if (BTCHR_A_USERS[aFile] <= 0) {
        BTCHR_A_USERS[aFile] = 0;
        if (BTCHR_A_FILES[aFile] != NULL) {
            heapFree(BTCHR_A_FILES[aFile]);
            BTCHR_A_FILES[aFile] = NULL;
        }
    }
    BTCHR_P_USERS[pFile]--;
    if (BTCHR_P_USERS[pFile] <= 0) {
        BTCHR_P_USERS[pFile] = 0;
        if (BTCHR_P_FILES[pFile] != NULL) {
            heapFree(BTCHR_P_FILES[pFile]);
            BTCHR_P_FILES[pFile]  = NULL;
            BTCHR_PALETTES[pFile] = NULL;
        }
    }
}

/* Sets flags of a main screen character in use. */
void setMainBattleChrFlags(u32 slot, s32 flags) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &MAIN_BATTLE_CHRS[slot];
    if (chr->flags & BATTLE_CHR_IN_USE) {
        chr->flags |= flags;
    }
}

/* Sets flags of a sub screen character in use. */
void setSubBattleChrFlags(u32 slot, s32 flags) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &SUB_BATTLE_CHRS[slot];
    if (chr->flags & BATTLE_CHR_IN_USE) {
        chr->flags |= flags;
    }
}

/* Clears flags of a main screen character in use. */
void clearMainBattleChrFlags(u32 slot, s32 flags) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &MAIN_BATTLE_CHRS[slot];
    if (chr->flags & BATTLE_CHR_IN_USE) {
        chr->flags &= ~flags;
    }
}

/* Clears flags of a sub screen character in use. */
void clearSubBattleChrFlags(u32 slot, s32 flags) {
    struct BattleChr *chr;

    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    chr = &SUB_BATTLE_CHRS[slot];
    if (chr->flags & BATTLE_CHR_IN_USE) {
        chr->flags &= ~flags;
    }
}

/* Returns a main screen character, NULL when its slot is empty or past the
 * last. */
void *getMainBattleChr(u32 slot) {
    if (slot >= BATTLE_CHR_COUNT) {
        return NULL;
    }
    if (MAIN_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE) {
        return &MAIN_BATTLE_CHRS[slot];
    }
    return NULL;
}

/* Returns a sub screen character, NULL when its slot is empty or past the
 * last. */
void *getSubBattleChr(u32 slot) {
    if (slot >= BATTLE_CHR_COUNT) {
        return NULL;
    }
    if (SUB_BATTLE_CHRS[slot].flags & BATTLE_CHR_IN_USE) {
        return &SUB_BATTLE_CHRS[slot];
    }
    return NULL;
}

/* Starts a main screen character's sequence seq over, to play loopLimit times. */
void playMainBattleChrSeq(u32 slot, s16 seq, s16 loopLimit) {
    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    MAIN_BATTLE_CHRS[slot].seq       = seq;
    MAIN_BATTLE_CHRS[slot].time      = 0;
    MAIN_BATTLE_CHRS[slot].loopLimit = loopLimit;
    MAIN_BATTLE_CHRS[slot].loops     = 0;
    MAIN_BATTLE_CHRS[slot].animDone  = 0;
}

/* Starts a sub screen character's sequence seq over, to play loopLimit times. */
void playSubBattleChrSeq(u32 slot, s16 seq, s16 loopLimit) {
    if (slot >= BATTLE_CHR_COUNT) {
        return;
    }
    SUB_BATTLE_CHRS[slot].seq       = seq;
    SUB_BATTLE_CHRS[slot].time      = 0;
    SUB_BATTLE_CHRS[slot].loopLimit = loopLimit;
    SUB_BATTLE_CHRS[slot].loops     = 0;
    SUB_BATTLE_CHRS[slot].animDone  = 0;
}

/* Moves frames past seq sequences. */
void skipBattleChrSeqs(struct BtchrFrame **frames, u16 seq) {
    u16 n;

    if (seq == 0) {
        return;
    }
    for (n = 0;; (*frames)++) {
        if (n == seq) {
            return;
        }
        if ((*frames)->duration == BTCHR_SEQ_END) {
            n++;
        }
    }
}

/* The cell a character's sequence shows at its time, keeping the frame it is
 * at, or -1 once the time is past the sequence. */
s16 getBattleChrCell(struct BattleChr *chr) {
    struct BtchrFrame *frames;
    s16 time;
    u16 frame;
    u16 end;

    frames = chr->frames;
    time   = chr->time;
    skipBattleChrSeqs(&frames, chr->seq);
    for (frame = 0, end = 0;; frame++) {
        if (frames[frame].duration == BTCHR_SEQ_END) {
            return -1;
        }
        end += frames[frame].duration;
        if (end >= time) {
            chr->frame = frame;
            return frames[frame].cell;
        }
    }
}

/* Overlay 1's data object sections, in mwccarm's section order. */
s8 data_ov001_022093d4[BATTLE_CHR_FILE_COUNT];
s8 data_ov001_022091a4[BATTLE_CHR_FILE_COUNT];
s8 BTCHR_P_USERS[BATTLE_CHR_FILE_COUNT];
s8 BTCHR_A_USERS[BATTLE_CHR_FILE_COUNT];
s8 BTCHR_C_USERS[BATTLE_CHR_FILE_COUNT];
u8 SUB_BATTLE_CHR_RELOAD[BATTLE_CHR_FILE_COUNT];
u8 MAIN_BATTLE_CHR_RELOAD[BATTLE_CHR_FILE_COUNT];
struct BattleChr SUB_BATTLE_CHRS[BATTLE_CHR_COUNT];
struct BattleChr MAIN_BATTLE_CHRS[BATTLE_CHR_COUNT];
struct CellAnimFile *data_ov001_0220ae8c[BATTLE_CHR_FILE_COUNT];
void *BTCHR_A_FILES[BATTLE_CHR_FILE_COUNT];
void *BTCHR_P_FILES[BATTLE_CHR_FILE_COUNT];
void *BTCHR_C_FILES[BATTLE_CHR_FILE_COUNT];
void *data_ov001_022098d4[BATTLE_CHR_FILE_COUNT];
struct NNSG2dPaletteData *BTCHR_PALETTES[BATTLE_CHR_FILE_COUNT];
struct CharacterData *BTCHR_CHAR_DATA[BATTLE_CHR_FILE_COUNT];
struct BtchrCellBank *data_ov001_0220b73c[BATTLE_CHR_FILE_COUNT];
void *data_ov001_0220b2e4[BATTLE_CHR_FILE_COUNT];
struct BtchrCellAnim data_ov001_0220bfec[BATTLE_CHR_FILE_COUNT];

char data_ov001_02201314[]                                      = "%d.p";
char data_ov001_0220131c[]                                      = "/dat/btchr/";
const struct BtchrFiles BATTLE_CHR_FILES[BATTLE_CHR_FILE_COUNT] = {
    {0, 0, 0, 0, 0},           {1, 1, 1, 1, 1},           {2, 2, 2, 2, 2},           {3, 3, 3, 3, 3},
    {4, 4, 4, 4, 4},           {5, 5, 5, 5, 5},           {6, 6, 6, 6, 6},           {7, 7, 7, 7, 7},
    {8, 8, 8, 8, 8},           {9, 9, 9, 9, 9},           {10, 10, 10, 10, 10},      {11, 11, 11, 11, 11},
    {12, 12, 12, 12, 12},      {13, 13, 13, 13, 13},      {14, 14, 14, 14, 14},      {15, 15, 15, 15, 15},
    {16, 16, 16, 16, 16},      {17, 17, 17, 17, 17},      {18, 18, 18, 18, 18},      {19, 19, 19, 19, 19},
    {20, 20, 20, 20, 20},      {21, 21, 21, 21, 21},      {22, 22, 22, 22, 22},      {23, 23, 23, 23, 23},
    {24, 24, 24, 24, 24},      {25, 25, 25, 25, 25},      {26, 26, 26, 26, 26},      {27, 27, 27, 27, 27},
    {28, 28, 28, 28, 28},      {29, 29, 29, 29, 29},      {30, 30, 30, 30, 30},      {31, 31, 31, 31, 31},
    {32, 32, 32, 32, 32},      {33, 33, 33, 33, 33},      {34, 34, 34, 34, 34},      {35, 35, 35, 35, 35},
    {36, 36, 36, 36, 36},      {37, 37, 37, 37, 37},      {38, 38, 38, 38, 38},      {39, 39, 39, 39, 39},
    {40, 40, 40, 40, 40},      {41, 41, 41, 41, 41},      {42, 42, 42, 42, 42},      {43, 43, 43, 43, 43},
    {44, 44, 44, 44, 44},      {45, 45, 45, 45, 45},      {46, 46, 46, 46, 46},      {47, 47, 47, 47, 47},
    {48, 48, 48, 48, 48},      {49, 49, 49, 49, 49},      {50, 50, 50, 50, 50},      {51, 51, 51, 51, 51},
    {52, 52, 52, 52, 52},      {53, 53, 53, 53, 53},      {54, 54, 54, 54, 54},      {55, 55, 55, 55, 55},
    {56, 56, 56, 56, 56},      {57, 57, 57, 57, 57},      {58, 58, 58, 58, 58},      {59, 59, 59, 59, 59},
    {60, 60, 60, 60, 60},      {61, 61, 61, 61, 61},      {62, 62, 62, 62, 62},      {63, 63, 63, 63, 63},
    {64, 64, 64, 64, 64},      {65, 65, 65, 65, 65},      {66, 66, 66, 66, 66},      {67, 67, 67, 67, 67},
    {68, 68, 68, 68, 68},      {69, 69, 69, 69, 69},      {70, 70, 70, 70, 70},      {71, 71, 71, 71, 71},
    {72, 72, 72, 72, 72},      {73, 73, 73, 73, 73},      {74, 74, 74, 74, 74},      {75, 75, 75, 75, 75},
    {76, 76, 76, 76, 76},      {77, 77, 77, 77, 77},      {78, 78, 78, 78, 78},      {79, 79, 79, 79, 79},
    {80, 80, 80, 80, 80},      {81, 81, 81, 81, 81},      {82, 82, 82, 82, 82},      {83, 83, 83, 83, 83},
    {84, 84, 84, 84, 84},      {85, 85, 85, 85, 85},      {86, 86, 86, 86, 86},      {87, 87, 87, 87, 87},
    {88, 88, 88, 88, 88},      {89, 89, 89, 89, 89},      {90, 90, 90, 90, 90},      {91, 91, 91, 91, 91},
    {92, 92, 92, 92, 92},      {93, 93, 93, 93, 93},      {94, 94, 94, 94, 94},      {95, 95, 95, 95, 95},
    {96, 96, 96, 96, 96},      {97, 97, 97, 97, 97},      {98, 98, 98, 98, 98},      {99, 99, 99, 99, 99},
    {100, 100, 100, 100, 100}, {101, 101, 101, 101, 101}, {102, 102, 102, 102, 102}, {103, 103, 103, 103, 103},
    {104, 104, 104, 104, 104}, {105, 105, 105, 105, 105}, {106, 106, 106, 106, 106}, {107, 107, 107, 107, 107},
    {108, 108, 108, 108, 108}, {109, 109, 109, 109, 109}, {110, 110, 110, 110, 110}, {111, 111, 111, 111, 111},
    {112, 112, 112, 112, 112}, {113, 113, 113, 113, 113}, {114, 114, 114, 114, 114}, {115, 115, 115, 115, 115},
    {116, 116, 116, 116, 116}, {117, 117, 117, 117, 117}, {118, 118, 118, 118, 118}, {119, 119, 119, 119, 119},
    {120, 120, 120, 120, 120}, {121, 121, 121, 121, 121}, {122, 122, 122, 122, 122}, {123, 123, 123, 123, 123},
    {124, 124, 124, 124, 124}, {125, 125, 125, 125, 125}, {126, 126, 126, 126, 126}, {127, 127, 127, 127, 127},
    {128, 128, 128, 128, 128}, {129, 129, 129, 129, 129}, {130, 130, 130, 130, 130}, {131, 131, 131, 131, 131},
    {132, 132, 132, 132, 132}, {133, 133, 133, 133, 133}, {134, 134, 134, 134, 134}, {135, 135, 135, 135, 135},
    {136, 136, 136, 136, 136}, {137, 137, 137, 137, 137}, {138, 138, 138, 138, 138}, {139, 139, 139, 139, 139},
    {140, 140, 140, 140, 140}, {141, 141, 141, 141, 141}, {142, 142, 142, 142, 142}, {143, 143, 143, 143, 143},
    {144, 144, 144, 144, 144}, {145, 145, 145, 145, 145}, {146, 146, 146, 146, 146}, {147, 147, 147, 147, 147},
    {148, 148, 148, 148, 148}, {149, 149, 149, 149, 149}, {150, 150, 150, 150, 150}, {151, 151, 151, 151, 151},
    {152, 152, 152, 152, 152}, {153, 153, 153, 153, 153}, {154, 154, 154, 154, 154}, {155, 155, 155, 155, 155},
    {156, 156, 156, 156, 156}, {157, 157, 157, 157, 157}, {158, 158, 158, 158, 158}, {159, 159, 159, 159, 159},
    {160, 160, 160, 160, 160}, {161, 161, 161, 161, 161}, {162, 162, 162, 162, 162}, {163, 163, 163, 163, 163},
    {164, 164, 164, 164, 164}, {165, 165, 165, 165, 165}, {166, 166, 166, 166, 166}, {167, 167, 167, 167, 167},
    {168, 168, 168, 168, 168}, {169, 169, 169, 169, 169}, {170, 170, 170, 170, 170}, {171, 171, 171, 171, 171},
    {172, 172, 172, 172, 172}, {173, 173, 173, 173, 173}, {174, 174, 174, 174, 174}, {175, 175, 175, 175, 175},
    {176, 176, 176, 176, 176}, {177, 177, 177, 177, 177}, {178, 178, 178, 178, 178}, {179, 179, 179, 179, 179},
    {180, 180, 180, 180, 180}, {181, 181, 181, 181, 181}, {182, 182, 182, 182, 182}, {183, 183, 183, 183, 183},
    {184, 184, 184, 184, 184}, {185, 185, 185, 185, 185}, {186, 186, 186, 186, 186}, {187, 187, 187, 187, 187},
    {188, 188, 188, 188, 188}, {189, 189, 189, 189, 189}, {190, 190, 190, 190, 190}, {191, 191, 191, 191, 191},
    {192, 192, 192, 192, 192}, {193, 193, 193, 193, 193}, {194, 194, 194, 194, 194}, {195, 195, 195, 195, 195},
    {196, 196, 196, 196, 196}, {197, 197, 197, 197, 197}, {198, 198, 198, 198, 198}, {199, 199, 199, 199, 199},
    {200, 200, 200, 200, 200}, {201, 201, 201, 201, 201}, {202, 202, 202, 202, 202}, {203, 203, 203, 203, 203},
    {204, 204, 204, 204, 204}, {205, 205, 205, 205, 205}, {206, 206, 206, 206, 206}, {207, 207, 207, 207, 207},
    {208, 208, 208, 208, 208}, {209, 209, 209, 209, 209}, {210, 210, 210, 210, 210}, {211, 211, 211, 211, 211},
    {212, 212, 212, 212, 212}, {213, 213, 213, 213, 213}, {214, 214, 214, 214, 214}, {215, 215, 215, 215, 215},
    {216, 216, 216, 216, 216}, {217, 217, 217, 217, 217}, {218, 218, 218, 218, 218}, {219, 219, 219, 219, 219},
    {220, 220, 220, 220, 220}, {221, 221, 221, 221, 221}, {222, 222, 222, 222, 222}, {223, 223, 223, 223, 223},
    {224, 224, 224, 224, 224}, {225, 225, 225, 225, 225}, {226, 226, 226, 226, 226}, {227, 227, 227, 227, 227},
    {228, 228, 228, 228, 228}, {229, 229, 229, 229, 229}, {230, 230, 230, 230, 230}, {231, 231, 231, 231, 231},
    {232, 232, 232, 232, 232}, {233, 233, 233, 233, 233}, {234, 234, 234, 234, 234}, {235, 235, 235, 235, 235},
    {236, 236, 236, 236, 236}, {237, 237, 237, 237, 237}, {238, 238, 238, 238, 238}, {239, 239, 239, 239, 239},
    {240, 240, 240, 240, 240}, {241, 241, 241, 241, 241}, {242, 242, 242, 242, 242}, {243, 243, 243, 243, 243},
    {244, 244, 244, 244, 244}, {245, 245, 245, 245, 245}, {246, 246, 246, 246, 246}, {247, 247, 247, 247, 247},
    {248, 248, 248, 248, 248}, {249, 249, 249, 249, 249}, {250, 250, 250, 250, 250}, {251, 251, 251, 251, 251},
    {252, 252, 252, 252, 252}, {253, 253, 253, 253, 253}, {254, 254, 254, 254, 254}, {255, 255, 255, 255, 255},
    {256, 256, 256, 256, 256}, {257, 257, 257, 257, 257}, {258, 258, 258, 258, 258}, {259, 259, 259, 259, 259},
    {260, 260, 260, 260, 260}, {261, 261, 261, 261, 261}, {262, 262, 262, 262, 262}, {263, 263, 263, 263, 263},
    {264, 264, 264, 264, 264}, {265, 265, 265, 265, 265}, {266, 266, 266, 266, 266}, {267, 267, 267, 267, 267},
    {268, 268, 268, 268, 268}, {269, 269, 269, 269, 269}, {270, 270, 270, 270, 270}, {271, 271, 271, 271, 271},
    {272, 272, 272, 272, 272}, {273, 273, 273, 273, 273}, {274, 274, 274, 274, 274}, {275, 275, 275, 275, 275},
    {276, 276, 276, 276, 276}, {277, 277, 277, 277, 277},
};
