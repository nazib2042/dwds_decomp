#ifndef ENGINE_TEXT_WINDOW_TEXT_H
#define ENGINE_TEXT_WINDOW_TEXT_H

/* Text boxes: a window with a text drawn as sprites and three sprites, a task
 * of their own (runSubTextBoxTask, runMainTextBoxTask, runMarkerTextBoxTask). */

#include "engine/data.h"
#include "types.h"

struct TextBox {
    struct Task task;
    /* 0x1C */ s32 state;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s8 gfxSlot;
    /* 0x25 */ u8 window;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ s16 unk2A;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ u16 sprites[3]; /* 0xFFFF for none */
    /* 0x38 */ s32 spriteText; /* a struct SpriteText's task id, or 0 */
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
};

void drawWindowText(u8 window, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u16 font, u16 flags);
void fillTiles(void *tiles, s32 color, s32 count);
void drawWindowTextBg2(u8 window, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u8 palette, u8 color, u16 font,
                       u16 flags);
void runSubTextBoxTask(void);
void drawWindowTextBg3(u8 window, s16 x, s16 y, s32 width, s16 height, void *text, u16 tiles, u8 palette, u8 color, u16 font,
                       u16 flags);
void clearTextCanvas(void *picture);
void initTextCanvas(void *picture);
void closeMainTextBox(void);

#endif /* ENGINE_TEXT_WINDOW_TEXT_H */
