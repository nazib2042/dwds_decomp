#include "link/link_transfer.h"
#include "engine/data.h"
#include "engine/libs.h"
#include "link/exchange.h"
#include "link/wifi.h"

/* Ends any transfer: called once at boot. */
s32 resetLinkTransfer(void) {
    LINK_TRANSFER.type       = 0;
    LINK_TRANSFER.size       = 0;
    LINK_TRANSFER.chunkSize  = 0;
    LINK_TRANSFER.offset     = 0;
    LINK_TRANSFER.chunkCount = 0;
    LINK_TRANSFER.chunk      = 0;
    LINK_TRANSFER.data       = 0;
    return 0;
}

/* Starts sending size bytes of data to the other DS in packets of the given
 * type, 64 bytes at a time (tickLinkTransfer sends one a frame). FALSE while a
 * transfer is still going. The data is an s32 because the callers pass it as
 * one. */
BOOL startLinkTransfer(s32 data, u32 size, s32 type) {
    struct LinkTransfer *transfer = &LINK_TRANSFER;

    if (transfer->type != 0) {
        return FALSE;
    }
    transfer->type       = type;
    transfer->size       = size;
    transfer->offset     = 0;
    transfer->chunkCount = (size / LINK_CHUNK_SIZE) + ((size % LINK_CHUNK_SIZE) ? 1 : 0);
    transfer->chunk      = 0;
    transfer->chunkSize  = LINK_CHUNK_SIZE;
    if (transfer->chunkCount == 1) {
        transfer->chunkSize = size;
    }
    transfer->data = data;
    return TRUE;
}

/* Whether a transfer is going. */
BOOL isLinkTransferBusy(void) {
    if (LINK_TRANSFER.type != 0) {
        return TRUE;
    }
    return FALSE;
}

/* Sends the transfer's next packet, once the link is ready, and clears the
 * transfer after its last packet. With no transfer going, clears the packet
 * to send. */
void tickLinkTransfer(void) {
    struct LinkTransfer *transfer;
    struct LinkPacket *packet;

    if (func_020b599c() == 0) {
        return;
    }
    transfer = &LINK_TRANSFER;
    if (func_020b640c() == 0) {
        return;
    }
    packet = (struct LinkPacket *) getSendPacket();
    if (transfer->type != 0) {
        transfer->chunk++;
        packet->type   = (u8) transfer->type;
        packet->offset = (u16) transfer->offset;
        packet->size   = (u8) transfer->chunkSize;
        func_02030f78(packet->data, (void *) transfer->data, transfer->chunkSize);
        transfer->data += transfer->chunkSize;
        transfer->offset += transfer->chunkSize;
        if (transfer->chunk + 1 == transfer->chunkCount) {
            transfer->chunkSize = (transfer->size & 0x3F) != 0 ? (transfer->size & 0x3F) : LINK_CHUNK_SIZE;
        } else if (transfer->chunk + 1 < transfer->chunkCount) {
            transfer->chunkSize = LINK_CHUNK_SIZE;
        } else if (transfer->chunk + 1 > transfer->chunkCount) {
            CLEAR(transfer, sizeof(struct LinkTransfer));
            transfer->type = 0;
        }
        return;
    }
    packet->type   = 0;
    packet->offset = 0;
    packet->size   = 0;
    func_02030f18(packet->data, 0, LINK_CHUNK_SIZE);
}
