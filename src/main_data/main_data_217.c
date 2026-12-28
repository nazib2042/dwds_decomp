#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u32 data_02137884[];
extern u32 data_02137890[];

u32 data_0213787c[1] = {
    (u32) data_02137884,
};
u32 data_02137880[1] = {
    (u32) data_02137890,
};
u32 data_02137884[3] = {
    0x656d6167u,
    0x79746d5fu,
    0x6570u,
};
u32 data_02137890[6] = {
    0x61726461u, 0x67667265u, 0x62617261u, 0x31797461u, 0x33303932u, 0x35u,
};
