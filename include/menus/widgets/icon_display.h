#ifndef MENUS_WIDGETS_ICON_DISPLAY_H
#define MENUS_WIDGETS_ICON_DISPLAY_H

#include "engine/data.h"
#include "types.h"

extern struct IconDisplay ICON_DISPLAY;

/* The icon display of ov006's item menu (struct IconDisplay), and the drawing
 * of the item icons' display (redrawItemMenuPanels). */

/* struct IconDisplay's fields beyond the ones named in engine/data.h. */
struct IconDisplayView {
    /* 0x00 */ u8 window;
    /* 0x01 */ u8 flags;
    /* 0x02 */ s16 x;
    /* 0x04 */ s16 y;
    /* 0x06 */ u8 unk6[2];
    /* 0x08 */ s32 sprite;
    /* 0x0C */ u16 palette;
    /* 0x0E */ s16 count;
    /* 0x10 */ s16 bg;
    /* 0x12 */ s16 tiles;
    /* 0x14 */ u16 screenFlags;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 *text;
    /* 0x1C */ struct WindowImage images[2];
};

void redrawItemMenuPanels(void);
void openIconDisplay(u8 window, s16 bg, s16 y, u16 screenFlags, s16 tiles, u16 spriteKind, u16 palette, u16 *text, s16 count);
void setIconDisplayText(u16 *text, s16 count);
void placeIconDisplaySprite(void);
void closeIconDisplay(void);

#endif /* MENUS_WIDGETS_ICON_DISPLAY_H */
