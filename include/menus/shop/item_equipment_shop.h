#ifndef MENUS_SHOP_ITEM_EQUIPMENT_SHOP_H
#define MENUS_SHOP_ITEM_EQUIPMENT_SHOP_H

/* The item shop (modes 2 and 3, run by runItemShop) and the equipment shop
 * (modes 0 and 1, run by runEquipmentShop). */

#include "types.h"

struct Shop;

void closeShopEquipmentDisplay(struct Shop *shop);
s32 isShopBackPressed(void);
void appendSecondEquipmentShopTable(s32 value);
void fillEquipmentShopFixedLists(void);
void generateEquipmentShopLists(void);
void clearEquipmentStockCount(struct Shop *shop);
void fadeInItemShop(struct Shop *shop);
void fadeInEquipmentShop(struct Shop *shop);
s32 handleShopListInput(struct Shop *shop);
void showShopEquipmentDisplay(u16 item, struct Shop *shop);
u8 countAccessoryStockItems(s32 item);
u8 countArmorStockItems(s32 item);
u8 countWeaponStockItems(s32 item);
void setShopDigimonAnimation(s16 animation, struct Shop *shop);
s32 fillEquipmentShopList(void);
s32 fillEquipmentShopListB(void);
s32 fillEquipmentShopListA(void);
void fillFirstEquipmentShopTable(void);
void closeEquipmentShop(struct Shop *shop);
void drawShopLabelWindow(s32 index);
void tickItemShopMenu(struct Shop *shop);
void initItemShop(struct Shop *shop);
void runItemShop(struct Shop *shop);
void showWhoCanEquip(s32 item, struct Shop *shop);
void tickEquipmentShopResult(struct Shop *shop);
void tickEquipmentShopConfirm(struct Shop *shop);
void tickEquipmentShopList(struct Shop *shop);
void tickEquipmentShopMenu(struct Shop *shop);
void initEquipmentShop(struct Shop *shop);
void runEquipmentShop(struct Shop *shop);
void drawShopMoney(struct Shop *shop);
void placeShopScrollThumb(struct Shop *shop);
void drawEquipmentStockCount(u16 item, struct Shop *shop);
void showEquippedDigimon(struct Shop *shop);
void refreshEquipmentShopList(struct Shop *shop);
s16 fillAccessoryShopSellList(void);
s16 fillArmorShopSellList(void);
s16 fillWeaponShopSellList(void);
void buildEquipmentShopLists(void);

#endif /* MENUS_SHOP_ITEM_EQUIPMENT_SHOP_H */
