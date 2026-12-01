#include "common.h"

extern const u16 sjis_table81_001FE998[31][0xBD];
extern const u16 sjis_table_e0_001F3AE0[11][0xBD];

/* Decodes one Shift-JIS character at s into *out (0xFFFF when the trail byte
 * is not in a table) and returns the next character, or 0 at the end. */
u8 *Sjis_DecodeChar(u16 *out, u8 *s) {
    u32 c;
    u8 row;
    u8 *p;

    *out = -1;
    c = *s;
    if (*(s8 *)s == 0) {
        *out = 0;
        return 0;
    }
    p = s;
    if ((u8)c < 0x81) {
        *out = *p;
        return p + 1;
    }
    if ((u8)c < 0xA0) {
        p++;
        row = c - 0x81;
        if ((u8)(*p - 0x40) >= 0xBD) {
            return p;
        }
        *out = sjis_table81_001FE998[row][*p - 0x40];
        return p + 1;
    }
    if ((u8)c < 0xA1) {
        *out = *p;
        return p + 1;
    }
    if ((u8)c < 0xE0) {
        /* half-width katakana: U+FF61.. */
        *out = *p - 0x140;
        return p + 1;
    }
    if ((u8)c < 0xEB) {
        p++;
        row = c - 0xE0;
        if ((u8)(*p - 0x40) >= 0xBD) {
            return p;
        }
        *out = sjis_table_e0_001F3AE0[row][*p - 0x40];
        return p + 1;
    }
    *out = *p;
    return p + 1;
}
