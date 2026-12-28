#include "engine/system/display.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_upload.h"
#include "engine/script/interpreter.h"
#include "engine/system/system.h"
#include "nitro/gx.h"

/* A BG layer's control register: its bits, as the SDK's bitfield union. */
union BgControl16 {
    /* 0x0 */ u16 raw;
    struct {
        u16 priority : 2;
        u16 charBase : 4;
        u16 mosaic : 1;
        u16 colorMode : 1;
        u16 screenBase : 5;
        u16 screenSize : 2;
        u16 bgExtPltt : 1;
    } bits;
};

/* Sets the display up: the VBlank task, the VRAM transfer queue, the BG
 * layers, the palettes and the layers' priorities. */
void initDisplay(void) {
    DISPLAY_FLAGS = 0;
    clearDisplayFlag2();
    setDisplayFlag4();
    resetBgPriorities();
    clearTouch();
    createTask(&tickTouch, 2);
    ((struct StateTask *) createTask(&tickVBlank, 0xF00D))->state = 0;
    clearVramTransfers();
    clearBgOffsets();
    initPalettes();
    setMainBgPriorities(0, 1, 2, 3);
    setSubBgPriorities(0, 1, 2, 3);
    VBLANK_CALLBACK_COUNT = 0;
    setDisplayReady();
}

/* The VBlank task: while its state is 0, uploads the palettes, runs the
 * queued VRAM transfers and applies the BG offsets, then calls and clears the
 * VBlank callbacks. Returns a random number. */
s32 tickVBlank(void) {
    struct StateTask *task = (struct StateTask *) getCurrentTask();

    if (task->state == 0) {
        uploadPalettes();
        runVramTransfers();
        applyBgOffsets();
        while (VBLANK_CALLBACK_COUNT > 0) {
            VBLANK_CALLBACK_COUNT--;
            data_021bc718[VBLANK_CALLBACK_COUNT]();
        }
    }
    return getRandom(0xFFFF);
}

/* Gives both screens' BG layers the priority of their number. */
void resetBgPriorities(void) {
    REG_BG0CNT &= ~REG_BGCNT_PRIORITY_MASK;
    REG_BG1CNT = (REG_BG1CNT & ~REG_BGCNT_PRIORITY_MASK) | 1;
    REG_BG2CNT = (REG_BG2CNT & ~REG_BGCNT_PRIORITY_MASK) | 2;
    REG_BG3CNT = (REG_BG3CNT & ~REG_BGCNT_PRIORITY_MASK) | 3;
    REG_DB_BG0CNT &= ~REG_BGCNT_PRIORITY_MASK;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~REG_BGCNT_PRIORITY_MASK) | 1;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~REG_BGCNT_PRIORITY_MASK) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~REG_BGCNT_PRIORITY_MASK) | 3;
}

/* Sets display flag 2. */
void setDisplayFlag2(void) {
    DISPLAY_FLAGS |= DISPLAY_FLAG_2;
}

/* Clears display flag 2. */
void clearDisplayFlag2(void) {
    DISPLAY_FLAGS &= ~DISPLAY_FLAG_2;
}

/* Resets the game, leaving SOFT_RESET_MAGIC for isSoftReset. */
void softReset(void) {
    OS_ResetSystem(SOFT_RESET_MAGIC);
}

/* Whether the game started from a reset by softReset. */
s32 isSoftReset(void) {
    if (RESET_PARAMETER == SOFT_RESET_MAGIC) {
        return 1;
    }
    return 0;
}

/* Sets display flag 4. */
void setDisplayFlag4(void) {
    DISPLAY_FLAGS |= DISPLAY_FLAG_4;
}

/* Clears display flag 4. */
void clearDisplayFlag4(void) {
    DISPLAY_FLAGS &= ~DISPLAY_FLAG_4;
}

/* Marks the display as set up. */
void setDisplayReady(void) {
    DISPLAY_READY = 1;
}

/* Whether the display is set up. */
u8 isDisplayReady(void) {
    return DISPLAY_READY;
}

/* Adds a callback to the VBlank task's list, unless it is already there;
 * if the list is full (16), waits for a frame first. */
void addVBlankCallback(void (*callback)()) {
    s32 i;

    if (VBLANK_CALLBACK_COUNT >= 16) {
        OS_Terminate();
    }
    for (i = 0; i < VBLANK_CALLBACK_COUNT; i++) {
        if (data_021bc718[i] == callback) {
            return;
        }
    }
    data_021bc718[VBLANK_CALLBACK_COUNT++] = callback;
}

/* Sets which of the main screen's layers show, from the next VBlank. */
void setMainLayersShown(s8 layers) {
    MAIN_LAYERS_SHOWN = layers;
    addVBlankCallback(&applySetMainLayers);
}

/* Shows the main screen's layers MAIN_LAYERS_SHOWN says, at VBlank. */
void applySetMainLayers(void) {
    REG_DISPCNT = (REG_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (MAIN_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Sets which of the sub screen's layers show, from the next VBlank. */
void setSubLayersShown(s8 layers) {
    SUB_LAYERS_SHOWN = layers;
    addVBlankCallback(&applySetSubLayers);
}

/* Shows the sub screen's layers SUB_LAYERS_SHOWN says, at VBlank. */
void applySetSubLayers(void) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (SUB_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Shows some of the main screen's layers from the next VBlank. */
void showMainLayers(s32 layers) {
    MAIN_LAYERS_SHOWN |= layers;
    addVBlankCallback(&applyShowMainLayers);
}

/* Shows the main screen's layers MAIN_LAYERS_SHOWN says, at VBlank. */
void applyShowMainLayers(void) {
    REG_DISPCNT = (REG_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (MAIN_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Shows some of the sub screen's layers from the next VBlank. */
void showSubLayers(s32 layers) {
    SUB_LAYERS_SHOWN |= layers;
    addVBlankCallback(&applyShowSubLayers);
}

/* Shows the sub screen's layers SUB_LAYERS_SHOWN says, at VBlank. */
void applyShowSubLayers(void) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (SUB_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Hides some of the main screen's layers from the next VBlank. */
void hideMainLayers(s32 layers) {
    MAIN_LAYERS_SHOWN &= ~layers;
    addVBlankCallback(&applyHideMainLayers);
}

/* Shows the main screen's layers MAIN_LAYERS_SHOWN says, at VBlank. */
void applyHideMainLayers(void) {
    REG_DISPCNT = (REG_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (MAIN_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Hides some of the sub screen's layers from the next VBlank. */
void hideSubLayers(s32 layers) {
    SUB_LAYERS_SHOWN &= ~layers;
    addVBlankCallback(&applyHideSubLayers);
}

/* Shows the sub screen's layers SUB_LAYERS_SHOWN says, at VBlank. */
void applyHideSubLayers(void) {
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~REG_DISPCNT_DISPLAY_MASK) | (SUB_LAYERS_SHOWN << REG_DISPCNT_DISPLAY_SHIFT);
}

/* Sets the main screen's BG layers' priorities, from the next VBlank. */
void setMainBgPriorities(s32 bg0, s32 bg1, s32 bg2, s32 bg3) {
    MAIN_BG_PRIORITIES[0] = bg0;
    MAIN_BG_PRIORITIES[1] = bg1;
    MAIN_BG_PRIORITIES[2] = bg2;
    MAIN_BG_PRIORITIES[3] = bg3;
    addVBlankCallback(&applyMainBgPriorities);
}

/* Gives the main screen's BG layers their priorities, at VBlank. */
void applyMainBgPriorities(void) {
    REG_BG0CNT = (REG_BG0CNT & ~REG_BGCNT_PRIORITY_MASK) | MAIN_BG_PRIORITIES[0];
    REG_BG1CNT = (REG_BG1CNT & ~REG_BGCNT_PRIORITY_MASK) | MAIN_BG_PRIORITIES[1];
    REG_BG2CNT = (REG_BG2CNT & ~REG_BGCNT_PRIORITY_MASK) | MAIN_BG_PRIORITIES[2];
    REG_BG3CNT = (REG_BG3CNT & ~REG_BGCNT_PRIORITY_MASK) | MAIN_BG_PRIORITIES[3];
}

/* Sets the sub screen's BG layers' priorities, from the next VBlank. */
void setSubBgPriorities(s32 bg0, s32 bg1, s32 bg2, s32 bg3) {
    SUB_BG_PRIORITIES[0] = bg0;
    SUB_BG_PRIORITIES[1] = bg1;
    SUB_BG_PRIORITIES[2] = bg2;
    SUB_BG_PRIORITIES[3] = bg3;
    addVBlankCallback(&applySubBgPriorities);
}

/* Gives the sub screen's BG layers their priorities, at VBlank. */
void applySubBgPriorities(void) {
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~REG_BGCNT_PRIORITY_MASK) | SUB_BG_PRIORITIES[0];
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~REG_BGCNT_PRIORITY_MASK) | SUB_BG_PRIORITIES[1];
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~REG_BGCNT_PRIORITY_MASK) | SUB_BG_PRIORITIES[2];
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~REG_BGCNT_PRIORITY_MASK) | SUB_BG_PRIORITIES[3];
}

/* Gets the main screen's BG layers' priorities; any pointer may be NULL. */
void getMainBgPriorities(s32 *bg0, s32 *bg1, s32 *bg2, s32 *bg3) {
    if (bg0 != NULL) {
        *bg0 = MAIN_BG_PRIORITIES[0];
    }
    if (bg1 != NULL) {
        *bg1 = MAIN_BG_PRIORITIES[1];
    }
    if (bg2 != NULL) {
        *bg2 = MAIN_BG_PRIORITIES[2];
    }
    if (bg3 != NULL) {
        *bg3 = MAIN_BG_PRIORITIES[3];
    }
}

/* Gets the sub screen's BG layers' priorities; any pointer may be NULL. */
void getSubBgPriorities(s32 *bg0, s32 *bg1, s32 *bg2, s32 *bg3) {
    if (bg0 != NULL) {
        *bg0 = SUB_BG_PRIORITIES[0];
    }
    if (bg1 != NULL) {
        *bg1 = SUB_BG_PRIORITIES[1];
    }
    if (bg2 != NULL) {
        *bg2 = SUB_BG_PRIORITIES[2];
    }
    if (bg3 != NULL) {
        *bg3 = SUB_BG_PRIORITIES[3];
    }
}

/* Empties the VRAM transfer queue. */
void clearVramTransfers(void) {
    VRAM_TRANSFER_END  = VRAM_TRANSFERS;
    VRAM_TRANSFER_DATA = &data_021d8c90;
}

/* Runs the queued VRAM transfers and empties the queue, at VBlank. */
void runVramTransfers(void) {
    struct VramTransfer *transfer;

    transfer = VRAM_TRANSFERS;
    if (VRAM_TRANSFER_END == VRAM_TRANSFERS) {
        return;
    }
    for (; transfer < VRAM_TRANSFER_END; transfer++) {
        if (transfer->unitBits == 32) {
            MIi_CpuCopy32(transfer->src, transfer->dst, transfer->size);
        } else if (transfer->unitBits == 16) {
            MIi_CpuCopy16(transfer->src, transfer->dst, transfer->size);
        }
    }
    VRAM_TRANSFER_END  = VRAM_TRANSFERS;
    VRAM_TRANSFER_DATA = &data_021d8c90;
}

/* Adds a copy to the queue of VRAM transfers, as rows when flags bit 0 is
 * set (over unkC tiles in the destination per row of unk10 characters) or as
 * one transfer otherwise, and flushes the source unless flags bit 1 is set. */
void queueVramTransfer(struct VramCopy *copy) {
    struct VramTransfer *transfer = VRAM_TRANSFER_END;
    s32 count;

    if (copy->flags & 1) {
        s32 src  = (s32) copy->src;
        s32 dest = (s32) copy->dest;
        u16 i;

        count = copy->unk10 * copy->unk12;
        for (i = 0; i < copy->unk12; i++) {
            transfer->src  = src + i * 0x40;
            transfer->dst  = dest + (copy->unkC + i * 0x20) * 2;
            transfer->size = copy->unk10;
            if ((transfer->src | transfer->dst | transfer->size) & 3) {
                transfer->unitBits = 16;
            } else {
                transfer->unitBits = 32;
            }
            transfer++;
        }
        VRAM_TRANSFER_END = transfer;
    } else {
        count          = copy->size;
        transfer->src  = (s32) copy->src;
        transfer->dst  = (s32) copy->dest;
        transfer->size = count;
        if ((transfer->src | transfer->dst | transfer->size) & 3) {
            transfer->unitBits = 16;
        } else {
            transfer->unitBits = 32;
        }
        VRAM_TRANSFER_END = transfer + 1;
    }
    if (!(copy->flags & 2)) {
        DC_FlushRange(copy->src, count);
    }
}

/* Takes size bytes for data to transfer from the top of the queue's buffer. */
s32 *allocVramTransferData(s32 size) {
    VRAM_TRANSFER_DATA -= size / 4 + 1;
    return VRAM_TRANSFER_DATA;
}

/* Loads characters into the main screen's BG layer bg (main screen; its
 * control register picks 32- or 64-byte tiles; bg 4 is main OBJ VRAM) at
 * slot (-1 for the first free one) and returns where they went. */
s16 putMainBgChars(u8 bg, s16 slot, s16 count, s32 data) {
    struct VramCopy copy;
    s32 base;
    s32 tileSize;
    s32 stride;
    union BgControl16 control0;
    union BgControl16 control2;
    vu16 raw0;
    vu16 raw1;
    vu16 raw2;
    vu16 raw3;
    union BgControl16 control1;
    union BgControl16 control3;

    if (slot == -1) {
        slot = allocMainVram(bg, count);
    }
    switch (bg) {
        case 0:
            base         = G2_GetBG0CharPtr();
            raw0         = REG_BG0CNT;
            control0.raw = raw0;
            if (control0.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 1:
            base         = G2_GetBG1CharPtr();
            raw1         = REG_BG1CNT;
            control1.raw = raw1;
            if (control1.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 2:
            base         = G2_GetBG2CharPtr();
            raw2         = REG_BG2CNT;
            control2.raw = raw2;
            if (control2.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 3:
            base         = G2_GetBG3CharPtr();
            raw3         = REG_BG3CNT;
            control3.raw = raw3;
            if (control3.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 4:
            base     = 0x6400000;
            tileSize = 0x20;
            stride   = 0x80;
            break;
    }
    copy.flags = 0;
    copy.src   = (void *) data;
    copy.dest  = (void *) (base + slot * stride);
    copy.size  = count * tileSize;
    queueVramTransfer(&copy);
    return slot;
}

/* Loads characters into the sub screen's BG layer bg (sub screen; its
 * control register picks 32- or 64-byte tiles; bg 4 is sub OBJ VRAM) at slot
 * (-1 for the first free one) and returns where they went. */
s16 putSubBgChars(u8 bg, s16 slot, s16 count, s32 data) {
    struct VramCopy copy;
    s32 base;
    s32 tileSize;
    s32 stride;
    union BgControl16 control0;
    union BgControl16 control2;
    vu16 raw0;
    vu16 raw1;
    vu16 raw2;
    vu16 raw3;
    union BgControl16 control1;
    union BgControl16 control3;

    if (slot == -1) {
        slot = allocSubVram(bg, count);
    }
    switch (bg) {
        case 0:
            base         = G2S_GetBG0CharPtr();
            raw0         = REG_DB_BG0CNT;
            control0.raw = raw0;
            if (control0.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 1:
            base         = G2S_GetBG1CharPtr();
            raw1         = REG_DB_BG1CNT;
            control1.raw = raw1;
            if (control1.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 2:
            base         = G2S_GetBG2CharPtr();
            raw2         = REG_DB_BG2CNT;
            control2.raw = raw2;
            if (control2.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 3:
            base         = G2S_GetBG3CharPtr();
            raw3         = REG_DB_BG3CNT;
            control3.raw = raw3;
            if (control3.bits.colorMode) {
                tileSize = 0x40;
            } else {
                tileSize = 0x20;
            }
            stride = tileSize;
            break;
        case 4:
            base     = 0x6600000;
            tileSize = 0x20;
            stride   = 0x80;
            break;
    }
    copy.flags = 0;
    copy.src   = (void *) data;
    copy.dest  = (void *) (base + slot * stride);
    copy.size  = count * tileSize;
    queueVramTransfer(&copy);
    return slot;
}

/* Loads characters into the main screen's BG layer bg at slot (-1 for the
 * first free one) and returns where they went. */
s16 loadMainBgChars(u8 bg, s16 slot, struct CharacterData *chars) {
    u32 count;

    switch (chars->format) {
        case GX_TEXFMT_PLTT16:
            count = chars->size >> 5;
            break;
        case GX_TEXFMT_PLTT256:
            count = chars->size >> 6;
            break;
    }
    return putMainBgChars(bg, slot, (s16) count, (s32) chars->data);
}

/* Loads characters into the sub screen's BG layer bg at slot (-1 for the
 * first free one) and returns where they went. */
s16 loadSubBgChars(u8 bg, s16 slot, struct CharacterData *chars) {
    u32 count;

    switch (chars->format) {
        case GX_TEXFMT_PLTT16:
            count = chars->size >> 5;
            break;
        case GX_TEXFMT_PLTT256:
            count = chars->size >> 6;
            break;
    }
    return putSubBgChars(bg, slot, (s16) count, (s32) chars->data);
}

/* Copies tiles onto the main screen's BG layer (params is a struct ScreenCopy)
 * and flushes what it wrote. */
struct BgData *copyMainBgScreenAndFlush(u8 *params) {
    struct BgData *data;

    data = copyMainBgScreen(params);
    if (data != NULL) {
        DC_FlushRange(data->data, data->unk0 * data->unk2);
    }
    return data;
}

/* Copies tiles onto the sub screen's BG layer (params is a struct ScreenCopy)
 * and flushes what it wrote. */
struct BgData *copySubBgScreenAndFlush(u8 *params) {
    struct BgData *data;

    data = copySubBgScreen(params);
    if (data != NULL) {
        DC_FlushRange(data->data, data->unk0 * data->unk2);
    }
    return data;
}

/* Loads the palette, character and screen files of entry index of
 * getBgGraphicsFiles's table into gfx, a struct BgGraphics, and unpacks them. */
void loadBgGraphicsEntry(s32 index, s32 *gfx) {
    s32 *files;

    files  = getBgGraphicsFiles(index);
    gfx[0] = loadTempPaletteFile(gfx + 3, files[0]);
    gfx[1] = loadTempCharFile(gfx + 4, files[1]);
    gfx[2] = loadTempScreenFile(gfx + 5, files[2]);
}
