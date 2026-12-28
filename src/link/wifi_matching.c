/* The matching session's work, choice and profiles need the screen header's
 * full struct view. */
#define LINK_WIFI_MATCHING_SCREEN_SOURCE
#define WIFI_MATCHING_SOURCE
#include "link/wifi_matching.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/farm_task.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/wifi.h"
#include "link/wifi_connect.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"

/* Opens the quest window's windows and sprites, then draws its quest. */
void runQuestWindow(void) {
    struct QuestWindow *questWindow;
    struct Window *window;
    struct WindowParams params;
    struct Rect rect;

    questWindow = (struct QuestWindow *) getCurrentTask();
    if (questWindow->unk1E != 0) {
        questWindow->unk1E--;
        return;
    }
    /* match depends on every case ending in break: mwcc then puts the
     * epilogue's add sp before the final state store. */
    switch (questWindow->state) {
        case 0:
            questWindow->font = loadMainFontFileSlot(0x61, -1, questWindow->unk20);
            questWindow->state++;
            break;
        case 1:
            params.flags        = 0;
            params.x            = 0;
            params.y            = 0;
            params.gfxSlot      = questWindow->font;
            params.unk8         = 0;
            params.unkA         = 0x34;
            params.width        = 0x20;
            params.height       = 7;
            params.unk10        = 0;
            params.unk12        = 0;
            params.unk14        = 0xA0;
            params.unk16        = 0xFFFF;
            params.unk18        = 0xFFFF;
            params.callback     = NULL;
            questWindow->unk27  = createWindow(&params);
            params.flags        = 0x2000;
            params.x            = 1;
            params.y            = 7;
            params.gfxSlot      = questWindow->font;
            params.unk8         = 0;
            params.unkA         = 0;
            params.width        = 0x1D;
            params.height       = 0x10;
            params.unk10        = 0;
            params.unk12        = 0;
            params.unk14        = 0xF0;
            params.unk16        = 0xFFFF;
            params.unk18        = 0xFFFF;
            params.callback     = NULL;
            questWindow->window = createWindow(&params);
            rect.x              = 0;
            rect.y              = 0;
            rect.width          = 0x12;
            rect.height         = 0x10;
            drawWindowFrame20(questWindow->window, questWindow->font, rect, 0, 0);
            window = getWindow(questWindow->unk27);
            /* match depends on the s16 casts: the target narrows the sprite
             * coordinates to s16. */
            window->sprites[0] = createLoopingSubSprite(0x3E5, (s16) (window->x * 8), (s16) (window->y * 8),
                                                        (u16) (questWindow->unk21 + 3), 0, 0, 0, 0);
            drawWindowText(questWindow->unk27, 9, 2, 0x14, 4, getTableString(data_0211738c, 0), 0, 2, 0x80);
            window             = getWindow(questWindow->window);
            window->sprites[0] = createLoopingSubSprite(0x3E3, 0x3E7, 0x3E7, (u16) (questWindow->unk21 + 1), 0, 0, 0, 2);
            window->sprites[1] = createLoopingSubSprite(0x3E3, 0x3E7, 0x3E7, (u16) (questWindow->unk21 + 1), 0, 0, 0, 1);
            window->sprites[2] = createLoopingSubSprite(0x3E2, (s16) (window->x * 8 + 0x90), (s16) (window->y * 8 + 0x20),
                                                        (u16) (questWindow->unk21 + 2), 0, 0, 0, 0);
            drawQuest(questWindow->window, questWindow->unk31[questWindow->quest + questWindow->unk2C], questWindow->unk24);
            questWindow->state = 500;
            break;
        case 500:
            break;
        case 10000:
            closeQuestWindow();
            break;
    }
}

/* Draws a quest in the quest window, with the title, the quest's text and
 * the progress, rank and number it shows. */
void drawQuest(u8 windowIndex, s32 quest, u16 unk24) {
    struct Window *window;
    struct QuestRecord *entry;
    u16 text[0x20];
    void *name;
    u8 rank;

    loadTextBank(0x54);
    window = getWindow(windowIndex);
    entry  = (struct QuestRecord *) data_02127678 + quest;
    rank   = getSaveRankUnk3E34();
    fillWindowMap24(windowIndex, -1, -1, -1, -1, 0xFFFF);
    if (getFlag2BC(quest) != 0) {
        /* match depends on casting quest to s16: mwcc emits smulbb for the
         * 16-bit multiply. */
        name = getTextBankText((s16) quest * 3);
    } else {
        name = getTableString(data_0211738c, 0xF);
    }
    drawWindowText(windowIndex, 2, 1, 0xE, 2, name, 0, 2, 0x84);
    switch (unk24) {
        case 0:
            if (getFlag2BC(quest) != 0) {
                name = getTextBankText((s16) quest * 3 + 2);
            } else {
                name = getTableString(data_0211738c, 8);
            }
            drawWindowText(windowIndex, 1, 4, 0x10, 0xA, name, 0x1C, 2, 0x80);
            setMainSpritePos(window->sprites[0], 0x3E7, 0x3E7);
            break;
        case 1:
            if (rank >= entry->rank || getFlag2BC(quest) != 0) {
                name = getTextBankText((s16) quest * 3 + 1);
            } else {
                name = getTableString(data_0211738c, entry->rank + 9);
            }
            drawWindowText(windowIndex, 1, 6, 0x10, 8, name, 0x1C, 2, 0x80);
            setMainSpritePos(window->sprites[0], (u16) (window->x * 8 + 0x10), (u16) (window->y * 8 + 0x20));
            break;
    }
    if (getFlag1C9(quest) != 0) {
        setMainSpritePos(window->sprites[1], (u16) (window->x * 8 + 0x90), (u16) (window->y * 8 + 8));
        setMainSpriteAnim(window->sprites[1], 1, -1);
    } else if (getFirstSetQuestIndex() == quest) {
        setMainSpritePos(window->sprites[1], (u16) (window->x * 8 + 0x90), (u16) (window->y * 8 + 8));
        setMainSpriteAnim(window->sprites[1], 0, -1);
    } else {
        setMainSpritePos(window->sprites[1], 0x3E7, 0x3E7);
    }
    if (getFirstSetQuestIndex() == quest && SAVE->unk443C != 0) {
        if (SAVE->unk443C == -244) {
            name = getSpeciesShortName(0xB);
        } else {
            name = getDigimonName(SAVE->unk443C);
        }
    } else {
        name = getTableString(data_0211738c, 0x10);
    }
    drawWindowText(windowIndex, 0x15, 6, 8, 2, name, 0xBC, 2, 0x88);
    drawWindowText(windowIndex, 0x15, 0xA, 8, 2, getTamerRankName((u16) entry->rank), 0xD0, 2, 0x88);
    formatSignedNumberText(entry->points, 5, text);
    drawWindowText(windowIndex, 0x17, 0xD, 6, 2, text, 0xE0, 2, 0x88);
}

/* Shows a quest in the quest window, if it is open. */
void showQuestWindowQuest(s32 quest, u16 unk24) {
    struct QuestWindow *window;

    if (getUiFlag(UI_FLAG_QUEST_WINDOW) == 0) {
        return;
    }
    window        = findTask(QUEST_WINDOW_TASK_ID);
    window->unk24 = unk24;
    drawQuest(window->window, quest, unk24);
}

/* Closes the quest window, if it is open. */
void closeQuestWindow(void) {
    struct QuestWindow *window;

    if (getUiFlag(UI_FLAG_QUEST_WINDOW) == 0) {
        return;
    }
    window = findTask(QUEST_WINDOW_TASK_ID);
    closeWindow(window->window);
    closeWindow(window->unk27);
    releaseGfxSlot(window->font);
    endTask(window);
    QUEST_WINDOW_TASK_ID = 0;
    clearUiFlag(UI_FLAG_QUEST_WINDOW);
    freeTextBank();
}

/* Calls runLinkStateMachine; for mode 2, first gives getWifiUserDataAddress's buffer the
 * save's Wi-Fi block. */
void syncWifiSaveAndDispatch(s32 mode, s32 unk) {
    s32 dest;

    if (mode == 2 && readLinkState() != 0) {
        dest = getWifiUserDataAddress();
        if (dest != 0) {
            MI_CpuCopy8(dest, data_021db618, sizeof(struct WifiData));
        }
    }
    runLinkStateMachine(mode, unk);
}

/* Starts the Wi-Fi matching session, with the buffers it sends and receives
 * and their size. */
void startWifiMatching(u8 *sendData, void *recvData, u32 dataSize) {
    struct WifiMatching *matching;
    const char **files;

    setupDisplayModeScreens(9);
    matching              = createTask(runWifiMatching, 0x103);
    matching->task.onEnd  = onWifiMatchingEnd;
    WIFI_MATCHING_TASK_ID = getTaskId(matching);
    WIFI_MATCHING         = matching;
    matching->unk28       = 0;
    matching->state       = 0;
    matching->unk2C       = 0;
    matching->wait        = 0;
    matching->unk32       = 0;
    matching->buttons     = -1;
    matching->unk38       = 0;
    matching->unk60       = allocMainVram(2, 0xA);
    matching->unk62       = allocMainVram(2, 0x10);
    matching->unk64       = allocMainVram(2, 0xC);
    matching->unk66       = allocMainVram(2, 0x12);
    matching->unk68       = allocMainVram(2, 0x40);
    matching->unk6A       = allocMainVram(2, 0x14);
    matching->unk6C       = allocMainVram(2, 0x14);
    matching->work        = heapAlloc(sizeof(struct WifiMatchingWork), 4);
    memset(matching->work, 0, sizeof(struct WifiMatchingWork));
    matching->work->sprites[0] = -1;
    matching->work->sprites[1] = -1;
    matching->work->sprites[2] = -1;
    matching->work->sprites[3] = -1;
    matching->work->sprites[4] = -1;
    matching->work->sprites[5] = -1;
    matching->choice           = heapAlloc(4, 4);
    CLEAR(matching->choice, 4);
    matching->profile = heapAlloc(sizeof(struct WifiPlayer), 4);
    memset(matching->profile, 0, sizeof(struct WifiPlayer));
    matching->partner = heapAlloc(sizeof(struct WifiPlayer), 4);
    memset(matching->partner, -1, sizeof(struct WifiPlayer));
    files                              = getBgGraphicsFiles(0x71);
    matching->work->bgs[2].paletteFile = loadPaletteFile(&matching->work->bgs[2].palette, files[0]);
    matching->work->bgs[2].charFile    = loadCharFile(&matching->work->bgs[2].chars, files[1]);
    matching->work->bgs[2].screenFile  = loadScreenFile(&matching->work->bgs[2].screen, files[2]);
    matching->sendData                 = sendData;
    matching->recvData                 = recvData;
    matching->dataSize                 = dataSize;
    setReceiveBuffer(NULL, 0);
    matching->unk6E = 0;
    matching->unk6F = 0;
    matching->unk70 = 0;
    setWifiMatchingResult(1);
}

/* Ends the Wi-Fi matching session: frees its work, choice and profiles, and
 * resets the display and Wi-Fi link. */
void onWifiMatchingEnd(void) {
    struct WifiMatching *matching;

    matching = (struct WifiMatching *) getCurrentTask();
    freeBgGraphics(&matching->work->bgs[2]);
    heapFree(matching->work);
    matching->work = NULL;
    heapFree(matching->choice);
    matching->choice = NULL;
    heapFree(matching->profile);
    matching->profile = NULL;
    heapFree(matching->partner);
    matching->partner     = NULL;
    WIFI_MATCHING_TASK_ID = -1;
    WIFI_MATCHING         = NULL;
    setDisplayFlag4();
    setDisplayFlag2();
    resetLinkState();
}

/* Frees the Wi-Fi matching session's buttons, icons, sprites, backgrounds,
 * pictures and fonts, then clears both screens. */
void freeWifiMatching(void) {
    struct WifiMatching *matching;

    if (WIFI_MATCHING == NULL) {
        return;
    }
    matching = findTask(WIFI_MATCHING_TASK_ID);
    if (matching->buttons != -1) {
        closeButtonGroup(matching->buttons);
        matching->buttons = -1;
    }
    freeWifiLinkIcon();
    freeMainSprites();
    freeSubSprites();
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    freeBgGraphics(&matching->work->bgs[1]);
    freeBgGraphics(&matching->work->bgs[0]);
    freeBgGraphics(&matching->work->bgs[2]);
    stopSubPaletteEffectsButFades(matching->unk3C[0]);
    stopSubPaletteEffectsButFades(matching->unk3C[1]);
    stopMainPaletteEffectsButFades(matching->unk44[0]);
    stopMainPaletteEffectsButFades(matching->unk44[1]);
    freeWifiMatchingFonts();
    clearWifiMatchingScreens();
}

/* Whether the Wi-Fi matching session has ended. */
u8 isWifiMatchingEnded(void) {
    u8 ended;

    if (WIFI_MATCHING == NULL) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}

/* Whether the Wi-Fi matching session's unk6F is set; TRUE with no session. */
u8 isWifiMatchingComplete(void) {
    u8 set;
    struct WifiMatching *matching;

    matching = findTask(WIFI_MATCHING_TASK_ID);
    if (matching != NULL) {
        if (matching->unk6F != 0) {
            set = TRUE;
        } else {
            set = FALSE;
        }
        return set;
    }
    return TRUE;
}

/* Sets the Wi-Fi matching session's unk32 to 0x1C20. */
void forceWifiMatchingTimeout(void) {
    struct WifiMatching *matching;

    matching = findTask(WIFI_MATCHING_TASK_ID);
    if (matching != NULL) {
        matching->unk32 = 0x1C20;
    }
}

/* The Wi-Fi matching session's unk34, or 0 with no session. */
s32 getWifiMatchingResult(void) {
    struct WifiMatching *matching;

    matching = findTask(WIFI_MATCHING_TASK_ID);
    if (matching != NULL) {
        return matching->unk34;
    }
    return 0;
}

/* Clears the Wi-Fi matching session's unk34. */
void clearWifiMatchingResult(void) {
    setWifiMatchingResult(0);
}

/* Sets the Wi-Fi matching session's unk34. */
void setWifiMatchingResult(s32 value) {
    struct WifiMatching *matching;

    matching = findTask(WIFI_MATCHING_TASK_ID);
    if (matching != NULL) {
        matching->unk34 = value;
    }
}

/* Loads the Wi-Fi matching session's fonts. */
void loadWifiMatchingFonts(void) {
    loadSubFontEntry(2, 0, 0xF);
    loadSubFontEntry(1, 1, 0xF);
    loadSubFontEntry(4, 2, 0xF);
    loadSubFontEntry(5, 3, 0xF);
    loadSubFontEntry(3, 4, 0xF);
    loadMainFontEntry(2, 5, 0xF);
    loadMainFontEntry(0, 7, 0xE);
}

/* Frees the Wi-Fi matching session's fonts. */
void freeWifiMatchingFonts(void) {
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(4);
    releaseSubGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(3);
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(0);
}

/* Clears both screens' backgrounds, sprites and blending. */
void clearWifiMatchingScreens(void) {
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
