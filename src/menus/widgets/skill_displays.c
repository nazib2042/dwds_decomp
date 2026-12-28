#define SKILL_DISPLAYS_SOURCE
#include "menus/widgets/skill_displays.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/sprite/sprite_draw.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/text_list.h"

/* The skill displays' data, not declared in the shared headers yet. */
extern u16 data_02135644[];
extern s16 data_0213564c[];
extern s16 data_0213565c[];
extern s16 data_0213569c[];
extern s16 data_021356b4[];
extern s16 data_021356e4[];
extern s16 data_021356fc[];

/* struct AbilityListDisplay's fields beyond the ones in engine/data.h. */
struct AbilityListDisplayLayout {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprites[4];
    /* 0x01C */ u16 palette;
    /* 0x020 */ s32 icons[6];
    /* 0x038 */ u16 iconPalette;
    /* 0x03C */ s32 rows[6];
    /* 0x054 */ u16 palettes[6];
    /* 0x060 */ s32 sprite5;
    /* 0x064 */ u16 palette5;
    /* 0x068 */ s32 sprite6;
    /* 0x06C */ u16 palette6;
    /* 0x06E */ s16 textBg;
    /* 0x070 */ s16 imageTiles;
    /* 0x072 */ u16 imageFile;
    /* 0x074 */ u16 screenFlags;
    /* 0x076 */ u16 unk76;
    /* 0x078 */ struct WindowImage images[4][6];
    /* 0x438 */ void *names[6];
    /* 0x450 */ s16 nameRows[6];
    /* 0x45C */ u16 *costTexts[6];
    /* 0x474 */ s16 costRows[6];
    /* 0x480 */ u16 *valueTexts[6];
    /* 0x498 */ s16 valueRows[6];
    /* 0x4A4 */ u16 *levelTexts[6];
    /* 0x4BC */ s16 levelRows[6];
    /* 0x4C8 */ s32 textLists[4];
    /* 0x4D8 */ u8 toggle;
    /* 0x4D9 */ u8 unk4D9[3];
};

/* struct AbilityDisplay's fields beyond the ones in engine/data.h. */
struct AbilityDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 textX;
    /* 0x08 */ s16 textY;
    /* 0x0A */ u16 item;
    /* 0x0C */ s32 sprites[4];
    /* 0x1C */ u16 spritePalette;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ s32 sprite2;
    /* 0x24 */ u16 palette;
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ s32 sprite;
    /* 0x2C */ u16 iconPalette;
    /* 0x2E */ s16 imageBg;
    /* 0x30 */ s16 imageTiles;
    /* 0x32 */ u16 imageFile;
    /* 0x34 */ u16 screenFlags;
    /* 0x36 */ u16 unk36;
    /* 0x38 */ struct WindowImage images[4];
};

/* struct MoveListDisplay's fields beyond the ones in engine/data.h. */
struct MoveListDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ s32 sprite;
    /* 0x10 */ u16 palette;
    /* 0x12 */ s16 textBg;
    /* 0x14 */ s16 imageTiles;
    /* 0x16 */ u16 imageFile;
    /* 0x18 */ u16 screenFlags;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ struct WindowImage images[4];
    /* 0xBC */ void *names[4];
    /* 0xCC */ s16 namesRows[4];
    /* 0xD4 */ s32 textList;
};

/* struct MoveDisplay's fields beyond the ones in engine/data.h. */
struct MoveDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 textX;
    /* 0x08 */ s16 textY;
    /* 0x0A */ u16 item;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 sprite;
    /* 0x14 */ u16 palette;
    /* 0x16 */ u16 bgPriority;
    /* 0x18 */ s16 imageBg;
    /* 0x1A */ s16 imageTiles;
    /* 0x1C */ u16 imageFile;
    /* 0x1E */ u16 screenFlags;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ u8 unk22[2];
    /* 0x24 */ struct WindowImage images[3];
};

/* The bits of a skill's range flags, as colorCompareRows takes them. */
struct SkillRangeBits {
    u32 unk0 : 24;
    u32 row4 : 1;
    u32 row3 : 1;
    u32 row2 : 1;
    u32 row1 : 1;
    u32 row0 : 1;
    u32 unk29_30 : 2;
    u32 cool : 1;
};

/* SpeciesData's bytes at 0x34: the level a species learns each skill at. */
struct SpeciesSkillLevels {
    /* 0x00 */ u8 unk0[0x34];
    /* 0x34 */ u8 levels[6];
};

/* Opens the ability display of a skill in a window. */
void openAbilityDisplay(s16 index, struct Params02056940 *params) {
    struct AbilityDisplayLayout *display = (struct AbilityDisplayLayout *) &ABILITY_DISPLAY[index];
    struct Window *window;
    struct SkillData *skill;
    s32 i;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window        = params->window;
    display->flags         = PANEL_IN_USE | PANEL_CHANGED;
    display->x             = params->x;
    display->y             = params->y;
    display->textX         = params->unk6;
    display->textY         = params->unk8;
    display->item          = params->item;
    skill                  = getSkillData(display->item);
    display->spritePalette = params->unkC;
    display->iconPalette   = params->unk10;
    display->palette       = params->unkE;
    display->imageBg       = params->unk12;
    display->imageTiles    = params->unk14;
    display->imageFile     = params->unk16;
    display->screenFlags   = params->unk18;
    display->unk36         = 0xC0;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    memset(&display->images[2], 0, sizeof(struct WindowImage));
    memset(&display->images[3], 0, sizeof(struct WindowImage));
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 4; i++) {
                display->sprites[i] =
                    createSubSprite(data_02135644[i], (s16) ((window->x + (display->x + data_0213564c[i * 2])) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + data_0213564c[i * 2 + 1])) * TILE_SIZE + 0x10),
                                    display->spritePalette, 0);
                setSubSpriteAnim(display->sprites[i], 0, -1);
            }
            if (skill != NULL) {
                display->sprite =
                    createSubSkillIconSprite(skill->unk04, (s16) ((window->x + (display->x + 0xD)) * TILE_SIZE),
                                             (s16) ((window->y + (display->y + 4)) * TILE_SIZE), display->iconPalette, 0xFFFF);
            }
            display->sprite2 = createSubSprite(0x3C6, (s16) ((window->x + (display->x + 4)) * TILE_SIZE + 3),
                                               (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
        } else {
            for (i = 0; i < 4; i++) {
                display->sprites[i] =
                    createMainSprite(data_02135644[i], (s16) ((window->x + (display->x + data_0213564c[i * 2])) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + data_0213564c[i * 2 + 1])) * TILE_SIZE + 0x10),
                                     display->spritePalette, 0);
                setMainSpriteAnim(display->sprites[i], 0, -1);
            }
            if (skill != NULL) {
                display->sprite = createMainSkillIconSprite(skill->unk04, (s16) ((window->x + (display->x + 0xD)) * TILE_SIZE),
                                                            (s16) ((window->y + (display->y + 4)) * TILE_SIZE),
                                                            display->iconPalette, 0xFFFF);
            }
            display->sprite2 = createMainSprite(0x3C6, (s16) ((window->x + (display->x + 4)) * TILE_SIZE + 3),
                                                (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 4; i++) {
                display->sprites[i] = createSubSprite(
                    data_02135644[i], (s16) ((display->x + data_0213564c[i * 2]) * TILE_SIZE),
                    (s16) ((display->y + data_0213564c[i * 2 + 1]) * TILE_SIZE + 0x10), display->spritePalette, 0);
                setSubSpriteAnim(display->sprites[i], 0, -1);
            }
            if (skill != NULL) {
                display->sprite = createSubSkillIconSprite(skill->unk04, (s16) ((display->x + 0xD) * TILE_SIZE),
                                                           (s16) ((display->y + 4) * TILE_SIZE), display->iconPalette, 0xFFFF);
            }
            display->sprite2 = createSubSprite(0x3C6, (s16) ((display->x + 4) * TILE_SIZE + 3), (s16) (display->y * TILE_SIZE),
                                               display->palette, 0);
        } else {
            for (i = 0; i < 4; i++) {
                display->sprites[i] = createMainSprite(
                    data_02135644[i], (s16) ((display->x + data_0213564c[i * 2]) * TILE_SIZE),
                    (s16) ((display->y + data_0213564c[i * 2 + 1]) * TILE_SIZE + 0x10), display->spritePalette, 0);
                setMainSpriteAnim(display->sprites[i], 0, -1);
            }
            if (skill != NULL) {
                display->sprite =
                    createMainSkillIconSprite(skill->unk04, (s16) ((display->x + 0xD) * TILE_SIZE),
                                              (s16) ((display->y + 4) * TILE_SIZE), display->iconPalette, 0xFFFF);
            }
            display->sprite2 = createMainSprite(0x3C6, (s16) ((display->x + 4) * TILE_SIZE + 3),
                                                (s16) (display->y * TILE_SIZE), display->palette, 0);
        }
    }
}

/* Frees the ability display's images and empties it. */
void closeAbilityDisplay(s16 index) {
    struct AbilityDisplay *display = &ABILITY_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    if (display->images[3].width != 0 && display->images[3].height != 0) {
        freeWindowImage(&display->images[3]);
        memset(&display->images[3], 0, sizeof(struct WindowImage));
    }
    memset(display, 0, sizeof(struct AbilityDisplay));
}

/* Frees the ability display's sprites. */
void freeAbilityDisplaySprites(s16 index) {
    struct AbilityDisplay *display = &ABILITY_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 4; i++) {
            freeSubSprite(display->sprites[i]);
        }
        freeSubSprite(display->sprite);
        freeSubSprite(display->sprite2);
    } else {
        for (i = 0; i < 4; i++) {
            freeMainSprite(display->sprites[i]);
        }
        freeMainSprite(display->sprite);
        freeMainSprite(display->sprite2);
    }
}

/* Sets the ability display's unkA and has it drawn again. */
void setAbilityDisplayItem(s16 index, u16 value) {
    struct AbilityDisplay *display = &ABILITY_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->unkA = value;
    }
}

/* Redraws the ability display: places its sprites, then, when it changed, its
 * palette, icon and images. */
void redrawAbilityDisplay(void) {
    /* match depends on the declaration order and on text holding both the
     * skill text and the number buffers: they give the original registers. */
    struct Window *window;
    struct SkillData *skill;
    struct AbilityDisplayLayout *display = (struct AbilityDisplayLayout *) &ABILITY_DISPLAY[0];
    struct WindowImage *image;
    struct SkillRangeBits *range;
    u16 *text;
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    skill = getSkillData(display->item);
    if (skill == NULL) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            addSubSpriteFlags(display->sprite, 0x10);
        } else {
            addMainSpriteFlags(display->sprite, 0x10);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            clearSubSpriteFlags(display->sprite, 0x10);
        } else {
            clearMainSpriteFlags(display->sprite, 0x10);
        }
    }
    if (display->window == 0xFF) {
        for (i = 0; i < 4; i++) {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprites[i]);
            } else {
                sprite = getMainSprite(display->sprites[i]);
            }
            if (sprite != NULL) {
                sprite->x = (display->x + data_0213564c[i * 2]) * TILE_SIZE;
                sprite->y = (display->y + data_0213564c[i * 2 + 1]) * TILE_SIZE + 0x10;
            }
        }
        {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprite);
            } else {
                sprite = getMainSprite(display->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (display->x + 0xD) * TILE_SIZE;
                sprite->y = (display->y + 4) * TILE_SIZE;
            }
        }
        {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprite2);
            } else {
                sprite = getMainSprite(display->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (display->x + 4) * TILE_SIZE + 3;
                sprite->y = display->y * TILE_SIZE;
            }
        }
    } else {
        window = getWindow(display->window);
        for (i = 0; i < 4; i++) {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprites[i]);
            } else {
                sprite = getMainSprite(display->sprites[i]);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + data_0213564c[i * 2])) * TILE_SIZE;
                sprite->y = (window->y + (display->y + data_0213564c[i * 2 + 1])) * TILE_SIZE + 0x10;
            }
        }
        {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprite);
            } else {
                sprite = getMainSprite(display->sprite);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0xD)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 4)) * TILE_SIZE;
            }
        }
        {
            struct Sprite *sprite;
            if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
                sprite = getSubSprite(display->sprite2);
            } else {
                sprite = getMainSprite(display->sprite2);
            }
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 4)) * TILE_SIZE + 3;
                sprite->y = (window->y + display->y) * TILE_SIZE;
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        u16 *color = getSubPaletteColor((s16) (display->palette * 0x10 + 0x900));
        MIi_CpuCopy16(getSubPaletteBase((s16) (display->palette * 0x10 + 0x900)), color, 0x20);
    } else {
        u16 *color = getMainPaletteColor((s16) (display->palette * 0x10 + 0x900));
        MIi_CpuCopy16(getMainPaletteBase((s16) (display->palette * 0x10 + 0x900)), color, 0x20);
    }
    if (skill != NULL) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            createSubSkillIconSprite(skill->unk04, (s16) ((window->x + (display->x + 0xD)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 4)) * TILE_SIZE), display->iconPalette,
                                     (u16) display->sprite);
            range = (struct SkillRangeBits *) &skill->range;
            colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                             (u8) range->row4, display->palette, 1);
        } else {
            createMainSkillIconSprite(skill->unk04, (s16) ((window->x + (display->x + 0xD)) * TILE_SIZE),
                                      (s16) ((window->y + (display->y + 4)) * TILE_SIZE), display->iconPalette,
                                      (u16) display->sprite);
            range = (struct SkillRangeBits *) &skill->range;
            colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                             (u8) range->row4, display->palette, 0);
        }
    }
    fillWindowMap24(display->window, display->x, display->y, 0xE, 0xB, 0);
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->item == 0xFFFF) {
        text = (u16 *) allocVramTransferData(0x16);
        for (i = 0; i < 9; i++) {
            text[i] = 0x18;
        }
        text[9] = 0xFFFF;
    } else {
        text = getSkillName((s16) display->item);
    }
    image         = &display->images[0];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 1;
    image->file   = display->imageFile;
    image->width  = 0xA;
    image->height = 2;
    image->pixels = allocVramTransferData(0x280);
    image->map    = allocVramTransferData(0x28);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, display->textX, display->textY, display->window);
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    text = (u16 *) allocVramTransferData(8);
    if (skill == NULL) {
        for (i = 0; i < 3; i++) {
            text[i] = 0x18;
        }
        text[3] = 0xFFFF;
    } else {
        formatNumber(skill->mpCost, 3, text, 0);
    }
    image         = &display->images[1];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x15;
    image->file   = display->imageFile;
    image->width  = 4;
    image->height = 2;
    image->pixels = allocVramTransferData(0x100);
    image->map    = allocVramTransferData(0x10);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) (display->x + 0xB), display->y, display->window);
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    text = (u16 *) allocVramTransferData(8);
    if (skill == NULL) {
        for (i = 0; i < 3; i++) {
            text[i] = 0x18;
        }
        text[3] = 0xFFFF;
    } else if (skill->kind == 0) {
        formatNumber(*(s16 *) &skill->unk06[2], 3, text, 0);
    } else {
        for (i = 0; i < 3; i++) {
            text[i] = 0x18;
        }
        text[3] = 0xFFFF;
    }
    image         = &display->images[2];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x1D;
    image->file   = display->imageFile;
    image->width  = 4;
    image->height = 2;
    image->pixels = allocVramTransferData(0x100);
    image->map    = allocVramTransferData(0x10);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 2), display->window);
    if (display->images[3].width != 0 && display->images[3].height != 0) {
        freeWindowImage(&display->images[3]);
        memset(&display->images[3], 0, sizeof(struct WindowImage));
    }
    if (skill != NULL) {
        text          = getSkillHelp((s16) display->item);
        image         = &display->images[3];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 0x25;
        image->file   = display->imageFile;
        image->width  = 0xD;
        image->height = 6;
        image->pixels = allocVramTransferData(0x9C0);
        image->map    = allocVramTransferData(0x9C);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 1), (s16) (display->y + 5), display->window);
    }
    clearTextFlag80();
}

/* Opens the ability list display of a Digimon in a window. */
void openAbilityListDisplay(s16 index, struct Params02054e00 *params) {
    /* match depends on the declaration order, the -2 row values and on text
     * holding the value pointers: they give the original stack and registers. */
    struct SpeciesData *species;
    struct AbilityListDisplayLayout *display = (struct AbilityListDisplayLayout *) &ABILITY_LIST_DISPLAY[index];
    struct Window *window;
    struct SkillData *skill;
    struct TextListParams textList;
    s32 i;
    s32 j;
    u16 *text;

    species = loadSpeciesData(params->digimon->species);
    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window  = params->window;
    display->flags   = PANEL_IN_USE | PANEL_CHANGED;
    display->x       = params->x;
    display->y       = params->y;
    display->digimon = params->digimon;
    for (i = 0; i < 6; i++) {
        display->palettes[i] = params->unk14[i];
    }
    display->iconPalette = params->unk12;
    display->palette     = params->unkC;
    display->palette5    = params->unkE;
    display->palette6    = params->unk10;
    display->textBg      = params->unk20;
    display->imageTiles  = params->unk22;
    display->imageFile   = params->unk24;
    display->screenFlags = params->unk26;
    display->unk76       = 0xFC;
    display->toggle      = FALSE;
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 6; i++) {
                skill = getSkillData(display->digimon->skills[i]);
                if (skill != NULL) {
                    display->icons[i] = createSubSkillIconSprite(
                        skill->unk04, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                        (s16) ((window->y + (display->y + 3)) * TILE_SIZE + i * 0x10), display->iconPalette, 0xFFFF);
                    display->rows[i] = createSubSprite(0x3C6, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                                       (s16) ((window->y + (display->y + 1)) * TILE_SIZE + i * 0x10),
                                                       display->palettes[i], 0);
                }
            }
            display->sprites[0] = createSubSprite(0x3CB, (s16) ((window->x + (display->x + 0xE)) * TILE_SIZE),
                                                  (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[1] = createSubSprite(0x3CA, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                                  (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[2] = createSubSprite(0x3CC, (s16) ((window->x + (display->x + 0x16)) * TILE_SIZE),
                                                  (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[3] = createSubSprite(0x3CD, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE + 4),
                                                  (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            addSubSpriteFlags(display->sprites[3], 0x10);
            display->sprite5 = createSubSprite(0x3C5, (s16) ((window->x + (display->x - 1)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 2)) * TILE_SIZE), display->palette5, 0);
            display->sprite6 = createSubSprite(0x3C3, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), display->palette6, 0);
        } else {
            for (i = 0; i < 6; i++) {
                skill = getSkillData(display->digimon->skills[i]);
                if (skill != NULL) {
                    display->icons[i] = createMainSkillIconSprite(
                        skill->unk04, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                        (s16) ((window->y + (display->y + 3)) * TILE_SIZE + i * 0x10), display->iconPalette, 0xFFFF);
                    display->rows[i] = createMainSprite(0x3C6, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                                        (s16) ((window->y + (display->y + 1)) * TILE_SIZE + i * 0x10),
                                                        display->palettes[i], 0);
                }
            }
            display->sprites[0] = createMainSprite(0x3CB, (s16) ((window->x + (display->x + 0xE)) * TILE_SIZE),
                                                   (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[1] = createMainSprite(0x3CA, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                                   (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[2] = createMainSprite(0x3CC, (s16) ((window->x + (display->x + 0x16)) * TILE_SIZE),
                                                   (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            display->sprites[3] = createMainSprite(0x3CD, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE + 4),
                                                   (s16) ((window->y + display->y) * TILE_SIZE), display->palette, 0);
            addMainSpriteFlags(display->sprites[3], 0x10);
            display->sprite5 = createMainSprite(0x3C5, (s16) ((window->x + (display->x - 1)) * TILE_SIZE),
                                                (s16) ((window->y + (display->y - 2)) * TILE_SIZE), display->palette5, 0);
            display->sprite6 = createMainSprite(0x3C3, (s16) ((window->x + (display->x + 0x11)) * TILE_SIZE),
                                                (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), display->palette6, 0);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 6; i++) {
                skill = getSkillData(display->digimon->skills[i]);
                if (skill != NULL) {
                    display->icons[i] = createSubSkillIconSprite(skill->unk04, (s16) ((display->x + 2) * TILE_SIZE),
                                                                 (s16) ((display->y + 3) * TILE_SIZE + i * 0x10),
                                                                 display->iconPalette, 0xFFFF);
                    display->rows[i] =
                        createSubSprite(0x3C6, (s16) ((display->x + 0x11) * TILE_SIZE),
                                        (s16) ((display->y + 1) * TILE_SIZE + i * 0x10), display->palettes[i], 0);
                }
            }
            display->sprites[0] = createSubSprite(0x3CB, (s16) ((display->x + 0xE) * TILE_SIZE),
                                                  (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[1] = createSubSprite(0x3CA, (s16) ((display->x + 0x11) * TILE_SIZE),
                                                  (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[2] = createSubSprite(0x3CC, (s16) ((display->x + 0x16) * TILE_SIZE),
                                                  (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[3] = createSubSprite(0x3CD, (s16) (((display->x + 0x11) * TILE_SIZE) + 4),
                                                  (s16) (display->y * TILE_SIZE), display->palette, 0);
            addSubSpriteFlags(display->sprites[3], 0x10);
            display->sprite5 = createSubSprite(0x3C5, (s16) ((display->x - 1) * TILE_SIZE),
                                               (s16) ((display->y - 2) * TILE_SIZE), display->palette5, 0);
            display->sprite6 = createSubSprite(0x3C3, (s16) ((display->x + 0x11) * TILE_SIZE),
                                               (s16) ((display->y + 0xE) * TILE_SIZE), display->palette6, 0);
        } else {
            for (i = 0; i < 6; i++) {
                skill = getSkillData(display->digimon->skills[i]);
                if (skill != NULL) {
                    display->icons[i] = createMainSkillIconSprite(skill->unk04, (s16) ((display->x + 2) * TILE_SIZE),
                                                                  (s16) ((display->y + 3) * TILE_SIZE + i * 0x10),
                                                                  display->iconPalette, 0xFFFF);
                    display->rows[i] =
                        createMainSprite(0x3C6, (s16) ((display->x + 0x11) * TILE_SIZE),
                                         (s16) ((display->y + 1) * TILE_SIZE + i * 0x10), display->palettes[i], 0);
                }
            }
            display->sprites[0] = createMainSprite(0x3CB, (s16) ((display->x + 0xE) * TILE_SIZE),
                                                   (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[1] = createMainSprite(0x3CA, (s16) ((display->x + 0x11) * TILE_SIZE),
                                                   (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[2] = createMainSprite(0x3CC, (s16) ((display->x + 0x16) * TILE_SIZE),
                                                   (s16) (display->y * TILE_SIZE), display->palette, 0);
            display->sprites[3] = createMainSprite(0x3CD, (s16) (((display->x + 0x11) * TILE_SIZE) + 4),
                                                   (s16) (display->y * TILE_SIZE), display->palette, 0);
            addMainSpriteFlags(display->sprites[3], 0x10);
            display->sprite5 = createMainSprite(0x3C5, (s16) ((display->x - 1) * TILE_SIZE),
                                                (s16) ((display->y - 2) * TILE_SIZE), display->palette5, 0);
            display->sprite6 = createMainSprite(0x3C3, (s16) ((display->x + 0x11) * TILE_SIZE),
                                                (s16) ((display->y + 0xE) * TILE_SIZE), display->palette6, 0);
        }
    }
    for (i = 0; i < 6; i++) {
        skill = getSkillData(display->digimon->skills[i]);
        if (skill != NULL) {
            if (display->digimon->unk62[i] == NO_ITEM) {
                if (display->digimon->level >= *((u8 *) ((u32) species + i) + 0x34)) {
                    display->names[i]     = getSkillName((s16) display->digimon->skills[i]);
                    display->nameRows[i]  = i;
                    display->costTexts[i] = (u16 *) allocVramTransferData(6);
                    display->costRows[i]  = i;
                    formatNumber(skill->mpCost, 3, display->costTexts[i], 0);
                    display->valueTexts[i] = (u16 *) allocVramTransferData(6);
                    display->valueRows[i]  = i;
                    if (skill->kind == 0) {
                        formatNumber(*(s16 *) &skill->unk06[2], 3, display->valueTexts[i], 0);
                    } else {
                        text = display->valueTexts[i];
                        for (j = 0; j < 3; j++) {
                            text[j] = 0x18;
                        }
                        text[3] = 0xFFFF;
                    }
                } else {
                    display->nameRows[i]  = -2;
                    display->costRows[i]  = -2;
                    display->valueRows[i] = -2;
                }
                display->levelTexts[i] = (u16 *) allocVramTransferData(0xA);
                display->levelRows[i]  = i;
                formatNumber(*((u8 *) ((u32) species + i) + 0x34), 3, &display->levelTexts[i][2], 0);
                display->levelTexts[i][0] = 0;
                display->levelTexts[i][1] = 0x5B;
                display->levelTexts[i][2] = 0x65;
            } else {
                display->names[i]     = getSkillName((s16) display->digimon->skills[i]);
                display->nameRows[i]  = i;
                display->costTexts[i] = (u16 *) allocVramTransferData(6);
                display->costRows[i]  = i;
                formatNumber(skill->mpCost, 3, display->costTexts[i], 0);
                display->valueTexts[i] = (u16 *) allocVramTransferData(6);
                display->valueRows[i]  = i;
                if (skill->kind == 0) {
                    formatNumber(*(s16 *) &skill->unk06[2], 3, display->valueTexts[i], 0);
                } else {
                    text = display->valueTexts[i];
                    for (j = 0; j < 3; j++) {
                        text[j] = 0x18;
                    }
                    text[3] = 0xFFFF;
                }
                display->levelTexts[i] = NULL;
                display->levelRows[i]  = -1;
            }
        } else {
            display->nameRows[i]  = -1;
            display->costRows[i]  = -1;
            display->valueRows[i] = -1;
            display->levelRows[i] = -1;
        }
    }
    textList.unk0  = display->names;
    textList.unk4  = display->nameRows;
    textList.unk8  = (u8) display->textBg;
    textList.unk9  = 0xA;
    textList.unkA  = display->imageTiles;
    textList.unkC  = display->imageFile;
    textList.unkE  = -1;
    textList.unk10 = 6;
    textList.unk12 = 6;
    textList.unk14 = data_0213569c;
    textList.unk18 = display->screenFlags;
    textList.unk1A = 1;
    textList.unk1C = 0;
    textList.unk20 = display->images[0];
    textList.unk24 = params->window;
    for (i = 0; i < 8; i++) {
        textList.unk25[i] = 0;
    }
    display->textLists[0] = createTextList(&textList);
    textList.unk0         = display->costTexts;
    textList.unk4         = display->costRows;
    textList.unk8         = (u8) display->textBg;
    textList.unk9         = 3;
    textList.unkA         = display->imageTiles + 0x78;
    textList.unkC         = display->imageFile;
    textList.unkE         = -1;
    textList.unk10        = 6;
    textList.unk12        = 6;
    textList.unk14        = data_021356fc;
    textList.unk18        = display->screenFlags | 8;
    textList.unk1A        = 1;
    textList.unk1C        = 0;
    textList.unk20        = display->images[1];
    textList.unk24        = params->window;
    for (i = 0; i < 8; i++) {
        textList.unk25[i] = 0;
    }
    display->textLists[1] = createTextList(&textList);
    textList.unk0         = display->valueTexts;
    textList.unk4         = display->valueRows;
    textList.unk8         = (u8) display->textBg;
    textList.unk9         = 3;
    textList.unkA         = display->imageTiles + 0x9C;
    textList.unkC         = display->imageFile;
    textList.unkE         = -1;
    textList.unk10        = 6;
    textList.unk12        = 6;
    textList.unk14        = data_021356b4;
    textList.unk18        = display->screenFlags | 8;
    textList.unk1A        = 1;
    textList.unk1C        = 0;
    textList.unk20        = display->images[2];
    textList.unk24        = params->window;
    for (i = 0; i < 8; i++) {
        textList.unk25[i] = 0;
    }
    display->textLists[2] = createTextList(&textList);
    textList.unk0         = display->levelTexts;
    textList.unk4         = display->levelRows;
    textList.unk8         = (u8) display->textBg;
    textList.unk9         = 5;
    textList.unkA         = display->imageTiles + 0xC0;
    textList.unkC         = display->imageFile;
    textList.unkE         = -1;
    textList.unk10        = 6;
    textList.unk12        = 6;
    textList.unk14        = data_021356e4;
    textList.unk18        = display->screenFlags | 2;
    textList.unk1A        = 1;
    textList.unk1C        = 0;
    textList.unk20        = display->images[3];
    textList.unk24        = params->window;
    for (i = 0; i < 8; i++) {
        textList.unk25[i] = 0;
    }
    display->textLists[3] = createTextList(&textList);
}

/* Closes the ability list display's text lists and empties it. */
void closeAbilityListDisplay(s16 index) {
    struct AbilityListDisplay *display = &ABILITY_LIST_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    closeTextList(display->textLists[0]);
    closeTextList(display->textLists[1]);
    closeTextList(display->textLists[2]);
    closeTextList(display->textLists[3]);
    memset(display, 0, sizeof(struct AbilityListDisplay));
}

/* Frees the ability list display's sprites. */
void freeAbilityListDisplaySprites(s16 index) {
    struct AbilityListDisplayLayout *display = (struct AbilityListDisplayLayout *) &ABILITY_LIST_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 6; i++) {
            freeSubSprite(display->icons[i]);
            freeSubSprite(display->rows[i]);
        }
        for (i = 0; i < 4; i++) {
            freeSubSprite(display->sprites[i]);
        }
        freeSubSprite(display->sprite5);
        freeSubSprite(display->sprite6);
    } else {
        for (i = 0; i < 6; i++) {
            freeMainSprite(display->icons[i]);
            freeMainSprite(display->rows[i]);
        }
        for (i = 0; i < 4; i++) {
            freeMainSprite(display->sprites[i]);
        }
        freeMainSprite(display->sprite5);
        freeMainSprite(display->sprite6);
    }
}

/* Fills the ability list display's rows and texts from its Digimon. */
void fillAbilityListDisplay(s16 index, struct Digimon *digimon) {
    /* match depends on the declaration order and on text holding both value
     * pointers: the compiler hoists the pointer loads out of the two loops. */
    struct SpeciesData *species;
    struct SkillData *skill;
    s32 i;
    s32 j;
    u16 *text;
    struct AbilityListDisplayLayout *display = (struct AbilityListDisplayLayout *) &ABILITY_LIST_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    display->digimon = digimon;
    species          = loadSpeciesData(digimon->species);
    for (i = 0; i < 6; i++) {
        skill = getSkillData(display->digimon->skills[i]);
        if (skill != NULL) {
            if (display->digimon->unk62[i] == NO_ITEM) {
                if (display->digimon->level >= *((u8 *) ((u32) species + i) + 0x34)) {
                    display->names[i]     = getSkillName((s16) display->digimon->skills[i]);
                    display->nameRows[i]  = i;
                    display->costTexts[i] = (u16 *) allocVramTransferData(6);
                    display->costRows[i]  = i;
                    formatNumber(skill->mpCost, 3, display->costTexts[i], 0);
                    display->valueTexts[i] = (u16 *) allocVramTransferData(6);
                    display->valueRows[i]  = i;
                    if (skill->kind == 0) {
                        formatNumber(*(s16 *) &skill->unk06[2], 3, display->valueTexts[i], 0);
                    } else {
                        text = display->valueTexts[i];
                        for (j = 0; j < 3; j++) {
                            text[j] = 0x18;
                        }
                        text[3] = 0xFFFF;
                    }
                } else {
                    display->nameRows[i]  = -2;
                    display->costRows[i]  = -2;
                    display->valueRows[i] = -2;
                }
                display->levelTexts[i] = (u16 *) allocVramTransferData(0xA);
                display->levelRows[i]  = i;
                formatNumber(*((u8 *) ((u32) species + i) + 0x34), 3, &display->levelTexts[i][2], 0);
                display->levelTexts[i][0] = 0;
                display->levelTexts[i][1] = 0x5B;
                display->levelTexts[i][2] = 0x65;
            } else {
                display->names[i]     = getSkillName((s16) display->digimon->skills[i]);
                display->nameRows[i]  = i;
                display->costTexts[i] = (u16 *) allocVramTransferData(6);
                display->costRows[i]  = i;
                formatNumber(skill->mpCost, 3, display->costTexts[i], 0);
                display->valueTexts[i] = (u16 *) allocVramTransferData(6);
                display->valueRows[i]  = i;
                if (skill->kind == 0) {
                    formatNumber(*(s16 *) &skill->unk06[2], 3, display->valueTexts[i], 0);
                } else {
                    text = display->valueTexts[i];
                    for (j = 0; j < 3; j++) {
                        text[j] = 0x18;
                    }
                    text[3] = 0xFFFF;
                }
                display->levelTexts[i] = NULL;
                display->levelRows[i]  = -1;
            }
        } else {
            display->nameRows[i]  = -1;
            display->costRows[i]  = -1;
            display->valueRows[i] = -1;
            display->levelRows[i] = -1;
        }
    }
}

/* Toggles the ability list display's secondary rows and has it filled again. */
void toggleAbilityListDisplay(s16 index, struct Digimon *digimon) {
    struct AbilityListDisplayLayout *display = (struct AbilityListDisplayLayout *) &ABILITY_LIST_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->toggle = !display->toggle;
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        if (!display->toggle) {
            for (i = 0; i < 6; i++) {
                clearSubSpriteFlags(display->rows[i], 0x10);
            }
            clearSubSpriteFlags(display->sprites[1], 0x10);
            clearSubSpriteFlags(display->sprites[2], 0x10);
            addSubSpriteFlags(display->sprites[3], 0x10);
        } else {
            for (i = 0; i < 6; i++) {
                addSubSpriteFlags(display->rows[i], 0x10);
            }
            addSubSpriteFlags(display->sprites[1], 0x10);
            addSubSpriteFlags(display->sprites[2], 0x10);
            clearSubSpriteFlags(display->sprites[3], 0x10);
        }
    } else {
        if (!display->toggle) {
            for (i = 0; i < 6; i++) {
                clearMainSpriteFlags(display->rows[i], 0x10);
            }
            clearMainSpriteFlags(display->sprites[1], 0x10);
            clearMainSpriteFlags(display->sprites[2], 0x10);
            addMainSpriteFlags(display->sprites[3], 0x10);
        } else {
            for (i = 0; i < 6; i++) {
                addMainSpriteFlags(display->rows[i], 0x10);
            }
            addMainSpriteFlags(display->sprites[1], 0x10);
            addMainSpriteFlags(display->sprites[2], 0x10);
            clearMainSpriteFlags(display->sprites[3], 0x10);
        }
    }
    fillAbilityListDisplay(index, digimon);
}

/* Redraws the ability list display: places its sprites, then, when it
 * changed, its palette, icons and text lists. */
void redrawAbilityListDisplay(void) {
    struct SpeciesData *species;
    struct AbilityListDisplayLayout *display = (struct AbilityListDisplayLayout *) &ABILITY_LIST_DISPLAY[0];
    struct Window *window;
    struct SkillData *skill;
    struct SkillRangeBits *range;
    struct Sprite *sprite;
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    species = loadSpeciesData(display->digimon->species);
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 6; i++) {
                sprite = getSubSprite(display->icons[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 3) * TILE_SIZE + i * 0x10;
                }
                sprite = getSubSprite(display->rows[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 0x11) * TILE_SIZE;
                    sprite->y = (display->y + 1) * TILE_SIZE + i * 0x10;
                }
            }
            sprite = getSubSprite(display->sprites[0]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0xE) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[1]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[2]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x16) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[3]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE + 4;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprite5);
            if (sprite != NULL) {
                sprite->x = (display->x - 1) * TILE_SIZE;
                sprite->y = (display->y - 2) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprite6);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE;
                sprite->y = (display->y + 0xE) * TILE_SIZE;
            }
        } else {
            for (i = 0; i < 6; i++) {
                getSkillData(display->digimon->skills[i]);
                sprite = getMainSprite(display->icons[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 3) * TILE_SIZE + i * 0x10;
                }
                sprite = getMainSprite(display->rows[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 0x11) * TILE_SIZE;
                    sprite->y = (display->y + 1) * TILE_SIZE + i * 0x10;
                }
            }
            sprite = getMainSprite(display->sprites[0]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0xE) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[1]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[2]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x16) * TILE_SIZE;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[3]);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE + 4;
                sprite->y = (display->y + 1) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprite5);
            if (sprite != NULL) {
                sprite->x = (display->x - 1) * TILE_SIZE;
                sprite->y = (display->y - 2) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprite6);
            if (sprite != NULL) {
                sprite->x = (display->x + 0x11) * TILE_SIZE;
                sprite->y = (display->y + 0xE) * TILE_SIZE;
            }
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < 6; i++) {
                sprite = getSubSprite(display->icons[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 3)) * TILE_SIZE + i * 0x10;
                }
                sprite = getSubSprite(display->rows[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1)) * TILE_SIZE + i * 0x10;
                }
            }
            sprite = getSubSprite(display->sprites[0]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0xE)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[1]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[2]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x16)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprites[3]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE + 4;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprite5);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x - 1)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 2)) * TILE_SIZE;
            }
            sprite = getSubSprite(display->sprite6);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 0xE)) * TILE_SIZE;
            }
        } else {
            for (i = 0; i < 6; i++) {
                sprite = getMainSprite(display->icons[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 3)) * TILE_SIZE + i * 0x10;
                }
                sprite = getMainSprite(display->rows[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1)) * TILE_SIZE + i * 0x10;
                }
            }
            sprite = getMainSprite(display->sprites[0]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0xE)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[1]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[2]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x16)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprites[3]);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE + 4;
                sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprite5);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x - 1)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 2)) * TILE_SIZE;
            }
            sprite = getMainSprite(display->sprite6);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 0x11)) * TILE_SIZE;
                sprite->y = (window->y + (display->y + 0xE)) * TILE_SIZE;
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 6; i++) {
            u16 *color;
            u16 *base;
            skill = getSkillData(display->digimon->skills[i]);
            color = getSubPaletteColor((s16) (display->palettes[i] * 0x10 + 0x900));
            /* The game takes the main palette base on the sub screen too. */
            base = getMainPaletteBase((s16) (display->palettes[i] * 0x10 + 0x900));
            MIi_CpuCopy16(base, color, 0x20);
            if (skill == NULL) {
                continue;
            }
            if (display->digimon->unk62[i] == NO_ITEM) {
                if (display->digimon->level < *((u8 *) &species->unk34 + i)) {
                    addSubSpriteFlags(display->icons[i], 0x10);
                    continue;
                }
                clearSubSpriteFlags(display->icons[i], 0x10);
                range = (struct SkillRangeBits *) &skill->range;
                colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                                 (u8) range->row4, display->palettes[i], 1);
            } else {
                clearSubSpriteFlags(display->icons[i], 0x10);
                range = (struct SkillRangeBits *) &skill->range;
                colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                                 (u8) range->row4, display->palettes[i], 1);
            }
        }
    } else {
        for (i = 0; i < 6; i++) {
            u16 *color;
            u16 *base;
            skill = getSkillData(display->digimon->skills[i]);
            color = getMainPaletteColor((s16) (display->palettes[i] * 0x10 + 0x900));
            base  = getMainPaletteBase((s16) (display->palettes[i] * 0x10 + 0x900));
            MIi_CpuCopy16(base, color, 0x20);
            if (skill == NULL) {
                continue;
            }
            if (display->digimon->unk62[i] == NO_ITEM) {
                if (display->digimon->level < *((u8 *) &species->unk34 + i)) {
                    addMainSpriteFlags(display->icons[i], 0x10);
                    continue;
                }
                clearMainSpriteFlags(display->icons[i], 0x10);
                range = (struct SkillRangeBits *) &skill->range;
                colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                                 (u8) range->row4, display->palettes[i], 0);
            } else {
                clearMainSpriteFlags(display->icons[i], 0x10);
                range = (struct SkillRangeBits *) &skill->range;
                colorCompareRows((u8) range->cool, (u8) range->row0, (u8) range->row1, (u8) range->row2, (u8) range->row3,
                                 (u8) range->row4, display->palettes[i], 0);
            }
        }
    }
    fillWindowMap24(display->window, display->x, display->y, 0x1C, 0xE, 0);
    redrawTextList(display->textLists[0]);
    redrawTextList(display->textLists[1]);
    if (display->toggle == 0) {
        redrawTextList(display->textLists[2]);
    } else {
        redrawTextList(display->textLists[3]);
    }
}

/* Opens the move display of a move in a window. */
void openMoveDisplay(s16 index, struct Params020539ac *params) {
    struct MoveDisplayLayout *display = (struct MoveDisplayLayout *) &MOVE_DISPLAY[index];
    struct Window *window;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window = params->window;
    display->flags  = PANEL_IN_USE | PANEL_CHANGED;
    display->x      = params->x;
    display->y      = params->y;
    display->textX  = params->unk6;
    display->textY  = params->unk8;
    display->item   = params->unkA;
    display->unkC   = params->unkC;
    getAbilityData(display->item);
    display->palette     = params->unk10;
    display->bgPriority  = params->unk12;
    display->imageBg     = params->unk14;
    display->imageTiles  = params->unk16;
    display->imageFile   = params->unk18;
    display->screenFlags = params->unk1A;
    display->unk20       = 0xAE;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    memset(&display->images[2], 0, sizeof(struct WindowImage));
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C7, (s16) ((window->x + display->x) * TILE_SIZE),
                                              (s16) ((window->y + (display->y + 0xA)) * TILE_SIZE), display->palette, 0);
            setSubSpriteBgPriority(display->sprite, display->bgPriority);
        } else {
            display->sprite = createMainSprite(0x3C7, (s16) ((window->x + display->x) * TILE_SIZE),
                                               (s16) ((window->y + (display->y + 0xA)) * TILE_SIZE), display->palette, 0);
            setMainSpriteBgPriority(display->sprite, display->bgPriority);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C7, (s16) (display->x * TILE_SIZE), (s16) ((display->y + 0xA) * TILE_SIZE),
                                              display->palette, 0);
            setSubSpriteBgPriority(display->sprite, display->bgPriority);
        } else {
            display->sprite = createMainSprite(0x3C7, (s16) (display->x * TILE_SIZE), (s16) ((display->y + 0xA) * TILE_SIZE),
                                               display->palette, 0);
            setMainSpriteBgPriority(display->sprite, display->bgPriority);
        }
    }
}

/* Frees the move display's images and empties it. */
void closeMoveDisplay(s16 index) {
    struct MoveDisplay *display = &MOVE_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    memset(display, 0, sizeof(struct MoveDisplay));
}

/* Frees the move display's sprite. */
void freeMoveDisplaySprite(s16 index) {
    struct MoveDisplay *display = &MOVE_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(display->sprite);
    } else {
        freeMainSprite(display->sprite);
    }
}

/* Sets the move display's unkA and unkC and has it drawn again. */
void setMoveDisplayMoveAndSpecies(s16 index, u16 value, s32 source) {
    struct MoveDisplayLayout *display = (struct MoveDisplayLayout *) &MOVE_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->item = value;
        display->unkC = source;
    }
}

/* Redraws the move display: places its sprite, then, when it changed, its
 * palette and images. */
void redrawMoveDisplay(void) {
    struct MoveDisplayLayout *display = (struct MoveDisplayLayout *) &MOVE_DISPLAY[0];
    struct Window *window;
    struct WindowImage *image;
    struct Sprite *sprite;
    u16 *text;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    getAbilityData(display->item);
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = display->x * TILE_SIZE;
            sprite->y = (display->y + 0xA) * TILE_SIZE;
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + display->x) * TILE_SIZE;
            sprite->y = (window->y + (display->y + 0xA)) * TILE_SIZE;
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    if (display->item == 0xFFFF) {
        redrawWindow(display->window);
        return;
    }
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    text          = getAbilityName((s16) display->item);
    image         = &display->images[0];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 1;
    image->file   = display->imageFile;
    image->width  = 9;
    image->height = 2;
    image->pixels = allocVramTransferData(0x240);
    image->map    = allocVramTransferData(0x24);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, display->textX, display->textY, display->window);
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    text          = getAbilityHelp((s16) display->item);
    image         = &display->images[1];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x13;
    image->file   = display->imageFile;
    image->width  = 0xE;
    image->height = 0xA;
    image->pixels = allocVramTransferData(0x1180);
    image->map    = allocVramTransferData(0x118);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, display->x, display->y, display->window);
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    if (display->unkC == -1) {
        text = NULL;
    } else {
        text = getSpeciesShortName((s16) display->unkC);
    }
    if (text != NULL) {
        image         = &display->images[2];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 0x9F;
        image->file   = 1;
        image->width  = 8;
        image->height = 2;
        image->pixels = allocVramTransferData(0x200);
        image->map    = allocVramTransferData(0x20);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 5), (s16) (display->y + 0xA), display->window);
    }
    clearTextFlag80();
}

/* Opens the move list display of a Digimon in a window. */
void openMoveListDisplay(s16 index, struct Params02053200 *params) {
    /* match depends on the declaration order and the inverted test below:
     * they give display, i, params and the -1 constant their registers. */
    s32 i;
    struct MoveListDisplayLayout *display = (struct MoveListDisplayLayout *) &MOVE_LIST_DISPLAY[index];
    struct Window *window;
    struct TextListParams textList;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window      = params->window;
    display->flags       = PANEL_IN_USE | PANEL_CHANGED;
    display->x           = params->x;
    display->y           = params->y;
    display->digimon     = params->digimon;
    display->palette     = params->unkC;
    display->textBg      = params->unkE;
    display->imageTiles  = params->unk10;
    display->imageFile   = params->unk12;
    display->screenFlags = params->unk14;
    display->unk1A       = 0x48;
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C8, (s16) ((window->x + (display->x + 9)) * TILE_SIZE),
                                              (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette, 0);
        } else {
            display->sprite = createMainSprite(0x3C8, (s16) ((window->x + (display->x + 9)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette, 0);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C8, (s16) ((display->x + 9) * TILE_SIZE),
                                              (s16) ((display->y - 1) * TILE_SIZE), display->palette, 0);
        } else {
            display->sprite = createMainSprite(0x3C8, (s16) ((display->x + 9) * TILE_SIZE),
                                               (s16) ((display->y - 1) * TILE_SIZE), display->palette, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (getAbilityData((u16) display->digimon->abilities[i]) != NULL) {
            display->names[i]     = getAbilityName(display->digimon->abilities[i]);
            display->namesRows[i] = i;
        } else {
            display->namesRows[i] = -1;
        }
    }
    textList.unk0  = display->names;
    textList.unk4  = display->namesRows;
    textList.unk8  = (u8) display->textBg;
    textList.unk9  = 9;
    textList.unkA  = display->imageTiles;
    textList.unkC  = display->imageFile;
    textList.unkE  = -1;
    textList.unk10 = 4;
    textList.unk12 = 4;
    textList.unk14 = data_0213565c;
    textList.unk18 = display->screenFlags;
    textList.unk1A = 1;
    textList.unk1C = 0;
    textList.unk20 = display->images;
    textList.unk24 = params->window;
    for (i = 0; i < 8; i++) {
        textList.unk25[i] = 0;
    }
    display->textList = createTextList(&textList);
}

/* Closes the move list display's text list and empties it. */
void closeMoveListDisplay(s16 index) {
    struct MoveListDisplay *display = &MOVE_LIST_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        closeTextList(display->textList);
        memset(display, 0, sizeof(struct MoveListDisplay));
    }
}

/* Frees the move list display's sprite. */
void freeMoveListDisplaySprite(s16 index) {
    struct MoveListDisplay *display = &MOVE_LIST_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(display->sprite);
    } else {
        freeMainSprite(display->sprite);
    }
}

/* Fills the move list display's ability names from its Digimon. */
void fillMoveListDisplay(s16 index, struct Digimon *digimon) {
    /* match depends on the declaration order and the inverted test below:
     * they give display r4, i r5 and the -1 constant r6. */
    s32 i;
    struct MoveListDisplayLayout *display = &((struct MoveListDisplayLayout *) MOVE_LIST_DISPLAY)[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    display->digimon = digimon;
    for (i = 0; i < 4; i++) {
        if (getAbilityData((u16) display->digimon->abilities[i]) != NULL) {
            display->names[i]     = getAbilityName(display->digimon->abilities[i]);
            display->namesRows[i] = i;
        } else {
            display->namesRows[i] = -1;
        }
    }
}
