#include "link/exchange.h"
#include "engine/bg/bg_layers.h"
#include "engine/bg/bg_load.h"
#include "engine/digimon/digimon_records.h"
#include "engine/digimon/game_data.h"
#include "engine/digimon/species_flags.h"
#include "engine/input/touch.h"
#include "engine/libs.h"
#include "engine/palette/palette_buffers.h"
#include "engine/save/save_data.h"
#include "engine/system/display.h"
#include "engine/system/display_modes.h"
#include "engine/system/system.h"
#include "engine/text/font.h"
#include "engine/ui/buttons.h"
#include "engine/ui/digimon_list.h"
#include "engine/window/message_box.h"
#include "farm/farm_groups.h"
#include "farm/farms.h"
#include "farm/panel_digimon.h"
#include "farm/panel_pages.h"
#include "field/actors/actor_create.h"
#include "field/actors/actor_tasks.h"
#include "link/exchange_programs.h"
#include "link/link_screen.h"
#include "link/link_session.h"
#include "link/link_start.h"
#include "link/wifi.h"
#include "nitro/gx.h"

/* The exchange's task: reads the partner's packets and runs the exchange's
 * states as they call the menus and the two Digimon panels. */
void runExchange(void) {
    struct Exchange *exchange;
    s32 unk;

    exchange = (struct Exchange *) getCurrentTask();
    if (data_021b77b8 != exchange->state) {
        data_021b77b8 = exchange->state;
    }
    if (data_021b77b4 != exchange->subState) {
        data_021b77b4 = exchange->subState;
    }
    unk = getLinkSessionResultCode();
    if (getLinkSessionOutcome() != 0) {
        exchange->packetType = readPartnerPacket(exchange);
    }
    switch (exchange->state) {
        case 0:
            playBgm(0x10);
            loadOverlay(4);
            memcpy(exchange->unk40, &data_021db5f8, 0x7DC0);
            exchange->state = 10;
            break;
        case 5:
            playBgm(0x10);
            loadOverlay(4);
            memcpy(exchange->unk40, &data_021db5f8, 0x7DC0);
            exchange->state = 20;
            break;
        case 10:
            startLinkSessionWithSavePrompt(exchange->unk44);
            exchange->state = 30;
            break;
        case 20:
            startLinkSessionWithoutSavePrompt(exchange->unk44);
            exchange->state = 30;
            break;
        case 30:
            if (unk == 3) {
                clearLinkSessionResultCode();
                exchange->state = 9999;
            } else if (unk == 2) {
                clearLinkSessionResultCode();
                exchange->state = 1000;
            } else {
                exchange->unk6C[0] = getLinkSessionOutcome();
                if (exchange->unk6C[0] != 0) {
                    exchange->state++;
                }
            }
            break;
        case 31:
            if (exchange->wait++ < 5) {
                break;
            }
            if (unk == 3) {
                clearLinkSessionResultCode();
                exchange->state = 9999;
                break;
            }
            exchange->wait = 0;
            if (exchange->unk6C[0] != 6) {
                exchange->state = 0x32;
            } else {
                exchange->state = 0x258;
            }
            break;
        case 50:
            setupDisplayModeScreens(9);
            startMainActorTask();
            startSubActorTask();
            setMainBgOffset(0, 0, 0);
            setMainBgOffset(1, 0, 0);
            setMainBgOffset(2, 0, 0);
            setMainBgOffset(3, 0, 0);
            setSubBgOffset(0, 0, 0);
            setSubBgOffset(1, 0, 0);
            setSubBgOffset(2, 0, 0);
            setSubBgOffset(3, 0, 0);
            setMainWindowBackgrounds(2, 1);
            setSubWindowBackgrounds(2, 1);
            loadExchangeFonts();
            exchange->state++;
            break;
        case 51:
            REG_POWCNT1 |= 0x8000;
            loadMainBgGraphicsDefault(&exchange->work->bgs[0], 0x72, 0, 0);
            loadSubBgGraphicsDefault(&exchange->work->bgs[1], 0x72, 0, 0);
            exchange->unk74[0] = startMainPaletteFlash(1, 0xC, 6, 1, 10000);
            exchange->unk74[1] = startMainPaletteFlash(0x11, 8, 6, 1, 10000);
            exchange->unk7C[0] = startSubPaletteFlash(1, 0xC, 6, 1, 10000);
            exchange->unk7C[1] = startSubPaletteFlash(0x11, 8, 6, 1, 10000);
            showSubLinkIcon(0, 0xF);
            exchange->state = 0x3C;
            exchange->wait  = 0;
            break;
        case 60:
            if (exchange->wait++ < 2) {
                break;
            }
            openDigimonList(0, 0, 0, 0, 10, 1, 0);
            exchange->state++;
            exchange->wait = 0;
            break;
        case 61:
            if (exchange->wait++ < 4) {
                break;
            }
            memcpy(exchange->unk2C, getDigimon(getCursorDigimonId()), sizeof(struct Digimon));
            ((struct Digimon *) exchange->unk2C)->id = 0;
            openFarmDigimonPanelById(getCursorDigimonId(), 10, 0);
            exchange->subState = 0;
            exchange->wait     = 0;
            switch (exchange->unk6C[0]) {
                case 1:
                    exchange->state = 0x64;
                    break;
                case 2:
                    exchange->state = 0x78;
                    break;
                case 3:
                    exchange->state = 0x8C;
                    break;
            }
            break;
        case 70:
            openDigimonList(0, 0, 0, 0, 10, 1, 0);
            exchange->subState = 0;
            exchange->wait     = 0;
            switch (exchange->unk6C[0]) {
                case 1:
                    exchange->state = 0x64;
                    break;
                case 2:
                    exchange->state = 0x78;
                    break;
                case 3:
                    exchange->state = 0x8C;
                    break;
            }
            break;
        case 100:
            stepTradeSelection(exchange, unk);
            break;
        case 101:
            exchange->state    = 0xC8;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 102:
            exchange->state    = 0x44C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 103:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 109:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 120:
            stepSecondTradeSelection(exchange, unk);
            break;
        case 121:
            exchange->state    = 0xDC;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 122:
            exchange->state    = 0x44C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 123:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 129:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 140:
            stepTrainingSelection(exchange, unk);
            break;
        case 141:
            exchange->state    = 0xF0;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 142:
            exchange->state    = 0x44C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 143:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 149:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 200:
            stepFirstTransfer(exchange, unk);
            break;
        case 201:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 202:
            exchange->state    = 0x12C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 209:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 220:
            stepSecondTransfer(exchange, unk);
            break;
        case 221:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 222:
            exchange->state    = 0x12C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 229:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 240:
            stepThirdTransfer(exchange, unk);
            break;
        case 241:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 242:
            exchange->state    = 0x12C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 249:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 300:
            stepSaveAndEndExchange(exchange, unk);
            clearDisplayFlag2();
            break;
        case 301:
            switch (exchange->unk6C[0]) {
                case 1:
                    exchange->state = 0x190;
                    break;
                case 2:
                    exchange->state = 0x44C;
                    break;
                case 3:
                    exchange->state = 0x1F4;
                    break;
            }
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 302:
            exchange->state    = 9999;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 400:
            stepFinalTradeExchange(exchange, unk);
            break;
        case 401:
            exchange->state    = 0x3C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 402:
            exchange->state    = 0x44C;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 409:
            exchange->state    = 0x578;
            exchange->subState = 0;
            exchange->wait     = 0;
            break;
        case 500:
            endLinkSession();
            exchange->wait = 0;
            exchange->state++;
            break;
        case 501:
            if (isLinkSessionEnded() != 0) {
                exchange->state++;
            }
            break;
        case 502:
            stepExchangeEndScreen(exchange, unk);
            break;
        case 503:
            freeExchange(exchange);
            exchange->state++;
            break;
        case 504:
            endTask(exchange);
            break;
        case 600:
            endLinkSession();
            exchange->state++;
            break;
        case 601:
            if (isLinkSessionEnded() != 0) {
                exchange->state = 9999;
            }
            break;
        case 1000:
            if (exchange->wait++ >= 5) {
                exchange->state++;
            }
            break;
        case 1001:
            exchange->wait  = 0;
            exchange->state = 9999;
            break;
        case 1100:
            exchange->wait = 0;
            exchange->state++;
            break;
        case 1101:
            if (exchange->wait++ < 10) {
                break;
            }
            freeExchange(exchange);
            endLinkSession();
            exchange->wait = 0;
            exchange->state++;
            break;
        case 1102:
            if (isLinkSessionEnded() != 0) {
                exchange->state = 9999;
            }
            break;
        case 1300:
            closeDigimonList();
            closeFarmDigimonPanel();
            closeMessageWindow();
            deleteMainActors();
            deleteSubActors();
            endMainActorTask();
            endSubActorTask();
            exchange->state = 0x578;
            break;
        case 1400:
            openFarmMessage(0x81, 1, 0xA, 8, 0xA, 2);
            endLinkSession();
            exchange->state++;
            break;
        case 1401:
            if ((getPadPressed() & 1) != 0 || getTouchPressed() != 0) {
                closeMessageWindow();
                freeExchange(exchange);
                exchange->state++;
            }
            break;
        case 1402:
            if (isLinkSessionEnded() != 0) {
                exchange->state = 9999;
            }
            break;
        case 9999:
            exchange->state++;
            break;
        case 10000:
            freeExchange(exchange);
            endLinkSession();
            exchange->state++;
            break;
        case 10001:
            if (isLinkSessionEnded() != 0) {
                endTask(exchange);
                exchange->state++;
            }
            break;
        default:
            break;
    }
}

/* Reads the partner's packet into the block its type names, and returns the
 * type. */
u8 readPartnerPacket(struct Exchange *exchange) {
    struct LinkPacket *packet;
    u8 *block;

    packet = (struct LinkPacket *) getReceivedPacket(getPartnerLinkAid() == 1 ? 1 : 0);
    switch (packet->type) {
        default:
            block    = exchange->unk20;
            block[0] = 0;
            block[1] = 0;
            block[2] = 0;
            block[3] = 0;
            break;
        case 2:
            memcpy(exchange->unk20 + packet->offset, packet->data, packet->size);
            break;
        case 3:
            memcpy(exchange->unk28 + packet->offset, packet->data, packet->size);
            break;
    }
    return packet->type;
}

/* Copies digimon to copy, then raises its stats by a tenth, up to their
 * limits, unless its 0x80 flag is set; then sets the flag and refreshes its
 * species. */
void applyTrainedDigimonBonus(struct Digimon *digimon, void *copy) {
    s32 id;

    id = digimon->id;
    MI_CpuCopy8(copy, digimon, sizeof(struct Digimon));
    digimon->id = id;
    if ((digimon->unk108 & 0x80) == 0) {
        digimon->maxHp += digimon->maxHp / 10;
        if (digimon->maxHp >= 9999) {
            digimon->maxHp = 9999;
        }
        digimon->hp = digimon->maxHp;
        digimon->maxMp += digimon->maxMp / 10;
        if (digimon->maxMp >= 9999) {
            digimon->maxMp = 9999;
        }
        digimon->mp = digimon->maxMp;
        digimon->attack += (s16) (digimon->attack / 10);
        if (digimon->attack >= 999) {
            digimon->attack = 999;
        }
        digimon->defense += (s16) (digimon->defense / 10);
        if (digimon->defense >= 999) {
            digimon->defense = 999;
        }
        digimon->spirit += (s16) (digimon->spirit / 10);
        if (digimon->spirit >= 999) {
            digimon->spirit = 999;
        }
        digimon->speed += (s16) (digimon->speed / 10);
        if (digimon->speed >= 999) {
            digimon->speed = 999;
        }
        digimon->maxLevel += (s16) (digimon->maxLevel / 10);
        if (digimon->maxLevel >= 99) {
            digimon->maxLevel = 99;
        }
    }
    setDigimonStatusBits(digimon, 0x80);
    setSpeciesFlag4B0UnlessFlag640(digimon->species);
    setSpeciesFlags640And7D0(digimon->species);
}

/* Takes in another player's Digimon for training in a new record, and marks
 * the one lent in its place as away. */
void receiveTrainingGuest(struct Digimon *lent, struct Digimon *guest) {
    struct Digimon *record;
    s32 id;

    setSpeciesFlag4B0UnlessFlag640(guest->species);
    record = getDigimonAt(addDigimon(guest->species));
    id     = record->id;
    memcpy(record, guest, sizeof(struct Digimon));
    record->id     = id;
    record->homeId = guest->homeId;
    record->unk10C = getPartnerSaveId();
    setDigimonStatusBits(record, DIGIMON_GUEST);
    setDigimonStatusBits(lent, DIGIMON_LENT);
    removeFarmDigimon(lent->id);
    addDigimonToFreeFarm(record);
}

/* Takes back an own Digimon, home from training, and frees the guest's
 * record. */
void receiveTrainedDigimon(struct Digimon *guest, struct Digimon *home) {
    struct Digimon *record;

    record = getDigimon(home->homeId);
    memcpy(record, home, sizeof(struct Digimon));
    record->id     = home->homeId;
    record->homeId = 0;
    record->unk10C = 0;
    clearDigimonStatusBits(record, DIGIMON_LENT);
    clearDigimonStatusBits(record, DIGIMON_GUEST);
    freeDigimonRecord(guest->id);
    addDigimonToFreeFarm(record);
}

/* Loads the exchange's fonts. */
void loadExchangeFonts(void) {
    loadMainFontEntry(2, 0, 0xE);
    loadMainFontEntry(1, 1, 0xE);
    loadMainFontEntry(4, 3, 0xE);
    loadMainFontEntry(5, 2, 0xE);
    loadSubFontEntry(2, 4, 0xE);
    loadSubFontEntry(1, 5, 0xE);
    loadSubFontEntry(5, 6, 0xE);
    loadSubFontEntry(0, 7, 0xF);
    loadSubFontEntry(4, 8, 0x1F);
}

/* Frees the exchange's fonts. */
void freeExchangeFonts(void) {
    releaseMainGfxSlotsWithFile(2);
    releaseMainGfxSlotsWithFile(1);
    releaseMainGfxSlotsWithFile(4);
    releaseMainGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(2);
    releaseSubGfxSlotsWithFile(1);
    releaseSubGfxSlotsWithFile(5);
    releaseSubGfxSlotsWithFile(0);
    releaseSubGfxSlotsWithFile(4);
}
