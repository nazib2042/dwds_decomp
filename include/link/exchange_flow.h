#ifndef LINK_EXCHANGE_FLOW_H
#define LINK_EXCHANGE_FLOW_H

/* The exchange's selection, transfer and save states for its trades and
 * training. */

#include "link/exchange.h"
#include "types.h"

void stepFinalTradeExchange(struct Exchange *exchange, s32 unk);
void stepSaveAndEndExchange(struct Exchange *exchange, s32 unk);
void stepThirdTransfer(struct Exchange *exchange, s32 unk);
void stepSecondTransfer(struct Exchange *exchange, s32 unk);
void stepFirstTransfer(struct Exchange *exchange, s32 unk);
void stepTrainingSelection(struct Exchange *exchange, s32 unk);
void stepSecondTradeSelection(struct Exchange *exchange, s32 unk);
void stepTradeSelection(struct Exchange *exchange, s32 unk);

#endif /* LINK_EXCHANGE_FLOW_H */
