#ifndef MENUS_WIDGETS_ITEM_MENU_PANEL_H
#define MENUS_WIDGETS_ITEM_MENU_PANEL_H

/* The item panels of ov006's item menu (struct ItemMenuPanel), and the
 * drawing of the key items' display (redrawKeyItemDisplay). */

#include "engine/data.h"
#include "types.h"

extern struct ItemMenuPanel ITEM_MENU_PANELS[PANEL_COUNT];

struct Params0204e910 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ struct Digimon *digimon;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 screenFlags;
};

/* struct ItemMenuPanel's fields beyond the ones named in engine/data.h. */
struct ItemMenuPanelView {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprite;
    /* 0x010 */ u16 palette;
    /* 0x012 */ s16 unk12;
    /* 0x014 */ s32 sprite2;
    /* 0x018 */ u16 iconPalette;
    /* 0x01A */ u16 numberPalette;
    /* 0x01C */ s16 numberX;
    /* 0x01E */ s16 numberY;
    /* 0x020 */ u16 screenFlags;
    /* 0x022 */ s16 unk22;
    /* 0x024 */ struct WindowImage images[3];
    /* 0x09C */ struct NumberSprite numbers[2];
};

/* struct KeyItemDisplay's fields beyond the ones named in engine/data.h: its
 * image and the image parameters it is drawn with. */
struct KeyItemDisplayView {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ s16 count;
    /* 0x008 */ s32 sprites[6];
    /* 0x020 */ u8 unk20[0x28];
    /* 0x048 */ s16 imageBg;
    /* 0x04A */ s16 imageTiles;
    /* 0x04C */ u8 unk4C[2];
    /* 0x04E */ u16 screenFlags;
    /* 0x050 */ u8 unk50[2];
    /* 0x052 */ s16 unk52;
    /* 0x054 */ u8 unk54[0x1E0];
    /* 0x234 */ struct WindowImage image;
    /* 0x25C */ u8 unk25C[0x118];
    /* 0x374 */ u8 list[0x8C];
    /* 0x400 */ s32 textList;
};

void redrawKeyItemDisplay(void);
void openItemMenuPanel(s16 index, struct Params0204e910 *params);
void closeItemMenuPanel(s16 index);
void freeItemMenuPanelSprites(s16 index);
void updateItemMenuPanel(s16 index, struct Digimon *digimon);

#endif /* MENUS_WIDGETS_ITEM_MENU_PANEL_H */
