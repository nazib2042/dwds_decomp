#include "menus/field_menu/party_panel.h"
#include "engine/bg/bg_affine.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/save/progress.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/text/font.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/field_menu/field_menu.h"
#include "menus/field_menu/panel.h"

/* What func_020499b4 opens a party panel with. */
struct Params020499b4 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ u16 palette;
    /* 0x0E */ u16 iconPalette;
    /* 0x10 */ u16 sprite1Palette;
    /* 0x12 */ u16 numberPalette;
    /* 0x14 */ u16 priority;
    /* 0x16 */ s16 bg;
    /* 0x18 */ s16 tiles;
    /* 0x1A */ u16 screenFlags;
};

/* struct PartyPanel's fields as func_020499b4 and func_02049fc4 use them. */
struct PartyPanelFields {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprite;
    /* 0x010 */ u16 palette;
    /* 0x012 */ u16 unk12;
    /* 0x014 */ s32 sprite2;
    /* 0x018 */ u16 iconPalette;
    /* 0x01A */ u16 unk1A;
    /* 0x01C */ s32 sprite1;
    /* 0x020 */ u16 sprite1Palette;
    /* 0x022 */ u16 numberPalette;
    /* 0x024 */ u16 priority;
    /* 0x026 */ s16 bg;
    /* 0x028 */ s16 tiles;
    /* 0x02A */ u16 screenFlags;
    /* 0x02C */ u16 unk2C;
    /* 0x02E */ u16 unk2E;
    /* 0x030 */ struct WindowImage images[4];
    /* 0x0D0 */ struct NumberSprite numbers[2];
};

/* The part of data_021e0bf8 that func_02049fc4 reads: the id at 0xD0 that
 * func_0209fc30 turns into a text. */
struct Data021e0bf8View {
    /* 0x00 */ u8 unk0[0xD0];
    /* 0xD0 */ u16 unkD0;
};

/* struct FieldMenuWork's images at its unk7C. */
struct FieldMenuWorkImages {
    /* 0x00 */ u8 unk0[0x7C];
    /* 0x7C */ struct WindowImage images[3];
};

/* Opens the party panels of the first three Digimon of party slots 0 to 4
 * and of the three Digimon of slots 5 to 7 (func_02048eb4), and draws the
 * save's money and food and the text of data_021e0bf8's id at 0xD0 in the
 * work's three images. */
void func_02049fc4(struct FieldMenuTask *task) {
    struct Params020499b4 params;
    struct Params02048eb4 panelParams;
    struct WindowImage *image;
    struct Digimon *digimon;
    u16 *buffer;
    void *text;

    params.window        = task->unk28;
    params.numberPalette = 0xE;
    params.bg            = 2;
    params.screenFlags   = PANEL_ON_SUB_SCREEN;
    params.priority      = 2;
    digimon              = getDigimon(func_020a11e0(0));
    if (digimon != NULL) {
        params.digimon        = digimon;
        params.x              = 1;
        params.y              = 3;
        params.palette        = 0;
        params.iconPalette    = 1;
        params.sprite1Palette = 2;
        params.tiles          = 0;
        func_020499b4(0, &params);
    }
    digimon = getDigimon(func_020a11e0(1));
    if (digimon != NULL) {
        params.digimon        = digimon;
        params.x              = 1;
        params.y              = 8;
        params.palette        = 3;
        params.iconPalette    = 4;
        params.sprite1Palette = 5;
        params.tiles          = 0x29;
        func_020499b4(1, &params);
    }
    digimon = getDigimon(func_020a11e0(2));
    if (digimon != NULL) {
        params.digimon        = digimon;
        params.x              = 1;
        params.y              = 0xD;
        params.palette        = 6;
        params.iconPalette    = 7;
        params.sprite1Palette = 8;
        params.tiles          = 0x52;
        func_020499b4(2, &params);
    }
    panelParams.window      = task->unk28;
    panelParams.unkE        = 0xE;
    panelParams.unk12       = 2;
    panelParams.screenFlags = PANEL_ON_SUB_SCREEN;
    panelParams.unk10       = 2;
    digimon                 = getDigimon(func_020a1188(0));
    if (digimon != NULL) {
        panelParams.digimon = digimon;
        panelParams.x       = 0x15;
        panelParams.y       = 6;
        panelParams.unkC    = 0;
        panelParams.unk14   = 0x7B;
        func_02048eb4(0, &panelParams);
    }
    digimon = getDigimon(func_020a1188(1));
    if (digimon != NULL) {
        panelParams.digimon = digimon;
        panelParams.x       = 0x15;
        panelParams.y       = 9;
        panelParams.unkC    = 3;
        panelParams.unk14   = 0x92;
        func_02048eb4(1, &panelParams);
    }
    digimon = getDigimon(func_020a1188(2));
    if (digimon != NULL) {
        panelParams.digimon = digimon;
        panelParams.x       = 0x15;
        panelParams.y       = 0xC;
        panelParams.unkC    = 6;
        panelParams.unk14   = 0xA9;
        func_02048eb4(2, &panelParams);
    }
    func_020a5848();
    func_020a8a98(task->unk28, 4, 0x13, 7, 2, 0);
    if (((struct FieldMenuWorkImages *) task->work)->images[0].width != 0 &&
        ((struct FieldMenuWorkImages *) task->work)->images[0].height != 0) {
        freeWindowImage(&((struct FieldMenuWorkImages *) task->work)->images[0]);
        func_02030f18(&((struct FieldMenuWorkImages *) task->work)->images[0], 0, sizeof(struct WindowImage));
    }
    buffer = (u16 *) allocVramTransferData(0x10);
    formatNumber(SAVE->money, 7, buffer, 0);
    image         = &((struct FieldMenuWorkImages *) task->work)->images[0];
    image->bg     = 2;
    image->tiles  = 0xC1;
    image->file   = 2;
    image->width  = 7;
    image->height = 2;
    image->pixels = allocVramTransferData(0x1C0);
    image->map    = allocVramTransferData(0x1C);
    image->flags  = 0xB;
    func_020a6b10(image);
    func_020a5338(image, buffer, 0, 0x270F);
    func_020a5bbc(image, 4, 0x13, task->unk28);
    func_020a8a98(task->unk28, 5, 0x15, 6, 2, 0);
    if (((struct FieldMenuWorkImages *) task->work)->images[1].width != 0 &&
        ((struct FieldMenuWorkImages *) task->work)->images[1].height != 0) {
        freeWindowImage(&((struct FieldMenuWorkImages *) task->work)->images[1]);
        func_02030f18(&((struct FieldMenuWorkImages *) task->work)->images[1], 0, sizeof(struct WindowImage));
    }
    buffer = (u16 *) allocVramTransferData(0xE);
    formatNumber(SAVE->food, 6, buffer, 0);
    image         = &((struct FieldMenuWorkImages *) task->work)->images[1];
    image->bg     = 2;
    image->tiles  = 0xCF;
    image->file   = 2;
    image->width  = 6;
    image->height = 2;
    image->pixels = allocVramTransferData(0x180);
    image->map    = allocVramTransferData(0x18);
    image->flags  = 0xB;
    func_020a6b10(image);
    func_020a5338(image, buffer, 0, 0x270F);
    func_020a5bbc(image, 5, 0x15, task->unk28);
    func_020a8a98(task->unk28, 0x16, 0x15, 9, 2, 0);
    if (((struct FieldMenuWorkImages *) task->work)->images[2].width != 0 &&
        ((struct FieldMenuWorkImages *) task->work)->images[2].height != 0) {
        freeWindowImage(&((struct FieldMenuWorkImages *) task->work)->images[2]);
        func_02030f18(&((struct FieldMenuWorkImages *) task->work)->images[2], 0, sizeof(struct WindowImage));
    }
    text          = func_0209fc30(((struct Data021e0bf8View *) &data_021e0bf8)->unkD0);
    image         = &((struct FieldMenuWorkImages *) task->work)->images[2];
    image->bg     = 2;
    image->tiles  = 0xE1;
    image->file   = 2;
    image->width  = 9;
    image->height = 2;
    image->pixels = allocVramTransferData(image->width * image->height * 0x20);
    image->map    = allocVramTransferData(image->width * image->height * 2);
    image->flags  = 1;
    func_020a6b10(image);
    func_020a5338(image, text, 0, 0x270F);
    func_020a5bbc(image, 0x16, 0x15, task->unk28);
    func_020a5830();
}

/* Frees every panel of both kinds. */
void closePanels(void) {
    freePartyPanelSprites(0);
    closePartyPanel(0);
    freePartyPanelSprites(1);
    closePartyPanel(1);
    freePartyPanelSprites(2);
    closePartyPanel(2);
    freePanelSprite(0);
    closePanel(0);
    freePanelSprite(1);
    closePanel(1);
    freePanelSprite(2);
    closePanel(2);
}

/* Sets up slot `slot` of func_020aa29c with the files of background 0x61. */
void func_02049f18(s8 slot, s32 unk1) {
    data_021b4a08 = slot;
    func_020aa29c(func_0204871c(0x61), slot, -1, unk1);
}

/* Frees that slot, if one is set up (func_020a9610). */
void func_02049edc(void) {
    if (data_021b4a08 == -1) {
        return;
    }
    func_020a9610(data_021b4a08);
    data_021b4a08 = -1;
}

/* Opens the field menu's window of kind index at (x, y): its graphics slot is
 * data_021b4a08 when flags's bit 0 is set, else data_021b4a0c. Returns its
 * window, or 0xFF. */
u8 func_02049de8(s32 index, u16 flags, s16 x, s16 y) {
    struct WindowParams params;

    if (flags & 1) {
        if (data_021b4a08 == -1) {
            return 0xFF;
        }
    } else {
        if (data_021b4a0c == -1) {
            return 0xFF;
        }
    }
    params.flags    = flags;
    params.x        = x;
    params.y        = y;
    params.gfxSlot  = (flags & 1) ? data_021b4a08 : data_021b4a0c;
    params.unk8     = data_021167c4[index * 4];
    params.unkA     = data_021167c4[index * 4 + 1];
    params.width    = data_021167c4[index * 4 + 2];
    params.height   = data_021167c4[index * 4 + 3];
    params.unk10    = 0;
    params.unk12    = 0;
    params.unk14    = 0xFFFF;
    params.unk16    = 0xFFFF;
    params.unk18    = 0xFFFF;
    params.callback = NULL;
    return func_020a91c4(&params);
}

/* Opens a party panel from params, making its sprites and numbers. */
void func_020499b4(s32 index, struct Params020499b4 *params) {
    struct PartyPanelFields *panel = (struct PartyPanelFields *) &PARTY_PANELS[index];
    struct NumberSprite *number;
    struct Window *window;

    if (panel->flags & PANEL_IN_USE) {
        return;
    }
    panel->window         = params->window;
    panel->flags          = PANEL_IN_USE | PANEL_CHANGED;
    panel->x              = params->x;
    panel->y              = params->y;
    panel->digimon        = params->digimon;
    panel->palette        = params->palette;
    panel->sprite1Palette = params->sprite1Palette;
    panel->iconPalette    = params->iconPalette;
    panel->numberPalette  = params->numberPalette;
    panel->priority       = params->priority;
    panel->bg             = params->bg;
    panel->tiles          = params->tiles;
    panel->screenFlags    = params->screenFlags;
    panel->unk2C          = 0x29;
    func_02030f18(&panel->images[0], 0, sizeof(struct WindowImage));
    func_02030f18(&panel->images[1], 0, sizeof(struct WindowImage));
    func_02030f18(&panel->images[2], 0, sizeof(struct WindowImage));
    func_02030f18(&panel->images[3], 0, sizeof(struct WindowImage));
    window = getWindow(panel->window);
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        panel->sprite = createSubSprite(0x3C9, (s16) ((window->x + (panel->x + 4)) * TILE_SIZE),
                                        (s16) ((window->y + (panel->y - 1)) * TILE_SIZE), panel->palette, 0);
        setSubSpriteBgPriority(panel->sprite, panel->priority);
        addSubSpriteFlags(panel->sprite, 0x10);
        panel->sprite1 = func_020a0c00(0, (s16) ((window->x + (panel->x + 0xD)) * TILE_SIZE),
                                       (s16) ((window->y + (panel->y + 2)) * TILE_SIZE), panel->sprite1Palette, 0xFFFF);
        setSubSpriteBgPriority(panel->sprite1, panel->priority);
        addSubSpriteFlags(panel->sprite1, 0x10);
        panel->sprite2 = createSubSprite(func_020a31c4(panel->digimon->unk4), (s16) ((window->x + panel->x) * TILE_SIZE),
                                         (s16) ((window->y + panel->y) * TILE_SIZE), panel->iconPalette, 0);
        /* match depends on setting sprite1's priority and flags again here:
         * the original does, not sprite2's. */
        setSubSpriteBgPriority(panel->sprite1, panel->priority);
        addSubSpriteFlags(panel->sprite1, 0x10);
    } else {
        panel->sprite = createMainSprite(0x3C9, (s16) ((window->x + (panel->x + 4)) * TILE_SIZE),
                                         (s16) ((window->y + (panel->y - 1)) * TILE_SIZE), panel->palette, 0);
        setMainSpriteBgPriority(panel->sprite, panel->priority);
        addMainSpriteFlags(panel->sprite, 0x10);
        panel->sprite1 = func_020a0c88(0, (s16) ((window->x + (panel->x + 0xD)) * TILE_SIZE),
                                       (s16) ((window->y + (panel->y + 2)) * TILE_SIZE), panel->sprite1Palette, 0xFFFF);
        setMainSpriteBgPriority(panel->sprite1, panel->priority);
        addMainSpriteFlags(panel->sprite1, 0x10);
        panel->sprite2 = createSubSprite(func_020a31c4(panel->digimon->unk4), (s16) ((window->x + panel->x) * TILE_SIZE),
                                         (s16) ((window->y + panel->y) * TILE_SIZE), panel->iconPalette, 0);
        /* match depends on the original setting sprite1's priority and flags
         * through the Sub helpers in this branch too. */
        setSubSpriteBgPriority(panel->sprite1, panel->priority);
        addSubSpriteFlags(panel->sprite1, 0x10);
    }
    number          = &panel->numbers[0];
    number->unk00   = 0;
    number->unk01   = (u8) panel->bg;
    number->unk02   = panel->tiles + 0x1B;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->hp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxHp : 0;
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
    number          = &panel->numbers[1];
    number->unk00   = 1;
    number->unk01   = (u8) panel->bg;
    number->unk02   = panel->tiles + 0x26;
    number->palette = (u8) panel->numberPalette;
    number->unk05   = 0;
    number->digits  = 4;
    number->value   = panel->digimon != NULL ? panel->digimon->mp : 0;
    number->unk0C   = 0;
    number->unk10   = panel->digimon != NULL ? panel->digimon->maxMp : 0;
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(number);
    } else {
        func_020a5134(number);
    }
}

/* Clears a party panel's area of its window, frees its images and empties
 * it. */
void closePartyPanel(s16 index) {
    struct PartyPanel *panel = &PARTY_PANELS[index];

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    func_020a8a98(panel->window, panel->x, panel->y, PARTY_PANEL_WIDTH, PARTY_PANEL_HEIGHT, 0);
    redrawWindow(panel->window);
    if (panel->images[0].width != 0 && panel->images[0].height != 0) {
        freeWindowImage(&panel->images[0]);
        func_02030f18(&panel->images[0], 0, sizeof(struct WindowImage));
    }
    if (panel->images[1].width != 0 && panel->images[1].height != 0) {
        freeWindowImage(&panel->images[1]);
        func_02030f18(&panel->images[1], 0, sizeof(struct WindowImage));
    }
    if (panel->images[2].width != 0 && panel->images[2].height != 0) {
        freeWindowImage(&panel->images[2]);
        func_02030f18(&panel->images[2], 0, sizeof(struct WindowImage));
    }
    if (panel->images[3].width != 0 && panel->images[3].height != 0) {
        freeWindowImage(&panel->images[3]);
        func_02030f18(&panel->images[3], 0, sizeof(struct WindowImage));
    }
    func_02030f18(panel, 0, sizeof(struct PartyPanel));
}

/* Frees a party panel's sprites. */
void freePartyPanelSprites(s16 index) {
    struct PartyPanel *panel = &PARTY_PANELS[index];

    if (!(panel->flags & PANEL_IN_USE)) {
        return;
    }
    if (panel->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(panel->sprite);
        freeSubSprite(panel->sprite1);
        freeSubSprite(panel->sprite2);
    } else {
        freeMainSprite(panel->sprite);
        freeMainSprite(panel->sprite1);
        freeMainSprite(panel->sprite2);
    }
}
