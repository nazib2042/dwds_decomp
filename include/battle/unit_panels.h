#ifndef BATTLE_UNIT_PANELS_H
#define BATTLE_UNIT_PANELS_H

#include "engine/data.h"
#include "types.h"

extern struct UnitStatus UNIT_STATUS[UNIT_COUNT];
extern struct UnitPanel UNIT_PANELS[UNIT_PANEL_COUNT];
extern s8 data_021bb7d4;
extern u8 data_021bb7d8;
extern u8 data_021bb7dc;
extern u16 data_021bb7e0[16];
extern u16 data_021bb800[2][19];
extern u16 data_021bb84c[2][23];
extern u8 UNIT_CHANGES[UNIT_COUNT];
extern s8 PANEL_UNITS[UNIT_PANEL_COUNT];

/* The battle units' panels: what they show of the units, and moving and drawing
 * them once a frame. Then a few lists and modes that the shop screens of
 * menus/shop/farm_shops.c and menus/shop/item_equipment_shop.c read. */

/* Why a unit's panel is redrawn (UNIT_CHANGES). */
enum UnitChange {
    UNIT_UNCHANGED,
    UNIT_CHANGED,         /* by markUnitChanged or the numbers rolling */
    UNIT_CHANGED_BY_PANEL /* the mark of a panel's UNIT_PANEL_MARK_CHANGED, taken back when read */
};

struct UnitPanel;
struct UnitStatus;

struct UnitPanel *getUnitPanel(s32 index);
struct UnitStatus *getUnitStatus(s32 unit);
void freeUnitPanelTexts(void);
void setShopTable2Ids(s32 index, const u16 *src);
void setShopTable1Ids(s32 index, const u16 *src);
u16 *getFarmGoodsIds(void);
u16 *getShopTable2Ids(s32 index);
u16 *getShopTable1Ids(s32 index);
void setShopModeAndArg(u8 mode, u8 value);
s32 getShopListKind(void);
u8 getShopMode(void);
void setShopClosed(s8 value);
s32 isTouchInRect(u32 left, u32 top, u32 right, u32 bottom);
void shopOpenTask(void);
void markUnitChanged(s32 unit);
s32 isUnitChanged(s32 unit);
void setFarmGoodsIds(u16 *src);
s32 getShopListKindForMode(s32 mode);
void initUnitPanels(void);
void updateUnitPanels(void);

#endif /* BATTLE_UNIT_PANELS_H */
