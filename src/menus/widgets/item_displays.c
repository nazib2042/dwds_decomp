#define ITEM_DISPLAYS_SOURCE
#include "menus/widgets/item_displays.h"
#include "engine/data.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/display.h"
#include "engine/text/print_text.h"
#include "engine/text/text_args.h"
#include "engine/text/text_banks.h"
#include "engine/text/text_object.h"
#include "engine/text/window_text.h"
#include "engine/window/window.h"
#include "engine/window/window_draw.h"
#include "items/inventory.h"
#include "items/inventory_queries.h"
#include "menus/shop/shop.h"
#include "menus/widgets/compare_colors.h"
#include "menus/widgets/skill_displays.h"
#include "menus/widgets/text_list.h"

/* The item record's flags at 0x14, in the order colorCompareRows takes
 * them. */
struct ItemRecordFlags {
    u8 unk0[0x14];
    u32 unk14_0 : 24;
    u32 row4 : 1;
    u32 row3 : 1;
    u32 row2 : 1;
    u32 row1 : 1;
    u32 row0 : 1;
    u32 unk29_30 : 2;
    u32 cool : 1;
};

/* What openKeyItemDisplay needs to open the key item display. */
struct Params0204f200 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 spritePalette;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 imageBg;
    /* 0x0C */ s16 imageTiles;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 screenFlags;
    /* 0x12 */ s16 unk12;
};

/* What openItemNameDisplay needs to open the item name display. */
struct Params0204f9d8 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 item;
    /* 0x08 */ u16 palette;
    /* 0x0A */ s16 imageBg;
    /* 0x0C */ s16 imageTiles;
    /* 0x0E */ u16 imageFile;
    /* 0x10 */ u16 screenFlags;
};

/* What openBagDisplay needs to open the bag display. */
struct Params020503d0 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 spritePalette;
    /* 0x08 */ u16 rowPalettes[6];
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 imageBg;
    /* 0x18 */ s16 imageTiles;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 screenFlags;
    /* 0x1E */ s16 scroll;
};

/* shop.h's Params02050ffc and Params02052c00 name some fields s16 that the
 * displays load as u16. */
struct Params02050ffcView {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 item;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 unk18;
};

struct Params02052c00View {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 item;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
};

/* struct ItemNameDisplay's fields beyond the ones named in engine/data.h. */
struct ItemNameDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 item;
    /* 0x08 */ s32 sprite;
    /* 0x0C */ u16 palette;
    /* 0x0E */ s16 imageBg;
    /* 0x10 */ s16 imageTiles;
    /* 0x12 */ u16 imageFile;
    /* 0x14 */ u16 screenFlags;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ struct WindowImage images[2];
};

/* struct ItemRecordDisplay's fields beyond the ones named in engine/data.h. */
struct ItemRecordDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u16 item;
    /* 0x0C */ s32 sprite;
    /* 0x10 */ u16 palette0;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ s32 sprite2;
    /* 0x18 */ u16 palette1;
    /* 0x1A */ u8 unk1A[2];
    /* 0x1C */ s32 sprite3;
    /* 0x20 */ u16 palette2;
    /* 0x22 */ s16 imageBg;
    /* 0x24 */ s16 imageTiles;
    /* 0x26 */ u16 imageFile;
    /* 0x28 */ u16 screenFlags;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ struct WindowImage images[2];
};

/* struct BagDisplay's fields beyond the ones named in engine/data.h. */
struct BagDisplayLayout {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ s16 count;
    /* 0x008 */ s32 sprites[6];
    /* 0x020 */ u16 spritePalette;
    /* 0x022 */ u8 unk22[2];
    /* 0x024 */ s32 sprites2[6];
    /* 0x03C */ u16 rowPalettes[6];
    /* 0x048 */ s16 imageBg;
    /* 0x04A */ s16 imageTiles;
    /* 0x04C */ u16 unk4C;
    /* 0x04E */ u16 screenFlags;
    /* 0x050 */ s16 unk50;
    /* 0x052 */ s16 scroll;
    /* 0x054 */ struct WindowImage images[6];
    /* 0x144 */ struct WindowImage compareImages[6];
    /* 0x234 */ struct WindowImage image;
    /* 0x25C */ void *texts[50];
    /* 0x324 */ u16 items[50];
    /* 0x388 */ u16 *rowTexts[6];
    /* 0x3A0 */ s16 rowIndices[6];
    /* 0x3AC */ s32 textList;
    /* 0x3B0 */ s32 textList2;
};

/* struct KeyItemDisplay's fields beyond the ones named in engine/data.h. */
struct KeyItemDisplayLayout {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ s16 count;
    /* 0x008 */ s32 sprites[6];
    /* 0x020 */ u16 spritePalette;
    /* 0x022 */ u8 unk22[0x26];
    /* 0x048 */ s16 imageBg;
    /* 0x04A */ s16 imageTiles;
    /* 0x04C */ u16 unk4C;
    /* 0x04E */ u16 screenFlags;
    /* 0x050 */ s16 unk50;
    /* 0x052 */ s16 unk52;
    /* 0x054 */ struct WindowImage images[6];
    /* 0x144 */ u8 unk144[0xF0];
    /* 0x234 */ struct WindowImage image;
    /* 0x25C */ void *texts[ITEM_ID_END - ITEM_ID_KEY_ITEMS];
    /* 0x374 */ u8 list[0x8C];
    /* 0x400 */ s32 textList;
};

/* struct EquipmentDisplay's fields beyond the ones named in engine/data.h. */
struct EquipmentDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u16 item;
    /* 0x08 */ s32 sprite;
    /* 0x0C */ s32 sprite2;
    /* 0x10 */ u16 palette;
    /* 0x12 */ u16 palette2;
    /* 0x14 */ s16 imageBg;
    /* 0x16 */ s16 imageTiles;
    /* 0x18 */ u16 imageFile;
    /* 0x1A */ u16 screenFlags;
    /* 0x1C */ s16 unk1C;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ struct WindowImage images[3];
};

/* struct EquippedDisplay's fields beyond the ones named in engine/data.h. */
struct EquippedDisplayLayout {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ s32 sprite;
    /* 0x10 */ u16 palette;
    /* 0x12 */ u8 unk12[2];
    /* 0x14 */ s32 sprites[3];
    /* 0x20 */ s32 sprites2[3];
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ s16 imageBg;
    /* 0x30 */ s16 imageTiles;
    /* 0x32 */ u16 imageFile;
    /* 0x34 */ u16 screenFlags;
    /* 0x36 */ s16 unk36;
    /* 0x38 */ struct WindowImage images[3];
    /* 0xB0 */ u8 unkB0[0x78];
};

/* Redraws the move list display: places its sprite, then clears its area and
 * has its text list drawn again. */
void redrawMoveListDisplay(void) {
    /* match depends on declaration order: window before display gives the
     * original's registers. */
    struct Window *window;
    struct Sprite *sprite;
    struct MoveListDisplay *display = &MOVE_LIST_DISPLAY[0];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (display->x + 9) * TILE_SIZE;
                sprite->y = (display->y - 1) * TILE_SIZE;
            }
        } else {
            sprite = getMainSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (display->x + 9) * TILE_SIZE;
                sprite->y = (display->y - 1) * TILE_SIZE;
            }
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 1)) * TILE_SIZE;
            }
        } else {
            sprite = getMainSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 1)) * TILE_SIZE;
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    redrawTextList(display->textList);
}

/* Opens the equipment display of a piece of equipment in a window. */
void openEquipmentDisplay(s16 index, struct Params02052c00 *params) {
    struct EquipmentDisplayLayout *display = (struct EquipmentDisplayLayout *) &EQUIPMENT_DISPLAY[index];
    struct Params02052c00View *view        = (struct Params02052c00View *) params;
    struct Window *window;
    u8 *record;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window      = view->window;
    display->flags       = PANEL_IN_USE | PANEL_CHANGED;
    display->x           = view->x;
    display->y           = view->y;
    display->item        = view->item;
    record               = getEquipmentData(display->item);
    display->palette     = view->unk8;
    display->palette2    = view->unkA;
    display->imageBg     = view->unkC;
    display->imageTiles  = view->unkE;
    display->imageFile   = view->unk10;
    display->screenFlags = view->unk12;
    display->unk1C       = 0xB0;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    memset(&display->images[2], 0, sizeof(struct WindowImage));
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                              (s16) ((window->y + (display->y + 1)) * TILE_SIZE), display->palette, 0);
            if (record == NULL) {
                display->sprite2 = -1;
                return;
            }
            display->sprite2 =
                createSubEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((window->x + (display->x + 7)) * TILE_SIZE),
                                         (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), view->unkA, 0xFFFF);
        } else {
            display->sprite = createMainSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y + 1)) * TILE_SIZE), display->palette, 0);
            if (record == NULL) {
                display->sprite2 = -1;
                return;
            }
            display->sprite2 =
                createMainEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((window->x + (display->x + 7)) * TILE_SIZE),
                                          (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), view->unkA, 0xFFFF);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                              (s16) ((display->y + 0xA) * TILE_SIZE), display->palette, 0);
            if (record == NULL) {
                display->sprite2 = -1;
                return;
            }
            display->sprite2 = createSubEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((display->x + 7) * TILE_SIZE),
                                                        (s16) ((display->y + 0xE) * TILE_SIZE), view->unkA, 0xFFFF);
        } else {
            display->sprite = createMainSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                               (s16) ((display->y + 0xA) * TILE_SIZE), display->palette, 0);
            if (record == NULL) {
                display->sprite2 = -1;
                return;
            }
            display->sprite2 = createMainEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((display->x + 7) * TILE_SIZE),
                                                         (s16) ((display->y + 0xE) * TILE_SIZE), view->unkA, 0xFFFF);
        }
    }
}

/* Frees the equipment display's images and empties it. */
void closeEquipmentDisplay(s16 index) {
    struct EquipmentDisplay *display = &EQUIPMENT_DISPLAY[index];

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
    memset(display, 0, sizeof(struct EquipmentDisplay));
}

/* Frees the equipment display's sprites. */
void freeEquipmentDisplaySprites(s16 index) {
    struct EquipmentDisplay *display = &EQUIPMENT_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 2; i++) {
            freeSubSprite(display->sprites[i]);
        }
    } else {
        for (i = 0; i < 2; i++) {
            freeMainSprite(display->sprites[i]);
        }
    }
}

/* Sets the equipment display's unk6 and has it drawn again. */
void setEquipmentDisplayItem(s16 index, u16 value) {
    struct EquipmentDisplay *display = &EQUIPMENT_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->unk6 = value;
    }
}

/* Redraws the equipment display: places its two sprites, then, when it
 * changed, redraws its icons, text and images. */
void redrawEquipmentDisplay(void) {
    /* match depends on declaration order: image, text, window, record and
     * display give the original's registers. */
    struct WindowImage *image;
    u16 *text;
    struct Window *window;
    u8 *record;
    struct EquipmentDisplayLayout *display = (struct EquipmentDisplayLayout *) &EQUIPMENT_DISPLAY[0];
    struct Sprite *sprite;
    u16 *numberText;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    record = getEquipmentData(display->item);
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (display->x + 1) * TILE_SIZE;
            sprite->y = (display->y + 1) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite2);
        } else {
            sprite = getMainSprite(display->sprite2);
        }
        if (sprite != NULL) {
            sprite->x = (display->x + 7) * TILE_SIZE;
            sprite->y = (display->y + 0xE) * TILE_SIZE;
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
            sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite2);
        } else {
            sprite = getMainSprite(display->sprite2);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (display->x + 7)) * TILE_SIZE;
            sprite->y = (window->y + (display->y + 0xE)) * TILE_SIZE;
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    if (record == NULL) {
        redrawWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            addSubSpriteFlags(display->sprite, 0x10);
            addSubSpriteFlags(display->sprite2, 0x10);
        } else {
            addMainSpriteFlags(display->sprite, 0x10);
            addMainSpriteFlags(display->sprite2, 0x10);
        }
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        clearSubSpriteFlags(display->sprite, 0x10);
        clearSubSpriteFlags(display->sprite2, 0x10);
    } else {
        clearMainSpriteFlags(display->sprite, 0x10);
        clearMainSpriteFlags(display->sprite2, 0x10);
    }
    {
        s32 anim;

        anim = getItemCategory(display->item);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            setSubSpriteAnim(display->sprite, (s16) (anim - 1), -1);
        } else {
            setMainSpriteAnim(display->sprite, (s16) (anim - 1), -1);
        }
    }
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    text          = getItemName((s16) display->item);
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
    drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 1), display->window);
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    text          = getItemHelp((s16) display->item);
    image         = &display->images[1];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x15;
    image->file   = display->imageFile;
    image->width  = 0xD;
    image->height = 0xA;
    image->pixels = allocVramTransferData(0x1040);
    image->map    = allocVramTransferData(0x104);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) (display->x + 1), (s16) (display->y + 4), display->window);
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    numberText = (u16 *) allocVramTransferData(0x1C);
    if (display->sprite2 == -1) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite2 =
                createSubEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((window->x + (display->x + 7)) * TILE_SIZE),
                                         (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), display->palette2, 0xFFFF);
        } else {
            display->sprite2 =
                createMainEquipIconSprite(record[EQUIPMENT_KIND], (s16) ((window->x + (display->x + 7)) * TILE_SIZE),
                                          (s16) ((window->y + (display->y + 0xE)) * TILE_SIZE), display->palette2, 0xFFFF);
        }
    } else {
        u8 kind = record[EQUIPMENT_KIND];

        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            changeSubSpriteToEquipIcon(kind, (u16) display->sprite2);
        } else {
            changeMainSpriteToEquipIcon(kind, (u16) display->sprite2);
        }
    }
    numberText[0] = 0x5B;
    numberText[1] = 0x65;
    formatNumber(record[EQUIPMENT_LEVEL], 2, &numberText[2], 0);
    numberText[4] = 0x1B;
    numberText[5] = 0xB;
    numberText[6] = 0xFFFF;
    image         = &display->images[2];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x97;
    image->file   = 2;
    image->width  = 0xD;
    image->height = 2;
    image->pixels = allocVramTransferData(0x340);
    image->map    = allocVramTransferData(0x34);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, numberText, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) (display->x + 1), (s16) (display->y + 0xE), display->window);
    clearTextFlag80();
}

/* Opens the equipped display of a Digimon in a window. */
void openEquippedDisplay(s16 index, struct Params02051edc *params) {
    /* match depends on declaration order: loop index, display and window give
     * the original's registers. */
    s32 i;
    struct EquippedDisplayLayout *display = (struct EquippedDisplayLayout *) &EQUIPPED_DISPLAY[index];
    struct Window *window;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window      = params->window;
    display->flags       = PANEL_IN_USE | PANEL_CHANGED;
    display->x           = params->x;
    display->y           = params->y;
    display->digimon     = params->digimon;
    display->palette     = params->unkC;
    display->unk2C       = params->unkE;
    display->imageBg     = params->unk10;
    display->imageTiles  = params->unk12;
    display->imageFile   = params->unk14;
    display->screenFlags = params->unk16;
    display->unk36       = 0x54;
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C8, (s16) ((window->x + (display->x + 9)) * TILE_SIZE),
                                              (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette, 0);
            setSubSpriteAnim(display->sprite, 1, -1);
            for (i = 0; i < 3; i++) {
                display->sprites[i] =
                    createSubSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->palette, 0);
                setSubSpriteAnim(display->sprites[i], (s16) i, -1);
                display->sprites2[i] =
                    createSubSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->palette, 0);
                setSubSpriteAnim(display->sprites2[i], 3, -1);
            }
        } else {
            display->sprite = createMainSprite(0x3C8, (s16) ((window->x + (display->x + 9)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette, 0);
            setMainSpriteAnim(display->sprite, 1, -1);
            for (i = 0; i < 3; i++) {
                display->sprites[i] =
                    createMainSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->palette, 0);
                setMainSpriteAnim(display->sprites[i], (s16) i, -1);
                display->sprites2[i] =
                    createMainSprite(0x3D1, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->palette, 0);
                setMainSpriteAnim(display->sprites2[i], 3, -1);
            }
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3C8, (s16) ((display->x + 9) * TILE_SIZE),
                                              (s16) ((display->y - 1) * TILE_SIZE), display->palette, 0);
            setSubSpriteAnim(display->sprite, 1, -1);
            for (i = 0; i < 3; i++) {
                display->sprites[i] = createSubSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                                      (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->palette, 0);
                setSubSpriteAnim(display->sprites[i], (s16) i, -1);
                display->sprites2[i] = createSubSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                                       (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->palette, 0);
                setSubSpriteAnim(display->sprites2[i], 3, -1);
            }
        } else {
            display->sprite = createMainSprite(0x3C8, (s16) ((display->x + 9) * TILE_SIZE),
                                               (s16) ((display->y - 1) * TILE_SIZE), display->palette, 0);
            setMainSpriteAnim(display->sprite, 1, -1);
            for (i = 0; i < 3; i++) {
                display->sprites[i] = createMainSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                                       (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->palette, 0);
                setMainSpriteAnim(display->sprites[i], (s16) i, -1);
                display->sprites2[i] = createMainSprite(0x3D1, (s16) ((display->x + 1) * TILE_SIZE),
                                                        (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->palette, 0);
                setMainSpriteAnim(display->sprites2[i], 3, -1);
            }
        }
    }
}

/* Empties the equipped display. */
void closeEquippedDisplay(s16 index) {
    struct EquippedDisplay *display = &EQUIPPED_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        memset(display, 0, sizeof(struct EquippedDisplay));
    }
}

/* Frees the equipped display's sprites. */
void freeEquippedDisplaySprites(s16 index) {
    struct EquippedDisplay *display = &EQUIPPED_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(display->sprite);
        for (i = 0; i < 3; i++) {
            freeSubSprite(display->sprites[i]);
            freeSubSprite(display->sprites2[i]);
        }
    } else {
        freeMainSprite(display->sprite);
        for (i = 0; i < 3; i++) {
            freeMainSprite(display->sprites[i]);
            freeMainSprite(display->sprites2[i]);
        }
    }
}

/* Sets the equipped display's unk8 and has it drawn again. */
void setEquippedDisplayDigimon(s16 index, s32 value) {
    struct EquippedDisplay *display = &EQUIPPED_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->unk8 = value;
    }
}

/* Redraws the equipped display: places its sprites, then, when it changed,
 * redraws its three equipment images. Their text is filled by copying the
 * previous character (match depends on that chain). */
void redrawEquippedDisplay(void) {
    /* match depends on declaration order: window before display gives the
     * original's registers. */
    struct Window *window;
    struct EquippedDisplayLayout *display = (struct EquippedDisplayLayout *) &EQUIPPED_DISPLAY[0];
    struct Sprite *sprite;
    struct WindowImage *image;
    u16 *text;
    s32 item;
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (display->x + 9) * TILE_SIZE;
                sprite->y = (display->y - 1) * TILE_SIZE;
            }
            for (i = 0; i < 3; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 1) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 1) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        } else {
            sprite = getMainSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (display->x + 9) * TILE_SIZE;
                sprite->y = (display->y - 1) * TILE_SIZE;
            }
            /* match depends on the original calling getSubSprite for the
             * three pairs on the main screen here too. */
            for (i = 0; i < 3; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 1) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 1) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 1)) * TILE_SIZE;
            }
            for (i = 0; i < 3; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        } else {
            sprite = getMainSprite(display->sprite);
            if (sprite != NULL) {
                sprite->x = (window->x + (display->x + 9)) * TILE_SIZE;
                sprite->y = (window->y + (display->y - 1)) * TILE_SIZE;
            }
            for (i = 0; i < 3; i++) {
                sprite = getMainSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
                sprite = getMainSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    redrawWindow(display->window);
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    item = getEquippedItem(display->digimon->id, EQUIP_WEAPON);
    if (item != NO_ITEM) {
        text = getItemName((s16) item);
        if (text != NULL) {
            getEquipmentData(item);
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
            drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 1), display->window);
        }
    } else {
        text          = (u16 *) allocVramTransferData(0x12);
        text[7]       = 0x18;
        text[6]       = text[7];
        text[5]       = text[6];
        text[4]       = text[5];
        text[3]       = text[4];
        text[2]       = text[3];
        text[1]       = text[2];
        text[0]       = text[1];
        text[8]       = 0xFFFF;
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
        drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 1), display->window);
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    item = getEquippedItem(display->digimon->id, EQUIP_ARMOR);
    if (item != NO_ITEM) {
        text = getItemName((s16) item);
        if (text != NULL) {
            getEquipmentData(item);
            image         = &display->images[1];
            image->bg     = display->imageBg;
            image->tiles  = display->imageTiles + 0x15;
            image->file   = display->imageFile;
            image->width  = 0xA;
            image->height = 2;
            image->pixels = allocVramTransferData(0x280);
            image->map    = allocVramTransferData(0x28);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 3), display->window);
        }
    } else {
        text          = (u16 *) allocVramTransferData(0x12);
        text[7]       = 0x18;
        text[6]       = text[7];
        text[5]       = text[6];
        text[4]       = text[5];
        text[3]       = text[4];
        text[2]       = text[3];
        text[1]       = text[2];
        text[0]       = text[1];
        text[8]       = 0xFFFF;
        image         = &display->images[1];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 0x15;
        image->file   = display->imageFile;
        image->width  = 0xA;
        image->height = 2;
        image->pixels = allocVramTransferData(0x280);
        image->map    = allocVramTransferData(0x28);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 3), display->window);
    }
    if (display->images[2].width != 0 && display->images[2].height != 0) {
        freeWindowImage(&display->images[2]);
        memset(&display->images[2], 0, sizeof(struct WindowImage));
    }
    item = getEquippedItem(display->digimon->id, EQUIP_ACCESSORY);
    if (item != NO_ITEM) {
        text = getItemName((s16) item);
        if (text != NULL) {
            getEquipmentData(item);
            image         = &display->images[2];
            image->bg     = display->imageBg;
            image->tiles  = display->imageTiles + 0x29;
            image->file   = display->imageFile;
            image->width  = 0xA;
            image->height = 2;
            image->pixels = allocVramTransferData(0x280);
            image->map    = allocVramTransferData(0x28);
            image->flags  = display->screenFlags;
            initTextCanvas(image);
            printTextToCanvas(image, text, 0, 0x270F);
            drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 5), display->window);
        }
    } else {
        text          = (u16 *) allocVramTransferData(0x12);
        text[7]       = 0x18;
        text[6]       = text[7];
        text[5]       = text[6];
        text[4]       = text[5];
        text[3]       = text[4];
        text[2]       = text[3];
        text[1]       = text[2];
        text[0]       = text[1];
        text[8]       = 0xFFFF;
        image         = &display->images[2];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 0x29;
        image->file   = display->imageFile;
        image->width  = 0xA;
        image->height = 2;
        image->pixels = allocVramTransferData(0x280);
        image->map    = allocVramTransferData(0x28);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 5), display->window);
    }
    clearTextFlag80();
}

/* Opens the item record display of an item in a window. */
void openItemRecordDisplay(s16 index, struct Params02050ffc *params) {
    struct ItemRecordDisplayLayout *display = (struct ItemRecordDisplayLayout *) &ITEM_RECORD_DISPLAY[index];
    struct Params02050ffcView *view         = (struct Params02050ffcView *) params;
    struct Window *window;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    if (getConsumableItemData(view->item) == NULL) {
        return;
    }
    display->item        = view->item;
    display->window      = view->window;
    display->flags       = PANEL_IN_USE | PANEL_CHANGED;
    display->x           = view->x;
    display->y           = view->y;
    display->unk6        = view->unk6;
    display->unk8        = view->unk8;
    display->palette0    = view->unkC;
    display->palette1    = view->unkE;
    display->palette2    = view->unk10;
    display->imageBg     = view->unk12;
    display->imageTiles  = view->unk14;
    display->imageFile   = view->unk16;
    display->screenFlags = view->unk18;
    display->unk2A       = 0x7E;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite  = createSubSprite(0x3CA, (s16) ((window->x + display->x) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette0, 0);
            display->sprite2 = createSubSprite(0x3D2, (s16) ((window->x + display->x) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 6)) * TILE_SIZE), display->palette1, 0);
            display->sprite3 = createSubSprite(0x3C6, (s16) ((window->x + (display->x + 4)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y - 3)) * TILE_SIZE), display->palette2, 0);
        } else {
            display->sprite  = createMainSprite(0x3CA, (s16) ((window->x + display->x) * TILE_SIZE),
                                                (s16) ((window->y + (display->y - 1)) * TILE_SIZE), display->palette0, 0);
            display->sprite2 = createMainSprite(0x3D2, (s16) ((window->x + display->x) * TILE_SIZE),
                                                (s16) ((window->y + (display->y - 6)) * TILE_SIZE), display->palette1, 0);
            display->sprite3 = createMainSprite(0x3C6, (s16) ((window->x + (display->x + 4)) * TILE_SIZE),
                                                (s16) ((window->y + (display->y - 3)) * TILE_SIZE), display->palette2, 0);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite  = createSubSprite(0x3CA, (s16) (display->x * TILE_SIZE), (s16) ((display->y - 1) * TILE_SIZE),
                                               display->palette0, 0);
            display->sprite2 = createSubSprite(0x3D2, (s16) (display->x * TILE_SIZE), (s16) ((display->y - 6) * TILE_SIZE),
                                               display->palette1, 0);
            display->sprite3 = createSubSprite(0x3C6, (s16) ((display->x + 4) * TILE_SIZE),
                                               (s16) ((display->y - 3) * TILE_SIZE), display->palette2, 0);
        } else {
            display->sprite  = createMainSprite(0x3CA, (s16) (display->x * TILE_SIZE), (s16) ((display->y - 1) * TILE_SIZE),
                                                display->palette0, 0);
            display->sprite2 = createMainSprite(0x3D2, (s16) (display->x * TILE_SIZE), (s16) ((display->y - 6) * TILE_SIZE),
                                                display->palette1, 0);
            display->sprite3 = createMainSprite(0x3C6, (s16) ((display->x + 4) * TILE_SIZE),
                                                (s16) ((display->y - 3) * TILE_SIZE), display->palette2, 0);
        }
    }
}

/* Frees the item record display's images and empties it. */
void closeItemRecordDisplay(s16 index) {
    struct ItemRecordDisplay *display = &ITEM_RECORD_DISPLAY[index];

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
    memset(display, 0, sizeof(struct ItemRecordDisplay));
}

/* Frees the item record display's sprites. */
void freeItemRecordDisplaySprites(s16 index) {
    struct ItemRecordDisplay *display = &ITEM_RECORD_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(display->sprite);
        freeSubSprite(display->sprite2);
        freeSubSprite(display->sprite3);
    } else {
        freeMainSprite(display->sprite);
        freeMainSprite(display->sprite2);
        freeMainSprite(display->sprite3);
    }
}

/* Sets the item record display's unkA and has it drawn again. */
void setItemRecordDisplayItem(s16 index, u16 value) {
    struct ItemRecordDisplay *display = &ITEM_RECORD_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->unkA = value;
    }
}

/* Redraws the item record display: places its sprites, then, when it changed,
 * redraws its color comparison and its two images. */
void redrawItemRecordDisplay(void) {
    struct ItemRecordDisplayLayout *display = (struct ItemRecordDisplayLayout *) &ITEM_RECORD_DISPLAY[0];
    struct Window *window;
    struct Sprite *sprite;
    struct WindowImage *image;
    struct ItemRecordFlags *record;
    u16 *color;
    u16 *text;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    record = (struct ItemRecordFlags *) getConsumableItemData(display->item);
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = display->x * TILE_SIZE;
            sprite->y = (display->y - 1) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite2);
        } else {
            sprite = getMainSprite(display->sprite2);
        }
        if (sprite != NULL) {
            sprite->x = display->x * TILE_SIZE;
            sprite->y = (display->y - 6) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite3);
        } else {
            sprite = getMainSprite(display->sprite3);
        }
        if (sprite != NULL) {
            sprite->x = (display->x + 4) * TILE_SIZE;
            sprite->y = (display->y - 3) * TILE_SIZE;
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
            sprite->y = (window->y + (display->y - 1)) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite2);
        } else {
            sprite = getMainSprite(display->sprite2);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + display->x) * TILE_SIZE;
            sprite->y = (window->y + (display->y - 6)) * TILE_SIZE;
        }
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite3);
        } else {
            sprite = getMainSprite(display->sprite3);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (display->x + 4)) * TILE_SIZE;
            sprite->y = (window->y + (display->y - 3)) * TILE_SIZE;
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        color = getSubPaletteColor((s16) (display->palette2 * 0x10 + 0x900));
        MIi_CpuCopy16(getSubPaletteBase((s16) (display->palette2 * 0x10 + 0x900)), color, 0x20);
        colorCompareRows((u8) record->cool, (u8) record->row0, (u8) record->row1, (u8) record->row2, (u8) record->row3,
                         (u8) record->row4, display->palette2, 1);
    } else {
        color = getMainPaletteColor((s16) (display->palette2 * 0x10 + 0x900));
        MIi_CpuCopy16(getMainPaletteBase((s16) (display->palette2 * 0x10 + 0x900)), color, 0x20);
        colorCompareRows((u8) record->cool, (u8) record->row0, (u8) record->row1, (u8) record->row2, (u8) record->row3,
                         (u8) record->row4, display->palette2, 0);
    }
    fillWindowMap24(display->window, display->unk6, display->unk8, 8, 2, 0);
    fillWindowMap24(display->window, display->x, display->y, 0xD, 8, 0);
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    text          = getItemName((s16) display->item);
    image         = &display->images[0];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 1;
    image->file   = display->imageFile;
    image->width  = 0xB;
    image->height = 2;
    image->pixels = allocVramTransferData(0x2C0);
    image->map    = allocVramTransferData(0x2C);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, display->unk6, display->unk8, display->window);
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    text          = getItemHelp((s16) display->item);
    image         = &display->images[1];
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 0x17;
    image->file   = display->imageFile;
    image->width  = 0xD;
    image->height = 8;
    image->pixels = allocVramTransferData(0xD00);
    image->map    = allocVramTransferData(0xD0);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, display->x, display->y, display->window);
    clearTextFlag80();
}

/* Opens the bag display in a window. */
void openBagDisplay(s16 index, struct Params020503d0 *params) {
    /* match depends on declaration order: count, display and window give the
     * original's registers. */
    s32 count;
    struct BagDisplayLayout *display = (struct BagDisplayLayout *) &BAG_DISPLAY[index];
    struct Window *window;
    struct TextListParams textList;
    s32 i;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window        = params->window;
    display->flags         = PANEL_IN_USE | PANEL_CHANGED;
    display->x             = params->x;
    display->y             = params->y;
    display->spritePalette = params->spritePalette;
    for (i = 0; i < 6; i++) {
        display->rowPalettes[i] = params->rowPalettes[i];
    }
    display->imageBg     = params->imageBg;
    display->imageTiles  = params->imageTiles;
    display->unk4C       = params->unk1A;
    display->screenFlags = params->screenFlags;
    display->unk50       = 0x84;
    display->scroll      = params->scroll;
    for (i = 0; i < 50; i++) {
        display->texts[i] = getItemName((s16) i);
    }
    display->count = listConsumableItemIds(display->items, ITEM_STOCK);
    count          = 6;
    if (display->count < count) {
        count = display->count;
    }
    for (i = 0; i < count; i++) {
        display->rowTexts[i]   = formatItemStockCount((s16) display->items[display->scroll + i]);
        display->rowIndices[i] = i;
    }
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                display->sprites[i] =
                    createSubSprite(0x3D2, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->spritePalette, 0);
                display->sprites2[i] =
                    createSubSprite(0x3C6, (s16) ((window->x + (display->x + 0x14)) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->rowPalettes[i], 0);
            }
        } else {
            for (i = 0; i < count; i++) {
                display->sprites[i] =
                    createMainSprite(0x3D2, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->spritePalette, 0);
                display->sprites2[i] =
                    createMainSprite(0x3C6, (s16) ((window->x + (display->x + 0x14)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->rowPalettes[i], 0);
            }
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                display->sprites[i] = createSubSprite(0x3D2, (s16) ((display->x + 2) * TILE_SIZE),
                                                      (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->spritePalette, 0);
                display->sprites2[i] =
                    createSubSprite(0x3C6, (s16) ((display->x + 0x14) * TILE_SIZE),
                                    (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->rowPalettes[i], 0);
            }
        } else {
            /* match depends on the original calling createSubSprite for both
             * pairs here too. */
            for (i = 0; i < count; i++) {
                display->sprites[i] = createSubSprite(0x3D2, (s16) ((display->x + 2) * TILE_SIZE),
                                                      (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->spritePalette, 0);
                display->sprites2[i] =
                    createSubSprite(0x3C6, (s16) ((display->x + 0x14) * TILE_SIZE),
                                    (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->rowPalettes[i], 0);
            }
        }
    }
    textList.unk0  = display->texts;
    textList.unk4  = display->items;
    textList.unk8  = (u8) display->imageBg;
    textList.unk9  = 0xB;
    textList.unkA  = display->imageTiles;
    textList.unkC  = display->unk4C;
    textList.unkE  = -1;
    textList.unk10 = (s16) count;
    textList.unk12 = 0x32;
    textList.unk14 = data_02135684;
    textList.unk18 = display->screenFlags;
    textList.unk1A = 1;
    textList.unk1C = display->scroll;
    textList.unk20 = display->images;
    textList.unk24 = params->window;
    for (i = 0; i < TEXT_LIST_ROWS; i++) {
        textList.unk25[i] = 0;
    }
    display->textList = createTextList(&textList);
    textList.unk0     = display->rowTexts;
    textList.unk4     = display->rowIndices;
    textList.unk8     = (u8) display->imageBg;
    textList.unk9     = 3;
    textList.unkA     = display->imageTiles + 0x84;
    textList.unkC     = display->unk4C;
    textList.unkE     = -1;
    textList.unk10    = (s16) count;
    if (display->count < 6) {
        count = 6;
    }
    textList.unk12 = (s16) count;
    textList.unk14 = data_0213566c;
    textList.unk18 = display->screenFlags | 2;
    textList.unk1A = 1;
    textList.unk1C = 0;
    textList.unk20 = display->compareImages;
    textList.unk24 = params->window;
    for (i = 0; i < TEXT_LIST_ROWS; i++) {
        textList.unk25[i] = 0;
    }
    display->textList2 = createTextList(&textList);
}

/* Closes the bag display's text lists and empties it. */
void closeBagDisplay(s16 index) {
    struct BagDisplay *display = &BAG_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    closeTextList(display->textList);
    closeTextList(display->textList2);
    memset(display, 0, sizeof(struct BagDisplay));
}

/* Frees the bag display's sprites. */
void freeBagDisplaySprites(s16 index) {
    struct BagDisplay *display = &BAG_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 6; i++) {
            freeSubSprite(display->sprites[i]);
            freeSubSprite(display->sprites2[i]);
        }
    } else {
        for (i = 0; i < 6; i++) {
            freeMainSprite(display->sprites[i]);
            freeMainSprite(display->sprites2[i]);
        }
    }
}

/* Relists the bag's items and has the display drawn again. */
void relistBagDisplayItems(s16 index, s32 mode, s16 value) {
    /* match depends on declaration order: count before display gives the
     * original's registers. */
    s32 i;
    s32 count;
    struct BagDisplayLayout *display = (struct BagDisplayLayout *) &BAG_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    /* match depends on the original's three separate cases: each relists the
     * bag's items through listConsumableItemIds. */
    switch (mode) {
        case 0:
            display->count = listConsumableItemIds(display->items, ITEM_STOCK);
            break;
        case 1:
            display->count = listConsumableItemIds(display->items, ITEM_STOCK);
            break;
        case 2:
            display->count = listConsumableItemIds(display->items, ITEM_STOCK);
            break;
    }
    display->scroll = value;
    count           = 6;
    i               = 0;
    if (display->count < count) {
        count = display->count;
    }
    for (; i < count; i++) {
        display->rowTexts[i]   = formatItemStockCount((s16) display->items[display->scroll + i]);
        display->rowIndices[i] = i;
    }
}

/* The bag display's unk324, NULL if it is not in use. */
u8 *getBagDisplayItems(s16 index) {
    struct BagDisplay *display = &BAG_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        return display->unk324;
    }
    return NULL;
}

/* Redraws the bag display: places its sprites, then, when it changed, redraws
 * its rows or its picture. */
void redrawBagDisplay(void) {
    /* match depends on declaration order: count and window before display give
     * the original's registers. */
    s32 count;
    struct Window *window;
    struct BagDisplayLayout *display = (struct BagDisplayLayout *) &BAG_DISPLAY[0];
    struct Sprite *sprite;
    struct WindowImage *image;
    struct ItemRecordFlags *record;
    u16 *color;
    u16 *text;
    s32 width;
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    count = 6;
    if (display->count < count) {
        count = display->count;
    }
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 0x14) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                sprite = getMainSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 2) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
                sprite = getMainSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (display->x + 0x14) * TILE_SIZE;
                    sprite->y = (display->y + 1 + i * 2) * TILE_SIZE;
                }
            }
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                sprite = getSubSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
                sprite = getSubSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 0x14)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        } else {
            for (i = 0; i < count; i++) {
                sprite = getMainSprite(display->sprites[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 2)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
                sprite = getMainSprite(display->sprites2[i]);
                if (sprite != NULL) {
                    sprite->x = (window->x + (display->x + 0x14)) * TILE_SIZE;
                    sprite->y = (window->y + (display->y + 1 + i * 2)) * TILE_SIZE;
                }
            }
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    for (i = 0; i < count; i++) {
        record = (struct ItemRecordFlags *) getConsumableItemData(display->items[display->scroll + i]);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            color = getSubPaletteColor((s16) (display->rowPalettes[i] * 0x10 + 0x900));
            MIi_CpuCopy16(getSubPaletteBase((s16) (display->rowPalettes[i] * 0x10 + 0x900)), color, 0x20);
            colorCompareRows((u8) record->cool, (u8) record->row0, (u8) record->row1, (u8) record->row2, (u8) record->row3,
                             (u8) record->row4, display->rowPalettes[i], 1);
        } else {
            color = getMainPaletteColor((s16) (display->rowPalettes[i] * 0x10 + 0x900));
            MIi_CpuCopy16(getMainPaletteBase((s16) (display->rowPalettes[i] * 0x10 + 0x900)), color, 0x20);
            colorCompareRows((u8) record->cool, (u8) record->row0, (u8) record->row1, (u8) record->row2, (u8) record->row3,
                             (u8) record->row4, display->rowPalettes[i], 0);
        }
    }
    fillWindowMap24(display->window, display->x, display->y, 0x12, 0xC, 0);
    if (count > 0) {
        setTextListPos(display->textList, display->scroll);
        redrawTextList(display->textList);
        redrawTextList(display->textList2);
        return;
    }
    setTextFlag80();
    if (display->image.width != 0 && display->image.height != 0) {
        freeWindowImage(&display->image);
        memset(&display->image, 0, sizeof(struct WindowImage));
    }
    text          = getMenuHelpText(0x16);
    width         = findTextTerminator(text);
    image         = &display->image;
    image->bg     = display->imageBg;
    image->tiles  = display->imageTiles + 1;
    image->file   = 2;
    image->width  = width;
    image->height = 2;
    image->pixels = allocVramTransferData(width * 0x40);
    image->map    = allocVramTransferData(width * 4);
    image->flags  = display->screenFlags;
    initTextCanvas(image);
    printTextToCanvas(image, text, 0, 0x270F);
    drawWindowPictureBg2(image, (s16) ((window->width - width) / 2), 5, display->window);
    clearTextFlag80();
}

/* Opens the item name display of an item in a window. */
void openItemNameDisplay(s16 index, struct Params0204f9d8 *params) {
    struct ItemNameDisplayLayout *display = (struct ItemNameDisplayLayout *) &ITEM_NAME_DISPLAY[index];
    struct Window *window;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->item        = params->item;
    display->window      = params->window;
    display->flags       = PANEL_IN_USE | PANEL_CHANGED;
    display->x           = params->x;
    display->y           = params->y;
    display->palette     = params->palette;
    display->imageBg     = params->imageBg;
    display->imageTiles  = params->imageTiles;
    display->imageFile   = params->imageFile;
    display->screenFlags = params->screenFlags;
    display->unk16       = 0x98;
    memset(&display->images[0], 0, sizeof(struct WindowImage));
    memset(&display->images[1], 0, sizeof(struct WindowImage));
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3D2, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                              (s16) ((window->y + (display->y + 1)) * TILE_SIZE), display->palette, 0);
            setSubSpriteAnim(display->sprite, 1, -1);
        } else {
            display->sprite = createMainSprite(0x3D2, (s16) ((window->x + (display->x + 1)) * TILE_SIZE),
                                               (s16) ((window->y + (display->y + 1)) * TILE_SIZE), display->palette, 0);
            setMainSpriteAnim(display->sprite, 1, -1);
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            display->sprite = createSubSprite(0x3D2, (s16) ((display->x + 1) * TILE_SIZE),
                                              (s16) ((display->y + 1) * TILE_SIZE), display->palette, 0);
            setSubSpriteAnim(display->sprite, 1, -1);
        } else {
            display->sprite = createMainSprite(0x3D2, (s16) ((display->x + 1) * TILE_SIZE),
                                               (s16) ((display->y + 1) * TILE_SIZE), display->palette, 0);
            setMainSpriteAnim(display->sprite, 1, -1);
        }
    }
}

/* Frees the item name display's images and empties it. */
void closeItemNameDisplay(s16 index) {
    struct ItemNameDisplay *display = &ITEM_NAME_DISPLAY[index];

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
    memset(display, 0, sizeof(struct ItemNameDisplay));
}

/* Frees the item name display's sprite. */
void freeItemNameDisplaySprite(s16 index) {
    struct ItemNameDisplay *display = &ITEM_NAME_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        freeSubSprite(display->sprite);
    } else {
        freeMainSprite(display->sprite);
    }
}

/* Sets the item name display's unk6 and has it drawn again. */
void setItemNameDisplayItem(s16 index, u16 value) {
    struct ItemNameDisplay *display = &ITEM_NAME_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        display->flags |= PANEL_CHANGED;
        display->unk6 = value;
    }
}

/* Redraws the item name display: places its sprite, then, when it changed,
 * redraws its two images. */
void redrawItemNameDisplay(void) {
    struct ItemNameDisplayLayout *display = (struct ItemNameDisplayLayout *) &ITEM_NAME_DISPLAY[0];
    struct Window *window;
    struct Sprite *sprite;
    struct WindowImage *image;
    u16 *text;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->window == 0xFF) {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (display->x + 1) * TILE_SIZE;
            sprite->y = (display->y + 1) * TILE_SIZE;
        }
    } else {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            sprite = getSubSprite(display->sprite);
        } else {
            sprite = getMainSprite(display->sprite);
        }
        if (sprite != NULL) {
            sprite->x = (window->x + (display->x + 1)) * TILE_SIZE;
            sprite->y = (window->y + (display->y + 1)) * TILE_SIZE;
        }
    }
    if (!(display->flags & PANEL_CHANGED)) {
        return;
    }
    display->flags &= ~PANEL_CHANGED;
    fillWindowMap24(display->window, 0, 0, window->width, window->height, 0);
    setTextFlag80();
    if (display->images[0].width != 0 && display->images[0].height != 0) {
        freeWindowImage(&display->images[0]);
        memset(&display->images[0], 0, sizeof(struct WindowImage));
    }
    text = getItemName((s16) display->item);
    if (text != NULL) {
        image         = &display->images[0];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 1;
        image->file   = display->imageFile;
        image->width  = 0xB;
        image->height = 2;
        image->pixels = allocVramTransferData(0x2C0);
        image->map    = allocVramTransferData(0x2C);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 3), (s16) (display->y + 1), display->window);
    }
    if (display->images[1].width != 0 && display->images[1].height != 0) {
        freeWindowImage(&display->images[1]);
        memset(&display->images[1], 0, sizeof(struct WindowImage));
    }
    text = getItemHelp((s16) display->item);
    if (text != NULL) {
        image         = &display->images[1];
        image->bg     = display->imageBg;
        image->tiles  = display->imageTiles + 0x17;
        image->file   = display->imageFile;
        image->width  = 0xD;
        image->height = 0xA;
        image->pixels = allocVramTransferData(0x1040);
        image->map    = allocVramTransferData(0x104);
        image->flags  = display->screenFlags;
        initTextCanvas(image);
        printTextToCanvas(image, text, 0, 0x270F);
        drawWindowPictureBg2(image, (s16) (display->x + 1), (s16) (display->y + 4), display->window);
    }
    clearTextFlag80();
}

/* Opens the key item display in a window. */
void openKeyItemDisplay(s16 index, struct Params0204f200 *params) {
    /* match depends on declaration order: count and display before window give
     * the original's registers. */
    s32 count;
    s32 i;
    struct KeyItemDisplayLayout *display = (struct KeyItemDisplayLayout *) &KEY_ITEM_DISPLAY[index];
    struct TextListParams textList;
    struct Window *window;

    if (display->flags & PANEL_IN_USE) {
        return;
    }
    display->window        = params->window;
    display->flags         = PANEL_IN_USE | PANEL_CHANGED;
    display->x             = params->x;
    display->y             = params->y;
    display->spritePalette = params->spritePalette;
    display->imageBg       = params->imageBg;
    display->imageTiles    = params->imageTiles;
    display->unk4C         = params->unkE;
    display->screenFlags   = params->screenFlags;
    display->unk50         = 0x84;
    display->unk52         = params->unk12;
    for (i = 0; i < ITEM_ID_END - ITEM_ID_KEY_ITEMS; i++) {
        display->texts[i] = getItemName((s16) (ITEM_ID_KEY_ITEMS + i));
    }
    display->count = listKeyItemIds(display->list, KEY_ITEMS);
    count          = 6;
    if (display->count < count) {
        count = display->count;
    }
    if (display->window != 0xFF) {
        window = getWindow(display->window);
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                display->sprites[i] =
                    createSubSprite(0x3D2, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                                    (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->spritePalette, 0);
                setSubSpriteAnim(display->sprites[i], 1, -1);
            }
        } else {
            for (i = 0; i < count; i++) {
                display->sprites[i] =
                    createMainSprite(0x3D2, (s16) ((window->x + (display->x + 2)) * TILE_SIZE),
                                     (s16) ((window->y + (display->y + 1 + i * 2)) * TILE_SIZE), display->spritePalette, 0);
                setMainSpriteAnim(display->sprites[i], 1, -1);
            }
        }
    } else {
        if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
            for (i = 0; i < count; i++) {
                display->sprites[i] = createSubSprite(0x3D2, (s16) ((display->x + 2) * TILE_SIZE),
                                                      (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->spritePalette, 0);
                setSubSpriteAnim(display->sprites[i], 1, -1);
            }
        } else {
            /* match depends on the original calling createSubSprite here and
             * then animating it as a main sprite. */
            for (i = 0; i < count; i++) {
                display->sprites[i] = createSubSprite(0x3D2, (s16) ((display->x + 2) * TILE_SIZE),
                                                      (s16) ((display->y + 1 + i * 2) * TILE_SIZE), display->spritePalette, 0);
                setMainSpriteAnim(display->sprites[i], 1, -1);
            }
        }
    }
    textList.unk0  = display->texts;
    textList.unk4  = display->list;
    textList.unk8  = (u8) display->imageBg;
    textList.unk9  = 0xB;
    textList.unkA  = display->imageTiles;
    textList.unkC  = display->unk4C;
    textList.unkE  = -1;
    textList.unk10 = (s16) count;
    textList.unk12 = 0x32;
    textList.unk14 = data_021356cc;
    textList.unk18 = display->screenFlags;
    textList.unk1A = 1;
    textList.unk1C = display->unk52;
    textList.unk20 = display->images;
    textList.unk24 = params->window;
    for (i = 0; i < TEXT_LIST_ROWS; i++) {
        textList.unk25[i] = 0;
    }
    display->textList = createTextList(&textList);
}

/* Closes the key item display's text list and empties it. */
void closeKeyItemDisplay(s16 index) {
    struct KeyItemDisplay *display = &KEY_ITEM_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    closeTextList(display->textList);
    memset(display, 0, sizeof(struct KeyItemDisplay));
}

/* Frees the key item display's sprites. */
void freeKeyItemDisplaySprites(s16 index) {
    struct KeyItemDisplay *display = &KEY_ITEM_DISPLAY[index];
    s32 i;

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    if (display->screenFlags & PANEL_ON_SUB_SCREEN) {
        for (i = 0; i < 6; i++) {
            freeSubSprite(display->sprites[i]);
        }
    } else {
        for (i = 0; i < 6; i++) {
            freeMainSprite(display->sprites[i]);
        }
    }
}

/* Lists the key items again (listKeyItemIds) and has the display drawn again.
 * Both modes do the same. */
void refreshKeyItemDisplay(s16 index, s32 mode, s16 value) {
    struct KeyItemDisplay *display = &KEY_ITEM_DISPLAY[index];

    if (!(display->flags & PANEL_IN_USE)) {
        return;
    }
    display->flags |= PANEL_CHANGED;
    switch (mode) {
        case 0:
            display->count = listKeyItemIds(display->list, &KEY_ITEMS);
            break;
        case 1:
            display->count = listKeyItemIds(display->list, &KEY_ITEMS);
            break;
    }
    display->unk52 = value;
}

/* The key item display's list, NULL if it is not in use. */
u8 *getKeyItemDisplayList(s16 index) {
    struct KeyItemDisplay *display = &KEY_ITEM_DISPLAY[index];

    if (display->flags & PANEL_IN_USE) {
        return display->list;
    }
    return NULL;
}
