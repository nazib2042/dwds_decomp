#ifndef LINK_EXCHANGE_PROGRAMS_H
#define LINK_EXCHANGE_PROGRAMS_H

/* The exchange's start and end. */

#include "link/exchange.h"
#include "types.h"

u8 isExchangeEnded(void);
void freeExchange(struct Exchange *exchange);
void onExchangeEnd(void);
void startWifiExchange(void);
void startTrainingExchange(void);

#endif /* LINK_EXCHANGE_PROGRAMS_H */
