#ifndef MENUS_FIELD_MENU_PANEL_H
#define MENUS_FIELD_MENU_PANEL_H

#include "engine/data.h"
#include "types.h"

extern struct Panel PANELS[PANEL_COUNT];

/* The panels of menus/field_menu/panel.c's: 10 by 4 tile areas of a window with two
 * images and a sprite, and the party panels of redrawPartyPanels. */

#define PANEL_WIDTH 10 /* in tiles */
#define PANEL_HEIGHT 4

/* What openPanel opens a panel with. */
struct Params02048eb4 {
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

/* struct Panel's fields beyond the ones named in engine/data.h. */
struct PanelView {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprite;
    /* 0x010 */ u16 palette;
    /* 0x012 */ u16 numberPalette;
    /* 0x014 */ u16 priority;
    /* 0x016 */ s16 bg;
    /* 0x018 */ s16 tiles;
    /* 0x01A */ u16 screenFlags;
    /* 0x01C */ s16 unk1C;
    /* 0x01E */ u8 unk1E[2];
    /* 0x020 */ struct WindowImage images[2];
    /* 0x070 */ struct NumberSprite number;
};

/* struct PartyPanel's fields beyond the ones named in engine/data.h, as
 * redrawPartyPanels uses them. */
struct PartyPanelView {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ u8 unk6[2];
    /* 0x008 */ struct Digimon *digimon;
    /* 0x00C */ s32 sprite;
    /* 0x010 */ u8 unk10[4];
    /* 0x014 */ s32 sprite2;
    /* 0x018 */ u8 unk18[4];
    /* 0x01C */ s32 sprite1;
    /* 0x020 */ u8 unk20[6];
    /* 0x026 */ s16 bg;
    /* 0x028 */ s16 tiles;
    /* 0x02A */ u16 screenFlags;
    /* 0x02C */ u8 unk2C[4];
    /* 0x030 */ struct WindowImage images[4];
    /* 0x0D0 */ struct NumberSprite numbers[2];
};

void redrawPartyPanels(void);
void openPanel(s32 index, struct Params02048eb4 *params);
void closePanel(s16 index);
void freePanelSprite(s16 index);
void redrawPanels(void);

#endif /* MENUS_FIELD_MENU_PANEL_H */
