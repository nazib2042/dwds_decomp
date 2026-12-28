#ifndef MENUS_WIDGETS_STATUS_WINDOW_H
#define MENUS_WIDGETS_STATUS_WINDOW_H

/* The status windows (struct StatusWindow): a Digimon's status, drawn by
 * drawStatusWindow. */

#include "engine/data.h"
#include "types.h"

extern struct StatusWindow STATUS_WINDOWS[STATUS_WINDOW_COUNT];

/* struct StatusWindow's fields beyond the ones named in engine/data.h. */
struct StatusWindowView {
    /* 0x000 */ u8 window;
    /* 0x001 */ u8 flags;
    /* 0x002 */ s16 x;
    /* 0x004 */ s16 y;
    /* 0x006 */ s16 unk6;
    /* 0x008 */ s16 unk8;
    /* 0x00A */ u8 unkA[2];
    /* 0x00C */ struct Digimon *digimon;
    /* 0x010 */ s32 sprites[3];
    /* 0x01C */ s16 unk1C;
    /* 0x01E */ s16 unk1E;
    /* 0x020 */ u16 unk20;
    /* 0x022 */ u16 unk22;
    /* 0x024 */ s16 unk24;
    /* 0x026 */ u16 values[5];
    /* 0x030 */ s16 unk30;
    /* 0x032 */ s16 unk32;
    /* 0x034 */ u16 unk34;
    /* 0x036 */ u16 screenFlags;
    /* 0x038 */ s16 unk38;
    /* 0x03A */ u8 unk3A[2];
    /* 0x03C */ struct NumberSprite numbers[2];
    /* 0x184 */ struct WindowImage images[9];
    /* 0x2EC */ u8 unk2EC;
    /* 0x2ED */ u8 unk2ED[3];
};

void drawStatusWindow(s16 index, struct StatusParams *params);
s32 getStatusWindowTileCount(void);
void closeStatusWindow(s16 index);
void freeStatusWindowSprites(s16 index);
void updateStatusWindow(s16 index, struct Digimon *digimon);

#endif /* MENUS_WIDGETS_STATUS_WINDOW_H */
