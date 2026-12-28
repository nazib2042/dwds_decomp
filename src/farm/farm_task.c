#include "farm/farm_task.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/checks.h"
#include "farm/data.h"
#include "farm/events.h"
#include "farm/exit_question.h"
#include "farm/farm_commands.h"
#include "farm/farm_groups.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/goods_placing.h"
#include "farm/panel_digimon.h"
#include "link/sjis.h"
#include "nitro/gx.h"

/* The farm's task: opens the farm's screen, runs its menus, and closes it
 * again, one state at a time. */
void tickFarmTask(void) {
    struct FarmTaskState *task;

    task = (struct FarmTaskState *) getCurrentTask();
    switch (task->state) {
        case 0:
            lockMainPalettes();
            lockSubPalettes();
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            task->unk28 = 0;
            task->unk2A = 0;
            task->iconX = 0x80;
            task->iconY = 0x60;
            task->unk22 = 0;
            task->unk24 = 0;
            task->icon  = 0xFFFF;
            task->unk3A = 0xFFFF;
            /* match depends on the order of the resets: this order makes
             * the compiler pair the resets as the original does. */
            data_021e5c9c = 0xFFFF;
            data_021e5c80 = -1;
            data_021e5c98 = -1;
            data_021e5ca4 = -1;
            data_021e5cac = 0;
            data_021e5cc0 = 0;
            data_021e5c90 = 0xFF;
            data_021e5c88 = 0xFF;
            data_021e5c94 = 0xFF;
            data_021e5cb4 = 0;
            data_021e5cc4 = 0;
            data_021e5cb8 = 0;
            data_021e5cb0 = 0;
            REG_POWCNT1 |= REG_POWCNT1_DSEL_MASK;
            setupDisplayModeScreens(4);
            setupDisplayModeScreens(2);
            initFarmScreenFonts();
            startMainActorTask();
            startSubMap();
            startSubActorTask();
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(0, 1);
            task->gfxSlot = loadMainFontFileSlot(0x3A, -1, 0);
            task->unk52   = loadSubFontFileBgA(0x3B, -1, 0xE);
            task->unk53   = loadSubFontFileSlot(0x59, -1, 0xD);
            task->state++;
            break;
        case 1:
            loadFarmMapBackground();
            setupSubFarmMap(task->slot, task->unk28, task->unk2A);
            createGoodsSubActors((s8) task->slot);
            createFarmDigimonSubActors((s8) task->slot);
            task->state++;
            break;
        case 2:
            playBgm(0x15);
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 3:
            if (isMainPaletteEffectRunning(-1) == 0 && isSubPaletteEffectRunning(-1) == 0) {
                task->state = 0xC8;
            }
            break;
        case 0xC8: {
            struct WindowParams params;

            params.flags    = 0xD;
            params.x        = 0;
            params.y        = 0x18;
            params.gfxSlot  = task->unk52;
            params.unk8     = 0;
            params.unkA     = 4;
            params.width    = 0x20;
            params.height   = 0xA;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            data_021e5c88   = createWindow(&params);
            openFarmStatusBySlot((s8) task->slot, task->gfxSlot);
            task->state++;
            break;
        }
        case 0xC9: {
            struct Window *window;

            window = (struct Window *) getWindow(data_021e5c88);
            if (window->y > 0xE) {
                setWindowRelativeRedrawRect(data_021e5c88, 0, -1);
                break;
            }
            setupGoodsPanel(task->unk22, task->unk24, task->unk52, task->unk53);
            data_021e5ca4 = -1;
            task->state   = 0x12C;
            break;
        }
        case 0x12C: {
            struct Window *window;

            if (data_021e5ca4 == -1) {
                break;
            }
            task->unk22 = getButtonGroupCursor(data_021e5cac);
            task->unk24 = getButtonGroupCursor(data_021e5cc0);
            closeButtonGroup(data_021e5cc0);
            closeButtonGroup(data_021e5cac);
            data_021e5cc0 = 0;
            data_021e5cac = 0;
            data_021e5ca0 |= 0x8000;
            window = (struct Window *) getWindow(data_021e5c94);
            setWindowRedrawRectWithSize(data_021e5c94, window->x, 0x18, 0, 2);
            task->state = 0x1F4;
            break;
        }
        case 0x1F4: {
            s32 i;
            struct Window *window;

            if (hasWindowFlag200(data_021e5c94) != 0) {
                break;
            }
            i = 0;
            while (i < 4) {
                if (data_021e5cc8[i] != 0xFFFF) {
                    freeSubSprite(data_021e5cc8[i]);
                    data_021e5cc8[i] = 0xFFFF;
                }
                i++;
            }
            closeWindowAndClear(&data_021e5c90);
            window = (struct Window *) getWindow(data_021e5c88);
            setWindowRedrawRectWithSize(data_021e5c88, window->x, 0x18, 0, 2);
            task->state++;
            break;
        }
        case 0x1F5:
            if (hasWindowFlag200(data_021e5c88) != 0) {
                break;
            }
            freeGoodsPanelUi();
            closeFarmStatusWindow();
            releaseGfxSlot(task->gfxSlot);
            releaseGfxSlot(task->unk52);
            releaseGfxSlot(task->unk53);
            task->state++;
            break;
        case 0x1F6: {
            struct FarmTaskState *newTask;
            struct FarmCommandTask *commandTask;
            struct Task0228e23c *listTask;

            switch (data_021e5ca4) {
                case 0:
                    newTask = createTask(askExitFarm, 0x10F);
                    break;
                case 0xA:
                    newTask = createTask(tickFarmPagesReturnTask, 0x10F);
                    break;
                case 0xB:
                    newTask = createTask(tickFarmPickTask, 0x10F);
                    break;
                case 0x14:
                    newTask = createTask(tickFarmDigimonInteractionTask, 0x10F);
                    break;
                case 0x15:
                    commandTask         = (struct FarmCommandTask *) createTask(tickFarmCommandTask, 0x10F);
                    commandTask->flags  = 0;
                    commandTask->sort   = 0;
                    commandTask->page   = 0;
                    commandTask->scroll = 0;
                    commandTask->cursor = 0;
                    newTask             = (struct FarmTaskState *) commandTask;
                    break;
                case 0x16:
                    newTask = createTask(tickDigiconvertTransitionTask, 0x10F);
                    break;
                case 0x1E:
                    newTask = createTask(tickFarmEventMenuTask, 0x10F);
                    break;
                case 0x1F:
                    listTask        = (struct Task0228e23c *) createTask(tickFarmGoodsListTask, 0x10F);
                    listTask->unk50 = 0;
                    newTask         = (struct FarmTaskState *) listTask;
                    break;
                case 0x20:
                    newTask = createTask(tickFarmGoodsRemovalTask, 0x10F);
                    break;
            }
            newTask->state = 0;
            newTask->wait  = 0;
            newTask->slot  = task->slot;
            data_021e5cb4  = getTaskId(newTask);
            data_021e5ca4  = -1;
            task->state++;
            break;
        }
        case 0x1F7:
            if (data_021e5ca4 == -1) {
                break;
            }
            /* match depends on testing for 0 last: the binary lays the
             * nonzero path out first. */
            if (data_021e5ca4 != 0) {
                if (data_021e5ca4 == 1) {
                    task->state = 10000;
                }
            } else {
                task->gfxSlot = loadMainFontFileSlot(0x3A, -1, 0);
                task->unk52   = loadSubFontFileBgA(0x3B, -1, 0xE);
                task->unk53   = loadSubFontFileSlot(0x59, -1, 0xD);
                task->state   = 0xC8;
            }
            break;
        case 10000:
            if (data_021e5c80 != -1) {
                stopSubPaletteEffects(data_021e5c80);
            }
            if (data_021e5c98 != -1) {
                stopSubPaletteEffects(data_021e5c98);
            }
            data_021e5c80 = -1;
            data_021e5c98 = -1;
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 10001:
            if (isMainPaletteEffectRunning(-1) == 0 && isSubPaletteEffectRunning(-1) == 0) {
                task->state++;
            }
            break;
        case 10002:
            if (data_021e5cc0 != 0) {
                closeButtonGroup(data_021e5cc0);
            }
            if (data_021e5cac != 0) {
                closeButtonGroup(data_021e5cac);
            }
            data_021e5cc0 = 0;
            data_021e5cac = 0;
            closeFarmStatusWindow();
            data_021e5ca0 |= 0x8000;
            freeTextBank();
            closeAllWindows();
            freeAllGfxSlotBuffers();
            freeMainSprites();
            freeSubSprites();
            endMainActorTask();
            endSubActorTask();
            stopSubMapTask();
            if (data_021e5c9c != 0xFFFF) {
                popMainVramToMark(3, data_021e5c9c);
            }
            task->state++;
            break;
        case 10003:
            endTask(task);
            FARM_TASK_ID = 0;
            clearAllDigimonFlags(0x380);
            break;
    }
}

/* The id of the farm in the slot. */
s32 getFarmId(s32 slot) {
    return FARMS[slot].id;
}

/* Allocates a zeroed block from the main heap, counting the blocks and, in
 * the mode isFieldOverlayLoaded checks, keeping the most the heap has had in use. */
void *heapAllocZeroed(u32 size, s32 align) {
    void *block;

    block = heapAlloc(size, align);
    memset(block, 0, size);
    return block;
}

/* Frees a block of the main heap. */
void heapFreeBlock(void *block) {
    heapFree(block);
}

/* convertUnicodeToSjis, which converts Unicode text into Shift JIS. */
void convertUnicodeStringToSjis(char *dest, const u16 *src, u16 length) {
    convertUnicodeToSjis(dest, src, length);
}

/* Raises the flag takeSendCompleteFlag takes: a callback of onWifiUserSend. */
void raiseSendCompleteFlag(void) {
    data_021e5c70 = 1;
}

/* Copies the data received into the buffer of setReceiveBuffer, if one is set,
 * and marks it received. The size handed in is ignored: the buffer's own size
 * is copied. */
void copyReceivedData(void *data, u32 size) {
    if (RECEIVE_BUFFER.dest == NULL) {
        return;
    }
    MI_CpuCopy8(data, RECEIVE_BUFFER.dest, RECEIVE_BUFFER.size);
    RECEIVE_BUFFER.received = 1;
}

/* Whether raiseSendCompleteFlag raised its flag since the last call, lowering it. */
BOOL takeSendCompleteFlag(void) {
    if (data_021e5c70 == 1) {
        data_021e5c70 = 0;
        return TRUE;
    }
    return FALSE;
}

/* Whether data came into the buffer since the last call, clearing the mark. */
BOOL consumeReceivedData(void) {
    if (RECEIVE_BUFFER.received == 1) {
        RECEIVE_BUFFER.received = 0;
        return TRUE;
    }
    return FALSE;
}

/* Sets the buffer that copyReceivedData copies the data received into. */
void setReceiveBuffer(void *dest, u32 size) {
    RECEIVE_BUFFER.dest     = dest;
    RECEIVE_BUFFER.size     = size;
    RECEIVE_BUFFER.received = 0;
}

/* Frees the sub screen sprite *handle holds, if any. */
void freeSubSpriteHandle(u16 *handle) {
    if (*handle != 0xFFFF) {
        freeSubSprite(*handle);
    }
    *handle = 0xFFFF;
}
