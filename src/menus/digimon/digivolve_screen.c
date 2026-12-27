#include "menus/digimon/digivolve_screen.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/digimon/digivolution.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/ui/gauge.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_facing.h"
#include "field/actors/actor_files.h"
#include "items/inventory.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digivolve_preview.h"
#include "menus/digimon/digivolve_screen_open.h"
#include "menus/digimon/digivolve_texts.h"
#include "menus/digimon/digivolve_tree.h"
#include "menus/digimon/digivolve_tree_sprites.h"
#include "menus/digimon/learn_trait_menu_open.h"
#include "menus/digimon/menu_digivolve.h"
#include "menus/digimon/status_screen_open.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"

/* Runs the digivolution screen's task: its state machine, the tree and the
 * preview windows, and the menu of four choices. */
void tickDigivolveScreen(void) {
    struct DigivolveScreen *screen;
    struct WindowSlideParams slide;
    struct ScreenCopy copy;
    struct ScreenCopy copy2;
    struct WindowCloseParams close;
    struct Window *window;
    struct Sprite *sprite;
    u8 added;
    s32 statusDone;
    s32 previewDone;
    s32 unkDone;
    s32 i;

    screen = (struct DigivolveScreen *) getCurrentTask();
    switch (screen->state) {
        case 0:
            func_ov006_02296c3c(screen);
            screen->unk56              = func_ov006_022903a8(0, 1, 0, 0);
            screen->statusWindow       = func_ov006_022903a8(2, 1, 1, 8);
            screen->previewWindow      = func_ov006_022903a8(2, 1, 0x10, 8);
            screen->work->unk134       = createSubSprite(0x3A9, 0, 0, 0xF, 0);
            screen->work->cursorSprite = createMainSprite(0x201, 0, 0, 0xD, 0);
            addMainSpriteFlags(screen->work->cursorSprite, SPRITE_HIDDEN);
            setMainSpriteBgPriority(screen->work->cursorSprite, 1);
            screen->work->unk12C     = createMainSprite(0x1F7, 0x10, 0xA8, 0xF, 0);
            screen->work->menuSprite = createMainSprite(0x1F8, 0x14, 0x88, 0xF, 0);
            setMainSpriteBgPriority(screen->work->menuSprite, 1);
            screen->work->unk138 = createMainSprite(0x21F, 0xA4, 0xB0, 0xE, 0);
            for (i = 0; i < 5; i++) {
                screen->work->unk108[i] = createMainSprite(data_ov006_0229f248[i], 0, 0, 0xC, 0);
                addMainSpriteFlags(screen->work->unk108[i], SPRITE_HIDDEN);
                setMainSpriteBgPriority(screen->work->unk108[i], 3);
            }
            func_ov006_02294894(screen);
            func_ov006_02294830(screen);
            func_ov006_02294614(screen);
            func_ov006_02294510(screen);
            func_ov006_02294440(screen);
            func_ov006_0229434c(screen);
            func_ov006_022941ac(screen, 0);
            func_ov006_02293f48(screen);
            func_ov006_02292ff8(screen);
            func_ov006_02292494(screen);
            func_ov006_02293920(screen);
            func_ov006_0229542c(screen);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            screen->state++;
            break;
        case 1:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            func_ov006_02291c84();
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x3F2:
            func_ov006_02294690(screen);
            func_ov006_02295404(screen);
            func_ov006_02293f48(screen);
            screen->state++;
            break;
        case 0x3F3:
            func_ov006_0229542c(screen);
            screen->state = 0xA;
            break;
        case 0x7DA:
            playSound(1);
            func_ov006_02291c84();
            func_ov006_022953f4(screen);
            screen->menuWindow = func_ov006_022903a8(1, 0, -7, 3);
            func_ov006_02295068(screen);
            screen->state++;
            break;
        case 0x7DB:
            slide.window = screen->menuWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            screen->state++;
            break;
        case 0x7DC:
            if (isWindowSlideDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x7DD:
            func_ov006_02294da0(screen);
            createBackButton((s16 *) &screen->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0x64;
            break;
        case 0x2332:
            playSound(3);
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x2333:
            if (isMainPaletteEffectRunning(-1) != 1) {
                screen->state++;
            }
            break;
        case 0x2334:
            func_ov006_02295404(screen);
            closeBackButton();
            screen->state++;
            break;
        case 0x2335:
            closeDigivolveScreen(screen);
            endTask(getCurrentTask());
            DIGIVOLVE_SCREEN = NULL;
            return;
        case 0x44C:
            closeBackButton();
            func_ov006_02295034(screen);
            func_ov006_02294d78(screen);
            close.window = screen->menuWindow;
            close.flags  = 2;
            startWindowClose(&close);
            screen->state++;
            break;
        case 0x44D:
            if (isWindowCloseDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x44E:
            if (screen->menuWindow != 0xFF) {
                closeWindow(screen->menuWindow);
                screen->menuWindow = 0xFF;
            }
            screen->state++;
            break;
        case 0x44F:
            switch (screen->menu->cursor) {
                case 0:
                    screen->state = 0x78;
                    break;
                case 1:
                    screen->state = 0x96;
                    break;
                case 2:
                    screen->state = 0xC8;
                    break;
                case 3:
                    screen->state = 0x238C;
                    break;
            }
            break;
        case 0x238C:
            playSound(3);
            closeBackButton();
            func_ov006_02295034(screen);
            func_ov006_02294d78(screen);
            close.window = screen->menuWindow;
            close.flags  = 2;
            startWindowClose(&close);
            screen->state++;
            break;
        case 0x238D:
            if (isWindowCloseDone(screen->menuWindow) != 0) {
                screen->state++;
            }
            break;
        case 0x238E:
            if (screen->menuWindow != 0xFF) {
                closeWindow(screen->menuWindow);
                screen->menuWindow = 0xFF;
            }
            screen->state++;
            break;
        case 0x238F:
            func_ov006_022953e4(screen);
            createBackButton((s16 *) &screen->state, 0x2332, 0x10, 0xA8, 0x30, 0x10, 2);
            screen->state = 0xA;
            break;
        case 0x78:
            closeDigivolveScreen(screen);
            screen->state++;
            return;
        case 0x79:
            openStatusScreen(screen->species);
            screen->state++;
            return;
        case 0x7A:
            if (isStatusScreenClosed() != 0) {
                screen->state++;
            }
            return;
        case 0x7B:
            func_ov006_02297714();
            return;
        case 0x96:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = -8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            addMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            copy.bg        = 0;
            copy.unk2      = 0;
            copy.unk4      = 5;
            copy.x         = 0;
            copy.y         = 0x14;
            copy.srcX      = 0;
            copy.srcY      = 0x14;
            copy.width     = 0x20;
            copy.height    = 4;
            copy.src       = NULL;
            copy.srcWidth  = 0x20;
            copy.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy);
            screen->state++;
            break;
        case 0x97:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x98:
            askDigivolve(screen);
            func_ov006_02291d78(screen);
            func_ov006_022928f0(screen, 0);
            screen->state = 0x9B;
            break;
        case 0x9B:
            func_ov006_022949ac(screen);
            break;
        case 0x47E:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x47F:
            if (isMainPaletteEffectRunning(-1) != 1) {
                func_ov006_02295404(screen);
                screen->state++;
            }
            break;
        case 0x480:
            func_ov006_022974fc(screen);
            screen->state++;
            return;
        case 0x481:
            startMenuDigivolve(screen->digimon->species, screen->species);
            screen->state++;
            return;
        case 0x482:
            if (isMenuDigivolveDone() != 0) {
                screen->state = 0x866;
            }
            return;
        case 0x866:
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            return;
        case 0x867:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            added = func_020a23e4(screen->digimon, screen->species, (s16 *) &screen->unk30);
            unequipWeapon(screen->digimon->id);
            unequipArmor(screen->digimon->id);
            unequipAccessory(screen->digimon->id);
            func_020a0fd8(screen->species);
            closeDigivolveScreen(screen);
            if (added != 0) {
                screen->state = 0x190;
            } else {
                screen->state = 0x12C;
            }
            return;
        case 0x868:
            func_ov006_02297714();
            return;
        case 0x23BE:
            func_ov006_02290ccc(0);
            func_ov006_02290ccc(1);
            func_ov006_02290d38(0);
            func_ov006_02290d38(1);
            screen->state++;
            break;
        case 0x23BF:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = 0;
            slide.speed  = 1;
            startWindowSlide(&slide);
            clearMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            func_020422ac(&screen->work->bg[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
            screen->state++;
            break;
        case 0x23C0:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x23C1:
            func_ov006_02292494(screen);
            screen->state = 0x7DA;
            break;
        case 0xC8:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 3;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = -8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            addMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            addMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            copy2.bg        = 0;
            copy2.unk2      = 0;
            copy2.unk4      = 5;
            copy2.x         = 0;
            copy2.y         = 0x14;
            copy2.srcX      = 0;
            copy2.srcY      = 0x14;
            copy2.width     = 0x20;
            copy2.height    = 4;
            copy2.src       = NULL;
            copy2.srcWidth  = 0x20;
            copy2.srcHeight = 4;
            copyMainBgScreenAndFlush((u8 *) &copy2);
            screen->state++;
            break;
        case 0xC9:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0xCA:
            askDegenerate(screen);
            func_ov006_02291d78(screen);
            func_ov006_022928f0(screen, 1);
            screen->state = 0xCD;
            break;
        case 0xCD:
            func_ov006_022948f4(screen);
            break;
        case 0x4B0:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            break;
        case 0x4B1:
            if (isMainPaletteEffectRunning(-1) != 1) {
                func_ov006_02295404(screen);
                screen->state++;
            }
            break;
        case 0x4B2:
            func_ov006_022974fc(screen);
            screen->state++;
            return;
        case 0x4B3:
            func_0204801c(screen->digimon->species, screen->species);
            screen->state++;
            return;
        case 0x4B4:
            if (isMenuDigivolveDone() != 0) {
                screen->state = 0x898;
            }
            return;
        case 0x898:
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            screen->state++;
            return;
        case 0x899:
            if (isSubPaletteEffectRunning(-1) == 1) {
                break;
            }
            added = func_020a1f30(screen->digimon, screen->species, (s16 *) &screen->unk30);
            unequipWeapon(screen->digimon->id);
            unequipArmor(screen->digimon->id);
            unequipAccessory(screen->digimon->id);
            func_020a0fd8(screen->species);
            closeDigivolveScreen(screen);
            if (added != 0) {
                screen->state = 0x190;
            } else {
                screen->state = 0x12C;
            }
            return;
        case 0x89A:
            func_ov006_02297714();
            return;
        case 0x23F0:
            func_ov006_02290ccc(0);
            func_ov006_02290ccc(1);
            func_ov006_02290d38(0);
            func_ov006_02290d38(1);
            screen->state++;
            break;
        case 0x23F1:
            slide.window = screen->statusWindow;
            slide.x      = 1;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->previewWindow;
            slide.x      = 0x10;
            slide.y      = 8;
            slide.speed  = 1;
            startWindowSlide(&slide);
            slide.window = screen->unk56;
            slide.x      = 0;
            slide.y      = 0;
            slide.speed  = 1;
            startWindowSlide(&slide);
            clearMainSpriteFlags(screen->work->unk12C, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->menuSprite, SPRITE_HIDDEN);
            clearMainSpriteFlags(screen->work->unk138, SPRITE_HIDDEN);
            func_020422ac(&screen->work->bg[2], 0, 5, 0, 0, 0, 0, 0x20, 0x20, 0x20, 0x20, 0x380);
            screen->state++;
            break;
        case 0x23F2:
            statusDone  = isWindowSlideDone(screen->statusWindow);
            previewDone = isWindowSlideDone(screen->previewWindow);
            unkDone     = isWindowSlideDone(screen->unk56);
            window      = getWindow(screen->unk56);
            sprite      = getSubSprite(screen->work->unk134);
            sprite->x   = window->x * 8;
            sprite->y   = window->y * 8;
            if (statusDone == 0 || previewDone == 0 || unkDone == 0) {
                break;
            }
            screen->state++;
            break;
        case 0x23F3:
            func_ov006_02292494(screen);
            screen->state = 0x7DA;
            break;
        case 0x12C:
            /* match depends on the cast: the header's s16 prototype
             * sign-extends unk30, where the menu stores it as s16 and ignores
             * the high bits. */
            ((void (*)(struct Digimon *, u16)) openLearnTraitMenu)(screen->digimon, screen->unk30);
            screen->state++;
            return;
        case 0x12D:
            if (isLearnTraitMenuClosed() != 0) {
                screen->state++;
            }
            return;
        case 0x12E:
            screen->state = 0x190;
            return;
        case 0x190:
            startBgScreenTask(screen->digimon);
            screen->state++;
            return;
        case 0x191:
            if (isBgScreenDone() != 0) {
                screen->state++;
            }
            return;
        case 0x192:
            func_ov006_02297714();
            return;
        /* The idle states fall through to the screen's common update. */
        case 2:
        case 0xA:
        case 0x64:
            break;
    }
    func_ov006_02294fb8(screen);
    func_ov006_022934ec(screen);
    func_ov006_0229393c(screen);
    func_ov006_02291090();
    func_ov006_022905dc();
    func_ov006_02292be4(screen);
}

/* Rebuilds the tree's button group over the actors it shows and picks the
 * actor of the cursor's button. */
void func_ov006_0229542c(struct DigivolveScreen *screen) {
    struct ButtonGroup *group;
    struct Button *button;
    struct Actor *actor;
    s32 i;
    s32 j;

    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
    screen->treeButtons = createButtonGroup(0x32, screen->tree->cursor, func_ov006_022951f4);
    for (i = 0; i < 5; i++) {
        if (screen->work->historyActors[i] != 0xFFFF) {
            addObjectButton((s16) screen->work->historyActors[i], 0x40, screen->treeButtons);
        }
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 3; j++) {
            if (screen->work->nextActors[i * 3 + j] != 0xFFFF) {
                addObjectButton((s16) screen->work->nextActors[i * 3 + j], 0x40, screen->treeButtons);
            }
        }
    }
    group               = (struct ButtonGroup *) findTask(screen->treeButtons);
    *(u8 *) group->work = 0;
    button              = getButton(screen->tree->cursor, screen->treeButtons);
    actor               = getMainActor(button->sprite);
    screen->species     = func_020a31e8(actor->kind);
    screen->selected    = button->sprite;
    screen->chosen      = button->sprite;
    fixMainActorFacing(button->sprite);
    setActorAnimation(actor, 0x11);
}

/* Closes the tree's button group. */
void func_ov006_02295404(struct DigivolveScreen *screen) {
    if (screen->treeButtons != -1) {
        closeButtonGroup(screen->treeButtons);
        screen->treeButtons = -1;
    }
}

/* Pauses the tree's buttons. */
void func_ov006_022953f4(struct DigivolveScreen *screen) {
    pauseButtonGroup(screen->treeButtons);
}

/* Resumes the tree's buttons. */
void func_ov006_022953e4(struct DigivolveScreen *screen) {
    resumeButtonGroup(screen->treeButtons);
}

/* Whether the form selected can be picked. */
u8 func_ov006_02295378(struct DigivolveScreen *screen) {
    struct DigimonHistory *history;
    s32 stage;

    stage   = func_020a30d4(getSpeciesStage(screen->species));
    history = func_ov006_02294684(screen);
    if (stage >= 3) {
        return history->unk0 == 0;
    }
    return (history->unk0 & (1 << (stage + 1))) == 0;
}

/* The tree's button callback: moves the cursor, updates the actors and
 * starts the menu or leaves the screen. */
void func_ov006_022951f4(s16 touched, s16 cursor, struct ButtonGroup *group) {
    struct DigivolveScreen *screen;
    struct Button *button;
    struct Actor *oldActor;
    struct Actor *newActor;
    u8 *work;
    s32 taskId;
    s32 changed;

    screen  = DIGIVOLVE_SCREEN;
    work    = (u8 *) group->work;
    taskId  = getTaskId(group);
    changed = 0;
    switch (work[0]) {
        case 0:
            work[0]++;
            return;
        case 1:
            break;
        default:
            return;
    }
    if (screen->state != 0xA) {
        return;
    }
    if (touched != -1) {
        if (touched != screen->tree->cursor) {
            screen->tree->cursor = touched;
            changed              = 1;
        }
    }
    if (changed == 1) {
        button = getButton(screen->tree->cursor, taskId);
        if (button != NULL) {
            newActor         = getMainActor(button->sprite);
            oldActor         = getMainActor(screen->selected);
            screen->species  = func_020a31e8(newActor->kind);
            screen->selected = button->sprite;
            fixMainActorFacing(screen->selected);
            setActorAnimation(oldActor, 7);
            fixMainActorFacing(button->sprite);
            setActorAnimation(newActor, 0x11);
            func_ov006_02292dcc(screen);
            func_ov006_02293920(screen);
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) != 0 || takeButtonGroupTap(taskId) != 0) {
        if (func_ov006_02295378(screen) != 0) {
            screen->chosen = screen->selected;
            screen->state  = 0x3F2;
        }
        return;
    }
    if ((getPadPressed() & PAD_BUTTON_X) != 0 || isSpriteTapped((u16) screen->work->menuSprite) != 0) {
        screen->menu->cursor = 0;
        screen->state        = 0x7DA;
    }
}

/* Makes the menu's four choice sprites and sets each one's look. */
void func_ov006_02295068(struct DigivolveScreen *screen) {
    /* match depends on the struct copy: it emits the four halfword loads
     * before the stores. */
    struct DigivolveMenuKinds kinds = data_ov006_0229f240;
    s32 i;

    for (i = 0; i < 4; i++) {
        screen->work->menuSprites[i] = createMainSprite(kinds.kinds[i], 0, 0, 7, 0);
        if (i == 0) {
            if (screen->currentActor != screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 1) {
            if (func_ov006_02293484(screen) != 0 && func_ov006_02293418(screen) != 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 2) {
            if (func_ov006_0229336c(screen) != 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            } else {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
    }
}

/* Frees the sprites of the menu's four choices. */
void func_ov006_02295034(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 0; i < 4; i++) {
        freeMainSprite(screen->work->menuSprites[i]);
    }
}

/* Lines the menu's four choices up in the menu window, two tiles in and a
 * row of 16 pixels each. */
void func_ov006_02294fb8(struct DigivolveScreen *screen) {
    struct Window *window;
    s32 i;
    struct Sprite *sprite;

    if (screen->menuWindow == 0xFF) {
        return;
    }
    window = getWindow(screen->menuWindow);
    for (i = 0; i < 4; i++) {
        sprite = getMainSprite(screen->work->menuSprites[i]);
        if (sprite != NULL) {
            sprite->x = (window->x + 2) * 8;
            sprite->y = i * 16 + (window->y + 1) * 8;
        }
    }
}

/* Rebuilds the menu's button group and its choice sprites' looks. */
void func_ov006_02294da0(struct DigivolveScreen *screen) {
    s32 i;

    screen->menuButtons = createButtonGroup(0x34, screen->menu->cursor, func_ov006_02294a68);
    for (i = 0; i < 4; i++) {
        func_020b139c((s16) screen->work->menuSprites[i], 0, screen->menuButtons);
    }
    for (i = 0; i < 4; i++) {
        setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
        if (i == 0) {
            if (screen->currentActor == screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 1) {
            if (func_ov006_02293484(screen) == 0 || func_ov006_02293418(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
        if (i == 2) {
            if (func_ov006_0229336c(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
            }
        }
    }
    setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 1, -1);
    if (screen->menu->cursor == 0) {
        if (screen->currentActor == screen->selected) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
    if (screen->menu->cursor == 1) {
        if (func_ov006_02293484(screen) == 0 || func_ov006_02293418(screen) == 0) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
    if (screen->menu->cursor == 2) {
        if (func_ov006_0229336c(screen) == 0) {
            setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
        }
    }
}

/* Closes the menu's button group. */
void func_ov006_02294d78(struct DigivolveScreen *screen) {
    if (screen->menuButtons != -1) {
        closeButtonGroup(screen->menuButtons);
        screen->menuButtons = -1;
    }
}

/* The menu's button callback: updates the choice cursor and picks the choice
 * when A or its buttons are used. */
void func_ov006_02294a68(s16 touched, s16 cursor, struct ButtonGroup *group) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    s32 taskId;
    s32 i;
    struct DigivolveScreen *screen;
    s32 changed;

    screen  = DIGIVOLVE_SCREEN;
    taskId  = getTaskId(group);
    changed = 0;
    if (touched != -1) {
        if (touched != screen->menu->cursor) {
            screen->menu->cursor = touched;
            changed              = 1;
        }
    }
    if (changed == 1) {
        for (i = 0; i < 4; i++) {
            setMainSpriteAnim(screen->work->menuSprites[i], 0, -1);
            if (i == 0) {
                if (screen->currentActor == screen->selected) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
            if (i == 1) {
                if (func_ov006_02293484(screen) == 0 || func_ov006_02293418(screen) == 0) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
            if (i == 2) {
                if (func_ov006_0229336c(screen) == 0) {
                    setMainSpriteAnim(screen->work->menuSprites[i], 2, -1);
                }
            }
        }
        setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 1, -1);
        if (screen->menu->cursor == 0) {
            if (screen->currentActor == screen->selected) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
        if (screen->menu->cursor == 1) {
            if (func_ov006_02293484(screen) == 0 || func_ov006_02293418(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
        if (screen->menu->cursor == 2) {
            if (func_ov006_0229336c(screen) == 0) {
                setMainSpriteAnim(screen->work->menuSprites[screen->menu->cursor], 3, -1);
            }
        }
    }
    if ((getPadPressed() & PAD_BUTTON_A) == 0 && takeButtonGroupTap(taskId) == 0) {
        return;
    }
    switch (screen->menu->cursor) {
        case 0:
            if (screen->currentActor != screen->selected) {
                playSound(1);
                changed = 0xFF;
            }
            break;
        case 1:
            /* match depends on the guarded branch: it keeps the second
             * changed = 0xFF block out of line. */
            if (getGameFlag(0x384) == 0) {
                if (func_ov006_02293484(screen) == 0 || func_ov006_02293418(screen) == 0) {
                    break;
                }
                playSound(1);
                changed = 0xFF;
                break;
            }
            changed = 0xFF;
            break;
        case 2:
            /* match depends on the guarded branch: it keeps the second
             * changed = 0xFF block out of line. */
            if (getGameFlag(0x384) == 0) {
                if (func_ov006_0229336c(screen) == 0) {
                    break;
                }
                playSound(1);
                changed = 0xFF;
                break;
            }
            changed = 0xFF;
            break;
        case 3:
            screen->state = 0x238C;
            changed       = 0;
            closeBackButton();
            break;
    }
    if (changed == 0xFF) {
        screen->state = 0x44C;
    }
}

/* Asks FARM_TEXTS's 0x72, "Digivolve <digimon's form> into <form
 * selected>?". */
void askDigivolve(struct DigivolveScreen *screen) {
    setTextArg(0, getSpeciesShortName(screen->digimon->species));
    setTextArg(1, getSpeciesShortName(screen->species));
    openFarmMessage(0x72, 1, 11, 12, 6, 4);
}

/* Waits for the answer to 0x72, and goes on to the state for
 * the first answer or for the second. */
void func_ov006_022949ac(struct DigivolveScreen *screen) {
    switch (func_020ac6b8()) {
        case 0:
            func_020ac6f8();
            screen->state = 0x47E;
            return;
        case 1:
            func_020ac6f8();
            screen->state = 0x23BE;
            return;
    }
}

/* Asks 0x73, "Degenerate <digimon's form> into <form selected>?". */
void askDegenerate(struct DigivolveScreen *screen) {
    setTextArg(0, getSpeciesShortName(screen->digimon->species));
    setTextArg(1, getSpeciesShortName(screen->species));
    openFarmMessage(0x73, 1, 11, 12, 6, 4);
}

/* Waits for the answer to 0x73, and goes on to the state for
 * the first answer or for the second. */
void func_ov006_022948f4(struct DigivolveScreen *screen) {
    switch (func_020ac6b8()) {
        case 0:
            func_020ac6f8();
            screen->state = 0x4B0;
            return;
        case 1:
            func_020ac6f8();
            screen->state = 0x23F0;
            return;
    }
}

/* Copies the three forms the species can take next into next. */
void func_ov006_022948c8(s32 *next, s32 species) {
    s32 *forms;
    s32 i;

    /* The record starts with the three forms the species can take next. */
    forms = (s32 *) func_020a137c(species);
    for (i = 0; i < 3; i++) {
        next[i] = forms[i];
    }
}

/* Copies the forms the digimon has had, from its record, into the tree. */
void func_ov006_02294894(struct DigivolveScreen *screen) {
    struct DigimonHistory *history;
    s32 i;

    history = func_ov006_02294684(screen);
    for (i = 0; i < 5; i++) {
        screen->work->history[i] = history->forms[i];
    }
}

/* Shows only the next forms of the form selected, in the column after its
 * stage. */
void func_ov006_02294830(struct DigivolveScreen *screen) {
    s32 stage;
    s32 column;

    stage = func_020a30d4(getSpeciesStage(screen->species));
    func_02030f18(screen->work->next, -1, sizeof(screen->work->next));
    column = stage + 1;
    if (column >= 5) {
        return;
    }
    func_ov006_022948c8(&screen->work->next[column * 3], screen->species);
}

/* Shows the next forms of the form selected in the tree, and hides those
 * that no longer hang from it. */
void func_ov006_02294690(struct DigivolveScreen *screen) {
    /* match depends on the declaration order: it gives the original's
     * registers. */
    s32 i;
    s32 found;
    s32 relation;
    s32 j;
    s32 stage;
    s32 ownStage;

    relation = func_ov006_0229376c(screen);
    stage    = func_020a30d4(getSpeciesStage(screen->species));
    ownStage = func_020a30d4(getSpeciesStage(screen->digimon->species));
    if (relation == 0) {
        func_02030f18(screen->work->next, -1, sizeof(screen->work->next));
    } else if (relation == 1) {
        for (i = stage + 1; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                if (screen->work->next[i * 3 + j] != 0xFFFF) {
                    screen->work->next[i * 3 + j] = -1;
                }
            }
        }
    }
    /* match depends on the s32 casts: they make the increment update the
     * register in place and the final base be computed again. */
    stage = (s32) stage + 1;
    if (stage >= 5) {
        return;
    }
    func_ov006_022948c8(&screen->work->next[stage * 3], screen->species);
    if (relation != 0) {
        return;
    }
    if (stage > ownStage) {
        return;
    }
    found = 0;
    for (i = 0; i < 3; i++) {
        if (screen->work->history[stage] == screen->work->next[stage * 3 + i]) {
            found = 1;
            break;
        }
    }
    if (found && i == 0) {
        screen->work->next[stage * 3 + i] = -1;
        return;
    }
    if (found) {
        screen->work->next[(s32) stage * 3 + i] = screen->work->next[(s32) stage * 3];
        screen->work->next[(s32) stage * 3]     = -1;
    }
}

/* The digimon's record of the forms it has had. */
struct DigimonHistory *func_ov006_02294684(struct DigivolveScreen *screen) {
    return &screen->digimon->history;
}

/* Makes the links drawn between each form the digimon has had and the one
 * before, hidden. */
void func_ov006_02294614(struct DigivolveScreen *screen) {
    s32 i;

    for (i = 1; i < 5; i++) {
        screen->work->historyLinks[i] = createMainSprite(0x1FE, 0, 0, 10, 0);
        addMainSpriteFlags(screen->work->historyLinks[i], SPRITE_HIDDEN);
    }
}
