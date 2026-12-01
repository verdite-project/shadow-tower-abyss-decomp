#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/gfx.h"

typedef struct {
    u8 pad[0x23];
    u8 on;
    u8 pad2[0xC];
} E_PointLight_Update;

typedef struct {
    f32 f[6];
    u8 pad[0xB0 - 0x18];
    E_PointLight_Update e[2][32];
    u8 padCB0[4];
    u16 n[2];
} S;

typedef struct {
    u8 b[4];
    u16 h;
    u8 c;
} C;

typedef struct {
    u8 b[0x600];
} E_PointLightGroup_Clear;

typedef struct {
    u8 pad[0xB0];
    Rec30 ents[2][32];
} W;

typedef struct {
    Vec v;
    f32 x10, x14, x18;
    u8 x1C, x1D, x1E, x1F;
    u16 x20;
    u8 x22, x23;
    u8 pad[0xC];
} __attribute__((aligned(16))) S30;
typedef struct {
    u8 pad[0x20];
    S30 a;
    S30 b;
    S30 c;
    u8 pad2[0xCC0 - 0xB0];
} Big;
extern f32 point_light_bss_0030C424[];
extern f32 point_light_bss_0030C428[];
extern f32 point_light_bss_0030C42C[];
extern f32 D_0030C434[];
extern u8 point_light_bss_0030C3E0[0x40];
extern Vec matrix_from_data_001F2150;
extern C point_light_bss_0030C48C[];
extern u16 D_0030D0D4[];
typedef union {
    f32 a[1];
    Big b;
    S c[1];
} U_gPointLightBss_0030C420;
extern U_gPointLightBss_0030C420 point_light_bss_0030C420;
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */

extern f32 D_0030C430[];
f32 PointLight_CalcIntensity(Ent_PointLight_CalcIntensity *e) {
    Vec v;
    Vec n;
    f32 k = 0.01f * e->x10;
    f32 s = e->x18;
    f32 d;
    f32 r;

    sceVu0CopyVector(&v, &e->a);
    v.w = 1.0f;
    sceVu0ApplyMatrix(&v, (Vec *)point_light_bss_0030C3E0, &v);
    sceVu0Normalize(&n, &v);
    d = sceVu0InnerProduct(&n, &matrix_from_data_001F2150);
    d += s;
    if (d < 0.0f) {
        return 0.0f;
    }
    k *= d / (1.0f + s);
    r = sqrtf(sceVu0InnerProduct(&v, &v));
    if (e->a.w < r) {
        return 0.0f;
    }
    k *= powf(1.0f - r / e->a.w, e->x14);
    point_light_bss_0030C420.a[0] += e->b1C * k;
    point_light_bss_0030C424[0] += e->b1D * k;
    point_light_bss_0030C428[0] += e->b1E * k;
    point_light_bss_0030C42C[0] += e->b1F * k;
    D_0030C430[0] += e->h20 * k;
    D_0030C434[0] += e->b22 * k;
    return k;
}

void PointLight_Update(void *arg0) {
    s32 i;
    s32 j;
    s32 cnt;
    f32 sum;
    f32 inv;

    cnt = 0;
    sum = 0.0f;
    point_light_bss_0030C420.c[0].f[0] = 0.0f;
    point_light_bss_0030C420.c[0].f[1] = 0.0f;
    point_light_bss_0030C420.c[0].f[2] = 0.0f;
    point_light_bss_0030C420.c[0].f[3] = 0.0f;
    point_light_bss_0030C420.c[0].f[4] = 0.0f;
    point_light_bss_0030C420.c[0].f[5] = 0.0f;
    sceVu0CopyMatrix((Vec *)point_light_bss_0030C3E0, arg0);
    for (i = 0; i < 2; i++) {
        if (point_light_bss_0030C420.c[0].n[i]) {
            for (j = 0; j < 32; j++) {
                if (point_light_bss_0030C420.c[0].e[i][j].on) {
                    sum += PointLight_CalcIntensity((void *)&point_light_bss_0030C420.c[0].e[i][j]);
                    cnt++;
                }
            }
        }
    }
    if (cnt) {
        inv = 1.0f / sum;
        point_light_bss_0030C48C[0].b[0] = point_light_bss_0030C420.c[0].f[0] * inv;
        point_light_bss_0030C48C[0].b[1] = point_light_bss_0030C420.c[0].f[1] * inv;
        point_light_bss_0030C48C[0].b[2] = point_light_bss_0030C420.c[0].f[2] * inv;
        point_light_bss_0030C48C[0].b[3] = point_light_bss_0030C420.c[0].f[3] * inv;
        point_light_bss_0030C48C[0].h = point_light_bss_0030C420.c[0].f[4] * inv;
        point_light_bss_0030C48C[0].c = point_light_bss_0030C420.c[0].f[5] * inv;
    } else {
        inv = 1.0f;
        point_light_bss_0030C48C[0].b[0] = point_light_bss_0030C420.c[0].f[0] * inv;
        point_light_bss_0030C48C[0].b[1] = point_light_bss_0030C420.c[0].f[1] * inv;
        point_light_bss_0030C48C[0].b[2] = point_light_bss_0030C420.c[0].f[2] * inv;
        point_light_bss_0030C48C[0].b[3] = point_light_bss_0030C420.c[0].f[3] * inv;
        point_light_bss_0030C48C[0].h = point_light_bss_0030C420.c[0].f[4] * inv;
        point_light_bss_0030C48C[0].c = point_light_bss_0030C420.c[0].f[5] * inv;
    }
    ScreenFx_SetFlashParams(point_light_bss_0030C48C[0].b[0], point_light_bss_0030C48C[0].b[1],
            point_light_bss_0030C48C[0].b[2], point_light_bss_0030C48C[0].b[3],
            point_light_bss_0030C48C[0].h, point_light_bss_0030C48C[0].c);
}

void PointLight_OffsetAll(f32 *arg0) {
    s32 i;
    s32 j;
    u8 *p;
    u8 *q;
    u8 *r;

    i = 0;
    p = ((u8 *)point_light_bss_0030C420.c);
    q = ((u8 *)point_light_bss_0030C420.c);
    do {
        j = 0;
        if (*(u16 *)(p + 0xCB4) != 0) {
            r = q;
            do {
                if (r[0xD3] != 0) {
                    sceVu0AddVector(r + 0xB0, r + 0xB0, arg0);
                }
                j++;
                r += 0x30;
            } while (j < 0x20);
        }
        i++;
        p += 2;
        q += 0x600;
    } while (i < 2);
}

void PointLightGroup_Clear(s32 i) {
    memset(((E_PointLightGroup_Clear *)point_light_bss_0030C420.c)[i].b + 0xB0, 0, 0x600);
    D_0030D0D4[i] = 0;
}

s32 PointLight_Add(
        s32 idx, Vec *v, f32 f0, f32 f1, f32 f2, f32 f3, u8 c0, u8 c1, u8 c2, u8 c3, u16 h, u8 c4) {
    s32 i;
    s32 id;
    Rec30 *e;

    for (i = 0; i < 32; i++) {
        if (((W *)point_light_bss_0030C420.c)->ents[idx & 1][i].used == 0) {
            id = i + (idx & 1) * 32;
            goto found;
        }
    }
    id = -1;
found:
    if (id == -1) {
        return id;
    }
    e = &((W *)point_light_bss_0030C420.c)->ents[(u32)id >> 5][id & 31];
    sceVu0CopyVector(&e->a, v);
    e->a.w = f0;
    e->x10 = f2;
    e->x14 = f3;
    e->x18 = f1;
    e->used = 1;
    e->b1C = c0;
    e->b1D = c1;
    e->b1E = c2;
    e->b1F = c3;
    e->h20 = h;
    e->b22 = c4;
    D_0030D0D4[idx]++;
    return id;
}

void PointLight_Init(void) {
    memset(&point_light_bss_0030C420.b, 0, 0xCC0);
    sceVu0CopyVector(&point_light_bss_0030C420.b.c.v, &zero_vec_003139A0);
    point_light_bss_0030C420.b.c.v.w = 40000.0f;
    point_light_bss_0030C420.b.c.x18 = 100.0f;
    point_light_bss_0030C420.b.c.x10 = 1.0f;
    point_light_bss_0030C420.b.c.x14 = 0.1f;
    point_light_bss_0030C420.b.c.x23 = 1;
    point_light_bss_0030C420.b.c.x1C = 0x18;
    point_light_bss_0030C420.b.c.x1D = 8;
    point_light_bss_0030C420.b.c.x1E = 8;
    point_light_bss_0030C420.b.c.x1F = 8;
    point_light_bss_0030C420.b.c.x20 = 0x40;
    point_light_bss_0030C420.b.c.x22 = 0x78;
    point_light_bss_0030C420.b.a = point_light_bss_0030C420.b.c;
    point_light_bss_0030C420.b.b = point_light_bss_0030C420.b.c;
}

/* .bss */
U_gPointLightBss_0030C420 point_light_bss_0030C420;
u8 point_light_bss_0030C3E0[0x40];
