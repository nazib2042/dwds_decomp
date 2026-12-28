#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
u8 NEXT_TASK_ID[4];
u8 CURRENT_TASK[4];
u8 TASK_COUNT[4];
u8 FREE_TASK_SLOTS[460];

u32 data_02128bf4[3] = {
    0x6c65645cu,
    0x64647562u,
    0x5c79u,
};
u32 data_02128c00[3] = {
    0x7365735cu,
    0x79656b73u,
    0x5cu,
};
u32 data_02128c0c[4] = {
    0x6c65645cu,
    0x666f7270u,
    0x69656c69u,
    0x5c64u,
};
const u32 data_021270dc[6] = {
    0x0u, 0x4u, 0x9u, 0x100000u, 0x100004u, 0x100009u,
};
const u32 data_021270f4[10] = {
    0xf0d0100u, 0x10d0eu, 0xf0b0100u, 0x10b0cu, 0xe0c0000u, 0xc0du, 0xd0e0d0fu, 0xf0c0c0cu, 0xb090000u, 0x90au,
};
const u32 data_0212711c[10] = {
    0x2020100u, 0x10202u, 0x3030100u, 0x10303u, 0x1010f00u, 0xf0101u, 0x303010fu, 0xf010303u, 0x2020100u, 0x10202u,
};
