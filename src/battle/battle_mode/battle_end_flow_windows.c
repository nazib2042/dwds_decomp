#include "battle/battle_mode/battle_end_flow_windows.h"
#include "battle/battle_mode/data.h"
#include "types.h"

/* The battle end flow's status and result window layouts, in mwccarm's
 * section order. */
struct WindowLayout data_ov002_0225a108 = {
    9, 13, {10, 0, 0, 0, 65535, 2, 0, 0, 7, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}};
struct WindowLayout data_ov002_0225a134 = {
    22, 4, {10, 0, 0, 0, 65535, 2, 0, 0, 6, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}};
struct WindowLayout data_ov002_0225a160[6] = {
    {22, 8, {10, 0, 0, 0, 65535, 2, 0, 0, 6, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {4, 17, {0, 0, 0, 0, 65535, 2, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {4, 19, {0, 0, 0, 0, 65535, 2, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {4, 21, {0, 0, 0, 0, 65535, 2, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {4, 23, {0, 0, 0, 0, 65535, 2, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {4, 25, {0, 0, 0, 0, 65535, 2, 0, 0, 9, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
};
struct WindowLayout data_ov002_0225a268[18] = {
    {2, 9, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {2, 11, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {5, 12, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {12, 9, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {12, 11, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {15, 12, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {22, 9, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {22, 11, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {25, 12, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {2, 17, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {2, 19, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {5, 20, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {12, 17, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {12, 19, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {15, 20, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {22, 17, {1, 1, 0, 0, 65535, 1, 0, 0, 8, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {22, 19, {3, 1, 0, 0, 65535, 2, 0, 0, 2, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
    {25, 20, {3, 1, 0, 0, 65535, 2, 0, 0, 5, 2, 0, 0, (void *) 0xffffffffu, (void *) 0xffffffffu, 0, 0}},
};
