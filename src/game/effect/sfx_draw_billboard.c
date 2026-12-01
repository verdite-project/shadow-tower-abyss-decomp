#include "actor.h"
#include "game/fx.h"
#include "game/gfx.h"
#include "game/map_object.h"

typedef struct {
    u32 t : 3;
    u32 b3 : 1;
    u32 A : 2;
    u32 B : 2;
    u32 C : 2;
    u32 D : 2;
    u32 fix : 8;
    u32 b20 : 1;
    u32 r : 11;
    u8 e0 : 5;
    u8 e5 : 1;
    u8 e6 : 1;
    u8 e7 : 1;
} S;

typedef struct {
    u8 pad[7];
    u8 g0 : 7;
    u8 g7 : 1;
    u8 pad8[2];
    u8 a0 : 1;
    u8 a1 : 7;
    u8 padB[0x39];
    f32 x44;
} M;

typedef struct {
    u8 pad[8];
    u16 x8;
    u8 padA[6];
    s8 *x10;
} Sub;

typedef struct {
    u8 pad[0x17C];
    f32 x17C;
    u8 pad180[8];
    u8 g0 : 2;
    u8 g2 : 1;
    u8 g3 : 5;
    u8 pad189[0x87];
    FxEmitter *x210;
} E;

typedef struct {
    u8 pad[0x4C];
    f32 x4C;
    u8 pad50[0x120 - 0x50];
} B;

typedef struct {
    f32 x, y, z;
    u8 pad[0x2B - 12];
    u8 a;
    u8 pad2[4];
} C;

typedef struct {
    C c[2];
} CC;

typedef struct {
    u8 pad[0x20];
    f32 x20;
    f32 x24;
    f32 x28;
    f32 x2C;
} R;

extern s32 sfx_all_sbss_00201F2C;
extern s32 sfx_draw_billboard_sbss_00201F40;
extern B *sfx_system_sbss_00201FC0;
extern CC *sfx_all_sbss_00201FD0;
extern FxLink *sfx_system_sbss_00201FD4;
extern f32 matrix_from_data_001F2160[0x4];

f32 Vec_Distance(Vec *, Vec *);

void Sfx_DrawBillboard(E *e, Sub *sub, M *m, S *s) {
    Vec t;
    Qword tag;
    u64 tes;
    u64 tst;
    u8 ca;
    u8 b;
    s32 alt;
    u8 d;
    u8 cc;
    u8 fix;
    u8 th;
    u8 ab;
    u16 idx;
    B *bp;
    CC *cp;
    C *c;
    u8 *pa;
    R *r;
    f32 lo;
    f32 hi;
    f32 a0;
    f32 a1;
    f32 f;
    f32 g;
    void *ap;
    s32 ok;
    s32 fl;
    s32 ofs;

    if (s->t == 1 && sub->x10) {
        Tex_Bind(sub->x10);
        GsPkt_CloseChain();
    }
    alt = 0;
    if (m->x44 == 0.0f && !(e->g2 != 0) != 0) {
        alt = 1;
    }
    ab = s->e5 ? 1 : 3;
    tes = ((u64)ab << 17) | 0x11011;
    tst = ((u64)s->e6 << 32) | 0x3A000118;
    ca = s->A;
    b = s->B;
    cc = s->C;
    d = s->D;
    fix = s->fix;
    th = s->b20;
    if (alt) {
        cc = 2;
        fix = 0;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4E, tst);
    GsPkt_SetReg(0x47, tes);
    GsPkt_SetReg(0x42, (u64)ca | ((u64)b << 2) | ((u64)cc << 4) | ((u64)d << 6) | ((u64)fix << 32));
    GsPkt_SetReg(0x49, th);
    GsPkt_Flush();
    for (idx = sub->x8; idx != 0xFFFF; idx = sfx_system_sbss_00201FD4[idx].sibling) {
        bp = &sfx_system_sbss_00201FC0[idx];
        cp = &sfx_all_sbss_00201FD0[idx];
        if (!m->a0) {
            pa = &cp->c[sfx_all_sbss_00201F2C].a;
            t.x = cp->c[sfx_all_sbss_00201F2C].x;
            t.y = cp->c[sfx_all_sbss_00201F2C].y;
            t.z = cp->c[sfx_all_sbss_00201F2C].z;
            t.w = 1.0f;
            r = (R *)Map_GetDefaultLight();
            lo = r->x20;
            hi = r->x24;
            a0 = r->x28;
            a1 = r->x2C;
            ok = 0;
            if (player_sbss_002022E4 && player_sbss_002022E4->unk518) {
                ok = 1;
            }
            if (ok) {
                ap = &player_sbss_002022E4->body->ctl.pos;
            } else {
                ap = matrix_from_data_001F2160;
            }
            f = (Vec_Distance(ap, &t) - lo) / (hi - lo);
            if (1.0f < f) {
                f = 1.0f;
            }
            if (0.0f < f) {
                f = a0 + f * (a1 - a0);
                g = 1.0f - f;
            } else {
                g = 1.0f;
            }
            if (g < 0.05f) {
                g = 0.05f;
            }
            *pa = e->x17C * (bp->x4C * e->x210->x84.v[2]);
            *pa = u2fScale(*pa, g);
        }
        fl = m->g7;
        ofs = sfx_draw_billboard_sbss_00201F40;
        c = &cp->c[sfx_all_sbss_00201F2C];
        {
            Qword *q = (Qword *)GsPkt_Alloc(6);

            tag.q = 0;
            tag.w[0] = 0x10000001;
            tag.w[3] = 0x6C018000;
            q[0] = tag;
            f = 0.0f;
            tag.f[0] = f;
            tag.f[1] = f;
            f = fl ? 200.0f : f;
            tag.f[2] = f;
            tag.w[3] = 0;
            q[1] = tag;
            tag.q = 0;
            tag.w[0] = 0x10000001;
            tag.w[3] = 0x6C01C001;
            q[2] = tag;
            tag.q = 0;
            tag.d[0] = ((u64)0xA0000000 << 32) | 0x8001;
            tag.d[1] = ((u64)0x43 << 32) | 0x434343E0;
            q[3] = tag;
            tag.q = 0;
            tag.w[0] = 0x30000003;
            tag.w[1] = (u32)c;
            tag.w[3] = 0x6C03C002;
            q[4] = tag;
            tag.q = 0;
            tag.w[0] = 0x10000000;
            tag.w[2] = ofs | 0x15000000;
            tag.w[3] = 0x11000000;
            q[5] = tag;
        }
        GsPkt_CloseChain();
    }
    Gfx_ResetBlendState();
}
