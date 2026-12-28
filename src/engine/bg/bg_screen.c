#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/sprite/sprite_resources.h"
#include "engine/system/system.h"
#include "link/wifi.h"
#include "nitro/g2.h"
#include "nitro/gx.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Tears down tickBgScreen's screen: its backgrounds, their graphics and the
 * sprites of both screens. */
void closeBgScreen(struct BgScreenTask *task) {
    stopSubPaletteEffectsButFades(task->unk28);
    stopMainPaletteEffectsButFades(task->unk2C);
    freeBgGraphics(&task->graphics[0]);
    freeBgGraphics(&task->graphics[1]);
    freeMainSprites();
    freeSubSprites();
    clearScreens();
}

/* Whether startBgScreenTask's task has ended. */
u8 isBgScreenDone(void) {
    return BG_SCREEN_TASK == NULL;
}

/* The task of the background screens of the link and exchange scenes: sets up
 * both screens' backgrounds and fades them in, waits for the name entry,
 * fades them out and tears the screen down. */
void tickBgScreen(void) {
    struct BgScreenTask *task = (struct BgScreenTask *) getCurrentTask();

    switch (task->state) {
        case 0:
            loadSubBgGraphicsDefault(task->graphics, 0xF, 3, 0);
            loadMainBgGraphicsDefault(&task->graphics[1], 0xF, 3, 0);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            task->unk28 = startSubPaletteFlash(2, 0xE, 6, 1, 10000);
            task->unk2C = startMainPaletteFlash(2, 0xE, 6, 1, 10000);
            task->state++;
            break;
        case 2:
            setNameEntry(1, 1, 8, (u8 *) task->arg + 8);
            setNameEntryFlag();
            setNameEntryValues(2, 1);
            setNameEntryDigimon(*(s32 *) task->arg);
            task->state++;
            break;
        case 3:
            startNameEntryScriptTask();
            task->state++;
            break;
        case 4:
            task->state = 0xA;
            break;
        case 10:
            if (isNameEntryArg2Two() != 0) {
                task->state++;
            }
            break;
        case 11:
            task->state = 0x384;
            break;
        case 0x384:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            task->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) == 1) {
                return;
            }
            closeBgScreen(task);
            task->state++;
            break;
        case 0x386:
            endTask(task);
            break;
    }
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off. */
void clearScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2S_BlendNone();
}

/* Whether a tap is inside the rectangle (x, y) of width by height. */
s32 isTapInRect(s32 x, s32 y, s32 width, s32 height) {
    s16 touchX;
    s16 touchY;

    touchX = getTouchX();
    touchY = getTouchY();
    if (getTouchTap() != 0 && x <= touchX && x + width >= touchX && y <= touchY && y + height >= touchY) {
        return 1;
    }
    return 0;
}

/* The offset of the sprites of an id; the table's last entry, all zero, for
 * the others. A void pointer for ov006's caller, which reads it as u16s. */
void *getSpriteOffset(u16 id) {
    u32 i;
    struct SpriteOffset *entry = SPRITE_OFFSETS;

    for (i = 0; i < 12; i++) {
        if (id == entry->id) {
            break;
        }
        entry++;
    }
    return entry;
}

/* The number of friends in the Wi-Fi roster: DWC_IsValidFriendData
 * (DWC_IsValidFriendData) for each. */
s16 countWifiFriends(void) {
    s32 i;
    s16 count             = 0;
    struct WifiData *wifi = (struct WifiData *) data_021db618;

    for (i = 0; i < 16; i++) {
        if (DWC_IsValidFriendData(wifi->friends[i]) != 0) {
            count++;
        }
    }
    return count;
}

/* Starts the tasks that draw both screens' sprites, clears their tables and
 * marks every sprite resource free. */
void initSprites(void) {
    struct Task *task;
    s32 i;
    s32 j;

    task        = createTask(&drawMainSprites, 0x402);
    task->onEnd = NULL;
    task        = createTask(&drawSubSprites, 0x402);
    task->onEnd = NULL;
    CLEAR(MAIN_SPRITES, sizeof(MAIN_SPRITES));
    CLEAR(SUB_SPRITES, sizeof(SUB_SPRITES));
    CLEAR(SPRITE_CHARS, sizeof(SPRITE_CHARS));
    CLEAR(SPRITE_CELLS, sizeof(SPRITE_CELLS));
    CLEAR(SPRITE_PALETTES, sizeof(SPRITE_PALETTES));
    for (i = 0; i < SPRITE_RESOURCE_COUNT; i++) {
        SPRITE_CHARS[i].id    = -1;
        SPRITE_CELLS[i].id    = -1;
        SPRITE_PALETTES[i].id = -1;
        for (j = 0; j < SPRITE_CHAR_SETS; j++) {
            SPRITE_CHARS[i].unk74[j]    = 0xFF;
            SPRITE_CHARS[i].mainSlot[j] = 0xFFFF;
            SPRITE_CHARS[i].subSlot[j]  = 0xFFFF;
        }
    }
}

/* Creates a sprite on the main screen in the given slot, with kind, position,
 * palette and arguments. */
void createMainSpriteAt(s32 kind, s32 x, s32 y, s32 palette, u16 arg, u32 index) {
    struct Sprite *sprite;

    if (index >= 0x83) {
        return;
    }
    freeMainSprite(index);
    sprite       = &MAIN_SPRITES[index];
    sprite->x    = x;
    sprite->y    = y;
    sprite->kind = kind;
    sprite->flags |= SPRITE_IN_USE;
    sprite->unk1C         = 0;
    sprite->unk1D         = 0x7F;
    sprite->unk2C         = 0;
    sprite->anim          = 0;
    sprite->unk2E         = 0;
    sprite->animLoops     = -1;
    sprite->animLoopsDone = 0;
    sprite->unk36         = 0;
    sprite->unk38         = 0x10000;
    sprite->unk3C         = 0x10000;
    setupMainSpriteChars(sprite, kind, arg);
    setupSubSpriteCells(sprite, kind);
    if (((struct CharacterData *) sprite->unk40)->format == GX_TEXFMT_PLTT256) {
        setupMainSpritePalette256(sprite, kind, palette, arg);
    } else {
        setupMainSpritePalette(sprite, kind, palette, arg);
    }
    switch (*(s32 *) ((struct CharacterData *) sprite->unk40)->unk8) {
        case 0x10:
            sprite->unk31 = 0x20;
            break;
        case 0x100010:
            sprite->unk31 = 0x40;
            break;
        case 0x200010:
            sprite->unk31 = 0x80;
            break;
        case 0x300010:
            sprite->unk31 = 0;
            break;
    }
}

/* Creates a sprite on the sub screen in the given slot, with kind, position,
 * palette and arguments. */
void createSubSpriteAt(s32 kind, s32 x, s32 y, s32 palette, u16 arg, u32 index) {
    struct Sprite *sprite;

    if (index >= 0x83) {
        return;
    }
    freeSubSprite(index);
    sprite       = &SUB_SPRITES[index];
    sprite->x    = x;
    sprite->y    = y;
    sprite->kind = kind;
    sprite->flags |= SPRITE_IN_USE;
    sprite->unk1C         = 0;
    sprite->unk1D         = 0x7F;
    sprite->unk2C         = 0;
    sprite->anim          = 0;
    sprite->unk2E         = 0;
    sprite->animLoops     = -1;
    sprite->animLoopsDone = 0;
    sprite->unk36         = 0;
    sprite->unk38         = 0x10000;
    sprite->unk3C         = 0x10000;
    setupSubSpriteChars(sprite, kind, arg);
    setupSubSpriteCells(sprite, kind);
    sprite->unk2A = 1;
    if (((struct CharacterData *) sprite->unk40)->format == GX_TEXFMT_PLTT256) {
        setupSubSpritePalette256(sprite, kind, palette, arg);
    } else {
        setupSubSpritePalette(sprite, kind, palette, arg);
    }
    switch (*(s32 *) ((struct CharacterData *) sprite->unk40)->unk8) {
        case 0x10:
            sprite->unk31 = 0x20;
            break;
        case 0x100010:
            sprite->unk31 = 0x40;
            break;
        case 0x200010:
            sprite->unk31 = 0x80;
            break;
        case 0x300010:
            sprite->unk31 = 0;
            break;
    }
}
