#include "game/ee.h"
#include "sdk/stdlib.h"

GsGlyph *GsText_FindGlyph(u16 key) {
    s32 lo, hi, mid;
    GsFontRange *e;

    lo = 0;
    if (gs_text_00201E5C->font == 0) {
        exit(1);
    }
    hi = gs_text_00201E5C->font->range_count - 1;
    while (1) {
        mid = (lo + hi) / 2;
        e = (GsFontRange *)((u8 *)gs_text_00201E5C->font + gs_text_00201E5C->font->ranges) + mid;
        if (key < e->lo) {
            if (lo >= hi) {
                break;
            }
            hi = mid - 1;
            continue;
        }
        if (key > e->hi) {
            if (lo >= hi) {
                break;
            }
            lo = mid + 1;
            continue;
        }
        return (GsGlyph *)((u8 *)gs_text_00201E5C->font + gs_text_00201E5C->font->glyphs) +
               (e->base + key - e->lo);
    }
    return 0;
}
