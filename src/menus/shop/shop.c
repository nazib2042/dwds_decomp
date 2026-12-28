#include "menus/shop/shop.h"
#include "battle/sprite_slots.h"
#include "battle/unit_panels.h"
#include "engine/data.h"
#include "engine/system/display.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/gauge.h"
#include "menus/shop/farm_shops.h"
#include "menus/shop/item_equipment_shop.h"

/* Opens the shop: starts its task with nothing loaded yet. */
void openShop(void) {
    struct Shop *shop = createTask(runShop, 0x117);
    s32 i;
    s32 j;

    shop->unk1C   = 0;
    shop->opening = 0;
    shop->state   = 0;
    shop->step    = 0;
    shop->unk27   = 0;
    for (i = 0; i <= 7; i++) {
        data_021f5cd4[i] = 0;
        for (j = 0; j < 10; j++) {
            data_021f7128[i][j][0] = 0xFFFF;
            data_021f6c28[i][j][0] = 0xFFFF;
        }
    }
    initSpriteSlots();
    loadMainFontEntry(2, 0xE, 0xF);
    loadSubFontEntry(2, 0xF, 0xF);
    for (i = 0; i < SHOP_BG_COUNT; i++) {
        SHOP_BGS[i].chars = 0xFFFF;
    }
    data_021f5d08.chars = 0xFFFF;
    hideMainLayers(0x1F);
}

/* The shop's task: opens it over its first steps, then runs the shop of the
 * current mode, and updates the sprite slots every frame. */
void runShop(void) {
    struct Shop *shop = (struct Shop *) getCurrentTask();

    switch (shop->opening) {
        case 0:
            fillFirstEquipmentShopTable();
            shop->timer = 0;
            shop->opening++;
            break;
        case 1:
            appendSecondEquipmentShopTable(shop->timer & 0xFF);
            shop->timer++;
            if (shop->timer >= 4) {
                shop->opening++;
            }
            break;
        case 2:
            fillEquipmentShopFixedLists();
            if (getGameFlag(0x3F0) == 0) {
                shop->opening = 3;
            } else {
                shop->opening = 4;
            }
            break;
        case 3:
            generateEquipmentShopLists();
            selectShopFarmGoods();
            setGameFlag(0x3F0);
            shop->opening++;
            break;
        case 4:
            switch (getShopMode()) {
                case 0:
                case 1:
                    runEquipmentShop(shop);
                    break;
                case 2:
                case 3:
                    runItemShop(shop);
                    break;
                case 4:
                    runFarmUpgradeShop(shop);
                    break;
                case 5:
                    runFarmGoodsShop(shop);
                    break;
            }
            break;
    }
    updateSpriteSlots();
}
