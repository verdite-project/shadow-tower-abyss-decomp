#include "common.h"
#include "m2c.h"
#include "game/ui_types.h"
#include "game/data.h"
#include "game/ui.h"

typedef struct {
    u32 n;
    UiSprite *items;
} List;

typedef struct {
    Qword a;
    Float4 b;
    f32 c0;
    f32 c4;
    s32 c8;
    Word1b cc;
    f32 d0;
    f32 d4;
    f32 d8;
    f32 dc;
} P;

void Ui_SetGlobalFlag(s32 *arg0_in) {
    s32 arg0 = (s32)arg0_in;

    ui_global_sbss_00202070 = arg0;
}

void Ui_DrawElemWrap(UiElem *e, UiSpriteGroup *g) {
    Ui_DrawElem(e, g);
}

void Ui_DrawList(UiElem *o, UiSpriteGroup *l, void (*fn)(), s32 arg) {
    Word1b c;
    Qword r;
    P p;
    u32 i;
    UiSprite *it;
    f32 sx;
    f32 sy;
    f32 t;
    u8 cg;
    u8 cb;
    u8 cr;
    u8 ca;

    for (i = 0; i < l->count; i++) {
        cg = o->color.b[1];
        cb = o->color.b[2];
        cr = o->color.b[0];
        ca = o->color.b[3];
        c.c.r = (cr >> 1) | (cr >= 0x80);
        c.c.g = (cg >> 1) | (cg >= 0x80);
        c.c.b = (cb >> 1) | (cb >= 0x80);
        c.c.a = (ca >> 1) | (ca >= 0x80);
        it = &l->sprites[i];
        sx = o->scale_x;
        sy = o->scale_y;
        t = sx * (it->rect[0] * o->zoom_x);
        r.f[0] = t + o->ofs_x;
        t = sy * (it->rect[1] * o->zoom_y);
        r.f[1] = t + o->ofs_y;
        t = sx * (it->rect[2] * o->zoom_x);
        r.f[2] = t + o->ofs_x;
        t = sy * (it->rect[3] * o->zoom_y);
        r.f[3] = t + o->ofs_y;
        p.c0 = 1.0f;
        p.c4 = 1.0f;
        p.d0 = o->x;
        p.d4 = o->y;
        p.d8 = r.f[0] + o->x;
        p.dc = r.f[1] + o->y;
        p.c8 = l->sprites[i].tex;
        p.b = l->sprites[i].uv;
        p.a = r;
        p.cc = c;
        fn(&p, o->id, l->sprites[i].mode, arg);
    }
}

s32 ui_global_sbss_00202070;
