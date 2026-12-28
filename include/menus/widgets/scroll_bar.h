#ifndef MENUS_WIDGETS_SCROLL_BAR_H
#define MENUS_WIDGETS_SCROLL_BAR_H

#include "engine/data.h"
#include "types.h"

extern s32 SCROLL_BAR_IDS[8]; /* the scroll bars' task ids, -1 for none */

/* The opening of the field menu, and the scroll bars (8 slots of tasks). */

#define FIELD_MENU_TASK_PRIORITY 0x11A
#define FIELD_MENU_UNK20_SIZE 0xE

#define SCROLL_BAR_COUNT 8
#define SCROLL_BAR_TASK_PRIORITY 0x11C

/* A scroll bar's states. */
#define SCROLL_BAR_ACTIVE 0
#define SCROLL_BAR_PAUSED 1
#define SCROLL_BAR_RESUMED 2 /* active from its next frame */

/* A scroll bar's task (tickScrollBar), created by createScrollBar. */
struct ScrollBarTask {
    /* 0x00 */ struct Task task;
    /* 0x1C */ s32 id;
    /* 0x20 */ u16 state;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 position;
    /* 0x28 */ s16 unk28[7];
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ struct Sprite *sprite;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ void (*callback)(struct ScrollBarTask *task);
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 unk45;
};

/* The parameters of a scroll bar: its position and range (the count less the
 * rows shown), the rectangle it responds to, its sprite and the sprite's
 * offset from the rectangle's position. */
struct ScrollBarParams {
    /* 0x00 */ s16 value;
    /* 0x02 */ s16 rows;
    /* 0x04 */ s16 count;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ s16 width;
    /* 0x0C */ s16 height;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ u32 sprite;
    /* 0x14 */ s16 spriteX;
    /* 0x16 */ s16 spriteY;
};

s32 isFieldMenuOpen(void);
void openFieldMenu(void);
s16 getScrollBarPos(s32 id);
void resumeScrollBar(s32 id);
void pauseScrollBar(s32 id);
void reopenFieldMenu(void);
void setScrollBarPos(s32 id, s16 position);
void updateScrollBar(struct ScrollBarTask *task, s16 touchX, s16 touchY);
void tickScrollBar(void);
s32 createScrollBar(void (*callback)(struct ScrollBarTask *), void *params);
void initScrollBars(void);
struct ScrollBarTask *findScrollBar(s32 id);
void closeScrollBar(s32 id);
void startFieldMenuTask(void);
void **collectSpeciesShortNames(void);
s16 *buildSpeciesNamePlaces(void **names);

#endif /* MENUS_WIDGETS_SCROLL_BAR_H */
