#ifndef FARM_GOODS_PANEL_H
#define FARM_GOODS_PANEL_H

/* The goods panel: the window that shows goods, its texts, and the goods
 * list's sorting. */

#include "engine/data.h"
#include "types.h"

extern s32 data_021e5cb8;
extern struct BgGraphics data_021e5cd8;
extern struct Rect data_ov005_022a1bb4;
extern s16 data_ov005_022a1bdc[4][3];
extern u16 data_ov005_022a1bf4[33];
extern const u16 data_ov005_022951bc[90];

struct Window;

#ifdef GOODS_PANEL_SOURCE
struct ButtonGroup;
struct GoodsPanel;

void func_ov005_0228d164(void);
void func_ov005_0228cedc(struct GoodsPanel *panel, s32 goodsId, u8 window);
void func_ov005_0228cd0c(s32 goodsId, u8 window);
void func_ov005_0228cb98(s32 goodsId, u8 window);
void func_ov005_0228ca20(s32 goodsId, u8 window);
void func_ov005_0228c994(u16 flags, struct Window *window);
void func_ov005_0228c950(u16 flags, struct Window *window);
void func_ov005_0228c7f0(void);
void func_ov005_0228c7c4(u16 *sprite);
void func_ov005_0228c798(u16 *sprite);
void func_ov005_0228c1c0(s16 touched, s16 selected, struct ButtonGroup *group);
void func_ov005_0228bb40(s32 mode, s32 count, s8 *order);
void func_ov005_0228b650(u8 window, s32 sort, s32 scroll, s32 count, s8 *order, u16 *sprites, u16 unk7, u16 unk8, u16 unk9);
void func_ov005_0228b19c(void);
void func_ov005_0228b060(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov005_0228afd8(u16 flags, struct Window *window);
void func_ov005_0228ae74(s8 slot);
void func_ov005_0228ad10(s8 slot);
void func_ov005_0228accc(void);
void func_ov005_0228ac88(void);
void func_ov005_0228ab04(s8 slot);
void func_ov005_0228a980(s8 slot);
void func_ov005_0228a91c(void);
void func_ov005_0228a8b8(void);
void func_ov005_0228a54c(u16 cursor, u16 cursor2, s8 gfxSlot, s8 gfxSlot2);
void func_ov005_0228a288(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov005_02289fd4(s16 touched, s16 cursor, struct ButtonGroup *group);
void func_ov005_02289f1c(void);
void func_ov005_02289df4(s32 row, u8 window);
void func_ov005_02289cd8(void);
void func_ov005_02289b80(void);
void func_ov005_02289b28(void);
void func_ov005_02289a78(void);
void func_ov005_02289a34(void);
void openFarmStatusBySlot(s32 slot, s8 gfxSlot);
void func_ov005_022899cc(s32 slot, s8 gfxSlot);
void openFarmStatusById(s32 farm, s8 gfxSlot);
void func_ov005_02289964(s32 value, s8 gfxSlot);
void openFarmStatus(s32 flags, s32 id, s8 gfxSlot, s32 palette, s32 unk);
void drawFarmStatusBySlot(s32 slot);
void drawFarmStatus(s32 id);
void func_ov005_022890f0(void);
void func_ov005_02289044(s32 index, s8 gfxSlot);
void func_ov005_02289004(u16 flags, struct Window *window);
void sortGoodsList(void);
void toggleGoodsPanelText(void);
void setGoodsPanelGoods(s32 goodsId);
#else
s32 openFarmStatus();
void func_ov005_02289964(s32 value, s8 gfxSlot);
void openFarmStatusById(s32 farm, s8 gfxSlot);
void func_ov005_02289a78(void);
void func_ov005_02289b28(void);
void func_ov005_02289b80(void);
void func_ov005_02289f1c(void);
void func_ov005_0228a54c(u16 cursor, u16 cursor2, s8 gfxSlot, s8 gfxSlot2);
void func_ov005_0228a980(s8 slot);
s32 func_ov005_0228ad10();
void func_ov005_0228b19c(void);
void sortGoodsList(void);
void toggleGoodsPanelText(void);
void setGoodsPanelGoods(s32 goodsId);
s32 func_ov005_022890f0();
s32 func_ov005_0228a8b8();
s32 drawFarmStatus();
void drawFarmStatusBySlot(); /* (s32 slot): func_020d06a8 calls it without */
s32 func_ov005_0228bb40();
void func_ov005_0228ab04(s8 slot);
void func_ov005_0228ae74(s8 slot);
void func_ov005_022899cc(s32 slot, s8 gfxSlot);
void openFarmStatusBySlot(s32 slot, s8 gfxSlot);
void func_ov005_02289a34(void);
void func_ov005_0228afd8(u16 flags, struct Window *window);
void func_ov005_0228c798(u16 *sprite);
void func_ov005_0228c7c4(u16 *sprite);
void func_ov005_02289004(u16 flags, struct Window *window);
void func_ov005_0228ac88(void);
void func_ov005_0228accc(void);
void func_ov005_0228c7f0();
void func_ov005_0228c950(u16 flags, struct Window *window);
void func_ov005_02289044(s32 index, s8 gfxSlot);
void func_ov005_0228d164();
#endif

extern struct WindowImage data_ov005_022a1e00;
extern u8 data_021e5c84;  /* the window of the farm tabs (struct FarmTabs) */

#endif /* FARM_GOODS_PANEL_H */
