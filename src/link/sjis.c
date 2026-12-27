#include "link/sjis.h"
#include "engine/data.h"
#include "link/wifi.h"

/* Converts up to length Unicode characters of src to Shift JIS in dest, or
 * until src's 0 terminator. */
void convertUnicodeToSjis(char *dest, const u16 *src, u16 length) {
    u16 code;
    u16 sjis;

    while (*src != 0 && length-- != 0) {
        code = *src++;
        if (code == 0xA5) {
            sjis = 0x5C;
        } else if (code == 0x5C) {
            sjis = 0x815F;
        } else if (code == 0x203E) {
            sjis = 0x7E;
        } else if (code == 0xD || code == 0xA) {
            sjis = code;
        } else if (code >= 0x20 && code < 0x7E) {
            sjis = code;
        } else if (code >= 0xA2 && code <= 0xF7) {
            sjis = findSjisCode(code, data_02127eb0, 0xAB);
        } else if (code >= 0xFF61 && code <= 0xFF9F) {
            sjis = (u16) (code - 0xFEC0);
        } else if (code == 0x4EDD) {
            sjis = 0x8157;
        } else if (code >= 0xFF01 && code <= 0xFFE5) {
            if (code >= 0xFF10 && code <= 0xFF19) {
                sjis = (u16) (code + 0xFFFF833F);
            } else if (code >= 0xFF21 && code <= 0xFF3A) {
                sjis = (u16) (code + 0xFFFF833F);
            } else if (code >= 0xFF41 && code <= 0xFF5A) {
                sjis = (u16) (code + 0xFFFF8340);
            } else {
                sjis = findSjisCode(code, data_02127e8c, 0x54);
            }
        } else if (code >= 0x3000 && code <= 0x30FE) {
            if (code >= 0x3041 && code <= 0x3093) {
                sjis = (u16) (code + 0x525E);
            } else if (code >= 0x30A1 && code <= 0x30F6) {
                sjis = (u16) (code + 0x529F);
                if (code >= 0x30E0) {
                    sjis++;
                }
            } else {
                sjis = findSjisCode(code, data_02127e80, 0x6C);
            }
        } else if (code >= 0x391 && code <= 0x3A9) {
            sjis = (u16) (code + 0x800E);
            if (code >= 0x3A3) {
                sjis--;
            }
        } else if (code >= 0x3B1 && code <= 0x3C9) {
            sjis = (u16) (code + 0x800E);
            if (code >= 0x3C3) {
                sjis--;
            }
        } else if (code == 0x401) {
            sjis = 0x8446;
        } else if (code >= 0x410 && code <= 0x42F) {
            sjis = (u16) (code + 0x8030);
            if (code >= 0x416) {
                sjis++;
            }
        } else if (code >= 0x430 && code <= 0x44F) {
            sjis = (u16) (code + 0x8040);
            if (code >= 0x436) {
                sjis++;
                if (code >= 0x43E) {
                    sjis++;
                }
            }
        } else if (code == 0x451) {
            sjis = 0x8476;
        } else if (code >= 0x2500 && code <= 0x254B) {
            sjis = findSjisCode(code, data_02127e00, 0x20);
        } else if ((code >= 0x2010 && code <= 0x2312) || (code >= 0x25A0 && code <= 0x266F)) {
            sjis = findSjisCode(code, data_02127ef0, 0xA0);
        } else {
            sjis = 0x8140;
        }
        if (sjis & 0xFF00) {
            *dest++ = sjis >> 8;
        }
        *dest++ = sjis;
    }
}

/* The Shift JIS code of a Unicode one, looked up in count + 1 pairs of {Shift
 * JIS, Unicode} (data_02127e00 and others, for convertUnicodeToSjis), or 0x8140, the
 * Shift JIS space. */
u16 findSjisCode(u16 code, u16 *table, s32 count) {
    count++;
    while (count-- != 0) {
        if (table[1] == code) {
            return table[0];
        }
        table += 2;
    }
    return 0x8140;
}

/* The work of a local link. */
struct LinkWork *getLinkWork(void) {
    return LINK_WORK;
}

/* The work of a link over Wi-Fi. */
struct WifiWork *getWifiWork(void) {
    return LINK_WORK;
}
