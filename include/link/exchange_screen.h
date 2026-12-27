#ifndef LINK_EXCHANGE_SCREEN_H
#define LINK_EXCHANGE_SCREEN_H

/* The save menu's end, and the exchange's screen: its font slots and its
 * windows. */

#include "engine/data.h"
#include "link/exchange.h"
#include "types.h"

extern s16 data_0213572c[]; /* the exchange screen's sprite positions */

/* A window slot that is not open (closeWindow closes the others). */
#define NO_WINDOW 0xFF

void onSaveMenuEnd(void);
void closeExchangeWindows(struct Exchange *exchange);
void loadExchangeFontSlots(struct Exchange *exchange);
void freeExchangeFontSlots(struct Exchange *exchange);

#ifdef LINK_EXCHANGE_SCREEN_SOURCE
void func_02064714(struct Exchange *exchange, s32 unk);
void func_020644c0(struct Exchange *exchange);
void func_020640b0(u8 windowA, u8 windowB, struct Digimon *digimon);
void openSaveMenu(void);
#endif

#endif /* LINK_EXCHANGE_SCREEN_H */
