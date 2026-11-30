/* NEAR: 71 of 82 instructions match (11 words). ee-gcc copies the input pointer before
 * testing for NUL and uses that copy for the final single-byte case.
 * More exactly: retail keeps two pointers, the parameter (a1: NUL test, first-byte
 * load and the final `else` single-byte case) and a cursor copy (a2 = a1, made in
 * the delay slot of the `c < 0x81` branch) used by every other case and bumped in
 * place for the two-byte cases. Ours has one pseudo (entry copy at the top, all
 * cases on a2).
 * Tried in round 2 (none beat this file): a separate cursor `p = s` at the top or
 * after the NUL test with the final case on `s` or `p` (192 combos of param type
 * u8/s8/char/void *, c type, NUL-test form, `p++` vs `*++p`: best 11, most 21);
 * `u8 *t = s` saved for the final case; a GNU range switch (gcc builds a
 * balanced tree, 89); 2-byte decode / whole chain in static inlines (74-76);
 * the single-byte case as a `goto single` block at the end (54-59); else-if
 * chain, nested ifs, inverted last test (54-56); u64/s64 parameter, `register`,
 * volatile copy. gcc's cse/gcse fold the copy into the parameter every time. */
#include "common.h"
extern const u16 gSjisTable81_001FE998[31][0xBD];
extern const u16 gSjisTableE0_001F3AE0[11][0xBD];

u8 *Sjis_DecodeChar_2_001E5B18(u16 *out, u8 *s) {
    u32 c;
    u8 row;

    *out = -1;
    c = *s;
    if (*(s8 *)s == 0) {
        *out = 0;
        return 0;
    }
    if ((u8)c < 0x81) {
        *out = *s;
        return s + 1;
    }
    if ((u8)c < 0xA0) {
        s++;
        row = c - 0x81;
        if ((u8)(*s - 0x40) >= 0xBD) return s;
        *out = gSjisTable81_001FE998[row][*s - 0x40];
        return s + 1;
    }
    if ((u8)c < 0xA1) {
        *out = *s;
        return s + 1;
    }
    if ((u8)c < 0xE0) {
        *out = *s - 0x140;
        return s + 1;
    }
    if ((u8)c < 0xEB) {
        s++;
        row = c - 0xE0;
        if ((u8)(*s - 0x40) >= 0xBD) return s;
        *out = gSjisTableE0_001F3AE0[row][*s - 0x40];
        return s + 1;
    }
    *out = *s;
    return s + 1;
}
