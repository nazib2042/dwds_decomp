#include "types.h"

/* The main program's data object sections, in mwccarm's section order. */
extern u32 data_02139cac[];
extern u32 data_02139cc4[];
extern u32 data_02139cf0[];

u32 data_02139cac[1] = {
    0x10001u,
};
u32 data_02139cb0[5] = {
    (u32) data_02139cc4, 0x80u, (u32) data_02139cf0, 0x3u, (u32) data_02139cac,
};
u32 data_02139cc4[11] = {
    0x202c5355u, 0x20455447u, 0x70726f43u, 0x7461726fu, 0x2c6e6f69u, 0x45544720u,
    0x62794320u, 0x72547265u, 0x20747375u, 0x746f6f52u, 0x0u,
};
u32 data_02139cf0[32] = {
    0xba4fe6b8u, 0x717c98dbu, 0xb744af7cu, 0xd9460fd3u, 0xc193e564u, 0xbac78e42u, 0x2d358d49u, 0xbd8be77au,
    0x593105e5u, 0xa2fb1c6u,  0xa79ffb0cu, 0x6609a23fu, 0x371e5684u, 0xe9871b29u, 0x9aca0c7eu, 0xf57fa59fu,
    0xd5a39415u, 0xd88246a2u, 0x37d14c68u, 0xaf680615u, 0xb3b0f8bdu, 0x95f529f0u, 0x6116095au, 0x25220a77u,
    0xaa454fd4u, 0x96e5bdc7u, 0xa8d4f9dfu, 0x24cc428eu, 0x27911ec0u, 0x66db54au,  0xc4396380u, 0x3385ea2u,
};
