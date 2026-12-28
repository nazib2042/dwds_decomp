#include "link/exchange_panels.h"
#include "engine/data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "field/actors/actor_commands.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_create_sub.h"
#include "field/actors/actor_files.h"
#include "menus/widgets/text_list.h"

/* Sets up the exchange's Digimon panels' buttons and three sprites. */
void setupExchangePanelButtons(struct Exchange *exchange) {
    s32 i;

    exchange->unk4C[0]         = 0;
    exchange->work->sprites[0] = createLoopingMainSprite(0x40F, 0x38, 0xA0, 9, 0, 0, 0, 1);
    exchange->work->sprites[1] = createLoopingMainSprite(0x40F, 0x78, 0xA0, 9, 0, 0, 0, 2);
    exchange->work->sprites[2] = createLoopingMainSprite(0x40F, 0xB8, 0xA0, 9, 0, 0, 0, 4);
    exchange->unk4C[0]         = 0;
    exchange->buttons          = createButtonGroup(0, (s16) exchange->unk4C[0], onExchangeDigimonPanelButton);
    for (i = 0; i < 3; i++) {
        addSpriteButton((s16) exchange->work->sprites[i], 0, exchange->buttons);
    }
    ((struct ButtonGroup *) findTask(exchange->buttons))->work[0] = 0;
}

/* Frees the exchange's buttons and its three sprites. */
void freeExchangePanels(struct Exchange *exchange) {
    s32 i;

    if (exchange->buttons != -1) {
        closeButtonGroup(exchange->buttons);
        exchange->buttons = -1;
    }
    for (i = 0; i < 3; i++) {
        freeSubSprite(exchange->work->sprites[i]);
    }
}

/* Pauses the exchange's buttons. */
void pauseExchangePanelButtons(struct Exchange *exchange) {
    pauseButtonGroup(exchange->buttons);
}

/* Resumes the exchange's buttons. */
void resumeExchangePanelButtons(struct Exchange *exchange) {
    resumeButtonGroup(exchange->buttons);
}

/* The panels' buttons' callback: switches the sprites' animations when the
 * panel changes, and advances the exchange on a tap. */
void onExchangeDigimonPanelButton(s16 touched, s16 cursor, struct ButtonGroup *group) {
    s32 id;
    struct Exchange *exchange;
    s32 changed;

    exchange = (struct Exchange *) findTask(EXCHANGE_TASK_ID);
    id       = getTaskId(group);
    changed  = 0;
    if (touched != -1) {
        if (exchange->unk4C[0] != touched) {
            exchange->unk4C[0] = touched;
            changed            = 1;
        }
    }
    if (changed == 1) {
        switch (exchange->unk4C[0]) {
            case 0:
                setSubSpriteAnim(exchange->work->sprites[0], 1, -1);
                setSubSpriteAnim(exchange->work->sprites[1], 2, -1);
                setSubSpriteAnim(exchange->work->sprites[2], 4, -1);
                break;
            case 1:
                setSubSpriteAnim(exchange->work->sprites[0], 0, -1);
                setSubSpriteAnim(exchange->work->sprites[1], 3, -1);
                setSubSpriteAnim(exchange->work->sprites[2], 4, -1);
                break;
            case 2:
                setSubSpriteAnim(exchange->work->sprites[0], 0, -1);
                setSubSpriteAnim(exchange->work->sprites[1], 2, -1);
                setSubSpriteAnim(exchange->work->sprites[2], 5, -1);
                break;
        }
    }
    if ((getPadPressed() & 1) != 0 || takeButtonGroupTap(id) != 0) {
        switch (exchange->unk4C[0]) {
            case 0:
                if (exchange->subState != 0x16) {
                    return;
                }
                pauseExchangePanelButtons(exchange);
                exchange->subState++;
                return;
            case 1:
                if (exchange->subState != 0xD) {
                    return;
                }
                pauseExchangePanelButtons(exchange);
                exchange->subState++;
                return;
            case 2:
                freeExchangePanels(exchange);
                exchange->subState += 2;
                return;
        }
    }
}

/* Sets up a Digimon's panel: its name and level images, its two sprites and
 * its sub-screen actor. */
void setupExchangeDigimonPanel(s32 index, struct Digimon *digimon, s16 x, s16 y, u16 tiles, u16 palette, u16 actorPalette) {
    struct Exchange *exchange;
    struct ExchangePanels *panels;
    struct WindowImage *image;
    u16 *text;
    u16 *name;
    s32 width;

    if (EXCHANGE_ACTIVE == 0) {
        return;
    }
    if (digimon == NULL) {
        return;
    }
    exchange                    = (struct Exchange *) findTask(EXCHANGE_TASK_ID);
    panels                      = &exchange->work->panels;
    panels->x[index]            = x;
    panels->y[index]            = y;
    panels->palette[index]      = palette;
    panels->actorPalette[index] = actorPalette;
    if (panels->names[index].width != 0 && panels->names[index].height != 0) {
        freeWindowImage(&panels->names[index]);
        memset(&panels->names[index], 0, sizeof(struct WindowImage));
    }
    image         = &panels->names[index];
    name          = (u16 *) digimon->name;
    width         = findTextTerminator(name);
    image->bg     = 2;
    image->tiles  = tiles + 1;
    image->file   = 1;
    image->width  = width;
    image->height = 2;
    image->pixels = allocVramTransferData(image->width * 0x40);
    image->map    = allocVramTransferData(image->width * 4);
    image->flags  = 1;
    initTextCanvas(image);
    printTextToCanvas(image, name, 0, 0x270F);
    drawWindowImage((s16) (x + 3), (s16) (y + 1), image);
    if (panels->nameSprites[index] != -1) {
        freeSubSprite(panels->nameSprites[index]);
        panels->nameSprites[index] = -1;
    }
    /* match depends on the narrower function pointer call: the game's
     * createSubDigimonIconSprite takes s16 x and y and a u16 palette. */
    panels->nameSprites[index] =
        ((s32(*)(u32, s16, s16, u16, u16)) createSubDigimonIconSprite)(0x1E6, x * 8 + 0x70, y * 8 + 0x18, palette, 0xFFFF);
    setSubSpriteBgPriority(panels->nameSprites[index], 0);
    if (panels->levels[index].width != 0 && panels->levels[index].height != 0) {
        freeWindowImage(&panels->levels[index]);
        memset(&panels->levels[index], 0, sizeof(struct WindowImage));
    }
    image = &panels->levels[index];
    text  = (u16 *) allocVramTransferData(6);
    formatNumber(digimon->level, 2, text, 0);
    width         = findTextTerminator(text);
    image->bg     = 2;
    image->tiles  = tiles + 0x11;
    image->file   = 5;
    image->width  = width;
    image->height = 2;
    image->pixels = allocVramTransferData(image->width * 0x40);
    image->map    = allocVramTransferData(image->width * 4);
    image->flags  = 3;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowImage((s16) (x + 0x11), (s16) (y + 2), image);
    if (panels->levelSprites[index] != -1) {
        freeSubSprite(panels->levelSprites[index]);
        panels->levelSprites[index] = -1;
    }
    panels->levelSprites[index] = ((s32(*)(u32, s16, s16, u16, u16)) createSubDigimonIconSprite)(
        digimon->unk1A, x * 8 + 0x70, y * 8 + 0x18, palette, 0xFFFF);
    setSubSpriteBgPriority(panels->levelSprites[index], 0);
    if (panels->actors[index] != -1) {
        endSubActor(panels->actors[index]);
        panels->actors[index] = -1;
    }
    panels->actors[index] =
        createSubActorInFreeSlot((u16) getSpeciesKey(digimon->species), (s16) (x * 8), (s16) (y * 8 + 0x18), actorPalette);
    setSubActorPriority(panels->actors[index], 0);
    addSubActorFlags(panels->actors[index], 0x40000);
}

/* Frees one panel's images, sprites and actor, and clears its part of the
 * sub screen. */
void freeExchangeDigimonPanel(s32 index) {
    struct Exchange *exchange;
    struct ExchangePanels *panels;
    struct ScreenCopy copy;

    if (EXCHANGE_ACTIVE == 0) {
        return;
    }
    exchange = (struct Exchange *) findTask(EXCHANGE_TASK_ID);
    panels   = &exchange->work->panels;
    if (panels->names[index].width != 0 && panels->names[index].height != 0) {
        freeWindowImage(&panels->names[index]);
        memset(&panels->names[index], 0, sizeof(struct WindowImage));
    }
    if (panels->levels[index].width != 0 && panels->levels[index].height != 0) {
        freeWindowImage(&panels->levels[index]);
        memset(&panels->levels[index], 0, sizeof(struct WindowImage));
    }
    copy.bg        = 2;
    copy.unk2      = 0;
    copy.unk4      = 0;
    copy.x         = panels->x[index];
    copy.y         = panels->y[index];
    copy.srcX      = 0;
    copy.srcY      = 0;
    copy.width     = 0x18;
    copy.height    = 4;
    copy.src       = NULL;
    copy.srcWidth  = 0x20;
    copy.srcHeight = 0x20;
    copySubBgScreenAndFlush((u8 *) &copy);
    if (panels->nameSprites[index] != -1) {
        freeSubSprite(panels->nameSprites[index]);
        panels->nameSprites[index] = -1;
    }
    if (panels->levelSprites[index] != -1) {
        freeSubSprite(panels->levelSprites[index]);
        panels->levelSprites[index] = -1;
    }
    if (panels->actors[index] != -1) {
        endSubActor(panels->actors[index]);
        panels->actors[index] = -1;
    }
}
