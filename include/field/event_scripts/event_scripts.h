#ifndef FIELD_EVENT_SCRIPTS_EVENT_SCRIPTS_H
#define FIELD_EVENT_SCRIPTS_EVENT_SCRIPTS_H

/* The event scripts (ov003): the table of script offsets and the scripts'
 * bytecode the script threads run. */

#include "types.h"

/* The event scripts' offsets in the bytecode, and the bytecode's 32-bit
 * words. */
#define EVENT_SCRIPT_COUNT 494
#define EVENT_SCRIPT_BYTECODE_WORD_COUNT 0x13E95

struct EventScripts {
    u32 offsets[EVENT_SCRIPT_COUNT];
    u32 bytecode[EVENT_SCRIPT_BYTECODE_WORD_COUNT];
};

extern const struct EventScripts EVENT_SCRIPTS;

#endif /* FIELD_EVENT_SCRIPTS_EVENT_SCRIPTS_H */
