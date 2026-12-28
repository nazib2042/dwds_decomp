#include "link/wifi_friend_roster.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/data.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/save/save_data.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/farm_groups.h"
#include "link/link_start.h"
#include "link/wifi.h"
#include "link/wifi_connect.h"
#include "link/wifi_friend_roster_data.h"
#include "menus/widgets/scroll_bar.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "title/title_menu.h"

/* Runs the friend roster menu's task: sets up its backgrounds, sprites and
 * message, opens the friend roster list, and handles the selected friend. */
void runFriendRosterMenu(void) {
    /* match depends on the declaration order (menu after message and text) and
     * on passing &menu->message to the calls but message to drawWindowImage: they
     * give the original's registers and argument order. */
    struct TextWindow *message;
    u16 *text;
    struct WifiMenu *menu;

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
            message         = &menu->message;
            text            = getMenuHelpText(0x44);
            message->flags  = 4;
            message->unk4   = 2;
            message->unkA   = allocMainVram(2, 0x30);
            message->font   = 0;
            message->width  = measureShortTextWidth(0, text) + 2;
            message->height = 2;
            message->unk1C  = (void *) -1;
            message->unk20  = (void *) -1;
            initTextCanvas(&menu->message);
            printExpandedTextClearFlags(&menu->message, text);
            drawWindowImage(5, 0x15, message);
            if (menu->message.width != 0 && menu->message.height != 0) {
                freeWindowImage(&menu->message);
                memset(&menu->message, 0, sizeof(struct TextWindow));
            }
            openFriendRosterList(0, 0, 3, 2, 1);
            menu->state = (u16) menu->state + 1;
            return;
        case 11:
            menu->state = 20;
            return;
        case 20:
            /* match depends on the three termination results keeping separate
             * arms: each gets its own block in the jump table. */
            switch (getFriendRosterListResult()) {
                case -2:
                    menu->state = 0x270F;
                    return;
                case -10:
                    menu->state = 0x270F;
                    return;
                case -3:
                    menu->state = (u16) menu->state + 1;
                    return;
                case -1:
                    break;
                case 1:
                    menu->state = 0x270F;
                    return;
            }
            if (isSpriteTapped((u16) menu->sprite) != 0) {
                menu->state = (u16) menu->state + 2;
            }
            return;
        case 21:
            menu->friendKey = getPickedFriendKey();
            menu->friendRow = getPickedFriendRow();
            if (getPickedFriendType() == 0) {
                freeFriendRosterList();
                menu->state = 100;
                return;
            }
            /* match depends on storing the top row in the field before reading
             * the cursor. */
            menu->friendIndex = getFriendRosterListTop();
            menu->friendIndex = (s16) (menu->friendIndex + getFriendRosterListCursor());
            freeFriendRosterList();
            menu->state = 90;
            return;
        case 22:
            freeFriendRosterList();
            menu->state = 0x270F;
            return;
        case 100:
            openFarmMessage(0xB0, 1, 4, 0xC, 0xF, 6);
            menu->state = (u16) menu->state + 1;
            return;
        case 101:
            if (!(getPadPressed() & 1) && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            menu->state = 10;
            return;
        case 90:
            setTextArg(0, menu->friendRow);
            openFarmMessage(0xAD, 1, 4, 0xC, 0xF, 4);
            menu->state = (u16) menu->state + 1;
            return;
        case 91:
            switch (getMessageWindowResult()) {
                case 0:
                    openFarmMessage(0xAE, 1, 4, 0xC, 0xF, 6);
                    menu->state = (u16) menu->state + 1;
                    return;
                case 1:
                    closeMessageWindow();
                    menu->state = 10;
                    return;
            }
            return;
        case 92:
            deleteFriend((struct WifiData *) data_021db618, menu->friendIndex);
            removeFriendRosterRow(menu->friendIndex);
            menu->state = (u16) menu->state + 1;
            return;
        case 93:
            openFarmMessage(0xAF, 1, 4, 0xC, 0xF, 6);
            menu->state = (u16) menu->state + 1;
            return;
        case 94:
            if (!(getPadPressed() & 1) && getTouchPressed() == 0) {
                return;
            }
            menu->state = 30;
            return;
        case 30:
            openFarmMessage(0x95, 1, 4, 0xC, 0xF, 6);
            menu->state = (u16) menu->state + 1;
            menu->unk28 = 0;
            return;
        case 31:
            if (menu->unk28++ <= 0x10) {
                return;
            }
            runSaveWriter();
            requestSaveWriter1And3();
            menu->state = (u16) menu->state + 1;
            menu->unk28 = 0;
            return;
        case 32:
            /* match depends on the unsigned compare: runSaveWriter() <= 0
             * compiles with add and an unsigned compare. */
            if ((u32) (runSaveWriter() + 1) <= 1) {
                closeMessageWindow();
                menu->state = 40;
                return;
            }
            if (isSaveWriterIdle() == 0) {
                return;
            }
            openFarmMessage(0x96, 1, 4, 0xC, 0xF, 6);
            menu->state = (u16) menu->state + 1;
            return;
        case 33:
            if (!(getPadPressed() & 1) && getTouchPressed() == 0) {
                return;
            }
            closeMessageWindow();
            menu->state = 10;
            return;
        case 40:
            openFarmMessage(0x97, 1, 4, 0xC, 0xF, 0x806);
            menu->state = (u16) menu->state + 1;
            return;
        case 41:
            /* waits with the message up */
            return;
        case 0x270F:
            freeFriendRosterMenu();
            endTask(menu);
            return;
    }
}

/* Clears both screens' backgrounds, sprites and blending. */
void clearWifiMenuScreens(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    GX_ResetBankForBG();
    GX_ResetBankForOBJ();
    GX_ResetBankForBGExtPltt();
    GX_ResetBankForOBJExtPltt();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    GX_ResetBankForSubBG();
    GX_ResetBankForSubOBJ();
    GX_ResetBankForSubBGExtPltt();
    GX_ResetBankForSubOBJExtPltt();
    G2_BlendNone();
    G2S_BlendNone();
}

/* Loads the Wi-Fi menus' fonts. */
void loadWifiMenuFonts(void) {
    loadMainFontEntry(1, 0, 0xE);
    loadMainFontEntry(2, 1, 0xE);
    loadMainFontEntry(5, 2, 0xE);
    loadMainFontEntry(0, 3, 0xF);
}

/* Frees the Wi-Fi menus' fonts. */
void freeWifiMenuFonts(void) {
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(5);
    releaseMainGfxSlotsWithFile(0);
}

/* Opens the friend roster's list, unless it is open. */
void openFriendRosterList(s16 top, s16 cursor, s16 c, s16 d, u16 e) {
    struct FriendRosterList *list;

    if (FRIEND_ROSTER_LIST != NULL) {
        return;
    }
    list                       = createTask(runFriendRosterList, 0x11B);
    list->task.onEnd           = onFriendRosterListEnd;
    FRIEND_ROSTER_LIST_TASK_ID = getTaskId(list);
    FRIEND_ROSTER_LIST         = list;
    list->state                = 0;
    list->unk1E                = 0;
    list->top                  = top;
    list->cursor               = cursor;
    list->unk2C                = -1;
    list->result               = 0;
    memset(&list->window, 0, sizeof(struct TextWindow));
    list->unk78 = c;
    list->unk7A = d;
    list->unk7C = e;
}

/* Frees the friend roster list: its palette effect, button group, windows,
 * scroll bar, sprites, graphics slot and task. */
void freeFriendRosterList(void) {
    struct FriendRosterList *list;

    if (FRIEND_ROSTER_LIST == NULL) {
        return;
    }
    list = findTask(FRIEND_ROSTER_LIST_TASK_ID);
    if (list->unk74 != -1) {
        restoreMainPalette((s16) (list->unk78 << 4), 0x10);
        stopMainPaletteEffects(list->unk74);
        list->unk74 = -1;
    }
    if (list->unk2C != -1) {
        closeButtonGroup(list->unk2C);
        list->unk2C = -1;
    }
    if (list->unk27 != 0xFF) {
        closeWindow(list->unk27);
        list->unk27 = 0xFF;
    }
    if (list->unk28 != 0xFF) {
        closeWindow(list->unk28);
        list->unk28 = 0xFF;
    }
    if (list->window.width != 0 && list->window.height != 0) {
        freeWindowImage(&list->window);
        memset(&list->window, 0, sizeof(struct TextWindow));
    }
    closeScrollBar(list->unk48);
    freeMainSprite(list->unk34);
    freeMainSprite(list->unk3C);
    freeMainSprite(list->unk40);
    freeMainSprite(list->unk44);
    if ((list->unk7C & 4) == 0) {
        freeMainSprite(list->unk38);
    }
    releaseFontSlot(list->unk26);
    endTask(list);
}

/* The friend roster list's onEnd. */
void onFriendRosterListEnd(void) {
    FRIEND_ROSTER_LIST_TASK_ID = -1;
    FRIEND_ROSTER_LIST         = NULL;
}

/* Runs the friend roster list's task: makes its windows, sprites and touch
 * buttons, waits for the result, and frees it at the end. */
void runFriendRosterList(void) {
    /* match depends on the declaration order: i, window and list take r10, r9
     * and r8. */
    s32 i;
    struct WindowParams params;
    struct ScrollBarParams scrollParams;
    struct Window *window;
    struct FriendRosterList *list;

    list = (struct FriendRosterList *) getCurrentTask();
    /* The state is a halfword: the cast reads and steps it unsigned. */
    switch ((u16) list->state) {
        case 0:
            list->unk26     = loadMainFontFileSlot(0x71, -1, (s8) list->unk78);
            params.flags    = 0;
            params.x        = 7;
            params.y        = 0;
            params.gfxSlot  = list->unk26;
            params.unk8     = 0;
            params.unkA     = 0x17;
            params.width    = 0x12;
            params.height   = 4;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xFFFF;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            list->unk27     = createWindow(&params);
            params.flags    = 0;
            params.x        = 1;
            params.y        = 4;
            params.gfxSlot  = list->unk26;
            params.unk8     = 0;
            params.unkA     = 0x2D;
            params.width    = 0x1E;
            params.height   = 0xE;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xD8;
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            list->unk28     = createWindow(&params);
            list->unk34     = createMainSprite(0x3F0, 0x80, 0x18, (u16) list->unk7A, 0);
            setMainSpriteAnim(list->unk34, 4, -1);
            if ((list->unk7C & 4) == 0) {
                list->unk38 = createMainSprite(0x423, 9, 0x90, (u16) (list->unk7A + 1), 0);
            }
            list->state = (u16) list->state + 1;
            return;
        case 1:
            window      = getWindow(list->unk28);
            list->unk24 = list->cursor;
            list->unk2C = createButtonGroup(1, list->top, onFriendRosterListButton);
            for (i = 0; i < 6; i++) {
                addRectButton((s16) (window->x * 8), (s16) ((window->y + i * 2 + 1) * 8), 0xE0, 0x10, 0, list->unk2C);
            }
            /* match depends on the returning function pointer call: the game's
             * startMainPaletteBlink returns the effect index, though the
             * prototype in palette_buffers.h says void. */
            list->unk74 = ((s32(*)(s32, s32, s32, s32, s16, s16, s16)) startMainPaletteBlink)(
                (s16) (list->unk78 * 0x10 + 0xA + list->top), 1, 0x7FFF, 0x50, 1, 2, 10000);
            list->unk3C = createMainSprite(0x3A1, 0, 0, (u16) (list->unk7A + 1), 0);
            list->unk40 = createMainSprite(0x3A7, 0x70, 0x18, (u16) (list->unk7A + 1), 0);
            addMainSpriteFlags(list->unk40, 0x10);
            list->unk44 = createMainSprite(0x3A8, 0x70, 0x88, (u16) (list->unk7A + 1), 0);
            addMainSpriteFlags(list->unk44, 0x10);
            scrollParams.value   = 0;
            scrollParams.rows    = 6;
            scrollParams.count   = 0x10;
            scrollParams.x       = 0xE8;
            scrollParams.y       = 0x28;
            scrollParams.width   = 0x10;
            scrollParams.height  = 0x60;
            scrollParams.sprite  = list->unk3C;
            scrollParams.spriteX = 0;
            scrollParams.spriteY = -8;
            list->unk48          = createScrollBar(0, &scrollParams);
            list->state          = (u16) list->state + 1;
            return;
        case 2:
            drawFriendRosterRows(list);
            list->state = 10;
            return;
        case 10:
            if (list->result == 1) {
                list->state = 90;
                return;
            }
            if (list->result == -1) {
                if ((list->unk7C & 8) != 0) {
                    list->state = 90;
                } else {
                    list->state = 0x270F;
                }
                return;
            }
            if (list->result == -2) {
                list->state = 90;
                return;
            }
            return;
        case 90:
            /* waits for the menu to end */
            return;
        case 0x270F:
            freeFriendRosterList();
            return;
    }
}
