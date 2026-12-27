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
void func_0207e5ac(s32 index, const u16 *src);
void func_0207e5f4(s32 index, const u16 *src);
u16 *func_0207e5a0(void);
u16 *func_0207e5e0(s32 index);
u16 *func_0207e628(s32 index);
void func_0207e63c(u8 mode, u8 value);
s32 func_0207e694(void);
u8 func_0207e6ac(void);
void func_0207e6bc(s8 value);
s32 isTouchInRect(u32 left, u32 top, u32 right, u32 bottom);
void func_0207e6cc(void);
void markUnitChanged(s32 unit);
s32 isUnitChanged(s32 unit);
void func_0207e574(u16 *src);
s32 func_0207e658(s32 mode);
void initUnitPanels(void);
void updateUnitPanels(void);

#endif /* BATTLE_UNIT_PANELS_H */
