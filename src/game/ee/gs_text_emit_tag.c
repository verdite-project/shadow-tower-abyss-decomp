#include "game/ee.h"

typedef int TI __attribute__((mode(TI)));

typedef union {
    TI q;
    s32 w[4];
} Q;

void GsText_EmitTag(GsTextVertex *v) {
    s32 i;
    Q q;
    f32 y;
    s32 **pp;
    s32 *p;
    GsTextState *g;

    for (i = 0; i < 4; i++, v++) {
        gs_text_00201E5C->cursor.w[0] = v->uv.w[0];
        gs_text_00201E5C->cursor.w[1] = v->uv.w[1];
        gs_text_00201E5C->cursor.w[2] = 0x3F800000;
        {
            s32 **a = &gs_text_00201E5C->cursor.w;
            s32 *b = *a;

            b[3] = 0;
            b += 4;
            *a = b;
        }
        q.w[0] = (v->pos[0] + 1728.0f) * 16.0f;
        y = 224.0f - v->pos[1];
        g = gs_text_00201E5C;
        if (g->u.flags & (0x8000ULL << 36)) {
            y *= 0.5f;
        }
        q.w[1] = (2048.0f - y) * 16.0f;
        q.w[2] = 0x1000000;
        q.w[3] = 0;
        pp = &g->cursor.w;
        p = *pp;
        *(TI *)p = q.q;
        p += 4;
        *pp = p;
    }
}
