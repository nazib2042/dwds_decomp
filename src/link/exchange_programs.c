#include "link/exchange_programs.h"
#include "engine/bg/bg_screen_task.h"
#include "engine/data.h"
#include "engine/debug/debug_print.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/sprite/sprite_create.h"
#include "engine/system/system.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "farm/panel_digimon.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/exchange.h"
#include "link/exchange_panels_task.h"
#include "link/link_screen.h"

/* Starts the training exchange: makes its task, allocates its blocks and sets
 * up its state. */
void startTrainingExchange(void) {
    struct Exchange *exchange;
    u8 *block;

    closeDebugPrint();
    stopDebugPrint();
    exchange             = (struct Exchange *) createTask(runExchange, 0x11A);
    exchange->task.onEnd = onExchangeEnd;
    EXCHANGE_TASK_ID     = getTaskId(exchange);
    EXCHANGE_ACTIVE      = (s32) exchange;
    exchange->work       = heapAlloc(sizeof(struct ExchangeWork), 4);
    func_02030f18(exchange->work, 0, sizeof(struct ExchangeWork));
    exchange->work->panels.nameSprites[0]  = -1;
    exchange->work->panels.nameSprites[1]  = -1;
    exchange->work->panels.levelSprites[0] = -1;
    exchange->work->panels.levelSprites[1] = -1;
    exchange->work->panels.actors[0]       = -1;
    exchange->work->panels.actors[1]       = -1;
    exchange->unk20                        = heapAlloc(4, 4);
    block                                  = exchange->unk20;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk24                        = heapAlloc(4, 4);
    block                                  = (u8 *) exchange->unk24;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk28                        = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk28, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk28)->species = -1;
    exchange->unk2C                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk2C, -1, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk2C)->species = -1;
    exchange->unk30                               = exchange->unk2C;
    exchange->unk34                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk34, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk34)->species = -1;
    exchange->unk38                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk38, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk38)->species = -1;
    exchange->unk4C                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk4C;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk50                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk50;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk54                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk54;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk40                               = heapAlloc(0x7DC0, 4);
    func_02030f18(exchange->unk40, 0, 0x7DC0);
    exchange->state      = 0;
    exchange->wait       = 0;
    exchange->packetType = 0;
    exchange->unk48      = 0;
    exchange->unk44      = 1;
    exchange->fonts[0]   = -1;
    exchange->fonts[1]   = -1;
    exchange->fonts[2]   = -1;
    exchange->fonts[3]   = -1;
    exchange->unk6C[0]   = 0;
}

/* Starts the Wi-Fi exchange: makes its task, allocates its blocks and sets up
 * its state. */
void startWifiExchange(void) {
    struct Exchange *exchange;
    u8 *block;

    closeDebugPrint();
    stopDebugPrint();
    exchange             = (struct Exchange *) createTask(runExchange, 0x11A);
    exchange->task.onEnd = onExchangeEnd;
    EXCHANGE_TASK_ID     = getTaskId(exchange);
    EXCHANGE_ACTIVE      = (s32) exchange;
    exchange->work       = heapAlloc(sizeof(struct ExchangeWork), 4);
    func_02030f18(exchange->work, 0, sizeof(struct ExchangeWork));
    exchange->work->panels.nameSprites[0]  = -1;
    exchange->work->panels.nameSprites[1]  = -1;
    exchange->work->panels.levelSprites[0] = -1;
    exchange->work->panels.levelSprites[1] = -1;
    exchange->work->panels.actors[0]       = -1;
    exchange->work->panels.actors[1]       = -1;
    exchange->unk20                        = heapAlloc(4, 4);
    block                                  = exchange->unk20;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk24                        = heapAlloc(4, 4);
    block                                  = (u8 *) exchange->unk24;
    block[0]                               = 0;
    block[1]                               = 0;
    block[2]                               = 0;
    block[3]                               = 0;
    exchange->unk28                        = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk28, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk28)->species = -1;
    exchange->unk2C                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk2C, -1, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk2C)->species = -1;
    exchange->unk30                               = exchange->unk2C;
    exchange->unk34                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk34, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk34)->species = -1;
    exchange->unk38                               = heapAlloc(sizeof(struct Digimon), 4);
    func_02030f18(exchange->unk38, 0, sizeof(struct Digimon));
    ((struct Digimon *) exchange->unk38)->species = -1;
    exchange->unk4C                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk4C;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk50                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk50;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk54                               = heapAlloc(4, 4);
    block                                         = (u8 *) exchange->unk54;
    block[0]                                      = 0;
    block[1]                                      = 0;
    block[2]                                      = 0;
    block[3]                                      = 0;
    exchange->unk40                               = heapAlloc(0x7DC0, 4);
    func_02030f18(exchange->unk40, 0, 0x7DC0);
    exchange->state      = 5;
    exchange->wait       = 0;
    exchange->packetType = 0;
    exchange->unk48      = 0;
    exchange->unk44      = 4;
    exchange->fonts[0]   = -1;
    exchange->fonts[1]   = -1;
    exchange->fonts[2]   = -1;
    exchange->fonts[3]   = -1;
    exchange->unk6C[0]   = 0;
}

/* The exchange's onEnd: frees its blocks. */
void onExchangeEnd(void) {
    struct Exchange *exchange;
    void *block;

    exchange = (struct Exchange *) getCurrentTask();
    block    = exchange->work;
    heapFree(block);
    exchange->work = NULL;
    block          = exchange->unk20;
    heapFree(block);
    exchange->unk20 = NULL;
    block           = exchange->unk24;
    heapFree(block);
    exchange->unk24 = NULL;
    block           = exchange->unk28;
    heapFree(block);
    exchange->unk28 = NULL;
    block           = exchange->unk2C;
    heapFree(block);
    exchange->unk2C = NULL;
    block           = exchange->unk34;
    heapFree(block);
    exchange->unk34 = NULL;
    block           = exchange->unk38;
    heapFree(block);
    exchange->unk38 = NULL;
    block           = exchange->unk4C;
    heapFree(block);
    exchange->unk4C = NULL;
    block           = exchange->unk50;
    heapFree(block);
    exchange->unk50 = NULL;
    block           = exchange->unk54;
    heapFree(block);
    exchange->unk54 = NULL;
    block           = exchange->unk40;
    heapFree(block);
    exchange->unk40  = NULL;
    EXCHANGE_TASK_ID = -1;
    EXCHANGE_ACTIVE  = 0;
}

/* Frees the exchange's windows, panels, sprites, backgrounds, pictures and
 * fonts, then clears both screens. */
void freeExchange(struct Exchange *exchange) {
    closeDigimonList();
    func_ov005_0227fd00();
    func_020ac6f8();
    func_02068638(exchange);
    freeSubLinkIcon();
    freeMainSprites();
    freeSubSprites();
    deleteMainActors();
    deleteSubActors();
    endMainActorTask();
    endSubActorTask();
    freeBgGraphics(&exchange->work->bgs[0]);
    freeBgGraphics(&exchange->work->bgs[1]);
    freeBgGraphics(&exchange->work->bgs[2]);
    stopSubPaletteEffectsButFades(exchange->unk74[0]);
    stopSubPaletteEffectsButFades(exchange->unk74[1]);
    stopMainPaletteEffectsButFades(exchange->unk7C[0]);
    stopMainPaletteEffectsButFades(exchange->unk7C[1]);
    freeExchangeFonts();
    clearExchangeScreens();
}

/* Whether the exchange has ended. */
u8 isExchangeEnded(void) {
    u8 ended;

    if (EXCHANGE_ACTIVE == 0) {
        ended = TRUE;
    } else {
        ended = FALSE;
    }
    return ended;
}
