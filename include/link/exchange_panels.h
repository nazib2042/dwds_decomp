#ifndef LINK_EXCHANGE_PANELS_H
#define LINK_EXCHANGE_PANELS_H

/* The exchange's Digimon panels: their buttons and sprites. */

#include "link/exchange.h"
#include "types.h"

void freeExchangeDigimonPanel(s32 index);
void setupExchangeDigimonPanel(s32 index, struct Digimon *digimon, s16 x, s16 y, u16 tiles, u16 palette, u16 actorPalette);
void onExchangeDigimonPanelButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void resumeExchangePanelButtons(struct Exchange *exchange);
void pauseExchangePanelButtons(struct Exchange *exchange);
void freeExchangePanels(struct Exchange *exchange);
void setupExchangePanelButtons(struct Exchange *exchange);

#endif /* LINK_EXCHANGE_PANELS_H */
