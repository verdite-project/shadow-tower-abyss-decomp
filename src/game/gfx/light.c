#include "m2c.h"
#include "game/gfx.h"
#include "game/data.h"
#include "sdk/string.h"
#include "sdk/math.h"

typedef struct {
    u8 d[0x40];
} E;

typedef struct {
    Vec a;
    Vec b;
    Vec c;
    f32 x30;
    f32 x34;
    Rec1c fl;
    u8 pad[7];
} Ent_Light_UpdateModel;

typedef struct {
    Ent_Light_UpdateModel sp[4];
    Ent_Light_UpdateModel ents[2][64];
    u16 x2100[2];
    u16 cnt[2];
} W_Light_UpdateModel;

typedef struct {
    u8 b[0x1000];
} E_LightGroup_Clear;

typedef struct {
    char pad[0x100];
    Byte64 e[0x3C];
} B_LightGroup_Clear;

typedef struct {
    Vec a;
    Vec b;
    Vec c;
    f32 x30;
    f32 x34;
    Rec1c fl;
    u8 pad[7];
} Ent_Light_Add;

extern s32 light_bss_0030A2D0[0x10];
extern Vec light_bss_0030A330;
extern Vec light_bss_0030A350;
extern u8 light_bss_0030A360[0x10];
extern u8 light_bss_0030A370[0x20];
extern u8 light_bss_0030A390[0x10];
extern Vec matrix_from_data_001F2150;
extern u16 light_bss_0030C3D0[0x8];
extern u16 D_0030C3D4[];
extern char light_bss_0030A310[0x10];
extern f32 light_bss_0030A39C[];
extern u8 light_bss_0030A3A0[0x10];
extern f32 light_bss_0030A3AC[];
extern u8 light_bss_0030A3B0[0x10];
extern f32 light_bss_0030A3B4[];
extern f32 light_bss_0030A3B8[];
extern f32 light_bss_0030A3BC[];
extern u8 light_bss_0030A290[0x40];
extern Vec light_bss_0030A320;
extern f32 light_bss_0030A3C0[0x804];
extern f32 light_bss_0030A3C4[];
extern Rec1c D_0030A3C8[];

f32 Light_CalcIntensity(void *a0, u8 *a1);
void sceVu0AddVector(void *, void *, void *);
u64 __fixunssfdi(f32);
void sceVu0CopyVector(void *, void *);
void sceVu0CopyMatrix(Vec *, void *);
void sceVu0InterVector(f32, Vec *, Vec *, Vec *);
void sceVu0ApplyMatrix(Vec *, Vec *, Vec *);
void sceVu0Normalize(Vec *, Vec *);
f32 sceVu0InnerProduct(Vec *, Vec *);
void sceVu0ScaleVector(Vec *, void *, f32);

void Light_OffsetAll(f32 *arg0) {
    s32 j;
    s32 i;
    u8 *h;
    u8 *b;
    E *e;

    j = 0;
    h = (u8 *)light_bss_0030A2D0;
    b = (u8 *)light_bss_0030A2D0;
    do {
        i = 0;
        if (*(u16 *)(h + 0x2104) != 0) {
            e = (E *)b;
            do {
                if (e[4].d[0x38] & 1) {
                    sceVu0AddVector(e[4].d, e[4].d, (void *)arg0);
                }
                i++;
                e++;
            } while (i < 0x40);
        }
        j++;
        h += 2;
        b += 0x1000;
    } while (j < 2);
}

void Fog_SetReg(Vec *src_in, s8 *c_in) {
    Qword *src = (Qword *)src_in;
    f32 *c = (f32 *)c_in;
    Qword q;
    Qword *p;

    q.q = 0;
    p = (Qword *)GsPkt_Alloc(2);
    q.w[0] = 0x10000001;
    q.w[3] = 0x6C010059;
    p[0].q = q.q;
    p[1].q = src->q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x3D, __fixunssfdi(c[0]) | __fixunssfdi(c[1]) << 8 | __fixunssfdi(c[2]) << 16);
    GsPkt_EndAD();
}

void Fog_ApplyDefault(void) {
    Vec c;
    Qword q;
    Qword *p;
    u64 r;
    u64 g;
    u64 b;

    q.q = 0;
    p = (Qword *)GsPkt_Alloc(1);
    q.w[0] = 0x30000001;
    q.w[1] = (u32)(((u8 *)light_bss_0030A2D0) + sfx_all_sbss_00201F2C * 32);
    q.w[3] = 0x6C010059;
    p->q = q.q;
    GsPkt_Commit();
    sceVu0CopyVector(&c, ((u8 *)light_bss_0030A2D0) + sfx_all_sbss_00201F2C * 32 + 0x10);
    GsPkt_BeginAD();
    r = __fixunssfdi(255.0f * c.x);
    g = __fixunssfdi(255.0f * c.y);
    r |= g << 8;
    b = __fixunssfdi(255.0f * c.z);
    GsPkt_SetReg(0x3D, (b << 16) | r);
    GsPkt_EndAD();
}

void Light_UpdateModel(void *a0, s32 mask) {
    Vec *h;
    Vec *h2;
    s32 i;
    s32 j;
    f32 sum;
    f32 inv;
    Vec d;
    Vec c;

    h = (Vec *)((u8 *)&(*(W_Light_UpdateModel *)light_bss_0030A2D0) + sfx_all_sbss_00201F2C * 32);
    h2 = h + 1;
    sceVu0CopyVector((Vec *)light_bss_0030A360, &zero_vec_003139A0);
    sceVu0CopyVector((Vec *)light_bss_0030A370, &zero_vec_003139A0);
    sceVu0CopyMatrix((Vec *)light_bss_0030A290, a0);
    sum = Light_CalcIntensity(&light_bss_0030A350, (Vec *)light_bss_0030A390);
    for (i = 0; i < 2; i++) {
        if ((mask & (1 << i)) && ((W_Light_UpdateModel *)light_bss_0030A2D0)->cnt[i]) {
            for (j = 0; j < 64; j++) {
                if (((W_Light_UpdateModel *)light_bss_0030A2D0)->ents[i][j].fl.b0) {
                    sum += Light_CalcIntensity(&light_bss_0030A350,
                            &((W_Light_UpdateModel *)light_bss_0030A2D0)->ents[i][j]);
                }
            }
        }
    }
    inv = 1.0f / sum;
    d.x = ((Vec *)light_bss_0030A360)->x * inv;
    d.y = ((Vec *)light_bss_0030A360)->y * inv;
    d.z = ((Vec *)light_bss_0030A360)->z * inv;
    d.w = 0.0f;
    c.x = ((Vec *)light_bss_0030A370)->x * inv;
    c.y = ((Vec *)light_bss_0030A370)->y * inv;
    c.z = ((Vec *)light_bss_0030A370)->z * inv;
    c.w = ((Vec *)light_bss_0030A370)->w * inv;
    sceVu0InterVector(0.85f, &light_bss_0030A320, &light_bss_0030A320, &d);
    sceVu0InterVector(0.85f, &light_bss_0030A330, &light_bss_0030A330, &c);
    if (h && &light_bss_0030A330) {
        h->x = light_bss_0030A330.x;
        h->y = light_bss_0030A330.y;
        h->z = 0.5f * (0.999999f - light_bss_0030A330.z);
        h->w = 0.5f * (1.0f - light_bss_0030A330.w);
    }
    sceVu0CopyVector(h2, &light_bss_0030A320);
    if (!(h2->x <= 1.0f)) {
        h2->x = 1.0f;
    }
    if (h2->x < 0.0f) {
        h2->x = 0.0f;
    }
    if (!(h2->y <= 1.0f)) {
        h2->y = 1.0f;
    }
    if (h2->y < 0.0f) {
        h2->y = 0.0f;
    }
    if (!(h2->z <= 1.0f)) {
        h2->z = 1.0f;
    }
    if (h2->z < 0.0f) {
        h2->z = 0.0f;
    }
}

void Light_CopyColor(Vec *arg0, s8 *arg1) {
    if ((arg0 == NULL) || (arg1 == NULL)) {
        return;
    }
    M2C_FIELD(arg0, f32 *, 0) = (f32)M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 4) = (f32)M2C_FIELD(arg1, f32 *, 4);
    M2C_FIELD(arg0, f32 *, 8) = (f32)(0.5f * (0.999999f - M2C_FIELD(arg1, f32 *, 8)));
    M2C_FIELD(arg0, f32 *, 0xC) = (f32)(0.5f * (1.0f - M2C_FIELD(arg1, f32 *, 0xC)));
}

f32 Light_CalcIntensity(void *a0, u8 *a1) {
    Vec v60;
    Vec v50;
    Vec v40;
    Vec v30;
    f32 r = 0.01f * *(f32 *)(a1 + 0x30);
    f32 k = *(f32 *)(a1 + 0x1C);
    f32 d;
    f32 s;

    sceVu0CopyVector(&v60, a1);
    v60.w = 1.0f;
    sceVu0ApplyMatrix(&v60, (Vec *)light_bss_0030A290, &v60);
    sceVu0Normalize(&v50, &v60);
    d = sceVu0InnerProduct(&v50, &matrix_from_data_001F2150);
    d += k;
    if (d < 0.0f) {
        return 0.0f;
    }
    r *= d / (1.0f + k);
    s = sqrtf(sceVu0InnerProduct(&v60, &v60));
    if (*(f32 *)(a1 + 0xC) < s) {
        return 0.0f;
    }
    r *= powf(1.0f - s / *(f32 *)(a1 + 0xC), *(f32 *)(a1 + 0x34));
    sceVu0ScaleVector(&v40, a1 + 0x10, r);
    sceVu0AddVector((Vec *)light_bss_0030A360, &v40, (Vec *)light_bss_0030A360);
    sceVu0ScaleVector(&v30, a1 + 0x20, r);
    sceVu0AddVector((Vec *)light_bss_0030A370, &v30, (Vec *)light_bss_0030A370);
    return r;
}

void LightGroup_Clear(s32 i) {
    memset(((E_LightGroup_Clear *)light_bss_0030A2D0)[i].b + 0x100, 0, 0x1000);
    light_bss_0030C3D0[i] = 0;
    D_0030C3D4[i] = 0;
}

void *LightGroup_Get(s32 i) {
    if (i < 0) {
        if (i == -1) {
            return light_bss_0030A310;
        }
        return ((char *)light_bss_0030A390);
    }
    return &((B_LightGroup_Clear *)light_bss_0030A2D0)[i / 64].e[i % 64];
}

static inline Ent_Light_Add *getEnt(s32 id) {
    if (id < 0) {
        if (id == -1) {
            return &((W_Light_UpdateModel *)light_bss_0030A2D0)->sp[1];
        }
        return &((W_Light_UpdateModel *)light_bss_0030A2D0)->sp[3];
    }
    return &((W_Light_UpdateModel *)light_bss_0030A2D0)->ents[id / 64][id % 64];
}

s32 Light_Add(s32 idx, Vec *a, Vec *b, Vec *c, f32 f0, f32 f1, f32 f2, f32 f3) {
    s32 i;
    s32 id;
    Ent_Light_Add *e;

    i = light_bss_0030C3D0[idx];
    for (;;) {
        if (!((W_Light_UpdateModel *)light_bss_0030A2D0)->ents[idx][i].fl.b0) {
            light_bss_0030C3D0[idx] = i + 1;
            id = i + idx * 64;
            break;
        }
        i++;
        if (i == 64) {
            i = 0;
        }
    }
    e = getEnt(id);
    sceVu0CopyVector(&e->a, a);
    sceVu0ScaleVector(&e->b, b, 1.0f / 255.0f);
    e->a.w = f0;
    e->b.w = f1;
    sceVu0CopyVector(&e->c, c);
    e->x30 = f2;
    e->x34 = f3;
    e->fl.b0 = 1;
    D_0030C3D4[idx]++;
    return id;
}

void Light_SetAmbient(Vec *a, Vec *b, f32 f) {
    sceVu0CopyVector((Vec *)light_bss_0030A390, (Vec *)&zero_vec_003139A0);
    light_bss_0030A39C[0] = 30000.0f;
    if (b != NULL) {
        sceVu0ScaleVector((Vec *)light_bss_0030A3A0, b, 1.0f / 255.0f);
    } else {
        sceVu0CopyVector((Vec *)light_bss_0030A3A0, (Vec *)&zero_vec_003139A0);
        ((Vec *)light_bss_0030A3A0)[0].x = 0.0f;
    }
    light_bss_0030A3AC[0] = 100.0f;
    if (a != NULL) {
        sceVu0CopyVector((Vec *)light_bss_0030A3B0, a);
    } else {
        light_bss_0030A3B8[0] = 0.0f;
        ((Vec *)light_bss_0030A3B0)[0].x = 1000.0f;
        light_bss_0030A3B4[0] = 15000.0f;
        light_bss_0030A3BC[0] = 1.0f;
    }
    if (f < 0.0f) {
        light_bss_0030A3C0[0] = 1.0f;
    } else {
        light_bss_0030A3C0[0] = f;
    }
    light_bss_0030A3C4[0] = 0.1f;
    D_0030A3C8[0].b0 = 1;
}

void Light_Init(void) {
    memset((s8 *)light_bss_0030A2D0, 0, 0x2110);
    sceVu0CopyVector((Vec *)light_bss_0030A390, (Vec *)&zero_vec_003139A0);
    light_bss_0030A39C[0] = 30000.0f;
    sceVu0CopyVector((Vec *)light_bss_0030A3A0, (Vec *)&zero_vec_003139A0);
    ((Vec *)light_bss_0030A3A0)[0].x = 0.0f;
    light_bss_0030A3AC[0] = 100.0f;
    ((Vec *)light_bss_0030A3B0)[0].x = 1000.0f;
    light_bss_0030A3B8[0] = 0.0f;
    light_bss_0030A3B4[0] = 15000.0f;
    light_bss_0030A3BC[0] = 1.0f;
    light_bss_0030A3C0[0] = 1.0f;
    light_bss_0030A3C4[0] = 0.1f;
    D_0030A3C8[0].b0 = 1;
    (*(Quad4 *)&light_bss_0030A350) = *(Quad4 *)((Vec *)light_bss_0030A390);
    (*(Quad4 *)light_bss_0030A310) = *(Quad4 *)((Vec *)light_bss_0030A390);
}

/* .bss */
u16 light_bss_0030C3D0[0x8];
f32 light_bss_0030A3C0[0x804];
u8 light_bss_0030A3B0[0x10];
u8 light_bss_0030A3A0[0x10];
u8 light_bss_0030A390[0x10];
u8 light_bss_0030A370[0x20];
u8 light_bss_0030A360[0x10];
Vec light_bss_0030A350;
u8 light_bss_0030A340[0x10];
Vec light_bss_0030A330;
Vec light_bss_0030A320;
char light_bss_0030A310[0x10];
s32 light_bss_0030A2D0[0x10];
u8 light_bss_0030A290[0x40];
