#include "game/gfx.h"
#include "game/texture.h"
#include "game/data.h"
#include "sdk/math.h"
#include "game/ui.h"

typedef struct {
    Qword q[9];
} E;

extern Qword ui_gauge_bss_0048C4B0[];
extern s32 draw_sbss_00201F3C;

// mwcc=mwcps2-3.0b38-030307
void Ui_BeginSprites(void) {
    Qword q;
    Qword *p;
    u32 i;

    if (ui_draw_sbss_0020206C > 0) {
        if (ui_draw_sdata_00201CD4 != 0) {
            Tex_BindFlush((Texture *)ui_draw_sdata_00201CD4);
        }
        p = (Qword *)(s32)GsPkt_Alloc(ui_draw_sbss_0020206C * 9 + 3);
        q.q = 0;
        q.w[0] = (ui_draw_sbss_0020206C * 9 + 2) | 0x10000000;
        q.w[3] = ((ui_draw_sbss_0020206C * 9 + 1) << 16) | 0x6C00C000;
        p[0] = q;
        if (ui_draw_sdata_00201CD4 != 0) {
            q.q = 0;
            q.d[0] = (u64)ui_draw_sbss_0020206C | (0x8000 | ((u64)0x90AE4000 << 32));
            q.d[1] = 0x3434343E | ((u64)4 << 32);
            p[1] = q;
            p += 2;
        } else {
            q.q = 0;
            q.d[0] = (u64)ui_draw_sbss_0020206C | (0x8000 | ((u64)0x90A64000 << 32));
            q.d[1] = 0x3434343E | ((u64)4 << 32);
            p[1] = q;
            p += 2;
        }
        ui_draw_sdata_00201CD4 = -1;
        for (i = 0; i < ui_draw_sbss_0020206C * 9; i++) {
            *p++ = ui_gauge_bss_0048C4B0[i];
        }
        q.q = 0;
        q.w[2] = draw_sbss_00201F3C | 0x15000000;
        q.w[3] = 0x11000000;
        *p = q;
        GsPkt_CloseChain();
        ui_draw_sbss_0020206C = 0;
    }
}

static inline void rot(Vec2 *p, f32 *m) {
    Vec2 t;

    t.x = p->x * m[0] + p->y * m[1];
    t.y = p->x * m[2] + p->y * m[3];
    *p = t;
}

void Ui_DrawSprite(s32 id, void *r_in, void *uv_in, void *col_in, void *m_in, s32 mode) {
    f32 *r = (f32 *)r_in;
    f32 *uv = (f32 *)uv_in;
    u8 *col = (u8 *)col_in;
    f32 *m = (f32 *)m_in;
    Vec2 p0, p1, p2, p3;
    Qword q;
    Qword *p;

    if (col[3] < 2) {
        return;
    }
    switch (mode) {
    default:
        p0.x = r[0];
        p0.y = r[1];
        p1.x = r[0];
        p1.y = r[3];
        p2.x = r[2];
        p2.y = r[1];
        p3.x = r[2];
        p3.y = r[3];
        break;
    case 1:
        p0.x = r[2];
        p0.y = r[1];
        p1.x = r[2];
        p1.y = r[3];
        p2.x = r[0];
        p2.y = r[1];
        p3.x = r[0];
        p3.y = r[3];
        break;
    case 2:
        p0.x = r[0];
        p0.y = r[3];
        p1.x = r[0];
        p1.y = r[1];
        p2.x = r[2];
        p2.y = r[3];
        p3.x = r[2];
        p3.y = r[1];
        break;
    case 3:
        p0.x = r[2];
        p0.y = r[3];
        p1.x = r[2];
        p1.y = r[1];
        p2.x = r[0];
        p2.y = r[3];
        p3.x = r[0];
        p3.y = r[1];
        break;
    }
    rot(&p0, m);
    rot(&p1, m);
    rot(&p2, m);
    rot(&p3, m);
    p0.x += m[4];
    p0.y += m[5];
    p1.x += m[4];
    p1.y += m[5];
    p2.x += m[4];
    p2.y += m[5];
    p3.x += m[4];
    p3.y += m[5];
    if (ui_draw_sdata_00201CD4 != id || ui_draw_sbss_0020206C >= 16) {
        Ui_BeginSprites();
        ui_draw_sdata_00201CD4 = id;
    }
    p = ((Qword(*)[9])ui_gauge_bss_0048C4B0)[ui_draw_sbss_0020206C];
    q.w[0] = (((col[3] * ui_draw_sdata_00201CD8) / 128) << 24) | (col[2] << 16) | (col[1] << 8) |
             col[0];
    q.w[1] = 0;
    q.w[2] = 1;
    q.w[3] = 0;
    p[0] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    p[1] = q;
    q.w[0] = (u32)(16.0f * p0.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p0.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    p[2] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * (uv[1] + uv[3])) - 8;
    q.w[2] = 0;
    q.w[3] = 0;
    p[3] = q;
    q.w[0] = (u32)(16.0f * p1.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p1.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    p[4] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) - 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    p[5] = q;
    q.w[0] = (u32)(16.0f * p2.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p2.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    p[6] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) - 8;
    q.w[1] = (u32)(16.0f * (uv[3] + uv[1])) - 8;
    q.w[2] = 0;
    q.w[3] = 0;
    p[7] = q;
    q.w[0] = (u32)(16.0f * p3.x) + 0x6C00;
    q.w[1] = (u32)(16.0f * p3.y) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    p[8] = q;
    ui_draw_sbss_0020206C++;
}

void Ui_SetAlphaClamped(s32 v) {
    if (v < 0) {
        v = 0;
    }
    if (v > 0x80) {
        v = 0x80;
    }
    ui_draw_sdata_00201CD8 = v;
}

void Ui_DrawSpriteRotated(s32 a0, f32 *r, f32 *uv, u8 *col, f32 ang) {
    f32 cx, cy, hw, hh, s, c;
    E *e;
    Qword q;

    if (col[3] < 2) {
        return;
    }
    if (ui_draw_sdata_00201CD4 != a0 || ui_draw_sbss_0020206C >= 16) {
        Ui_BeginSprites();
        ui_draw_sdata_00201CD4 = a0;
    }
    e = ((E *)ui_gauge_bss_0048C4B0) + ui_draw_sbss_0020206C;
    hw = 0.5f * (r[2] - r[0]);
    hh = 0.5f * (r[3] - r[1]);
    cx = r[0] + hw;
    cy = r[1] + hh;
    s = sinf(ang);
    c = cosf(ang);
    q.w[0] = col[0] |
             ((col[1] << 8) | ((col[2] << 16) | ((col[3] * ui_draw_sdata_00201CD8 / 128) << 24)));
    q.w[1] = 0;
    q.w[2] = 1;
    q.w[3] = 0;
    e->q[0] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    e->q[1] = q;
    q.w[0] = (u32)(16.0f * (cx + (c * -hw - s * -hh))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (s * -hw + c * -hh))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    e->q[2] = q;
    q.w[0] = (u32)(16.0f * uv[0]) + 8;
    q.w[1] = (u32)(16.0f * (uv[1] + uv[3])) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    e->q[3] = q;
    q.w[0] = (u32)(16.0f * (cx + (c * -hw - s * hh))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (s * -hw + c * hh))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = -1;
    e->q[4] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) + 8;
    q.w[1] = (u32)(16.0f * uv[1]) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    e->q[5] = q;
    q.w[0] = (u32)(16.0f * (cx + (c * hw - s * -hh))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (s * hw + c * -hh))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    e->q[6] = q;
    q.w[0] = (u32)(16.0f * (uv[2] + uv[0])) + 8;
    q.w[1] = (u32)(16.0f * (uv[3] + uv[1])) + 8;
    q.w[2] = 0;
    q.w[3] = 0;
    e->q[7] = q;
    q.w[0] = (u32)(16.0f * (cx + (c * hw - s * hh))) + 0x6C00;
    q.w[1] = (u32)(16.0f * (cy + (s * hw + c * hh))) + 0x7200;
    q.w[2] = 0x10;
    q.w[3] = 0;
    e->q[8] = q;
    ui_draw_sbss_0020206C++;
}

s32 ui_draw_sdata_00201CD4 = -1;
s32 ui_draw_sdata_00201CD8 = 0x80;
s32 ui_draw_sbss_0020206C;
