#ifndef MENUS_SHOP_FARM_SHOPS_H
#define MENUS_SHOP_FARM_SHOPS_H

/* The farm shops: the farm goods shop (mode 5, run by runFarmGoodsShop) and the
 * farm upgrade shop (mode 4, run by runFarmUpgradeShop), then the start of the item
 * shop (tickItemShopList to closeItemShop). */

#include "engine/data.h"
#include "types.h"

extern s32 data_0213854c[];
extern u16 data_021384c0[];
extern u16 data_0213857c[];

struct Shop;

void clearItemStockCount(struct Shop *shop);
void closeItemShopRecord(struct Shop *shop);
u8 getStockCount(u32 item);
u8 getStockRoom(u32 item);
void fadeInFarmGoodsShop(struct Shop *shop);
void fadeInFarmUpgradeShop(struct Shop *shop);
s32 getFarmShopPrice(s32 index);
void tickFarmUpgradeShopFarmList(struct Shop *shop);
void clearFarmUpgradeShopList(struct Shop *shop);
void drawFarmUpgradeShopList(struct Shop *shop);
u8 fillFarmUpgrades(u8 farm);
u8 fillFarmUpgradeShopBuyList(void);
u8 fillFarmShopFarmList(s32 mode);
s32 getFarmUpgradeCost(u8 farm, s32 upgrade, s32 sum);
void showItemShopRecord(u16 item, struct Shop *shop);
void selectShopFarmGoods(void);
s16 fillFarmGoodsSellList(void);
s32 fillFarmGoodsBuyList(void);
void loadFarmGoods(void);
void closeFarmGoodsShop(struct Shop *shop);
void closeFarmUpgradeShop(struct Shop *shop);
void closeItemShop(struct Shop *shop);
s32 fillItemShopList(void);
void tickFarmGoodsShopResult(struct Shop *shop);
void tickFarmGoodsShopConfirm(struct Shop *shop);
void tickFarmGoodsShopList(struct Shop *shop);
void tickFarmGoodsShopMenu(struct Shop *shop);
void initFarmGoodsShop(struct Shop *shop);
void runFarmGoodsShop(struct Shop *shop);
void drawFarmFoodCount(struct Shop *shop);
void tickFarmUpgradeShopResult(struct Shop *shop);
void tickFarmUpgradeShopConfirm(struct Shop *shop);
void tickFarmUpgradeShopList(struct Shop *shop);
void tickFarmUpgradeShopMenu(struct Shop *shop);
void initFarmUpgradeShop(struct Shop *shop);
s32 fillItemShopSellList(void);
void runFarmUpgradeShop(struct Shop *shop);
void drawItemStockCount(struct Shop *shop, u32 item);
void loadItemCatalogs(void);
void tickItemShopResult(struct Shop *shop);
void tickItemShopQuantity(struct Shop *shop);
void tickItemShopList(struct Shop *shop);

#endif /* MENUS_SHOP_FARM_SHOPS_H */
