#include "menus/experience/experience_screen.h"
#include "battle/characters/chr.h"
#include "battle/characters/chr_system.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_screen.h"
#include "engine/data.h"
#include "engine/palette/palette_buffers.h"
#include "engine/palette/palette_fade.h"
#include "engine/palette/palette_upload.h"
#include "engine/save/progress.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "engine/window/window.h"
#include "farm/farm_groups.h"
#include "menus/widgets/menu_displays.h"
#include "menus/widgets/status_window.h"
#include "menus/widgets/window_anim.h"
#include "nitro/pad.h"

/* Sets up the experience screen's windows and the Digimon's status, then
 * waits for B or a tap to start closing. */
void func_0209f2b0(void) {
    struct ExpScreen *screen;
    struct BgGraphics gfx;
    struct WindowParams params;
    struct Window *window;
    u16 pressed;

    screen  = (struct ExpScreen *) getCurrentTask();
    pressed = getPadPressed();
    switch (screen->state) {
        case 0:
            func_020ac1f8();
            func_020ac1cc();
            lockMainPalettes();
            lockSubPalettes();
            func_020a3454(0xB);
            loadOverlay(OVERLAY_MODE_BATTLE_CHARS);
            initMainBattleChrs(0x100);
            startMenuDisplaysTask();
            func_020aa340(1, 2);
            func_020aa308(1, 2);
            func_020a9c40(1, -1, 0xE);
            func_020a9c40(4, -1, 0xF);
            func_020a9c40(5, -1, 0xF);
            func_020a9c40(2, -1, 0xF);
            func_020a9ae0(1, -1, 0xE);
            func_020a9ae0(4, -1, 0xF);
            func_020a9ae0(2, -1, 0xF);
            func_020a9ae0(5, -1, 0xF);
            screen->gfxSlots[0] = func_020aa220(0x60, -1, 0);
            screen->gfxSlots[1] = func_020aa1a4(0x60, -1, 0);
            screen->gfxSlots[2] = func_020aa1a4(0xC, -1, 3);
            screen->state++;
            break;
        case 1:
            func_02086df4(0xF, (s32 *) &gfx);
            /* match depends on writing unk28 through an s16: it removes the
             * conversion to the u16 field that lets the scheduler hoist the
             * first window's width and height loads above its zero stores. */
            *(s16 *) &screen->unk28 = func_02085f34(&gfx, 3, 0xFFFF, 3, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk2A           = func_02085eac(&gfx, 3, 0xFFFF, 4, 0, 0, 0x20, 0x18, 0, 0);
            screen->unk31           = func_02083ea8(0x32, 0xE, 6, 1, 10000);
            screen->unk32           = func_02083e78(0x42, 0xE, 6, 1, 10000);

            params.flags    = 0;
            params.x        = 0;
            params.y        = 8;
            params.gfxSlot  = screen->gfxSlots[0];
            params.unk8     = 0;
            params.unkA     = 0;
            params.width    = 0x10;
            params.height   = 0x12;
            params.unk10    = 0;
            params.unk12    = 0;
            params.unk14    = (s16) (params.width * params.height);
            params.unk16    = 0xFFFF;
            params.unk18    = 0xFFFF;
            params.callback = NULL;
            /* match depends on the (s8) cast: the conversion it adds keeps the
             * later window setups' stores in the original's order. */
            screen->windows[0] = (s8) func_020a91c4(&params);

            params.flags       = 0;
            params.x           = 0;
            params.y           = 0;
            params.gfxSlot     = screen->gfxSlots[0];
            params.unk8        = 0;
            params.unkA        = 0x34;
            params.width       = 0x20;
            params.height      = 7;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x50;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[1] = func_020a91c4(&params);

            params.flags       = 1;
            params.x           = 1;
            params.y           = 2;
            params.gfxSlot     = screen->gfxSlots[1];
            params.unk8        = 0x2F;
            params.unkA        = 0x14;
            params.width       = 0x11;
            params.height      = 0x12;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = params.width * params.height;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[2] = func_020a91c4(&params);

            params.flags       = 1;
            params.x           = 0;
            params.y           = 0x14;
            params.gfxSlot     = screen->gfxSlots[2];
            params.unk8        = 0;
            params.unkA        = 0x14;
            params.width       = 0x20;
            params.height      = 4;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x18;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[3] = func_020a91c4(&params);

            params.flags       = 5;
            params.x           = 0x13;
            params.y           = 2;
            params.gfxSlot     = screen->gfxSlots[1];
            params.unk8        = 0;
            params.unkA        = 0;
            params.width       = 0xE;
            params.height      = 0x11;
            params.unk10       = 0;
            params.unk12       = 0;
            params.unk14       = 0x54;
            params.unk16       = 0xFFFF;
            params.unk18       = 0xFFFF;
            params.callback    = NULL;
            screen->windows[4] = func_020a91c4(&params);
            screen->state++;
            break;
        case 2:
            func_0209f12c(screen->windows[0], screen->windows[1], screen->digimon);
            func_0209ed80(screen->windows[2], screen->windows[3], screen->windows[4], screen->digimon);
            unlockMainPalettes();
            unlockSubPalettes();
            fadeInMainPalette(0, 0x100, 0, 0, 4);
            fadeInMainPalette(0x900, 0x100, 0, 0, 4);
            fadeInMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeInSubPalette(0, 0x100, 0, 0, 4);
            fadeInSubPalette(0x900, 0x100, 0, 0, 4);
            fadeInSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 3:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) == 0) {
                screen->state = 500;
            }
            break;
        case 500:
            getWindow(screen->windows[2]);
            window = getWindow(screen->windows[3]);
            getWindow(screen->windows[4]);
            if ((pressed & PAD_BUTTON_B) != 0 || isSpriteTapped(window->sprites[0])) {
                playSound(3);
                screen->state = 10000;
            }
            break;
        case 10000:
            fadeOutMainPalette(0, 0x100, 0, 0, 4);
            fadeOutMainPalette(0x900, 0x100, 0, 0, 4);
            fadeOutMainPalette(0xA00, 0x300, 0, 0, 4);
            fadeOutSubPalette(0, 0x100, 0, 0, 4);
            fadeOutSubPalette(0x900, 0x100, 0, 0, 4);
            fadeOutSubPalette(0xA00, 0x300, 0, 0, 4);
            screen->state++;
            break;
        case 10001:
            if (isMainPaletteEffectRunning(-1) != 0) {
                return;
            }
            if (isSubPaletteEffectRunning(-1) != 0) {
                return;
            }
            func_0209ec80();
            func_020ac1f8();
            func_020ac1cc();
            break;
    }
}

/* Draws the Digimon's status and its sprite on the main screen. */
void func_0209f12c(u8 windowA, u8 windowB, struct Digimon *digimon) {
    struct StatusParams params;
    struct SpriteOffset *offset;
    struct Window *window;
    struct Window *windowBView;
    u16 chr;

    window      = getWindow(windowA);
    windowBView = getWindow(windowB);
    windowBView->sprites[0] =
        createLoopingSubSprite(0x3A9, (s16) (windowBView->x * 8), (s16) (windowBView->y * 8), 0, 0, 0, 0, 0);
    func_020a6990(windowB, 9, 2, 0x14, 4, func_0209ec68(6), 0, 2, 0x80);
    params.window  = windowA;
    params.x       = 1;
    params.y       = 5;
    params.unk6    = 1;
    params.unk8    = 1;
    params.digimon = digimon;
    params.unk10   = 1;
    params.unk12   = 2;
    params.unk14   = 3;
    params.unk16   = 5;
    params.unk22   = 1;
    params.unk24   = window->unk2;
    params.unk26   = window->unk8;
    params.unk28   = 2;
    params.unk2A   = 0;
    params.unk2C   = 1;
    drawStatusWindow(0, &params);
    chr    = (u16) func_020a31d8(digimon->species);
    offset = getSpriteOffset(chr);
    placeMainBattleChr(chr, (s16) (offset->x + 0xC0), (s16) (offset->y + offset->y / 2 + 0xA0), 0, 0, 0, 0, 0);
    setMainBattleChrPriority(0, 3);
    clearMainBattleChrFlags(0, 0x10);
}

/* Fills the windows with the Digimon's experience, level and the status;
 * match depends on the calls to getWindow of windowC, whose result the
 * original discards. */
void func_0209ed80(u8 windowA, u8 windowB, u8 windowC, struct Digimon *digimon) {
    struct Window *windowAView;
    struct Window *windowBView;
    s32 sum;
    s32 i;
    void *text;

    windowAView = getWindow(windowA);
    windowBView = getWindow(windowB);
    getWindow(windowC);
    func_0209cfc4(0, digimon->exp[0], 6);
    func_0209cfc4(1, digimon->exp[1], 6);
    func_0209cfc4(2, digimon->exp[2], 6);
    func_0209cfc4(3, digimon->exp[3], 6);
    func_0209cfc4(4, digimon->exp[4], 6);
    func_0209cfc4(5, digimon->exp[5], 6);
    func_0209cfc4(6, digimon->exp[6], 6);
    func_0209cfc4(7, digimon->exp[7], 6);
    func_020a6990(windowA, 3, 1, 0xD, 0x10, func_0209ec68(7), 0, 2, 0x88);
    windowAView->sprites[0] =
        createLoopingMainSprite(0x3DF, (s16) (windowAView->x * 8 + 0x90), (s16) (windowAView->y * 8 + 0x10), 0, 0, 0x80, 2, 0);
    for (i = 0; i < 8; i++) {
        windowAView->sprites[i + 4] = createLoopingMainSprite(0x44A, (s16) (windowAView->x + 0x10),
                                                              (s16) (windowAView->y * 8 + 0x18 + i * 0x10), 2, 0, 0, 0, i);
    }
    func_020a6990(windowB, 0x13, 2, 0xC, 2, func_0209ec68(0xA), 0, 2, 0x84);
    windowBView->sprites[0] =
        createLoopingMainSprite(0x1F7, (s16) (windowBView->x + 0x14), (s16) (windowBView->y * 8 + 8), 1, 0, 0, 0, 0);
    sum = 0;
    for (i = 0; i < 9; i++) {
        sum += digimon->exp[i];
    }
    func_0209cfc4(0, sum, 6);
    func_020a6990(windowC, 3, 3, 9, 2, func_0209ec68(8), 0, 2, 0x88);
    if (digimon->level < digimon->maxLevel) {
        func_0209cfc4(0, digimon->expToNext, 6);
        func_020a6990(windowC, 3, 9, 9, 2, func_0209ec68(8), 0x12, 2, 0x88);
    } else {
        text = getFarmText(0x23);
        func_020a6990(windowC, 6, 9, 6, 2, text, 0x12, 2, 0x88);
    }
    func_0209cfc4(0, digimon->maxLevel, 2);
    func_020a6990(windowC, 3, 0xF, 9, 2, func_0209ec68(9), 0x24, 2, 0x88);
}

/* Returns whether the experience screen is open. */
BOOL func_0209ed64(void) {
    if (data_021da770 != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Closes the experience screen: frees its battle characters, windows and
 * graphics. */
void func_0209ec80(void) {
    struct ExpScreen *screen;

    screen = findTask(data_021da770);
    removeAllMainBattleChrs();
    endBattleChrs();
    freeStatusWindowSprites(0);
    func_020587fc(0);
    releaseMenuDisplays();
    stopMainPaletteEffectsButFades(screen->unk31);
    stopSubPaletteEffectsButFades(screen->unk32);
    func_0208577c(3, screen->unk28);
    func_02085710(3, screen->unk2A);
    closeWindow(screen->windows[0]);
    closeWindow(screen->windows[1]);
    closeWindow(screen->windows[2]);
    closeWindow(screen->windows[3]);
    closeWindow(screen->windows[4]);
    func_020a9610(screen->gfxSlots[0]);
    func_020a9610(screen->gfxSlots[1]);
    func_020a9610(screen->gfxSlots[2]);
    func_020a98a8(1);
    func_020a98a8(2);
    func_020a98a8(5);
    func_020a9844(1);
    func_020a9844(2);
    func_020a9844(5);
    endTask(screen);
    data_021da770 = 0;
}

/* Returns one of the system texts of data_02119350 ("Save complete.",
 * "Money", "Food", ...). */
void *func_0209ec68(s16 index) {
    return func_0209d470(data_02119350, index);
}
