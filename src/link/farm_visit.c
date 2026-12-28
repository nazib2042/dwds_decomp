#define LINK_FARM_VISIT_SOURCE
#include "link/farm_visit.h"
#include "eggs/egg_hatch.h"
#include "eggs/egg_panel.h"
#include "eggs/family_tree.h"
#include "eggs/family_tree_sprites.h"
#include "engine/bg/bg_layers.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/input/touch.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/save_data.h"
#include "engine/script/cmd_core.h"
#include "engine/script/interpreter.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_labels.h"
#include "engine/text/window_text.h"
#include "engine/ui/dial.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "farm/data.h"
#include "farm/event_script.h"
#include "farm/farm_groups.h"
#include "farm/farm_queries.h"
#include "farm/farm_screen.h"
#include "farm/farms.h"
#include "farm/goods_panel.h"
#include "farm/open_pick_farm.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "farm/panel_pick_farm.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "field/actors/actor_tasks.h"
#include "field/actors/actor_walk.h"
#include "field/map/map.h"
#include "link/exchange_data.h"
#include "nitro/gx.h"
#include "nitro/pad.h"
#include "title/title_menu.h"

/* The task of the visit of the other DS's farm: sets up its screen, picks a
 * Digimon and runs the menu of what to do with it, then fades out and ends. */
void runFarmVisit(void) {
    struct FarmVisit *task;
    struct Window *window;
    union Fixed16 viewX;
    union Fixed16 viewY;
    struct WindowParams params;
    u16 pad;
    s32 i;

    task = (struct FarmVisit *) getCurrentTask();
    pad  = getPadPressed();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            lockMainPalettes();
            lockSubPalettes();
            clearMainScreenPalettesAndGraphics();
            clearSubScreenPalettesAndGraphics();
            task->x         = 0;
            task->y         = 0;
            task->iconX     = 0x80;
            task->iconY     = 0x60;
            task->picked    = -1;
            task->farmPlace = 0;
            task->farmCount = countOtherDsFarms();
            task->digimon   = NULL;
            task->partner   = NULL;
            REG_POWCNT1 |= REG_POWCNT1_DSEL_MASK;
            setupDisplayModeScreens(4);
            setupDisplayModeScreens(2);
            initFamilyTreeGfx();
            startMainActorTask();
            startSubMap();
            startSubActorTask();
            setMainWindowBackgrounds(1, 2);
            setSubWindowBackgrounds(0, 1);
            task->gfxSlot = loadMainFontFileSlot(0x3a, -1, 0);
            task->state++;
            break;
        case 1:
            task->farmId = getOtherDsFarmIdAtPlace((s8) task->farmPlace);
            loadFarmMapBackground();
            placeOtherDsFarmOnSubScreen(task->farmId, task->x, task->y);
            createVisitFarmGoodsActors(task->farmId);
            createVisitFarmDigimonActors(task->farmId);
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
            if (isMainPaletteEffectRunning(-1) != 0) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                break;
            }
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 500:
            task->gfxSlot2  = loadSubFontFileSlot(0x5a, -1, 9);
            params.flags    = 1;
            params.x        = 3;
            params.y        = 1;
            params.gfxSlot  = task->gfxSlot2;
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x1a;
            params.height   = 2;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = 0xffff;
            params.unk16    = 0x34;
            params.unk18    = 0xffff;
            params.callback = NULL;
            task->window    = createWindow(&params);
            createWindowSprite(0x1d0, 0, 0xc0, 0, 0, 0, 0, 1, task->window, 0);
            createWindowSprite(0x41d, 0x100, 0xc0, 1, 0, 0, 0, 0, task->window, 1);
            task->icon    = createLoopingMainSprite(0x1cf, task->iconX, task->iconY, 2, 0, 0, 0, 0);
            task->sprite2 = createLoopingMainSprite(0x1c4, 0x3e7, 0x3e7, 3, 0, 0xc0, 3, 0);
            drawWindowTextBg3(task->window, 1, 0, 0x18, 2, getTableString(data_0211738c, 1), 0, 9, 4, 0, 4);
            task->state = 600;
            break;
        case 600:
            window = (struct Window *) getWindow(task->window);
            if ((pad & PAD_BUTTON_X) || isSpriteTapped(window->sprites[1])) {
                closeWindow(task->window);
                freeSubSprite(task->icon);
                freeSubSprite(task->sprite2);
                releaseGfxSlot(task->gfxSlot2);
                playSound(0xd);
                task->state = 800;
                break;
            }
            if ((pad & PAD_BUTTON_B) || isSpriteTapped(window->sprites[0])) {
                playSound(3);
                task->state = 10000;
                break;
            }
            if (((pad & PAD_BUTTON_A) || getTouchTap() != 0) && task->picked != -1) {
                struct Actor *actor;

                closeWindow(task->window);
                freeSubSprite(task->icon);
                freeSubSprite(task->sprite2);
                releaseGfxSlot(task->gfxSlot2);
                task->partner = getPartnerDigimon(data_ov005_022a1d9c[task->picked]);
                task->actor   = FARM_DIGIMON_ACTORS[task->picked];
                actor         = (struct Actor *) getSubActor(task->actor);
                task->actorX  = actor->x;
                task->actorY  = actor->y;
                playSound(1);
                task->state = 700;
                break;
            }
            setWindowRedrawRect(task->window, 3, 1);
            handleFarmScreenInput((struct FarmTask *) task, 0x500);
            break;
        case 700:
            closeFarmStatusWindow();
            task->state++;
            break;
        case 701:
            showOtherDsDigimonInFarm(task->partner->id, 0, 0);
            openMenu(5, 0, 0xa, 2, 0);
            task->state++;
            break;
        case 702:
            switch (getMenuResult()) {
                case 0:
                    task->check = checkFarmVisitPartner(task->partner);
                    if (task->check == 1) {
                        closeMenu();
                        closeFarmDigimonPanel();
                        task->state = 1200;
                    } else {
                        task->state = 1400;
                    }
                    if (getDigimonStatusBits(task->partner) & 0x10) {
                        task->check = -10;
                        task->state = 1400;
                    }
                    break;
                case 1:
                    closeMenu();
                    closeFarmDigimonPanel();
                    task->state = 1300;
                    break;
                case 2:
                case 9999:
                    closeMenu();
                    closeFarmDigimonPanel();
                    task->state++;
                    break;
            }
            break;
        case 703:
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 800:
            openMenu(4, 0, 0xa, 2, 0);
            task->state++;
            break;
        case 801:
            switch (getMenuResult()) {
                case -1:
                    break;
                case 0:
                    closeMenu();
                    task->state = 900;
                    break;
                case 1:
                    closeMenu();
                    closeFarmStatusWindow();
                    task->state = 1000;
                    break;
                case 2:
                    closeMenu();
                    closeFarmStatusWindow();
                    task->state = 1100;
                    break;
                case 3:
                case 9999:
                    closeMenu();
                    playSound(0xd);
                    task->state = 500;
                    break;
            }
            break;
        case 900: {
            struct Task0209ae94 *visitTask;

            visitTask        = (struct Task0209ae94 *) createTask(runOtherFarmPicker, 0x10f);
            visitTask->state = 0;
            visitTask->wait  = 0;
            data_021da400    = getTaskId(visitTask);
            task->state++;
            break;
        }
        case 901:
            if (data_021da400 != 0) {
                break;
            }
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 1000:
            freeFarmVisitGoodsSprites();
            freeGoodsSubActors();
            openEggMenu(5, 9, 0, 0, 1);
            task->state++;
            break;
        case 1001:
            if (isEggPopupOpen() == 0) {
                task->state++;
            }
            break;
        case 1002:
            createVisitFarmGoodsActors(task->farmId);
            task->state++;
            break;
        case 1003:
            createVisitFarmDigimonActors(task->farmId);
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 1100:
            startFarmCommandTask(0, 2);
            task->state++;
            break;
        case 1101:
            if (getFarmCommandResult() == -1) {
                break;
            }
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 1200:
            openDigimonList(1, 0, 0, 0, 10, 2, 0);
            task->state++;
            break;
        case 1201:
            openFarmDigimonPanelById(getCursorDigimonId(), 0, 0);
            task->state++;
            break;
        case 1202: {
            s32 id;

            id = getChosenDigimon();
            if (id == 0) {
                break;
            }
            if (id == -1) {
                closeDigimonList();
                closeFarmDigimonPanel();
                task->state = 1299;
                break;
            }
            closeDigimonList();
            closeFarmDigimonPanel();
            task->digimon = (struct Digimon *) getDigimon(id);
            task->check   = checkFarmVisitDigimon(task->digimon);
            if (task->check == 1) {
                task->state++;
            } else {
                task->state = 1400;
            }
            break;
        }
        case 1203:
            freeFarmVisitGoodsSprites();
            task->state++;
            break;
        case 1204:
            task->eggKind = pickEggKindFromParents(task->digimon, task->partner);
            task->eggSize = getEggSize(task->digimon, task->partner);
            createEgg(task->eggKind, task->eggSize, task->digimon, (u16 *) &PLAYER_NAME, task->partner,
                      (u16 *) &data_021da40c->playerName);
            task->state++;
            break;
        case 1205:
            getSubMapView(&viewX.value, &viewY.value, NULL, NULL);
            task->thread = startEventScript(0x1ca);
            setScriptThreadVar(task->thread, 0, (s16) getSpeciesKey(task->digimon->species));
            setScriptThreadVar(task->thread, 1, (s16) getSpeciesKey(task->partner->species));
            setScriptThreadVar(task->thread, 2, task->actorX);
            setScriptThreadVar(task->thread, 3, task->actorY);
            setScriptThreadVar(task->thread, 4, viewX.part.whole);
            setScriptThreadVar(task->thread, 5, viewY.part.whole);
            setScriptThreadVar(task->thread, 6, (s16) (task->eggKind + 0x135));
            startEggEventTask(task->eggSize, (s32) getSpeciesShortName((s16) (task->eggKind + 0x17a)));
            task->state++;
            break;
        case 1206:
            if (isScriptThreadUsed(task->thread) != 0) {
                break;
            }
            playBgm(0x15);
            createVisitFarmDigimonActors(task->farmId);
            task->state = 1299;
            break;
        case 1299:
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 1300:
            freeFarmVisitGoodsSprites();
            openFamilyTree(task->partner, 5, 9, 0, 0, 1);
            task->state++;
            break;
        case 1301:
            if (isFamilyTreeActive() == 1) {
                break;
            }
            createVisitFarmDigimonActors(task->farmId);
            task->state = 1399;
            break;
        case 1399:
            openTempFarmStatus((s32) getPartnerFarm(task->farmId), task->gfxSlot);
            task->state = 500;
            break;
        case 1400:
            closeMenu();
            task->state++;
            break;
        case 1401:
            for (i = 0;; i++) {
                if (task->check == data_02127644[i][0]) {
                    openFarmMessage((u16) data_02127644[i][1], 0, -1, 0xd, 8, 2);
                    break;
                }
            }
            playSound(4);
            task->state++;
            break;
        case 1402:
            if (getMessageWindowResult() == -1) {
                break;
            }
            closeMessageWindow();
            task->wait  = 8;
            task->state = 700;
            break;
        case 10000:
            closeWindow(task->window);
            freeSubSprite(task->icon);
            freeSubSprite(task->sprite2);
            releaseGfxSlot(task->gfxSlot2);
            openFarmMessage(0xef, 1, -1, 0xd, 8, 0);
            task->state++;
            break;
        case 10001: {
            s32 result;

            result = getMessageWindowResult();
            if (result == -1) {
                break;
            }
            switch (result) {
                case 0:
                    closeMessageWindow();
                    fadeOutMainPalette(0, 0x100, 0, 0, 4);
                    fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
                    fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
                    fadeOutSubPalette(0, 0x100, 0, 0, 4);
                    fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
                    fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
                    task->state++;
                    break;
                case 1:
                    closeMessageWindow();
                    task->state = 500;
                    break;
            }
            break;
        }
        case 10002:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            endFarmVisit();
            break;
    }
}

/* The task that picks a farm of the other DS, fades the visit's screen out
 * and sets its farm up, then ends. */
void runOtherFarmPicker(void) {
    struct Task0209ae94 *task;
    struct FarmVisit *visit;

    visit = (struct FarmVisit *) findTask(data_021da408);
    task  = (struct Task0209ae94 *) getCurrentTask();
    switch (task->state) {
        case 0:
            setSubWindowBackgrounds(0, 1);
            openFarmChoice(0, 7);
            task->farm  = 0;
            task->state = 500;
            break;
        case 500:
            task->farm = getChosenFarm();
            if (task->farm == 0) {
                break;
            }
            closeFarmChoice();
            if (task->farm == -1) {
                task->state = 10000;
                break;
            }
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            playSound(0x10);
            task->state++;
            break;
        case 501:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            lockSubPalettes();
            freeFarmVisitGoodsSprites();
            freeGoodsSubActors();
            endSubActorTask();
            stopSubMapTask();
            freeSubSprites();
            task->state++;
            break;
        case 502:
            visit->x      = 0;
            visit->y      = 0;
            visit->iconX  = 0x80;
            visit->iconY  = 0x60;
            visit->farmId = task->farm;
            startSubMap();
            startSubActorTask();
            placeOtherDsFarmOnSubScreen(visit->farmId, visit->x, visit->y);
            createVisitFarmGoodsActors(visit->farmId);
            createVisitFarmDigimonActors(visit->farmId);
            task->state++;
            break;
        case 503:
            unlockSubPalettes();
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            task->state++;
            break;
        case 504:
            if (isSubPaletteEffectRunning(-1) != 1) {
                task->state = 10000;
            }
            break;
        case 10000:
            endTask(task);
            data_021da400 = 0;
            break;
    }
}

/* Checks a Digimon: -12 when the 40 records are in use, -10 for an egg (flag
 * 0x10), else 1. */
s32 checkFarmVisitPartner(struct Digimon *digimon) {
    u16 flags;

    flags = getDigimonStatusBits(digimon);
    if (countKeptDigimon() == 40) {
        return -12;
    }
    if (flags & 0x10) {
        return -10;
    }
    return 1;
}

/* Checks a Digimon: -10 for an egg (flag 0x10), -11 with flag 0x4, else 1. */
s32 checkFarmVisitDigimon(struct Digimon *digimon) {
    u16 flags;

    flags = getDigimonStatusBits(digimon);
    if (flags & 0x10) {
        return -10;
    }
    if (flags & 4) {
        return -11;
    }
    return 1;
}

/* Frees the farm screen of the visit, keeping its task. */
void freeFarmVisitScreen(void) {
    struct FarmVisit *visit;

    visit = findTask(data_021da408);
    closeFarmStatusWindow();
    freeFarmVisitGoodsSprites();
    freeGoodsSubActors();
    releaseGfxSlot(visit->gfxSlot);
    freeFamilyTreeGfx();
    deleteMainActors();
    deleteSubActors();
}

/* Ends the visit of the other DS's farm: frees its screen and its map. */
void endFarmVisit(void) {
    struct FarmVisit *visit;

    visit = findTask(data_021da408);
    closeFarmStatusWindow();
    freeFarmVisitGoodsSprites();
    freeGoodsSubActors();
    freeFarmMapBackground();
    releaseGfxSlot(visit->gfxSlot);
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    stopSubMapTask();
    freeFamilyTreeGfx();
    endTask(visit);
    data_021da408 = 0;
}

/* Returns whether a farm visit runs. */
BOOL isFarmVisitRunning(void) {
    if (data_021da408 != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Returns the DigiEgg of a kind. */
struct DigiEgg *getDigiEgg(s16 kind) {
    return &DIGI_EGGS[kind];
}

/* Creates the actors of the other DS's farm's Digimon, skipping the ones
 * that are lent away. */
void createVisitFarmDigimonActors(s32 id) {
    struct Farm *farm;
    struct FarmLayout *layout;
    struct Digimon *digimon;
    s32 count;
    s32 i;

    farm   = getPartnerFarm(id);
    layout = getFarmLayout(getFarmKind(farm->kind)->layouts[farm->layoutLevel - 1]);
    for (i = 0; i < 8; i++) {
        data_ov005_022a1d9c[i] = 0;
        FARM_DIGIMON_ACTORS[i] = 0xffff;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (farm->digimon[i] != 0) {
            digimon = getPartnerDigimon(farm->digimon[i]);
            if ((getDigimonStatusBits(digimon) & 4) == 0) {
                data_ov005_022a1d9c[count] = farm->digimon[i];
                count++;
            }
        }
    }
    for (i = 0; i < count; i++) {
        digimon = getPartnerDigimon(data_ov005_022a1d9c[i]);
        FARM_DIGIMON_ACTORS[i] =
            createSubActorInFreeSlot((u16) getSpeciesKey(digimon->species), layout->digimonPos[data_021e5cd0[i]][0],
                                     layout->digimonPos[data_021e5cd0[i]][1], (u16) (0x20 + i));
        setSubActorFlags(FARM_DIGIMON_ACTORS[i], 0x100);
        if (!(digimon->unk108 & 0x10)) {
            startSubActorWander(FARM_DIGIMON_ACTORS[i], 0x40, 0x30);
        }
    }
}

/* Frees the 8 goods sprites of the farm screen (freeFarmDigimonSubActors). */
void freeFarmVisitGoodsSprites(void) {
    freeFarmDigimonSubActors();
}

/* Puts the other DS's farm goods on its map: creates their actors at the
 * layout's goods spots, then hides the goods' markers. */
void createVisitFarmGoodsActors(s32 id) {
    struct Farm *farm;
    /* match depends on the declaration order: it gives layout r8 and the goods
     * data r10, as in the binary. */
    struct FarmGoodsData *data;
    struct FarmGoods *goods;
    struct FarmLayout *layout;
    s32 slot;
    s32 j;

    farm   = getPartnerFarm(id);
    layout = getFarmLayout(getFarmKind(farm->kind)->layouts[farm->layoutLevel - 1]);
    for (slot = 0; slot < 8; slot++) {
        for (j = 0; j < 2; j++) {
            data_ov005_022a1d5c[slot][j] = 0xffff;
        }
        if (farm->goods[slot] != 0) {
            goods = getPartnerGoods(farm->goods[slot]);
            data  = getFarmGoodsData(goods->dataIndex);
            for (j = 0; j < 2; j++) {
                if (data->actors[j] == 0xffff) {
                    break;
                }
                data_ov005_022a1d5c[slot][j] =
                    createSubActorInFreeSlot(data->actors[j], layout->goodsPos[goods->unkC][0],
                                             layout->goodsPos[goods->unkC][1], (u16) (0x10 + slot * 2 + j));
                if (j == 0) {
                    startSubActorAnimate(data_ov005_022a1d5c[slot][0]);
                }
            }
        }
    }
    for (slot = 0; slot < 8; slot++) {
        if (data_ov005_022a1d5c[slot][0] != 0xffff) {
            startSubActorAnimate(data_ov005_022a1d5c[slot][0]);
        }
        if (data_ov005_022a1d5c[slot][1] != 0xffff) {
            struct Actor *actor;

            actor = getSubActor(data_ov005_022a1d5c[slot][0]);
            actor->flags |= 0x80000;
            actor = getSubActor(data_ov005_022a1d5c[slot][1]);
            actor->flags |= 0x80000;
        }
    }
}

/* Starts runEggEventTask's task. */
void startEggEventTask(s16 unk20, s32 unk24) {
    struct Task0209a694 *task;

    task          = createTask(runEggEventTask, 0x113);
    data_021da3fc = getTaskId(task);
    task->state   = 0;
    task->wait    = 0;
    task->unk20   = unk20;
    task->unk24   = unk24;
}

/* The task startEggEventTask starts: waits, runs the event scripts for the other
 * DS's number, then waits for the game flag to close them. */
void runEggEventTask(void) {
    struct Task0209a694 *task;
    /* match depends on the array's size: the binary reserves 18 s16, of which
     * the code fills six. */
    s16 digits[18];
    s16 value;
    s32 i;
    s32 thread;

    task = (struct Task0209a694 *) getCurrentTask();
    if (task->wait != 0) {
        task->wait--;
        return;
    }
    switch (task->state) {
        case 0:
            loadSubFontEntry(1, -1, 0x1e);
            task->wait = 0x15a;
            task->state++;
            break;
        case 1:
            clearGameFlag(0x3fa);
            clearGameFlag(0x3fb);
            startEventScript(0x1ce);
            value = task->unk20;
            /* match depends on the assignment order: the compiler interleaves
             * the modulo computations and the stores as in the binary. */
            digits[1] = value % 10;
            digits[0] = 11;
            digits[3] = value / 10 % 10;
            digits[2] = 10;
            digits[4] = value / 100 % 10;
            digits[5] = value / 1000 % 10;
            for (i = 0; i < 6; i++) {
                thread = startEventScript(0x1cc);
                setScriptThreadVar(thread, 0, data_02136c7c[i]);
                setScriptThreadVar(thread, 1, 0x90);
                setScriptThreadVar(thread, 2, digits[i]);
                setScriptThreadVar(thread, 3, (s16) (i * 10));
                setScriptThreadVar(thread, 5, 0x420);
            }
            task->state = 0x1f4;
            break;
        case 0x1f4:
            if (getGameFlag(0x3fb) == 0) {
                break;
            }
            task->textTask = startSubSpriteTextTask(task->unk24, 0x58, 0x80, 6, 0, 0, 1, 0);
            task->sprite1  = createLoopingMainSprite(0x41e, 0x48, 0x80, 7, 0, 1, 0, 1);
            task->sprite2  = createLoopingMainSprite(0x41d, 0x100, 0xc0, 8, 0, 1, 0, 1);
            playSound(9);
            task->state++;
            break;
        case 0x1f5:
            if (getGameFlag(0x3fa) != 0) {
                task->state = 0x2710;
            }
            break;
        case 0x2710:
            releaseSubGfxSlotsWithFile(1);
            freeSubSprite(task->sprite1);
            freeSubSprite(task->sprite2);
            freeSubSpriteText(task->textTask);
            endTask(task);
            break;
    }
}

/* Returns a farm of the other DS by its id, or NULL; -2 is the farm being
 * made (TEMP_FARM). */
struct Farm *getPartnerFarm(s32 id) {
    s32 i;

    if (id == -2) {
        /* declared an s32 in farm/data.h */
        return (struct Farm *) TEMP_FARM;
    }
    for (i = 0; i < 4; i++) {
        if (id == data_021da40c->farms[i].id) {
            break;
        }
    }
    if (i == 4) {
        return NULL;
    }
    return &data_021da40c->farms[i];
}

/* Returns a Digimon of the other DS by its id, or NULL. */
struct Digimon *getPartnerDigimon(s32 id) {
    s32 i;

    if (id == 0) {
        return NULL;
    }
    for (i = 0; i < 40; i++) {
        if (id == data_021da40c->digimon[i].id) {
            return &data_021da40c->digimon[i];
        }
    }
    return NULL;
}

/* Returns one of the 50 goods of the other DS by its id, or the temporary
 * farm's goods for -2; NULL for none. */
struct FarmGoods *getPartnerGoods(s32 id) {
    s32 i;

    if (id == -2) {
        return TEMP_FARM_GOODS;
    }
    for (i = 0; i < 50; i++) {
        if (id == data_021da40c->playerGoods[i].id) {
            break;
        }
    }
    if (i == 50) {
        return NULL;
    }
    return getPartnerGoodsByIndex((s8) i);
}

/* Returns one of the 50 farm goods of the other DS, or NULL. */
struct FarmGoods *getPartnerGoodsByIndex(s32 index) {
    if (index >= 0 && index < 50) {
        return &data_021da40c->playerGoods[index];
    }
    return NULL;
}
