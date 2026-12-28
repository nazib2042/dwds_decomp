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

void tickGoodsPanelTask(void);
void updateGoodsPanelActors(struct GoodsPanel *panel, s32 goodsId, u8 window);
void drawGoodsPanelInfo(s32 goodsId, u8 window);
void drawGoodsPanelInfoAlt(s32 goodsId, u8 window);
void drawGoodsPanelName(s32 goodsId, u8 window);
void onGoodsPanelActorWindowMove(u16 flags, struct Window *window);
void onGoodsPanelNameWindowMove(u16 flags, struct Window *window);
void closeGoodsPanel(void);
void freeMainSpriteSlot(u16 *sprite);
void freeSubSpriteSlot(u16 *sprite);
void onGoodsListButton(s16 touched, s16 selected, struct ButtonGroup *group);
void sortGoodsEntries(s32 mode, s32 count, s8 *order);
void drawGoodsListRows(u8 window, s32 sort, s32 scroll, s32 count, s8 *order, u16 *sprites, u16 unk7, u16 unk8, u16 unk9);
void tickFarmGoodsRemovalTask(void);
void onGoodsPlacingButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void onGoodsPlacingWindowMove(u16 flags, struct Window *window);
void createFarmDigimonMainActors(s8 slot);
void createFarmDigimonSubActors(s8 slot);
void freeFarmDigimonMainActors(void);
void freeFarmDigimonSubActors(void);
void createGoodsMainActors(s8 slot);
void createGoodsSubActors(s8 slot);
void freeGoodsMainActors(void);
void freeGoodsSubActors(void);
void setupGoodsPanel(u16 cursor, u16 cursor2, s8 gfxSlot, s8 gfxSlot2);
void onGoodsPanelLeftButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void onGoodsPanelRightButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void freeGoodsPanelUi(void);
void drawGoodsTypeRows(s32 row, u8 window);
void tickGoodsPanelCloseTask(void);
void initFarmScreenFonts(void);
void releaseFarmScreenGraphics(void);
void loadFarmMapBackground(void);
void freeFarmMapBackground(void);
void openFarmStatusBySlot(s32 slot, s8 gfxSlot);
void openFarmStatusBySlotMode1(s32 slot, s8 gfxSlot);
void openFarmStatusById(s32 farm, s8 gfxSlot);
void openTempFarmStatus(s32 value, s8 gfxSlot);
void openFarmStatus(s32 flags, s32 id, s8 gfxSlot, s32 palette, s32 unk);
void drawFarmStatusBySlot(s32 slot);
void drawFarmStatus(s32 id);
void closeFarmStatusWindow(void);
void openFarmEventInfo(s32 index, s8 gfxSlot);
void onFarmEventInfoWindowMove(u16 flags, struct Window *window);
void sortGoodsList(void);
void toggleGoodsPanelText(void);
void setGoodsPanelGoods(s32 goodsId);
#else
s32 openFarmStatus();
void openTempFarmStatus(s32 value, s8 gfxSlot);
void openFarmStatusById(s32 farm, s8 gfxSlot);
void loadFarmMapBackground(void);
void releaseFarmScreenGraphics(void);
void initFarmScreenFonts(void);
void freeGoodsPanelUi(void);
void setupGoodsPanel(u16 cursor, u16 cursor2, s8 gfxSlot, s8 gfxSlot2);
void createGoodsSubActors(s8 slot);
s32 createFarmDigimonSubActors();
void tickFarmGoodsRemovalTask(void);
void sortGoodsList(void);
void toggleGoodsPanelText(void);
void setGoodsPanelGoods(s32 goodsId);
s32 closeFarmStatusWindow();
s32 freeGoodsSubActors();
s32 drawFarmStatus();
void drawFarmStatusBySlot(); /* (s32 slot): tickFarmUpgradeShopFarmList calls it without */
s32 sortGoodsEntries();
void createGoodsMainActors(s8 slot);
void createFarmDigimonMainActors(s8 slot);
void openFarmStatusBySlotMode1(s32 slot, s8 gfxSlot);
void openFarmStatusBySlot(s32 slot, s8 gfxSlot);
void freeFarmMapBackground(void);
void onGoodsPlacingWindowMove(u16 flags, struct Window *window);
void freeSubSpriteSlot(u16 *sprite);
void freeMainSpriteSlot(u16 *sprite);
void onFarmEventInfoWindowMove(u16 flags, struct Window *window);
void freeFarmDigimonSubActors(void);
void freeFarmDigimonMainActors(void);
void closeGoodsPanel();
void onGoodsPanelNameWindowMove(u16 flags, struct Window *window);
void openFarmEventInfo(s32 index, s8 gfxSlot);
void tickGoodsPanelTask();
#endif

extern struct WindowImage data_ov005_022a1e00;
extern u8 data_021e5c84;  /* the window of the farm tabs (struct FarmTabs) */

#endif /* FARM_GOODS_PANEL_H */
