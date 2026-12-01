#include "common.h"

typedef struct {
    u8 pad[9];
    u8 type;
    u8 pada[6];
    Vec a;
    u8 pad2[0x10];
    Vec b;
} O;

extern f32 (*credits_interp_color_data_001F3AC8[])(O *);

Vec Credits_InterpRect(s32 a1, O *o) {
    Vec r;

    if (credits_interp_color_data_001F3AC8[o->type]) {
        f32 t = credits_interp_color_data_001F3AC8[o->type](o);

        r.x = o->a.x + t * (o->b.x - o->a.x);
        r.y = o->a.y + t * (o->b.y - o->a.y);
        r.z = o->a.z + t * (o->b.z - o->a.z);
        r.w = o->a.w + t * (o->b.w - o->a.w);
    }
    return r;
}
