#include "menus/digimon/digivolve_preview.h"
#include "engine/data.h"
#include "engine/digimon/digimon_records.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display_modes.h"
#include "engine/text/text_banks.h"
#include "engine/window/window.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "menus/digimon/data.h"
#include "menus/digimon/digivolve_texts.h"
#include "menus/digimon/digivolve_tree.h"

/* The first 0x10 bytes of a Digimon's name; the copy of it gives the game's
 * two-byte loop. */
struct ShortName {
    u8 bytes[0x10];
};

/* What func_ov006_02290eac sets a status panel up from. */
struct DigivolvePanelParams {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ u16 modes[5]; /* how each of the five stats compares */
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ s16 bg;
    /* 0x1C */ s16 tile;
    /* 0x1E */ u16 textFlags;
};

/* Sets up the status views of the digimon and of the form selected, and the
 * sprites and actors kept on their windows. */
void func_ov006_02292ff8(struct DigivolveScreen *screen) {
    struct DigivolveStatViewParams params;
    u16 unk30;

    params.window  = screen->statusWindow;
    params.x       = 1;
    params.y       = 3;
    params.digimon = screen->digimon;
    params.unkC    = 0xD;
    params.unkE    = 0xE;
    params.unk10   = 5;
    params.unk12   = 1;
    params.unk14   = 0;
    params.unk16   = 0;
    params.unk18   = 1;
    func_ov006_02291910(0, &params);
    params.window = screen->previewWindow;
    params.x      = 1;
    params.y      = 3;
    if (screen->currentActor == screen->selected) {
        params.digimon = screen->digimon;
    } else if (func_ov006_02293484(screen)) {
        func_02030f78(&screen->work->preview, screen->digimon, 0x180);
        func_020a23e4(&screen->work->preview, screen->species, &unk30);
        params.digimon                             = &screen->work->preview;
        *(struct ShortName *) params.digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else if (func_ov006_0229336c(screen)) {
        func_02030f78(&screen->work->preview, screen->digimon, 0x180);
        func_020a1f30(&screen->work->preview, screen->species, &unk30);
        params.digimon                             = &screen->work->preview;
        *(struct ShortName *) params.digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else {
        func_020a29c4(screen->species, &screen->work->preview);
        screen->work->preview.expCurve = 0xFF;
        screen->work->preview.unk1D    = 0xFF;
        params.digimon                 = &screen->work->preview;
    }
    params.unkC  = 0xD;
    params.unkE  = 0xE;
    params.unk10 = 5;
    params.unk12 = 1;
    params.unk14 = 0;
    params.unk16 = 0x29;
    params.unk18 = 1;
    func_ov006_02291910(1, &params);
    screen->work->unk13C = createSubSprite(0x209, 0, 0, 0xC, 0);
    screen->work->unk140 = createSubSprite(0x20A, 0, 0, 0xC, 0);
    screen->work->unk144 = createSubSprite(0x20C, 0, 0, 0xC, 0);
    addSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    screen->work->unk148      = createSubSprite(0x20B, 0, 0, 0xC, 0);
    screen->work->actor       = func_020c7ed8((u16) func_020a3224(screen->digimon->species), 0, 0, 0);
    screen->work->targetActor = func_020c7ed8((u16) func_020a3224(screen->species), 0, 0, 1);
    screen->work->unk154      = createSubSprite(0x1FC, 0, 0, 0xA, 0);
    addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
    screen->work->unk158 = createSubSprite(0x1FD, 0, 0, 0xA, 0);
    addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
}

/* Shows the form selected: its status view's numbers, its actor and its text,
 * and the two marks of whether it can be reached from the digimon. */
void func_ov006_02292dcc(struct DigivolveScreen *screen) {
    struct Digimon *digimon;
    u16 unk30;

    if (screen->currentActor == screen->selected) {
        digimon = screen->digimon;
    } else if (func_ov006_02293484(screen)) {
        func_02030f78(&screen->work->preview, screen->digimon, 0x180);
        func_020a23e4(&screen->work->preview, screen->species, &unk30);
        digimon                             = &screen->work->preview;
        *(struct ShortName *) digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else if (func_ov006_0229336c(screen)) {
        func_02030f78(&screen->work->preview, screen->digimon, 0x180);
        func_020a1f30(&screen->work->preview, screen->species, &unk30);
        digimon                             = &screen->work->preview;
        *(struct ShortName *) digimon->name = *(struct ShortName *) getSpeciesShortName(screen->species);
    } else {
        func_020a29c4(screen->species, &screen->work->preview);
        screen->work->preview.expCurve = 0xFF;
        screen->work->preview.unk1D    = 0xFF;
        digimon                        = &screen->work->preview;
    }
    func_ov006_02291814(1, digimon);
    func_020c7520((u16) func_020a3224(screen->species), 0, 0, 1, screen->work->targetActor);
    func_ov006_02292494(screen);
    if (func_ov006_02293484(screen)) {
        if (func_ov006_02293418(screen)) {
            clearSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
            addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
            return;
        }
        addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
        clearSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
        return;
    }
    addSubSpriteFlags(screen->work->unk154, SPRITE_HIDDEN);
    addSubSpriteFlags(screen->work->unk158, SPRITE_HIDDEN);
}

/* Keeps the sprites and the actors of the status windows on the windows. */
void func_ov006_02292be4(struct DigivolveScreen *screen) {
    struct Window *status;
    struct Window *preview;
    struct Sprite *sprite;
    struct Actor *actor;

    if (screen->statusWindow == 0xFF || screen->previewWindow == 0xFF) {
        return;
    }
    status  = getWindow(screen->statusWindow);
    preview = getWindow(screen->previewWindow);

    sprite = getSubSprite(screen->work->unk13C);
    if (sprite != NULL) {
        sprite->x = (status->x + 5) * 8;
        sprite->y = (status->y + 1) * 8;
    }
    actor = getSubActor(screen->work->actor);
    if (actor != NULL) {
        actor->x     = (status->x + 3) * 8;
        actor->y     = (status->y + 3) * 8;
        actor->unk80 = 1;
    }

    sprite = getSubSprite(screen->work->unk140);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 1) * 8;
    }
    sprite = getSubSprite(screen->work->unk144);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 1) * 8;
    }
    sprite = getSubSprite(screen->work->unk148);
    if (sprite != NULL) {
        sprite->x = (preview->x + 1) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
    actor = getSubActor(screen->work->targetActor);
    if (actor != NULL) {
        actor->x     = (preview->x + 12) * 8;
        actor->y     = (preview->y + 3) * 8;
        actor->unk80 = 1;
    }
    sprite = getSubSprite(screen->work->unk154);
    if (sprite != NULL) {
        sprite->x = (preview->x + 10) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
    sprite = getSubSprite(screen->work->unk158);
    if (sprite != NULL) {
        sprite->x = (preview->x + 10) * 8;
        sprite->y = (preview->y + 7) * 8;
    }
}

/* Shows the two status panels comparing the digimon with the form selected;
 * degenerate is 1 when that form is below the digimon in its tree. */
void func_ov006_022928f0(struct DigivolveScreen *screen, s32 degenerate) {
    struct DigivolvePanelParams params;
    u16 unk30;

    params.window    = screen->statusWindow;
    params.x         = 1;
    params.y         = 8;
    params.digimon   = screen->digimon;
    params.unk16     = 0xB;
    params.modes[0]  = 0;
    params.modes[1]  = 0;
    params.modes[2]  = 0;
    params.modes[3]  = 0;
    params.modes[4]  = 0;
    params.unk18     = 1;
    params.bg        = 0;
    params.tile      = 0x52;
    params.textFlags = 9;
    func_ov006_02290eac(0, &params);
    params.window = screen->previewWindow;
    params.x      = 1;
    params.y      = 8;
    if (screen->currentActor == screen->selected) {
        params.digimon = screen->digimon;
    } else {
        func_02030f78(&screen->work->preview, screen->digimon, 0x180);
        if (degenerate != 0) {
            func_020a1f30(&screen->work->preview, screen->species, &unk30);
            *(struct ShortName *) screen->work->preview.name = *(struct ShortName *) getSpeciesShortName(screen->species);
        } else {
            func_020a23e4(&screen->work->preview, screen->species, &unk30);
            *(struct ShortName *) screen->work->preview.name = *(struct ShortName *) getSpeciesShortName(screen->species);
        }
        params.digimon = &screen->work->preview;
    }
    params.unk16 = 0xB;
    if (params.digimon->attack > screen->digimon->attack) {
        params.modes[0] = 1;
    } else if (params.digimon->attack < screen->digimon->attack) {
        params.modes[0] = 2;
    } else {
        params.modes[0] = 0;
    }
    if (params.digimon->defense > screen->digimon->defense) {
        params.modes[1] = 1;
    } else if (params.digimon->defense < screen->digimon->defense) {
        params.modes[1] = 2;
    } else {
        params.modes[1] = 0;
    }
    if (params.digimon->spirit > screen->digimon->spirit) {
        params.modes[2] = 1;
    } else if (params.digimon->spirit < screen->digimon->spirit) {
        params.modes[2] = 2;
    } else {
        params.modes[2] = 0;
    }
    if (params.digimon->speed > screen->digimon->speed) {
        params.modes[3] = 1;
    } else if (params.digimon->speed < screen->digimon->speed) {
        params.modes[3] = 2;
    } else {
        params.modes[3] = 0;
    }
    if (params.digimon->maxLevel > screen->digimon->maxLevel) {
        params.modes[4] = 1;
    } else if (params.digimon->maxLevel < screen->digimon->maxLevel) {
        params.modes[4] = 2;
    } else {
        params.modes[4] = 0;
    }
    params.unk18     = 1;
    params.bg        = 0;
    params.tile      = 0x70;
    params.textFlags = 9;
    func_ov006_02290eac(1, &params);
    clearSubSpriteFlags(screen->work->unk13C, SPRITE_HIDDEN);
    if (degenerate == 0) {
        addSubSpriteFlags(screen->work->unk140, SPRITE_HIDDEN);
        clearSubSpriteFlags(screen->work->unk144, SPRITE_HIDDEN);
    }
    addSubSpriteFlags(screen->work->unk148, SPRITE_HIDDEN);
}
