#ifndef MENUS_WIDGETS_ITEM_MENU_PANEL_H
#define MENUS_WIDGETS_ITEM_MENU_PANEL_H

#include "types.h"

/* The item panels of ov006's item menu (struct ItemMenuPanel), and the
 * drawing of the key items' display (func_0204ed70). */

struct Params0204e910 {
    /* 0x00 */ u8 window;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x08 */ void *digimon;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ s16 unk12;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ u16 screenFlags;
};

s32 func_0204ed70();
void func_0204e910(s16 index, struct Params0204e910 *params);
void freeItemMenuPanelSprites(s16 index);
void closeItemMenuPanel(s16 index);

#endif /* MENUS_WIDGETS_ITEM_MENU_PANEL_H */
