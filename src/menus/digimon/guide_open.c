#include "menus/digimon/guide_open.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide.h"
#include "menus/digimon/guide_data.h"
#include "menus/digimon/guide_graphics.h"
#include "menus/digimon/guide_list.h"
#include "menus/digimon/guide_orders.h"
#include "menus/digimon/guide_slides.h"
#include "menus/digimon/guide_window_texts.h"
#include "menus/digimon/guide_windows.h"

/* Opens the Digimon guide: loads its overlays, clears its state, starts its task and creates its
 * work and lists. */
void openDigimonGuide(void) {
    struct DigimonGuide *guide;

    loadOverlay(OVERLAY_MODE_BATTLE_CHARS);
    loadOverlay(OVERLAY_MODE_DIGIMON_MENU);
    CLEAR(&data_ov006_0229f570, sizeof(data_ov006_0229f570));
    data_ov006_0229f540 = -1;
    CLEAR(&data_ov006_0229f770, sizeof(data_ov006_0229f770));
    CLEAR(&data_ov006_0229f6a8, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f680, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f658, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f630, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f720, sizeof(struct TextWindow));
    CLEAR(&data_ov006_0229f6d0, sizeof(struct TextWindow));
    CLEAR(data_ov006_0229f810, sizeof(data_ov006_0229f810));
    func_020a3454(8);
    startSubActorTaskWithVram(0x40);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    guide             = createTask(tickDigimonGuide, 0x11A);
    DIGIMON_GUIDE     = guide;
    guide->task.onEnd = NULL;
    guide->work       = heapAlloc(sizeof(struct DigimonGuideWork), 4);
    func_02030f18(guide->work, 0, sizeof(struct DigimonGuideWork));
    func_ov006_022997bc(guide);
    data_ov006_0229f548 = (u16 *) guide->work;
    func_ov006_02299a90(guide->work->lists[0]);
    func_ov006_022999f8(guide->work->lists[1]);
    func_ov006_0229992c(guide->work->lists[2]);
    func_ov006_02299854(guide->work->lists[3]);
    func_ov006_02299840(guide->work->lists[4]);
    guide->orderDial    = -1;
    guide->dialAngle    = 0;
    guide->listWindow   = 0xFF;
    guide->cursor       = 0;
    guide->rows         = 8;
    guide->scroll       = 0;
    guide->prevScroll   = -1;
    guide->maxScroll    = 0x17F - guide->rows;
    guide->chrChanged   = 0;
    guide->actorState   = 0;
    guide->order        = 0;
    guide->dialTurn     = 0;
    guide->slide        = 0;
    guide->seenCount    = func_020a101c();
    guide->unk80        = func_020a0f58();
    guide->scrollBar    = -1;
    guide->list         = -1;
    guide->rowButtons   = -1;
    guide->arrowButtons = -1;
    guide->pageButtons  = -1;
    guide->tabButtons   = -1;
    guide->unk40        = -1;
    guide->chrButton    = -1;
    guide->orderDial    = -1;
    guide->listWindow   = 0xFF;
    guide->unk5F        = 0xFF;
    guide->unk61        = 0xFF;
    guide->nameWindow   = 0xFF;
    guide->tabWindow    = 0xFF;
    guide->unk70        = NULL;
    guide->unk74        = NULL;
    func_ov006_0229c638();
    func_ov006_0229c214();
    data_ov006_0229f530 = 0;
    data_ov006_0229f534 = 0;
    data_ov006_0229f528 = 0;
    data_ov006_0229f538 = 0;
    data_ov006_0229f52c = 0;
    data_ov006_0229f524 = 0;
    loadGuideFonts();
    func_ov006_0229c104();
    func_ov006_0229bf20();
    data_ov006_0229f52c = -0xD0;
    scrollMainBg3(-0xD0, data_ov006_0229f524);
    createMainSpriteAt(0x22B, 0xA4, 0xB0, 0xC, 0, 0x10);
    setMainSpriteBgPriority(0x10, 0);
    createMainSpriteAt(0x3AA, 0, 0, 0, 0, 0);
    createSubSpriteAt(0x3AA, 0, 0x120, 0, 0, 0);
    createMainSpriteAt(0x3B8, 0x48, -0x90, 5, 0, 5);
    setMainSpriteBgPriority(5, 1);
    createSubSpriteAt(0x3B8, 0x48, 0x90, 1, 0, 1);
    setSubSpriteBgPriority(5, 0);
    guide->orderSprites[0] = createMainSprite(0x3A3, 0, 0, 2, 0);
    guide->orderSprites[1] = createMainSprite(0x3A4, 0, 0, 2, 0);
    guide->orderSprites[2] = createMainSprite(0x3A5, 0, 0, 2, 0);
    guide->orderSprites[3] = createMainSprite(0x3A6, 0, 0, 2, 0);
    createMainSpriteAt(0x3BC, 0x4E, 0x5C, 7, 0, 0xA);
    createMainSpriteAt(0x3AB, 0x44, 0x3A, 8, 0, 0xB);
    addMainSpriteFlags(0xB, 0x10);
    setMainSpriteBgPriority(0xB, 1);
    func_ov006_02298390();
    createMainSpriteAt(0x1F7, 0x14, 0xA8, 0xA, 0, 0xE);
}

/* Opens the guide: loads its overlays and clears its state, makes its task
 * and work, loads its fonts and graphics, and places its sprites. */
/* Rebuilds what func_ov006_0229e2d0 freed, with the guide's sprites and BG3
 * scroll. */
void restoreDigimonGuide(void) {
    struct DigimonGuide *guide;

    func_020a3454(8);
    initMainBattleChrs(0x200);
    initSubBattleChrs(0x200);
    startSubActorTaskWithVram(0x40);
    guide = DIGIMON_GUIDE;
    func_ov006_0229c638();
    func_ov006_0229c214();
    loadGuideFonts();
    func_ov006_0229c104();
    func_ov006_0229bf20();
    data_ov006_0229f52c = -0xD0;
    scrollMainBg3(-0xD0, data_ov006_0229f524);
    createMainSpriteAt(0x22B, 0xA4, 0xB0, 0xC, 0, 0x10);
    setMainSpriteBgPriority(0x10, 0);
    createMainSpriteAt(0x3AA, 0, 0, 0, 0, 0);
    createSubSpriteAt(0x3AA, 0, 0x120, 0, 0, 0);
    createMainSpriteAt(0x3B8, 0x48, -0x90, 5, 0, 5);
    setMainSpriteBgPriority(5, 1);
    createSubSpriteAt(0x3B8, (s16) (data_ov006_0229f530 + 0x48), (s16) (data_ov006_0229f534 + 0x90), 1, 0, 1);
    setSubSpriteBgPriority(5, 0);
    guide->orderSprites[0] = createMainSprite(0x3A3, 0, 0, 2, 0);
    guide->orderSprites[1] = createMainSprite(0x3A4, 0, 0, 2, 0);
    guide->orderSprites[2] = createMainSprite(0x3A5, 0, 0, 2, 0);
    guide->orderSprites[3] = createMainSprite(0x3A6, 0, 0, 2, 0);
    createMainSpriteAt(0x3BC, 0x4E, 0x5C, 7, 0, 0xA);
    createMainSpriteAt(0x3AB, 0x44, 0x3A, 8, 0, 0xB);
    addMainSpriteFlags(0xB, 0x10);
    setMainSpriteBgPriority(0xB, 1);
    func_ov006_02298390();
    func_ov006_02298598();
    getMainSprite(6)->x = 0x98;
    getMainSprite(7)->x = 0x98;
    getMainSprite(8)->x = 0x98;
    getMainSprite(9)->x = 0x98;
    createMainSpriteAt(0x1F7, 0x14, 0xA8, 0xA, 0, 0xE);
    func_ov006_0229ca1c();
    guide->state++;
}

/* Frees what the guide shows, but not its task or its work, and clears both
 * screens, before openStatusScreen takes them over with the Digimon of the
 * cursor's row; restoreDigimonGuide makes it all again. */
void func_ov006_0229e2d0(struct DigimonGuide *guide) {
    void *block;

    block = guide->unk70;
    if (block != NULL) {
        heapFree(block);
        guide->unk70 = NULL;
    }
    block = guide->unk74;
    if (block != NULL) {
        heapFree(block);
        guide->unk74 = NULL;
    }
    stopSubPaletteEffectsButFades(GUIDE_SUB_PALETTE_EFFECT);
    stopMainPaletteEffectsButFades(GUIDE_MAIN_PALETTE_EFFECT);
    freeMainSprites();
    freeSubSprites();
    removeAllMainBattleChrs();
    removeAllSubBattleChrs();
    endBattleChrs();
    deleteSubActors();
    endSubActorTask();
    func_ov006_0229c4d4();
    func_ov006_0229c04c();
    func_ov006_0229be68();
    func_ov006_0229b814(guide);
    if (guide->listWindow != 0xFF) {
        closeWindow(guide->listWindow);
        guide->listWindow = 0xFF;
    }
    if (guide->unk5F != 0xFF) {
        closeWindow(guide->unk5F);
        guide->unk5F = 0xFF;
    }
    if (guide->unk61 != 0xFF) {
        closeWindow(guide->unk61);
        guide->unk61 = 0xFF;
    }
    if (guide->nameWindow != 0xFF) {
        closeWindow(guide->nameWindow);
        guide->nameWindow = 0xFF;
    }
    if (guide->tabWindow != 0xFF) {
        closeWindow(guide->tabWindow);
        guide->tabWindow = 0xFF;
    }
    if (guide->pageButtons != -1) {
        closeButtonGroup(guide->pageButtons);
        guide->pageButtons = -1;
    }
    if (guide->arrowButtons != -1) {
        closeButtonGroup(guide->arrowButtons);
        guide->arrowButtons = -1;
    }
    if (guide->rowButtons != -1) {
        closeButtonGroup(guide->rowButtons);
        guide->rowButtons = -1;
    }
    if (guide->tabButtons != -1) {
        closeButtonGroup(guide->tabButtons);
        guide->tabButtons = -1;
    }
    if (guide->unk40 != -1) {
        closeButtonGroup(guide->unk40);
        guide->unk40 = -1;
    }
    if (guide->chrButton != -1) {
        closeButtonGroup(guide->chrButton);
        guide->chrButton = -1;
    }
    func_ov006_0229972c();
    func_ov006_02299548();
    func_ov006_02299364();
    freeGuideTexts();
    func_ov006_0229914c();
    func_ov006_02298640();
    func_ov006_02298fb8();
    func_ov006_02298cc4();
    func_020a95c0();
    func_ov006_0229c164();
}
