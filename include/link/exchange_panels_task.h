#ifndef LINK_EXCHANGE_PANELS_TASK_H
#define LINK_EXCHANGE_PANELS_TASK_H

/* The exchange screens and their panel task. */

#include "link/exchange.h"
#include "types.h"

extern s16 data_02116944[];

void onExchangePanelSwitchButton(s16 touched, s16 cursor, struct ButtonGroup *group);
void closeExchangePanelScreen(struct Exchange *exchange);
void openExchangePanelScreen(struct Exchange *exchange);
void clearExchangeScreens(void);

#endif /* LINK_EXCHANGE_PANELS_TASK_H */
