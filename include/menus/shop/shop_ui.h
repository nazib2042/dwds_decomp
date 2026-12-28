#ifndef MENUS_SHOP_SHOP_UI_H
#define MENUS_SHOP_SHOP_UI_H

/* The shop's list drawing (drawShopListRows) and its backgrounds (loadShopBackground
 * loads one, freeShopBg frees it). */

#include "types.h"

struct Shop;
struct ShopBg;

/* What loadShopBackground loads a shop background from (an entry of
 * data_0213846c). */
struct ShopBgParams {
    /* 0x00 */ u8 bg;
    /* 0x01 */ u8 unk1[3];
    /* 0x04 */ s32 index;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s16 srcX;
    /* 0x0E */ s16 srcY;
    /* 0x10 */ s16 width;
    /* 0x12 */ s16 height;
};

s32 loadShopBackground(u32 flags, u32 palette, struct ShopBg *bg, struct ShopBgParams *params);
void freeShopBg(struct ShopBg *bg);
void drawShopListRows(u8 kind, struct Shop *shop);
void clearShopListRows(struct Shop *shop);

#endif /* MENUS_SHOP_SHOP_UI_H */
