#include "link/wifi_friend_code.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/link_start.h"
#include "link/wifi.h"
#include "link/wifi_friend_roster.h"
#include "nitro/gx.h"
#include "title/title_menu.h"

/* Starts script program 102: the Wi-Fi menu that shows the own Friend Code. */
void startFriendCodeMenu(void) {
    struct WifiMenu *menu;
    struct WifiMenuWork *work;

    setupDisplayModeScreens(9);
    menu              = createTask(runFriendCodeMenu, 0x11B);
    menu->task.onEnd  = onFriendCodeMenuEnd;
    WIFI_MENU_TASK_ID = getTaskId(menu);
    WIFI_MENU         = menu;
    work              = heapAlloc(sizeof(struct WifiMenuWork), 4);
    menu->work        = work;
    memset(menu->work, 0, sizeof(struct WifiMenuWork));
    menu->state = 0;
    menu->unk26 = 0;
    menu->unk28 = 0;
}

/* Runs the Friend Code menu's task: sets up its backgrounds, sprite and fonts,
 * shows the own Friend Code, and waits for a button or a touch to end it. */
void runFriendCodeMenu(void) {
    struct WifiMenu *menu;
    s64 key;
    u16 *buffer;

    menu = (struct WifiMenu *) getCurrentTask();
    emptyBgLinkHook();
    /* The state is a halfword: the cast reads and steps it unsigned. */
    switch ((u16) menu->state) {
        case 0:
            setMainBgOffset(0, 0, 0);
            setMainBgOffset(1, 0, 0);
            setMainBgOffset(2, 0, 0);
            setMainBgOffset(3, 0, 0);
            setSubBgOffset(0, 0, 0);
            setSubBgOffset(1, 0, 0);
            setSubBgOffset(2, 0, 0);
            setSubBgOffset(3, 0, 0);
            setSubWindowBackgrounds(2, 1);
            setMainWindowBackgrounds(2, 1);
            loadWifiMenuFonts();
            menu->state = (u16) menu->state + 1;
            return;
        case 1:
            loadSubBgGraphicsDefault(&menu->work->bgs[1], 0x72, 0, 0);
            loadMainBgGraphicsDefault(&menu->work->bgs[0], 0x72, 0, 0);
            menu->sprite   = createMainSprite(0x40C, 0, 0xC0, 0, 0);
            menu->unk64[0] = startSubPaletteFlash(1, 0xC, 6, 1, 10000);
            menu->unk64[1] = startSubPaletteFlash(0x11, 8, 6, 1, 10000);
            menu->unk6C[0] = startMainPaletteFlash(1, 0xC, 6, 1, 10000);
            menu->unk6C[1] = startMainPaletteFlash(0x11, 8, 6, 1, 10000);
            menu->state    = 10;
            return;
        case 10:
            key = getWifiFriendKey(data_021db618);
            if (key == 0) {
                openFarmMessage(0xC9, 1, 4, 0xC, 0xF, 0x806);
            } else {
                buffer = (u16 *) allocVramTransferData(0x1A);
                formatNumber64(key, 0xC, buffer, 1);
                setTextArg(0, buffer);
                openFarmMessage(0xC8, 1, 4, 0xC, 0xF, 6);
            }
            menu->state = (u16) menu->state + 1;
            return;
        case 11:
            menu->state = (u16) menu->state + 1;
            return;
        case 12:
            if (!(getPadPressed() & 1) && !(getPadPressed() & 2) && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            menu->state = 0x270F;
            return;
        case 0x270F:
            freeFriendCodeMenu();
            endTask(menu);
            return;
    }
}

/* The Friend Code menu's onEnd. */
void onFriendCodeMenuEnd(void) {
    struct WifiMenu *menu;
    void *work;

    menu = (struct WifiMenu *) getCurrentTask();
    work = menu->work;
    heapFree(work);
    menu->work        = NULL;
    WIFI_MENU_TASK_ID = -1;
    WIFI_MENU         = NULL;
}

/* Frees the Friend Code menu's sprite, backgrounds, pictures and fonts. */
void freeFriendCodeMenu(void) {
    struct WifiMenu *menu;

    if (WIFI_MENU == NULL) {
        return;
    }
    menu = findTask(WIFI_MENU_TASK_ID);
    freeMainSprite(menu->sprite);
    freeMainSprites();
    freeSubSprites();
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    freeBgGraphics(&menu->work->bgs[1]);
    freeBgGraphics(&menu->work->bgs[0]);
    stopSubPaletteEffectsButFades(menu->unk64[0]);
    stopSubPaletteEffectsButFades(menu->unk64[1]);
    stopMainPaletteEffectsButFades(menu->unk6C[0]);
    stopMainPaletteEffectsButFades(menu->unk6C[1]);
    freeWifiMenuFonts();
    clearWifiMenuScreens();
}

/* Whether the Wi-Fi menu has ended. */
u8 isFriendCodeMenuEnded(void) {
    u8 ended;

    if (WIFI_MENU == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* Sets up the displays and backgrounds for script program 104's save and the
 * Friend Code menu. */
void setupWifiMenuDisplay(void) {
    initMainVramStacks(1, 0, 1, 1, 1);
    initSubVramStacks(1, 0, 1, 1, 1);
    REG_POWCNT1 |= 0x8000;
    GX_SetBankForBG(1);
    GX_SetBankForSubBG(4);
    GX_SetBankForOBJ(2);
    GX_SetBankForSubOBJ(8);
    GX_SetGraphicsMode(1, 0, 0);
    GXS_SetGraphicsMode(0);
    REG_DISPCNT    = (REG_DISPCNT & 0xFFCFFFEF) | 0x00200010;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & 0xFFCFFFEF) | 0x00200010;
    setMainLayersShown(0x1F);
    setSubLayersShown(0x1F);
    setMainBgPriorities(0, 1, 2, 3);
    setSubBgPriorities(0, 1, 2, 3);
    REG_DISPCNT &= ~0x38000000;
    REG_DISPCNT &= ~0x07000000;
    GX_SetBankForBGExtPltt(0x10);
    GX_SetBankForOBJExtPltt(0x20);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & 0x43) | 0x4004;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & 0x43) | 0x4208;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & 0x43) | 0x4410;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x4614;
    REG_BG0CNT    = (REG_BG0CNT & 0x43) | 0x4004;
    REG_BG1CNT    = (REG_BG1CNT & 0x43) | 0x4208;
    REG_BG2CNT    = (REG_BG2CNT & 0x43) | 0x4410;
    REG_BG3CNT    = (REG_BG3CNT & 0x43) | 0x4614;
}

/* Starts script program 104, which saves the game. */
void startProgram104(void) {
    struct Program104 *task;
    struct Program104Work *work;

    setupWifiMenuDisplay();
    task                = createTask(runProgram104, 0x11B);
    PROGRAM_104_TASK_ID = getTaskId(task);
    PROGRAM_104         = task;
    task->task.onEnd    = onProgram104End;
    task->state         = 0;
    task->unk22         = 0;
    work                = heapAlloc(sizeof(struct Program104Work), 4);
    task->work          = work;
    memset(task->work, 0, sizeof(struct Program104Work));
    task->work->unk30 = 0xFFFF;
    task->work->unk50 = 0;
}

/* Program 104's onEnd. */
void onProgram104End(void) {
    void *work;

    work = ((struct Program104 *) getCurrentTask())->work;
    heapFree(work);
    PROGRAM_104_TASK_ID = -1;
    PROGRAM_104         = NULL;
}
