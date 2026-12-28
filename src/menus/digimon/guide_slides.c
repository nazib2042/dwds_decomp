#include "menus/digimon/guide_slides.h"
#include "engine/bg/bg_load.h"
#include "engine/bg/bg_screen.h"
#include "engine/save/game_state.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "menus/digimon/data.h"
#include "menus/digimon/guide.h"

/* Frees main screen sprites 6 to 9, those of createGuideSlideSprites. */
void freeGuideSlideSprites(void) {
    freeMainSprite(6);
    freeMainSprite(7);
    freeMainSprite(8);
    freeMainSprite(9);
}

/* Makes sub screen sprites 3 to 11 (0x3B1 to 0x3B7), hidden. */
void createGuideSubSprites(void) {
    createSubSpriteAt(0x3B1, 0x80, 0x38, 2, 0, 3);
    createSubSpriteAt(0x3B2, 0x80, 0x58, 2, 0, 4);
    createSubSpriteAt(0x3B3, 0x80, 0x78, 2, 0, 5);
    createSubSpriteAt(0x3B4, 0x80, 0x88, 2, 0, 6);
    createSubSpriteAt(0x3B5, 0x58, 0xA0, 2, 0, 7);
    createSubSpriteAt(0x3B7, 0xC6, 0x98, 3, 0, 8);
    createSubSpriteAt(0x3B7, 0xB0, 0x98, 3, 0, 9);
    createSubSpriteAt(0x3B7, 0x9A, 0x98, 3, 0, 0xA);
    createSubSpriteAt(0x3B6, 0xDC, 0x98, 3, 0, 0xB);
    addSubSpriteFlags(3, SPRITE_HIDDEN);
    addSubSpriteFlags(4, SPRITE_HIDDEN);
    addSubSpriteFlags(5, SPRITE_HIDDEN);
    addSubSpriteFlags(6, SPRITE_HIDDEN);
    addSubSpriteFlags(7, SPRITE_HIDDEN);
    addSubSpriteFlags(8, SPRITE_HIDDEN);
    addSubSpriteFlags(9, SPRITE_HIDDEN);
    addSubSpriteFlags(0xA, SPRITE_HIDDEN);
    addSubSpriteFlags(0xB, SPRITE_HIDDEN);
}

/* Shows sub screen sprites 3 to 11. */
void showGuideSubSprites(void) {
    clearSubSpriteFlags(3, SPRITE_HIDDEN);
    clearSubSpriteFlags(4, SPRITE_HIDDEN);
    clearSubSpriteFlags(5, SPRITE_HIDDEN);
    clearSubSpriteFlags(6, SPRITE_HIDDEN);
    clearSubSpriteFlags(7, SPRITE_HIDDEN);
    clearSubSpriteFlags(8, SPRITE_HIDDEN);
    clearSubSpriteFlags(9, SPRITE_HIDDEN);
    clearSubSpriteFlags(0xA, SPRITE_HIDDEN);
    clearSubSpriteFlags(0xB, SPRITE_HIDDEN);
}

/* Hides sub screen sprites 3 to 11. */
void hideGuideSubSprites(void) {
    addSubSpriteFlags(3, SPRITE_HIDDEN);
    addSubSpriteFlags(4, SPRITE_HIDDEN);
    addSubSpriteFlags(5, SPRITE_HIDDEN);
    addSubSpriteFlags(6, SPRITE_HIDDEN);
    addSubSpriteFlags(7, SPRITE_HIDDEN);
    addSubSpriteFlags(8, SPRITE_HIDDEN);
    addSubSpriteFlags(9, SPRITE_HIDDEN);
    addSubSpriteFlags(0xA, SPRITE_HIDDEN);
    addSubSpriteFlags(0xB, SPRITE_HIDDEN);
}

/* Sets the sub screen sprites 8, 9 and 10 to the ones, tens and hundreds
 * digits of the cursor species' count2 (SPECIES_RECORDS). */
void setGuideSpeciesCountDigits(struct DigimonGuide *guide) {
    s32 count;

    count = SPECIES_RECORDS[data_ov006_0229f548[guide->scroll + guide->cursor]].count2;
    setSubSpriteAnim(8, (s8) (count % 10), -1);
    setSubSpriteAnim(9, (s8) ((count % 100) / 10), -1);
    setSubSpriteAnim(10, (s8) ((count % 1000) / 100), -1);
}

/* Slides main screen sprites 6 to 9 left, 16 pixels a frame, each once the
 * one before has reached x 0x98; whether all four have. */
u8 stepGuideSlideSprites(void) {
    u8 arrived;
    u8 done;
    struct Sprite *sprite;

    arrived = 0;
    done    = 0;
    sprite  = getMainSprite(6);
    sprite->x -= 16;
    if (sprite->x <= 0x98) {
        sprite->x = 0x98;
        done |= 1;
    }
    if (done == 1) {
        arrived |= 1;
    }
    if (arrived & 1) {
        done   = 0;
        sprite = getMainSprite(7);
        sprite->x -= 16;
        if (sprite->x <= 0x98) {
            sprite->x = 0x98;
            done |= 1;
        }
        if (done == 1) {
            arrived |= 2;
        }
    }
    if (arrived & 2) {
        done   = 0;
        sprite = getMainSprite(8);
        sprite->x -= 16;
        if (sprite->x <= 0x98) {
            sprite->x = 0x98;
            done |= 1;
        }
        if (done == 1) {
            arrived |= 4;
        }
    }
    if (arrived & 4) {
        done   = 0;
        sprite = getMainSprite(9);
        sprite->x -= 16;
        if (sprite->x <= 0x98) {
            sprite->x = 0x98;
            done |= 1;
        }
        if (done == 1) {
            arrived |= 8;
        }
    }
    return arrived == 0xF;
}

/* Sets slide index to move *value by step each time stepGuideSlide runs
 * it, until it reaches end. */
void setupGuideSlide(s32 index, s16 *value, s16 end, s16 step) {
    data_ov006_0229f5d0[index] = value;
    data_ov006_0229f550[index] = end;
    data_ov006_0229f560[index] = step;
}

/* Steps slide index's value toward its end by its step; whether it got
 * there (1 when reached, 0 before). */
s32 stepGuideSlide(s32 index) {
    data_ov006_0229f5d0[index][0] += data_ov006_0229f560[index];
    if (data_ov006_0229f560[index] > 0) {
        if (data_ov006_0229f5d0[index][0] >= data_ov006_0229f550[index]) {
            data_ov006_0229f5d0[index][0] = data_ov006_0229f550[index];
            return 1;
        }
    } else if (data_ov006_0229f560[index] < 0) {
        if (data_ov006_0229f5d0[index][0] <= data_ov006_0229f550[index]) {
            data_ov006_0229f5d0[index][0] = data_ov006_0229f550[index];
            return 1;
        }
    } else {
        data_ov006_0229f5d0[index][0] = data_ov006_0229f550[index];
        return 1;
    }
    return 0;
}

/* Draws a row's three-digit number (or the placeholder for 0xFFFE and
 * 0xFFFF) as a text window at x, y in the window, using tile as its tile
 * base, and frees the text window. */
void drawGuideRowNumber(u16 number, s16 x, s16 y, s16 tile, u8 window) {
    struct TextWindow text;
    u16 *buffer;

    buffer    = (u16 *) allocVramTransferData(0xA);
    buffer[0] = 0xD;
    if (number == 0xFFFE || number == 0xFFFF) {
        buffer[1] = buffer[2] = buffer[3] = 0;
        buffer[4]                         = 0xFFFF;
    } else {
        formatNumber(number, 3, &buffer[1], 1);
    }
    setTextFlag80();
    text.unk4   = 2;
    text.unkA   = tile + 1;
    text.font   = 3;
    text.width  = 4;
    text.height = 2;
    text.unk1C  = heapAlloc(0x100, -8);
    text.unk20  = heapAlloc(0x10, -8);
    freeLater(text.unk1C);
    freeLater(text.unk20);
    text.flags = 0;
    initTextCanvas(&text);
    printTextToCanvas(&text, buffer, 0, 0x270F);
    drawWindowPictureBg2(&text, x, y, window);
    clearTextFlag80();
    if (text.width == 0 || text.height == 0) {
        return;
    }
    freeWindowImage(&text);
    CLEAR(&text, sizeof(text));
}

s16 data_ov006_0229f534;
s16 data_ov006_0229f524;
s16 data_ov006_0229f538;
s16 data_ov006_0229f528;
s16 data_ov006_0229f530;
s16 data_ov006_0229f52c;
s32 GUIDE_MAIN_PALETTE_EFFECT;
struct DigimonGuide *DIGIMON_GUIDE;
s32 GUIDE_SUB_PALETTE_EFFECT;
s32 data_ov006_0229f540;
u16 *data_ov006_0229f548;
s16 data_ov006_0229f560[8];
s16 data_ov006_0229f550[8];
struct BgGraphics data_ov006_0229f588;
u32 data_ov006_0229f570[6];
struct BgGraphics data_ov006_0229f5b8;
struct BgGraphics data_ov006_0229f5a0;
s16 *data_ov006_0229f5d0[8];
