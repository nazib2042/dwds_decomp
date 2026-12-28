#include "menus/digiconvert/digiconvert_open.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/libs.h"
#include "engine/save/card_backup.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "menus/digiconvert/digiconvert.h"
#include "menus/digiconvert/digiconvert_data.h"
#include "menus/digiconvert/digiconvert_view.h"
#include "menus/widgets/menu_displays.h"
#include "title/title_menu.h"

/* Opens the card's backup and gives the save writer a buffer of SAVE_SIZE
 * rounded up to the card's page size: 1 done, 0 no buffer, -1 no card. */
s32 allocSaveBuffer(void) {
    struct SaveWriter *writer = &SAVE_WRITER;
    s32 pageSize;
    s32 size;

    if (openBackup(0x1001, &data_021db5f8) == 0) {
        setDisplayFlag4();
        setDisplayFlag2();
        return -1;
    }
    pageSize       = getBackupPageSize();
    size           = (~(pageSize - 1) & SAVE_SIZE) + (((pageSize - 1) & SAVE_SIZE) ? pageSize : 0);
    writer->buffer = heapAlloc(size, 4);
    if (setBackupChunkLayout(writer->buffer, size) != 0) {
        return 1;
    }
    setDisplayFlag4();
    setDisplayFlag2();
    return 0;
}

/* Frees the save writer's buffer. */
void freeSaveBuffer(void) {
    struct SaveWriter *writer = &SAVE_WRITER;
    void *buffer;

    if (writer->buffer == NULL) {
        return;
    }
    buffer = writer->buffer;
    heapFree(buffer);
    writer->buffer = NULL;
}

/* Runs the save writer: starts the pending request, waits for it to finish,
 * and recovers from errors. */
s32 runSaveWriter(void) {
    struct SaveWriter *writer = &SAVE_WRITER;
    s32 result;

    runBackupRequest();
    /* match depends on: case 0 and the default share the request handling
     * body, cases 8-11 are listed to give the target's 0-11 jump table, and
     * case 7 is written before case 6 for the block layout. */
    switch (writer->state) {
        case 0:
        default:
            if (writer->requests[2] != 0) {
                writer->tries[2]    = 1;
                writer->requests[2] = 0;
                result              = allocSaveBuffer();
                if (result != 1) {
                    return result;
                }
                if (isBackupDone() == 0 || startBackupFill() == 0) {
                    writer->state = 9999;
                    return 1;
                }
                writer->state = 1;
                break;
            }
            if (writer->requests[3] != 0) {
                writer->tries[3]++;
                writer->requests[3] = 0;
                result              = allocSaveBuffer();
                if (result != 1) {
                    return result;
                }
                if (isBackupDone() == 0 || startBackupFill() == 0) {
                    writer->state = 9999;
                    return 1;
                }
                writer->state = 1;
                break;
            }
            if (writer->requests[1] != 0) {
                writer->tries[1]    = 1;
                writer->requests[1] = 0;
                result              = allocSaveBuffer();
                if (result != 1) {
                    return result;
                }
                memcpy(writer->buffer, &data_021db5f8, SAVE_SIZE);
                if (isBackupDone() == 0 || startBackupWrite(&data_021db5f8, SAVE_SIZE) == 0) {
                    writer->state = 9999;
                    return 1;
                }
                writer->state = 1;
                break;
            }
            if (writer->requests[0] != 0) {
                writer->tries[0]++;
                writer->requests[0] = 0;
                result              = allocSaveBuffer();
                if (result != 1) {
                    return result;
                }
                if (isBackupDone() == 0 || startBackupRead(&data_021db5f8, SAVE_SIZE) == 0) {
                    writer->state = 9999;
                    return 1;
                }
                writer->state = 1;
                break;
            }
            break;
        case 1:
            if (getBackupResult() != 0) {
                writer->state = 9999;
                break;
            }
            if (isBackupFinished() == 0) {
                break;
            }
            freeSaveBuffer();
            if (writer->tries[3] == 1) {
                writer->state       = 0;
                writer->requests[3] = 1;
                break;
            }
            writer->state = 0;
            if (writer->requests[0] == 0) {
                writer->tries[0] = 0;
            }
            if (writer->requests[1] == 0) {
                writer->tries[1] = 0;
            }
            if (writer->requests[2] == 0) {
                writer->tries[2] = 0;
            }
            if (writer->requests[3] == 0) {
                writer->tries[3] = 0;
            }
            setDisplayFlag4();
            setDisplayFlag2();
            break;
        case 9999:
            switch (getBackupResult()) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    resetBackupState();
                    writer->state       = 0;
                    writer->requests[0] = 0;
                    writer->requests[1] = 0;
                    writer->requests[2] = 0;
                    writer->requests[3] = 0;
                    writer->tries[0]    = 0;
                    writer->tries[1]    = 0;
                    writer->tries[2]    = 0;
                    writer->tries[3]    = 0;
                    freeSaveBuffer();
                    settleBackupResult();
                    setDisplayFlag4();
                    setDisplayFlag2();
                    return 0;
                case 7:
                    if (writer->tries[0] >= 2) {
                        resetBackupState();
                        writer->state       = 0;
                        writer->requests[0] = 0;
                        writer->requests[1] = 0;
                        writer->requests[2] = 0;
                        writer->requests[3] = 0;
                        writer->tries[0]    = 0;
                        writer->tries[1]    = 0;
                        writer->tries[2]    = 0;
                        writer->tries[3]    = 0;
                        freeSaveBuffer();
                        settleBackupResult();
                        setDisplayFlag4();
                        setDisplayFlag2();
                        return 0;
                    }
                    writer->state       = 0;
                    writer->requests[0] = 1;
                    writer->requests[1] = 0;
                    writer->requests[2] = 1;
                    writer->requests[3] = 0;
                    writer->tries[1]    = 0;
                    writer->tries[2]    = 0;
                    writer->tries[3]    = 0;
                    freeSaveBuffer();
                    settleBackupResult();
                    break;
                case 6:
                    writer->state       = 0;
                    writer->requests[0] = 0;
                    writer->requests[1] = 0;
                    writer->requests[2] = 0;
                    writer->requests[3] = 0;
                    writer->tries[0]    = 0;
                    writer->tries[1]    = 0;
                    writer->tries[2]    = 0;
                    writer->tries[3]    = 0;
                    freeSaveBuffer();
                    settleBackupResult();
                    setDisplayFlag4();
                    setDisplayFlag2();
                    return 0;
                case 0:
                case 8:
                case 9:
                case 10:
                case 11:
                default:
                    writer->state       = 0;
                    writer->requests[0] = 0;
                    writer->requests[1] = 0;
                    writer->requests[2] = 0;
                    writer->requests[3] = 0;
                    writer->tries[0]    = 0;
                    writer->tries[1]    = 0;
                    writer->tries[2]    = 0;
                    writer->tries[3]    = 0;
                    freeSaveBuffer();
                    settleBackupResult();
                    setDisplayFlag4();
                    setDisplayFlag2();
                    return -1;
            }
    }
    return 1;
}

/* Whether the Digiconvert screen is closed. */
u8 isDigiconvertClosed(void) {
    u8 closed;

    if (DIGICONVERT == NULL) {
        closed = TRUE;
    } else {
        closed = FALSE;
    }
    return closed;
}

/* Ends the screen: frees what unloadDigiconvert does, then the task's blocks. */
void closeDigiconvert(struct Digiconvert *digiconvert) {
    void *block;

    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    freeDigiconvertBgs(digiconvert);
    freeDigiconvertBackground();
    freeDigiconvertFonts();
    if (digiconvert->windows[0] != 0xFF) {
        closeWindow(digiconvert->windows[0]);
        digiconvert->windows[0] = 0xFF;
    }
    if (digiconvert->windows[1] != 0xFF) {
        closeWindow(digiconvert->windows[1]);
        digiconvert->windows[1] = 0xFF;
    }
    if (digiconvert->windows[2] != 0xFF) {
        closeWindow(digiconvert->windows[2]);
        digiconvert->windows[2] = 0xFF;
    }
    if (digiconvert->windows[3] != 0xFF) {
        closeWindow(digiconvert->windows[3]);
        digiconvert->windows[3] = 0xFF;
    }
    if (digiconvert->windows[4] != 0xFF) {
        closeWindow(digiconvert->windows[4]);
        digiconvert->windows[4] = 0xFF;
    }
    if (digiconvert->buttons != -1) {
        closeButtonGroup(digiconvert->buttons);
        digiconvert->buttons = -1;
    }
    releaseMenuDisplays();
    block = digiconvert->work;
    heapFree(block);
    block = digiconvert->order;
    heapFree(block);
    block = digiconvert->scroll;
    heapFree(block);
    block = digiconvert->unk34;
    heapFree(block);
}

/* Frees the screen's graphics, windows and buttons, keeping its blocks. */
void unloadDigiconvert(struct Digiconvert *digiconvert) {
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    freeDigiconvertBgs(digiconvert);
    freeDigiconvertBackground();
    freeDigiconvertFonts();
    if (digiconvert->windows[0] != 0xFF) {
        closeWindow(digiconvert->windows[0]);
        digiconvert->windows[0] = 0xFF;
    }
    if (digiconvert->windows[1] != 0xFF) {
        closeWindow(digiconvert->windows[1]);
        digiconvert->windows[1] = 0xFF;
    }
    if (digiconvert->windows[2] != 0xFF) {
        closeWindow(digiconvert->windows[2]);
        digiconvert->windows[2] = 0xFF;
    }
    if (digiconvert->windows[3] != 0xFF) {
        closeWindow(digiconvert->windows[3]);
        digiconvert->windows[3] = 0xFF;
    }
    if (digiconvert->windows[4] != 0xFF) {
        closeWindow(digiconvert->windows[4]);
        digiconvert->windows[4] = 0xFF;
    }
    if (digiconvert->buttons != -1) {
        closeButtonGroup(digiconvert->buttons);
        digiconvert->buttons = -1;
    }
}

/* The task's onEnd: forgets the screen. */
void onDigiconvertEnd(void) {
    DIGICONVERT = NULL;
}

/* Opens the Digiconvert screen: loads the overlay, makes its task and blocks,
 * sets up its backgrounds and shows it. */
void openDigiconvert(void) {
    struct Digiconvert *digiconvert;

    loadOverlay(3);
    closeDebugPrint();
    stopDebugPrint();
    startMenuDisplaysTask();
    setupDisplayModeScreens(8);
    digiconvert             = (struct Digiconvert *) createTask(tickDigiconvert, 0x11A);
    DIGICONVERT             = digiconvert;
    digiconvert->task.onEnd = onDigiconvertEnd;
    digiconvert->work       = heapAlloc(sizeof(struct DigiconvertWork), 4);
    memset(digiconvert->work, 0, sizeof(struct DigiconvertWork));
    loadDigiconvertSpecies(digiconvert);
    digiconvert->work->list = digiconvert->work->lists[3];
    fillConvertListById(digiconvert->work->lists[0]);
    fillConvertListByGameOrder(digiconvert->work->lists[1]);
    sortConvertListByIcon(digiconvert->work->lists[2]);
    sortConvertListByScan(digiconvert->work->lists[3]);
    clearSpeciesList(digiconvert->work->lists[4]);
    digiconvert->order = heapAlloc(sizeof(struct DigiconvertOrder), 4);
    CLEAR(digiconvert->order, sizeof(struct DigiconvertOrder));
    digiconvert->order->order = 1;
    digiconvert->scroll       = heapAlloc(sizeof(struct DigiconvertScroll), 4);
    CLEAR(digiconvert->scroll, sizeof(struct DigiconvertScroll));
    digiconvert->unk34 = heapAlloc(12, 4);
    CLEAR(digiconvert->unk34, 12);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    digiconvert->species       = -1;
    digiconvert->scrollBar     = -1;
    digiconvert->buttons       = -1;
    digiconvert->unk40         = -1;
    digiconvert->choiceButtons = -1;
    digiconvert->windows[0]    = 0xFF;
    digiconvert->windows[1]    = 0xFF;
    digiconvert->windows[2]    = 0xFF;
    digiconvert->windows[3]    = 0xFF;
    digiconvert->windows[4]    = 0xFF;
    digiconvert->unk9E         = 0;
    loadDigiconvertBgs(digiconvert);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadDigiconvertFonts();
    loadDigiconvertBackground();
}

/* Comes back to the screen: as openDigiconvert makes it, keeping the lists and
 * the species' data. */
void reloadDigiconvert(void) {
    struct Digiconvert *digiconvert;
    struct DigiconvertWork *work;

    closeDebugPrint();
    stopDebugPrint();
    setupDisplayModeScreens(8);
    digiconvert             = DIGICONVERT;
    digiconvert->task.onEnd = onDigiconvertEnd;
    sortConvertListByScan(digiconvert->work->lists[3]);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    digiconvert->species       = -1;
    work                       = digiconvert->work;
    work->list                 = work->lists[3];
    digiconvert->order->order  = 1;
    digiconvert->scrollBar     = -1;
    digiconvert->buttons       = -1;
    digiconvert->unk40         = -1;
    digiconvert->choiceButtons = -1;
    digiconvert->windows[0]    = 0xFF;
    digiconvert->windows[1]    = 0xFF;
    digiconvert->windows[2]    = 0xFF;
    digiconvert->windows[3]    = 0xFF;
    digiconvert->windows[4]    = 0xFF;
    digiconvert->unk9E         = 0;
    loadDigiconvertBgs(digiconvert);
    setMainWindowBackgrounds(2, 1);
    setSubWindowBackgrounds(2, 1);
    loadDigiconvertFonts();
    loadDigiconvertBackground();
}
