#ifndef FIELD_MAP_MAP_FILES_H
#define FIELD_MAP_MAP_FILES_H

/* A map's files from /dat/map/: its .a file and its rectangles. */

#include "field/map/data.h"
#include "types.h"

struct Actor;

void func_ov000_022018e4(struct Actor *actor);
void func_ov000_02201bc4(struct Actor *actor);
void func_ov000_021fe598(u16 map);
void func_ov000_021feb6c(u16 map);
void func_ov000_0220130c(u16 map);
void func_ov000_0220140c(u16 map);
void func_ov000_02201594(s16 index);
void func_ov000_0220168c(void);
void func_ov000_022016ac(void);
void func_ov000_022016c0(void);
void func_ov000_022016e0(void);
void func_ov000_02201e40(void);
void func_ov000_02201f00(void);
u16 *func_ov000_0220150c(void);
u16 *func_ov000_02201524(void);
void func_ov000_022011cc(s32 *rect, s32 *pos, struct Actor *actor);
void func_ov000_0220126c(s32 *rect, s32 *pos, struct Actor *actor);
void restoreSubMapRects(void);
void saveSubMapRects(void);
void getSubMapRect(s32 index, s16 *left, s16 *top, s16 *right, s16 *bottom, u16 *value);
void getMainMapRect(s32 index, s16 *left, s16 *top, s16 *right, s16 *bottom, u16 *value);
void setSubMapRect(s32 index, s16 left, s16 top, s16 right, s16 bottom, u16 value);
void func_ov000_02201fc0(s32 map);
void func_ov000_02202048(s32 map);

extern u8 data_ov000_0220d950;
extern u8 data_ov000_0220d954;
extern u16 data_ov000_0220d958;
extern u16 data_ov000_0220d95c;
extern u16 SUB_MAP_CHARACTER_SLOTS[16];
extern struct MapRect SUB_MAP_RECTS[32];
extern struct MapGraphics *data_ov000_0220d960;
extern struct MapGraphics *data_ov000_0220d964;
extern u16 data_ov000_0220d968[16];
extern struct MapRect MAIN_MAP_RECTS[32];
extern char *const data_ov000_02203468[204][8];
extern const u16 data_ov000_02204de8[];
extern char *data_ov000_02209ba0[204];
extern const struct MapFileNames *data_ov000_02209ed0[204];
extern const struct MapFileNames *data_ov000_0220a200[204];
extern const struct MapFileNames *data_ov000_0220a530[204];
extern char *data_ov000_0220a860[204];
extern char data_ov000_0220ab90[];
extern char data_ov000_0220ab9c[];
extern char data_ov000_0220aba8[];
extern char data_ov000_0220abb4[];

#endif /* FIELD_MAP_MAP_FILES_H */
