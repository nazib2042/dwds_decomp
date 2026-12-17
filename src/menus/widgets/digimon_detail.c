#include "menus/widgets/digimon_detail.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/text/print_text.h"
#include "engine/text/text_object.h"
#include "engine/window/window.h"

/* The full layout of a details display; struct DigimonDetail in data.h still
 * names some of these fields as byte arrays and leaves the images unnamed. */
struct DigimonDetailLayout {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprites[2];
    /* 0x014 */ u16 unk14;
    /* 0x016 */ u16 unk16;
    /* 0x018 */ s32 sprites2[3];
    /* 0x024 */ u16 unk24;
    /* 0x026 */ u16 unk26;
    /* 0x028 */ struct GaugeParams gauge;
    /* 0x03C */ u8 unk3C[0x90];
    /* 0x0CC */ s16 values[5];
    /* 0x0D6 */ u16 unkD6;
    /* 0x0D8 */ s16 unkD8;
    /* 0x0DA */ s16 unkDA;
    /* 0x0DC */ u16 unkDC;
    /* 0x0DE */ u16 screenFlags;
    /* 0x0E0 */ s16 unkE0;
    /* 0x0E4 */ struct WindowImage images[5];
};

/* Draws a Digimon's details display from its parameters: clears its images,
 * creates its five sprites and sets up its gauge. */
void drawDigimonDetail(s16 index, struct Params02059d8c *params) {
    struct DigimonDetailLayout *display = (struct DigimonDetailLayout *) &DIGIMON_DETAILS[index];
    struct Window *window;
    struct GaugeParams *gauge;
    struct Digimon *shown;
    s32 i;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window  = params->window;
    display->flags   = PANEL_IN_USE | PANEL_CHANGED;
    display->x       = params->x;
    display->y       = params->y;
    display->digimon = params->digimon;
    display->unk14   = params->unkC;
    display->unk16   = params->unkE;
    display->unk24   = params->unk10;
    display->unk26   = params->unk12;
    for (i = 0; i < 5; i++) {
        display->values[i] = params->unk14[i];
    }
    display->unkD6       = params->unk1E;
    display->unkD8       = params->unk20;
    display->unkDA       = params->unk22;
    display->unkDC       = params->unk24;
    display->screenFlags = params->unk26;
    display->unkE0       = 0x58;
    func_02030f18(&display->images[0], 0, sizeof(struct WindowImage));
    func_02030f18(&display->images[1], 0, sizeof(struct WindowImage));
    func_02030f18(&display->images[2], 0, sizeof(struct WindowImage));
    func_02030f18(&display->images[3], 0, sizeof(struct WindowImage));
    func_02030f18(&display->images[4], 0, sizeof(struct WindowImage));
    window = getWindow(display->window);
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        display->sprites[0] = createSubSprite(0x3c0, (s16) ((window->x + display->x) * 8),
                                              (s16) ((window->y + display->y) * 8), params->unkC, 0);
        setSubSpriteAnim(display->sprites[0], 1, -1);
        setSubSpriteBgPriority(display->sprites[0], display->unkD6);
        display->sprites[1] = createSubSprite(0x3c9, (s16) ((window->x + display->x) * 8),
                                              (s16) (((window->y + (display->y - 1)) * 8) - 2), params->unkE, 0);
        setSubSpriteAnim(display->sprites[1], 1, -1);
        setSubSpriteBgPriority(display->sprites[1], display->unkD6);
        display->sprites2[0] = createSubSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 2),
                                               (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        display->sprites2[1] = createSubSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 0x10),
                                               (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        display->sprites2[2] = createSubSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 0x1E),
                                               (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        setSubSpriteBgPriority(display->sprites2[0], display->unkD6);
        setSubSpriteBgPriority(display->sprites2[1], display->unkD6);
        setSubSpriteBgPriority(display->sprites2[2], display->unkD6);
    } else {
        display->sprites[0] = createMainSprite(0x3c0, (s16) ((window->x + display->x) * 8),
                                               (s16) ((window->y + display->y) * 8), params->unkC, 0);
        setMainSpriteAnim(display->sprites[0], 1, -1);
        setMainSpriteBgPriority(display->sprites[0], display->unkD6);
        display->sprites[1] = createMainSprite(0x3c9, (s16) ((window->x + display->x) * 8),
                                               (s16) (((window->y + (display->y - 1)) * 8) - 2), params->unkE, 0);
        setMainSpriteAnim(display->sprites[1], 1, -1);
        setMainSpriteBgPriority(display->sprites[1], display->unkD6);
        display->sprites2[0] = createMainSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 2),
                                                (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        display->sprites2[1] = createMainSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 0x10),
                                                (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        display->sprites2[2] = createMainSprite(0x3c2, (s16) (((window->x + (display->x + 6)) * 8) + 0x1E),
                                                (s16) ((window->y + (display->y + 0xA)) * 8), params->unk10, 0);
        setMainSpriteBgPriority(display->sprites2[0], display->unkD6);
        setMainSpriteBgPriority(display->sprites2[1], display->unkD6);
        setMainSpriteBgPriority(display->sprites2[2], display->unkD6);
    }
    gauge        = &display->gauge;
    gauge->unk0  = 2;
    gauge->unk1  = display->unkD8;
    gauge->unk2  = display->unkDA + 0x51;
    gauge->unk4  = display->unk26;
    gauge->unk5  = 0;
    gauge->unk6  = 4;
    shown        = display->digimon;
    gauge->value = shown != NULL ? shown->unk72 : 0;
    gauge->unkC  = 0;
    gauge->max   = 100;
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        func_020a503c(gauge);
    } else {
        func_020a5134(gauge);
    }
}

/* Returns 0x58, as func_02058a24 returns 0x7C for the status windows. */
s32 func_02059d84(void) {
    return 0x58;
}

/* Frees a details display's images and clears it. */
void func_02059c50(s16 index) {
    struct DigimonDetailLayout *display = (struct DigimonDetailLayout *) &DIGIMON_DETAILS[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        func_02030f18(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        func_02030f18(&display->images[1], 0, sizeof(struct WindowImage));
    }
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        func_02030f18(&display->images[2], 0, sizeof(struct WindowImage));
    }
    if (display->images[3].width != 0 && display->images[3].height != 0) {
        freeWindowImage(&display->images[3]);
        func_02030f18(&display->images[3], 0, sizeof(struct WindowImage));
    }
    if (display->images[4].width != 0 && display->images[4].height != 0) {
        freeWindowImage(&display->images[4]);
        func_02030f18(&display->images[4], 0, sizeof(struct WindowImage));
    }
    func_02030f18(display, 0, sizeof(struct DigimonDetail));
}

/* Frees a details display's sprites. */
void freeDigimonDetailSprites(s16 index) {
    struct DigimonDetail *display = &DIGIMON_DETAILS[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 2; i++) {
            freeSubSprite(display->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            freeSubSprite(display->sprites2[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            freeMainSprite(display->sprites[i]);
        }
        for (i = 0; i < 3; i++) {
            freeMainSprite(display->sprites2[i]);
        }
    }
}

/* Shows another Digimon (or none) in a details display, and sets up its gauge
 * of the Digimon's unk72 out of 100. */
void setDigimonDetailDigimon(s16 index, struct Digimon *digimon) {
    struct DigimonDetail *display = &DIGIMON_DETAILS[index];
    struct GaugeParams *gauge;
    struct Digimon *shown;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    display->digimon = digimon;
    gauge            = &display->gauge;
    gauge->unk0      = 2;
    gauge->unk1      = display->unkD8;
    gauge->unk2      = display->unkDA + 0x51;
    gauge->unk4      = display->unk26;
    gauge->unk5      = 0;
    gauge->unk6      = 4;
    shown            = display->digimon;
    gauge->value     = shown != NULL ? shown->unk72 : 0;
    gauge->unkC      = 0;
    gauge->max       = 100;
}

/* Sets a details display's unkCC to unkD4. */
void func_02059acc(s16 index, s16 unkCC, s16 unkCE, s16 unkD0, u16 unkD2, u16 unkD4) {
    struct DigimonDetail *display = &DIGIMON_DETAILS[index];

    if (display->flags & PANEL_IN_USE) {
        display->unkCC = unkCC;
        display->unkCE = unkCE;
        display->unkD0 = unkD0;
        display->unkD2 = unkD2;
        display->unkD4 = unkD4;
    }
}
