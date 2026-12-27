#include "menus/digimon/learn_trait_menu.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_draw.h"
#include "engine/bg/bg_affine.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_object.h"
#include "engine/ui/buttons.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/digimon/data.h"
#include "menus/digimon/learn_trait_menu_open.h"
#include "menus/digimon/status_screen_open.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "nitro/g2.h"
#include "nitro/mi.h"
#include "nitro/mmap.h"
#include "title/title_menu.h"

/* Runs the trait learning menu's task: opens its windows, backgrounds and
 * sprites, asks the questions about learning the trait in place of the slot
 * picked, applies it and closes the menu. */
void tickLearnTraitMenu(void) {
    struct LearnTraitMenu *menu;
    struct WindowSlideParams params;
    struct ScreenCopy copy;

    menu = (struct LearnTraitMenu *) getCurrentTask();
    switch (menu->state) {
        case 0: {
            struct SpriteOffset *offset;
            s32 chr;

            func_ov006_0228ee50(menu);
            menu->windows[1] = createMenuWindow(0, 1, -0x11, 7);
            menu->windows[3] = createMenuWindow(3, 0, -0x11, 2);
            menu->windows[4] = createMenuWindow(8, 0, 0x20, 4);
            menu->windows[5] = createMenuWindow(0xE, 0, 0x20, 0xF);
            menu->windows[0] = createMenuWindow(0xA, 1, 0, 0);
            func_ov006_0228ec38(menu);
            *(u32 *) &menu->graphics->unk30[4] = createSubSprite(0x3A9, 0, 0, 5, 0);
            *(u32 *) &menu->graphics->unk30[0] = createMainSprite(0x1F7, 0x10, 0xA8, 0xE, 0);
            *(u32 *) &menu->graphics->unk30[8] = createMainSprite(0x223, 0xA4, 0xB0, 0xF, 0);
            chr                                = func_020a31d8(menu->digimon->species);
            offset                             = getSpriteOffset(chr);
            placeSubBattleChr(chr, offset->x + 0xB8, offset->y + offset->y / 2 + 0xA8, 0, 0, 0, 0, 0);
            clearSubBattleChrFlags(0, 0x10);
            setSubBattleChrPriority(0, 3);
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            break;
        }
        case 1: {
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            params.window = menu->windows[1];
            params.x      = 1;
            params.y      = 7;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[3];
            params.x      = 1;
            params.y      = 2;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[4];
            params.x      = 0x10;
            params.y      = 4;
            params.speed  = 1;
            startWindowSlide(&params);
            params.window = menu->windows[5];
            params.x      = 0x10;
            params.y      = 0xF;
            params.speed  = 1;
            startWindowSlide(&params);
            menu->state++;
            break;
        }
        case 2: {
            s32 window1Done;
            s32 window3Done;
            s32 window4Done;
            s32 window5Done;

            window1Done = isWindowSlideDone(menu->windows[1]);
            window3Done = isWindowSlideDone(menu->windows[3]);
            window4Done = isWindowSlideDone(menu->windows[4]);
            window5Done = isWindowSlideDone(menu->windows[5]);
            if (window1Done != 0 && window3Done != 0 && window4Done != 0 && window5Done != 0) {
                menu->state++;
            }
            break;
        }
        case 3:
            func_ov006_0228eac0(menu);
            func_ov006_0228e9bc(menu);
            menu->state = 0xA;
            break;
        case 0xA: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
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
            func_ov006_0228e690();
            menu->state++;
            break;
        }
        case 0xB:
            func_ov006_0228e550(menu, 0x3F2, 0x7DA);
            break;
        case 0x3F2:
            func_ov006_0228e900(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            menu->state = 0x64;
            break;
        case 0x64:
            break;
        case 0x7DA:
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x14;
            break;
        case 0x14: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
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
            func_ov006_0228e648(menu);
            menu->state++;
            break;
        }
        case 0x15:
            func_ov006_0228e550(menu, 0x3FC, 0x7E4);
            break;
        case 0x3FC:
            menu->state = 0x2332;
            break;
        case 0x7E4:
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0xA;
            break;
        case 0x1E: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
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
            func_ov006_0228e5d8(menu);
            menu->state++;
            break;
        }
        case 0x1F:
            func_ov006_0228e550(menu, 0x406, 0x7EE);
            break;
        case 0x406:
            menu->state = 0xC8;
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            break;
        /* match depends on the two no-answer cases (0x7EE and 0x7F8) each
         * having their own copy of this body, as the ROM has. */
        case 0x7EE:
            func_ov006_0228e900(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x64;
            break;
        case 0x28: {
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            addMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            CLEAR(&copy, sizeof(copy));
            copy.bg        = 2;
            copy.unk2      = 0;
            copy.unk4      = 0xE;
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
            func_ov006_0228e590(menu);
            menu->state++;
            break;
        }
        case 0x29:
            func_ov006_0228e550(menu, 0x410, 0x7F8);
            break;
        case 0x410:
            menu->state = 0x2332;
            break;
        case 0x7F8:
            func_ov006_0228e900(menu);
            createBackButton((s16 *) &menu->state, 0x238C, 0x10, 0xA8, 0x30, 0x10, 2);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[0], 0x10);
            clearMainSpriteFlags(*(u32 *) &menu->graphics->unk30[8], 0x10);
            func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
            menu->state = 0x64;
            break;
        case 0x44C:
            closeBackButton();
            menu->state = 0x1E;
            break;
        case 0x238C:
            func_ov006_0228e9bc(menu);
            closeBackButton();
            menu->state = 0x28;
            break;
        case 0xC8:
            /* match depends on reading the trait id as unsigned: the ROM
             * loads it with ldrh. */
            menu->digimon->abilities[menu->list->cursor] = *(u16 *) &menu->id;
            menu->digimon->unk2C[menu->list->cursor]     = menu->digimon->species;
            closeBackButton();
            menu->state = 0x384;
            break;
        case 0x2332:
            closeBackButton();
            menu->state = 0x384;
            break;
        case 0x384:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x7FD, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x7FD, 0, 0, 4);
            menu->state++;
            break;
        case 0x385:
            if (isMainPaletteEffectRunning(-1) == 1) {
                break;
            }
            closeLearnTraitMenu(menu);
            menu->state++;
            break;
        case 0x386:
            endTask(getCurrentTask());
            LEARN_TRAIT_MENU = NULL;
            break;
        default:
            break;
    }
}

/* Loads the graphics of the menu's two backgrounds, entries 0xF and 4 of
 * data_0213537c (/dat/bg/m_bg02 and md_flame00), and the window frames. */
void loadLearnTraitMenuBgs(struct LearnTraitMenu *menu) {
    const char **files;

    files                             = func_0204871c(0xF);
    menu->graphics->bg[0].paletteFile = loadPaletteFile(&menu->graphics->bg[0].palette, files[0]);
    menu->graphics->bg[0].charFile    = loadCharFile(&menu->graphics->bg[0].chars, files[1]);
    menu->graphics->bg[0].screenFile  = loadScreenFile(&menu->graphics->bg[0].screen, files[2]);

    files                             = func_0204871c(4);
    menu->graphics->bg[1].paletteFile = loadPaletteFile(&menu->graphics->bg[1].palette, files[0]);
    menu->graphics->bg[1].charFile    = loadCharFile(&menu->graphics->bg[1].chars, files[1]);
    menu->graphics->bg[1].screenFile  = loadScreenFile(&menu->graphics->bg[1].screen, files[2]);

    func_020aa340(2, 1);
    func_020aa308(2, 1);
    loadMainWindowFrameInSlot(0, 2);
    loadSubWindowFrameInSlot(1, 2);
}

/* Frees what loadLearnTraitMenuBgs loads. */
void freeLearnTraitMenuBgs(struct LearnTraitMenu *menu) {
    stopSubPaletteEffectsButFades(menu->subPaletteEffect);
    stopMainPaletteEffectsButFades(menu->mainPaletteEffect);
    if (menu->graphics->bg[0].paletteFile != NULL) {
        heapFree(menu->graphics->bg[0].paletteFile);
        menu->graphics->bg[0].paletteFile = NULL;
    }
    if (menu->graphics->bg[0].charFile != NULL) {
        heapFree(menu->graphics->bg[0].charFile);
        menu->graphics->bg[0].charFile = NULL;
    }
    if (menu->graphics->bg[0].screenFile != NULL) {
        heapFree(menu->graphics->bg[0].screenFile);
        menu->graphics->bg[0].screenFile = NULL;
    }
    if (menu->graphics->bg[1].paletteFile != NULL) {
        heapFree(menu->graphics->bg[1].paletteFile);
        menu->graphics->bg[1].paletteFile = NULL;
    }
    if (menu->graphics->bg[1].charFile != NULL) {
        heapFree(menu->graphics->bg[1].charFile);
        menu->graphics->bg[1].charFile = NULL;
    }
    if (menu->graphics->bg[1].screenFile != NULL) {
        heapFree(menu->graphics->bg[1].screenFile);
        menu->graphics->bg[1].screenFile = NULL;
    }
    unloadMainWindowFrame();
    unloadSubWindowFrame();
}

/* Loads the fonts the menu writes with (data_02127184's): font_dg and font00
 * on the main screen, those and font_s and font_s2 on the sub screen. */
void loadLearnTraitMenuFonts(void) {
    func_020a9c40(1, 2, 0xF);
    func_020a9c40(2, 3, 0xF);
    func_020a9ae0(1, 4, 0xF);
    func_020a9ae0(2, 5, 0xF);
    func_020a9ae0(4, 6, 0xF);
    func_020a9ae0(5, 7, 0xF);
}

/* Unloads the fonts of loadLearnTraitMenuFonts. */
void unloadLearnTraitMenuFonts(void) {
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(4);
    func_020a9844(5);
}

/* Puts both backgrounds' graphics on their screens, starts a palette effect on
 * each screen, puts background 2 on the main screen and resets every
 * background's offset. */
void func_ov006_0228ee50(struct LearnTraitMenu *menu) {
    /* match depends on the original's two zero-initialized locals: mwcc keeps
     * the stores that clear them and the calls below put the backgrounds on
     * the screens themselves. */
    struct VramCopy copy     = {0};
    struct ScreenCopy screen = {0};

    func_020423f0(&menu->graphics->bg[0], 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    menu->subPaletteEffect = func_02083e78(2, 0xE, 6, 1, 10000);
    func_0204252c(&menu->graphics->bg[0], 0, 0, 0, 0, 0, 0, 32, 32, 32, 32);
    menu->mainPaletteEffect = func_02083ea8(2, 0xE, 6, 1, 10000);
    func_020422ac(&menu->graphics->bg[1], 2, 0xE, 0, 0, 0, 0, 32, 32, 32, 32, 0x380);
    setMainBgOffset(0, 0, 0);
    setMainBgOffset(1, 0, 0);
    setMainBgOffset(2, 0, 0);
    setMainBgOffset(3, 0, 0);
    setSubBgOffset(0, 0, 0);
    setSubBgOffset(1, 0, 0);
    setSubBgOffset(2, 0, 0);
    setSubBgOffset(3, 0, 0);
}

/* Clears both screens' backgrounds and sprites and switches their blending
 * off, as main's clearScreens does. */
void func_ov006_0228eda0(void) {
    MI_CpuClearFast((void *) HW_BG_VRAM, HW_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OBJ_VRAM, HW_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_OAM, HW_OAM_SIZE);
    func_020da564();
    func_020da550();
    func_020da52c();
    func_020da508();
    G2_BlendNone();
    MI_CpuClearFast((void *) HW_DB_BG_VRAM, HW_DB_BG_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OBJ_VRAM, HW_DB_OBJ_VRAM_SIZE);
    MI_CpuClearFast((void *) HW_DB_OAM, HW_OAM_SIZE);
    func_020da4b8();
    func_020da4a4();
    func_020da47c();
    func_020da454();
    G2S_BlendNone();
}

/* Shows the Digimon in func_02053200's display in window 4, its first trait in
 * func_020539ac's in window 3, its status in window 1 and the trait offered's
 * name in window 5. */
void func_ov006_0228ec38(struct LearnTraitMenu *menu) {
    struct Params020539ac ability;
    struct Params02053200 params;
    struct StatusParams status;

    params.digimon = menu->digimon;
    params.window  = menu->windows[4];
    params.x       = 0;
    params.y       = 0;
    params.unkC    = 0;
    params.unkE    = 2;
    params.unk10   = 0x338;
    params.unk12   = 2;
    params.unk14   = 0;
    func_02053200(0, &params);

    ability.unkA   = menu->digimon->abilities[0];
    ability.unkC   = menu->digimon->unk2C[0];
    ability.window = menu->windows[3];
    ability.x      = 1;
    ability.y      = 4;
    ability.unk6   = 1;
    ability.unk8   = 1;
    ability.unk10  = 1;
    ability.unk12  = 2;
    ability.unk14  = 2;
    ability.unk16  = 0x26C;
    ability.unk18  = 2;
    ability.unk1A  = 0;
    func_020539ac(0, &ability);

    func_020e23c0(&status, 0, sizeof(status));
    status.digimon = menu->digimon;
    status.window  = menu->windows[1];
    status.x       = 1;
    status.y       = 5;
    status.unk6    = 1;
    status.unk8    = 1;
    status.unk10   = 2;
    status.unk12   = 3;
    status.unk14   = 4;
    status.unk16   = 0xD;
    status.unk24   = 2;
    status.unk26   = 1;
    status.unk28   = 2;
    status.unk2A   = 1;
    status.unk22   = 2;
    status.unk2C   = 0;
    drawStatusWindow(0, &status);

    func_ov006_0228e418(&menu->graphics->text, menu->id, menu->windows[5], 1, 1, 0x25C, 2, 0);
}

/* Frees the status and technique displays, clears the trait name's window and
 * its text window. */
void func_ov006_0228eb90(struct LearnTraitMenu *menu) {
    freeStatusWindowSprites(0);
    func_020587fc(0);
    freeMoveListDisplaySprite(0);
    closeMoveListDisplay(0);
    freeMoveDisplaySprite(0);
    closeMoveDisplay(0);
    if (menu->graphics->text.width != 0 && menu->graphics->text.height != 0) {
        freeWindowImage(&menu->graphics->text);
        func_02030f18(&menu->graphics->text, 0, sizeof(struct TextWindow));
    }
    func_020a8a98(menu->windows[5], 1, 1, 8, 2, 0);
    redrawWindow(menu->windows[5]);
}

/* Starts the five trait-slot buttons with the list's cursor on the first slot
 * and lights the slot picked. */
void func_ov006_0228eac0(struct LearnTraitMenu *menu) {
    s32 i;

    menu->list->cursor = 0;
    menu->buttons      = createButtonGroup(0x30, menu->list->cursor, func_ov006_0228e6c4);
    for (i = 0; i < 5; i++) {
        addRectButton(data_ov006_0229f2a0[i * 4], data_ov006_0229f2a0[i * 4 + 1], data_ov006_0229f2a0[i * 4 + 2],
                      data_ov006_0229f2a0[i * 4 + 3], 0, menu->buttons);
    }
    findTask(menu->buttons);
    func_020846bc((s16) (menu->list->cursor + 0x37), 1, 8);
}

/* Closes the buttons and gives back the five colors that show the cursor. */
void func_ov006_0228ea88(struct LearnTraitMenu *menu) {
    func_020846bc(0x37, 5, 0);
    if (menu->buttons == -1) {
        return;
    }
    closeButtonGroup(menu->buttons);
    menu->buttons = -1;
}

/* Leaves the choice for a message: clears windows 3 (but for its first four
 * rows of tiles), 4 and 5, gives back the cursor's color and pauses the
 * buttons. */
void func_ov006_0228e9bc(struct LearnTraitMenu *menu) {
    struct Window *window;

    window = getWindow(menu->windows[3]);
    func_020a8a98(menu->windows[3], 0, 4, window->width, (s16) (window->height - 4), 0);
    redrawWindow(menu->windows[3]);
    window = getWindow(menu->windows[4]);
    func_020a8a98(menu->windows[4], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[4]);
    window = getWindow(menu->windows[5]);
    func_020a8a98(menu->windows[5], 0, 0, window->width, window->height, 0);
    redrawWindow(menu->windows[5]);
    func_020846bc(0x37, 5, 0);
    pauseButtonGroup(menu->buttons);
}

/* Goes back to the choice: shows the trait of the slot the cursor is on, or
 * the one offered for the fifth button, brightens the cursor's color and
 * resumes the buttons. */
void func_ov006_0228e900(struct LearnTraitMenu *menu) {
    s16 slot = menu->list->cursor;

    if (slot < 4) {
        func_02053868(0, menu->digimon->abilities[slot], menu->digimon->unk2C[slot]);
    } else {
        func_02053868(0, menu->id, -1);
    }
    func_020530ec(0, menu->digimon);
    func_ov006_0228e418(&menu->graphics->text, menu->id, menu->windows[5], 1, 1, 0x25C, 2, 0);
    func_020846bc((s16) (menu->list->cursor + 0x37), 1, 8);
    resumeButtonGroup(menu->buttons);
}
