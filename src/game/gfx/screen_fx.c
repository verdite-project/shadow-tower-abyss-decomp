#include "m2c.h"
#include "common.h"
#include "game/data.h"
#include "game/gfx.h"
#include "sdk/math.h"
/* the weather state: tint, grid scale, two grids of points and their velocities, blend time */
typedef struct {
    u8 pad[0x130];
    f32 col[3];
    f32 sc;
    Rec4B pos[2][8][11];
    Rec4B vel[2][8][11];
    f32 t;
} W;

typedef union {
    u8 raw[0x710];
    W w;
    s32 layer[1];
} U_WeatherState;

typedef struct {
    s32 x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24, x28, x2C, x30, x34, x38, x3C, x40;
    s32 col;
    s32 x48;
    struct {
        u8 b0 : 1;
        u8 b1 : 1;
        u8 b2 : 1;
        u8 b3 : 5;
    } f4C;
    u8 pad4D[3];
} Buf;

typedef struct {
    u32 x0;
    u16 w, h;
    u8 r, g, b, a;
    s16 xC, xE, x10, x12;
    u16 x14, x16, x18;
    u8 x1A, x1B;
    s8 x1C, x1D, x1E, x1F;
} P;

typedef struct {
    s32 x0, x4;
    s16 x8;
    u8 xA, xB;
} Arg;

typedef Bits8 B8;

typedef struct {
    s32 x0, x4, x8, xC;
    s32 x10, x14, x18, x1C;
    u8 pad20[0x24];
    u32 col;
    u8 pad48[4];
    B8 f;
    u8 pad4D[3];
} S;

/* .bss */

Qword screen_fx_data_001F2040[0x1] = { { .f = { 0.0f, 0.0f, 0.0f, 1.0f } } };
Qword screen_fx_data_001F2050 = { .w = { 0, 0, 0, 0x3f800000 } };

extern s32 screen_fx_bss_002F1AE0[];
extern U_WeatherState weather_state_002F19B0;
extern f32 screen_fx_bss_002F2070[];
extern u64 screen_fx_update_sbss_00201F78;
extern f32 sound_emitter_bss_002F16C0[];
extern u8 game_main_bss_002F1840[];
extern f32 screen_fx_bss_002F19E0[];

typedef struct {
    unsigned char : 7;
    unsigned char f : 1;
    char pad[15];
} View_screen_fx;

extern s16 screen_fx_bss_002F1A64[];
extern s16 D_002F1A66[];
extern u8 screen_fx_bss_002F1A68[];
extern u8 D_002F1A69[];
extern u8 D_002F1A6A[];
extern u8 D_002F1A6B[];
extern s16 screen_fx_bss_002F1A6C[];
extern s16 D_002F1A6E[];
extern s16 screen_fx_bss_002F1A70[];
extern s16 D_002F1A72[];
extern s16 screen_fx_bss_002F1A74[];
extern s16 D_002F1A76[];
extern u16 screen_fx_bss_002F1A78[];
extern u8 D_002F1A7A[];
extern u8 D_002F1A7B[];
extern u8 D_002F1A7D[];
extern u8 D_002F1A7E[];
extern u8 D_002F1A7F[];
extern s32 screen_fx_bss_002F1AA0[];
extern s32 screen_fx_bss_002F1AB0[];
extern s32 screen_fx_bss_002F1AC0[];
extern s32 screen_fx_bss_002F1AD0[];
extern s16 screen_fx_bss_002F1A48[];
extern f32 screen_fx_bss_002F2080[];
extern f32 screen_fx_bss_002F20BC[];
extern s32 screen_fx_bss_002F1A80[];
extern s32 screen_fx_bss_002F1A60[];
extern s32 D_002F19CC[];
extern s32 screen_fx_bss_002F19C0[];
extern s32 screen_fx_bss_002F19D8[];
extern s32 screen_fx_bss_002F19DC[];

typedef struct {
    unsigned char : 6;
    unsigned char f : 1;
    char pad[15];
} View_ScreenFx_EnableWeather;

typedef struct {
    unsigned char : 5;
    unsigned char f : 1;
    char pad[15];
} View_ScreenFx_GetParamsA;

u64 __fixunssfdi(f32);
void memcpy(Rec4B (*)[11], Rec4B (*)[11], s32);
s32 Rand_Next(void);
void memset(void *, s32, s32);
void sceVu0ApplyMatrix(f32 *, f32 *, f32 *);
void sceVu0InversMatrix(f32 *, f32 *);
void sceVu0CopyMatrix(f32 *, f32 *);
void sceVu0CopyVector(void *, void *);
s32 sceVu0InterVector(f32, s8 *, s32 *, s32 *);

static inline s32 wd(void) {
    return sfx_all_sbss_00201F2C ? 0 : 0x1180;
}

void ScreenFx_DrawTint(s32 a0) {
    Qword q;
    Qword c;
    Qword *p;
    u64 v;
    f32 f;
    u16 i;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, (s64)(wd() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    f = game_main_sbss_00201E90;
    v = (__fixunssfdi(f) << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, v | (__fixunssfdi(448.0f - f - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x32001);
    GsPkt_EndAD();
    p = (Qword *)GsPkt_Alloc(0x20);
    q.q = 0;
    q.w[0] = 0x1000001F;
    q.w[3] = 0x5000001F;
    p[0].q = q.q;
    q.d[0] = ((u64)0x30834000 << 32) | 0x800A;
    q.d[1] = 0x551;
    p[1].q = q.q;
    p += 2;
    i = 0;
    do {
        c = screen_fx_data_001F2050;
        q.w[0] = 128.0f * c.f[0];
        q.w[1] = 128.0f * c.f[1];
        q.w[2] = 128.0f * c.f[2];
        q.w[3] = 128.0f * c.f[3];
        p[0].q = q.q;
        q.w[0] = (i + 0x6C0) << 4;
        q.w[1] = 0x7200;
        q.w[2] = a0;
        q.w[3] = 0;
        p[1].q = q.q;
        q.w[0] = (i + 0x700) << 4;
        q.w[1] = 0x8E00;
        q.w[2] = a0;
        q.w[3] = 0;
        p[2].q = q.q;
        p += 3;
        i += 0x40;
    } while (i < 0x280);
    GsPkt_Commit();
    Tex_FlushAll();
}

f32 *Weather_GetState(void) {
    return screen_fx_bss_002F1AE0;
}

static inline void WeatherQ_SetXY(Qword *q, s32 y, s32 x) {
    q->w[0] = x;
    q->w[1] = y;
}

static inline void WeatherQ_SetUV(Qword *q, s32 y, s32 x, s32 gy, s32 gx) {
    q->w[0] = x + gx;
    q->w[1] = y + gy;
}

/* a grid coordinate blended between the two grids */
static inline s16 Weather_Lerp(s32 a, s32 b) {
    return weather_state_002F19B0.w.sc * (a + weather_state_002F19B0.w.t * (b - a));
}

void Weather_Draw(void) {
    Qword *p;
    u8 j;
    u8 i;
    u8 l;
    u8 k;
    u8 m; /* walks the columns with l: retail keeps a second induction variable for the screen x */
    f32 f;
    u64 v;
    Qword q;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x4C, 0xA0118);
    GsPkt_SetReg(0x4E, ((u64)1 << 32) | 0x3A000118);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x40, ((u64)0xDF0000 << 32) | 0x27F0000);
    GsPkt_EndAD();
    p = (Qword *)GsPkt_Alloc(9);
    q.q = 0;
    q.w[0] = 0x10000008;
    q.w[3] = 0x50000008;
    p[0].q = q.q;
    q.d[0] = ((u64)0x708B4000 << 32) | 0x8001;
    q.d[1] = 0x53538E6;
    p[1].q = q.q;
    q.d[0] = (s64)wd() | (((u64)0xE << 32) | 0xA8028000);
    q.d[1] = 0;
    p[2].q = q.q;
    q.d[0] = 0;
    q.d[1] = 0x14;
    p[3].q = q.q;
    q.d[0] = 5;
    q.d[1] = 0;
    p[4].q = q.q;
    q.w[0] = 0;
    q.w[1] = 0;
    q.d[1] = 0;
    p[5].q = q.q;
    q.w[0] = 0x6C00;
    q.w[1] = 0x7200;
    q.w[2] = 0;
    q.w[3] = 0;
    p[6].q = q.q;
    q.w[0] = 0x2810;
    q.w[1] = 0x1C10;
    q.d[1] = 0;
    p[7].q = q.q;
    q.w[0] = 0x9400;
    q.w[1] = 0x8000;
    q.w[2] = 0;
    q.w[3] = 0;
    p[8].q = q.q;
    GsPkt_Commit();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x4C, (s64)(wd() / 32) | 0xA0000);
    GsPkt_SetReg(0x4E, 0x3A000118);
    f = game_main_sbss_00201E90;
    v = (__fixunssfdi(f) << 32) | 0x27F0000;
    GsPkt_SetReg(0x40, v | (__fixunssfdi(448.0f - f - 1.0f) << 48));
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, ((u64)6 << 32) | 0xA802A300);
    GsPkt_SetReg(0x14, 0x60);
    GsPkt_SetReg(1, 5);
    GsPkt_EndAD();
    for (i = 0; i < 7; i++) {
        for (j = 0; j < 10; j++) {
            Qword t;

            p = (Qword *)GsPkt_Alloc(0xB);
            t.q = 0;
            t.w[0] = 0x1000000A;
            t.w[3] = 0x5000000A;
            p[0].q = t.q;
            t.d[0] = ((u64)0x908A4000 << 32) | 0x8001;
            t.d[1] = ((u64)5 << 32) | 0x35353531;
            p[1].q = t.q;
            t.w[0] = 128.0f * weather_state_002F19B0.w.col[0];
            t.w[1] = 128.0f * weather_state_002F19B0.w.col[1];
            t.w[2] = 128.0f * weather_state_002F19B0.w.col[2];
            t.w[3] = 0x80;
            p[2].q = t.q;
            p += 3;
            for (k = i; k < i + 2; k++) {
                for (l = j, m = j; l < j + 2; l++, m++) {
                    WeatherQ_SetUV(&t,
                            (s16)(Weather_Lerp(weather_state_002F19B0.w.pos[0][k][l].y,
                                          weather_state_002F19B0.w.pos[1][k][l].y) >>
                                    2),
                            (s16)(Weather_Lerp(weather_state_002F19B0.w.pos[0][k][l].x,
                                          weather_state_002F19B0.w.pos[1][k][l].x) >>
                                    2),
                            k * 3584 / 7, l * 10240 / 10);
                    t.d[1] = 0;
                    p[0].q = t.q;
                    WeatherQ_SetXY(&t, k * 7168 / 7 + 0x7200, m * 10240 / 10 + 0x6C00);
                    t.w[2] = 0;
                    t.w[3] = 0;
                    p[1].q = t.q;
                    p += 2;
                }
            }
            GsPkt_Commit();
        }
    }
    Tex_FlushAll();
}

s32 Weather_Update(f32 dt) {
    u8 l;
    u8 j;
    u8 i;
    s16 ax;
    s16 ay;

    for (l = 0; l < 2; l++) {
        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                ax = 0;
                ay = 0;
                ax += weather_state_002F19B0.w.pos[l][i - 1][j].x;
                ay += weather_state_002F19B0.w.pos[l][i - 1][j].y;
                ax += weather_state_002F19B0.w.pos[l][i + 1][j].x;
                ay += weather_state_002F19B0.w.pos[l][i + 1][j].y;
                ax += weather_state_002F19B0.w.pos[l][i][j - 1].x;
                ay += weather_state_002F19B0.w.pos[l][i][j - 1].y;
                ax += weather_state_002F19B0.w.pos[l][i][j + 1].x;
                ay += weather_state_002F19B0.w.pos[l][i][j + 1].y;
                ax -= (s16)(weather_state_002F19B0.w.pos[l][i][j].x * 4);
                ay -= (s16)(weather_state_002F19B0.w.pos[l][i][j].y * 4);
                weather_state_002F19B0.w.vel[l][i][j].x += ax;
                weather_state_002F19B0.w.vel[l][i][j].y += ay;
            }
        }
        for (i = 1; i < 7; i++) {
            for (j = 1; j < 10; j++) {
                weather_state_002F19B0.w.pos[l][i][j].x +=
                        (s16)(0.005f * weather_state_002F19B0.w.vel[l][i][j].x);
                weather_state_002F19B0.w.pos[l][i][j].y +=
                        (s16)(0.005f * weather_state_002F19B0.w.vel[l][i][j].y);
            }
        }
    }
    screen_fx_bss_002F2070[0] += dt / 100.0f;
    if (screen_fx_bss_002F2070[0] > 1.0f) {
        screen_fx_bss_002F2070[0] -= 1.0f;
        memcpy(weather_state_002F19B0.w.pos[0], weather_state_002F19B0.w.pos[1], 0x160);
        memcpy(weather_state_002F19B0.w.vel[0], weather_state_002F19B0.w.vel[1], 0x160);
        Weather_RespawnParticle(1);
    }
}

void Weather_RespawnParticle(s32 a0_in) {
    u8 a0 = (u8)a0_in;
    u8 j;
    u8 i;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            weather_state_002F19B0.w.vel[a0][i][j].x = 0;
            weather_state_002F19B0.w.vel[a0][i][j].y = 0;
            if (i == 0 || i == 7 || j == 0 || j == 10) {
                weather_state_002F19B0.w.pos[a0][i][j].x = 0;
                weather_state_002F19B0.w.pos[a0][i][j].y = 0;
            } else {
                weather_state_002F19B0.w.pos[a0][i][j].x = (Rand_Next() & 0x3FF) - 0x200;
                weather_state_002F19B0.w.pos[a0][i][j].y = (Rand_Next() & 0x3FF) - 0x200;
            }
        }
    }
}

void ScreenFx_DrawRadialBlur(P *p) {
    Buf b;
    u64 tex, frame, sc;
    s32 k;
    u32 v;
    s32 dx, dy;
    u32 i;
    s32 ang;
    u8 a;
    s16 c, s;
    f32 f;

    if (p->x1A) {
        memset(&b, 0, 0x50);
        b.f4C.b0 = 1;
        b.f4C.b1 = 1;
        b.f4C.b2 = 1;
        k = p->x1C ? sfx_all_sbss_00201F2C : !(sfx_all_sbss_00201F2C != 0);
        if (k == 0) {
            v = 0;
        } else if (k == 1) {
            v = 0x118000;
        } else {
            v = 0;
        }
        tex = (u64)(v >> 8) | 0x68028000 | ((u64)2 << 32);
        sc = ((s64)(p->w - 1) << 16) | ((s64)(p->h - 1) << 48);
        frame = (u64)p->x0 | ((s64)(s32)((u32)p->w >> 6) << 16) | 0xA000000;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x4C, frame);
        GsPkt_SetReg(0x40, sc);
        GsPkt_SetReg(0x18, 0x8000 | ((u64)0x8000 << 32));
        GsPkt_SetReg(0x47, 0x31001);
        if (p->x1F) {
            GsPkt_SetReg(0x45, 1);
            GsPkt_SetReg(0x44, screen_fx_update_sbss_00201F78);
        }
        GsPkt_SetReg(6, tex);
        GsPkt_SetReg(0x14, 0x60);
        GsPkt_Flush();
        b.f4C.b1 = 1;
        b.f4C.b2 = 0;
        b.col = 0x80808080;
        b.x0 = 0x8000;
        b.x4 = 0x8000;
        b.x8 = -1;
        b.x10 = (p->w + 0x800) << 4;
        b.x14 = (p->h + 0x800) << 4;
        b.x18 = -1;
        b.x20 = 0;
        b.x24 = 0;
        b.x30 = 0x2800;
        b.x34 = 0x1C00;
        Draw_Sprite(&b);
        if (p->x1D) {
            dx = 0x1400 / p->w;
            dy = 0xE00 / p->h;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x64 | ((u64)0x40 << 32));
            GsPkt_Flush();
            b.f4C.b1 = 1;
            b.f4C.b2 = 1;
            b.col = 0x80808080;
            b.x0 = 0x8000;
            b.x4 = 0x8000;
            b.x8 = -1;
            b.x10 = (p->w + 0x800) << 4;
            b.x14 = (p->h + 0x800) << 4;
            b.x18 = -1;
            b.x20 = dx;
            b.x24 = dx;
            b.x30 = dy + 0x2800;
            b.x34 = dy + 0x1C00;
            Draw_Sprite(&b);
        }
        if (p->r | p->g | p->b) {
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x62 | ((u64)0x80 << 32));
            GsPkt_Flush();
            b.f4C.b1 = 0;
            b.f4C.b2 = 1;
            b.col = p->r | 0x80000000 | (p->g << 8) | (p->b << 16);
            Draw_Sprite(&b);
        }
        GsPkt_BeginFrame();
        if (p->x1A && p->x18) {
            tex = (u64)(p->x0 << 5) | ((s64)(s32)((u32)p->w >> 6) << 14) |
                  (0x68A00000 | ((u64)2 << 32));
            b.f4C.b1 = 1;
            b.f4C.b2 = 1;
            GsPkt_BeginAD();
            GsPkt_SetReg(0x42, 0x48);
            GsPkt_SetReg(6, tex);
            if (p->x1F) {
                GsPkt_SetReg(0x45, 0);
            }
            GsPkt_Flush();
            b.x0 = 0x6C00;
            b.x4 = 0x7200;
            b.x10 = 0x9400;
            b.x14 = 0x8E00;
            b.x20 = p->xC;
            b.x24 = p->xE + 8;
            b.x30 = (p->w << 4) + p->x10;
            b.x34 = (p->h << 4) + p->x12;
            b.col = (p->a << 24) | 0x808080;
            Draw_Sprite(&b);
            p->x16 += p->x1E;
            while (p->x16 >= p->x18) {
                p->x16 -= p->x18;
            }
            a = p->a;
            for (i = 1; i < p->x1A; i++) {
                a = (a * p->x1B) >> 7;
                b.col &= 0xFFFFFF;
                b.col |= a << 24;
                for (ang = p->x16; ang < 360; ang += p->x18) {
                    f = 3.1415f * ang / 180.0f;
                    c = (s32)(i * (p->x14 * cosf(f)));
                    s = (s32)(i * (p->x14 * sinf(f)));
                    b.x0 = c + 0x6C00;
                    b.x4 = s + 0x7200;
                    b.x10 = c + 0x9400;
                    b.x14 = s + 0x8E00;
                    Draw_Sprite(&b);
                }
            }
        }
        Tex_FlushAll();
    }
}

void ScreenFx_DrawMotionBlur(Arg *a0) {
    Buf b;
    u32 fbp;
    s32 i;
    s32 sel;

    sel = a0->x8 ? sfx_all_sbss_00201F2C : !sfx_all_sbss_00201F2C;
    if (sel == 0) {
        fbp = 0;
    } else if (sel == 1) {
        fbp = 0x118000;
    } else {
        fbp = 0;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x3F, 0xFFFFFFFF);
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(6, (u64)(fbp >> 8) | 0x68028000 | ((u64)2 << 32));
    GsPkt_SetReg(0x14, 0);
    GsPkt_Flush();
    memset(&b, 0, 0x50);
    b.f4C.b0 = 1;
    b.f4C.b1 = 1;
    b.f4C.b2 = 1;
    b.x0 = 0x7000;
    b.x4 = 0x8E10;
    b.x8 = -1;
    b.x10 = 0x6C00;
    b.x14 = 0x7210;
    b.x18 = -1;
    b.x20 = 0x400;
    b.x24 = 0x1C00;
    b.x30 = 0;
    b.x34 = 0;
    if (a0->xA) {
        b.x0 += a0->x0;
        b.x4 += a0->x4;
        b.col = (a0->xA << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&b);
            b.x0 += 0x400;
            b.x10 += 0x400;
            b.x20 += 0x400;
            b.x30 += 0x400;
        }
    }
    if (a0->xB) {
        b.x0 -= a0->x0;
        b.x4 -= a0->x4;
        b.col = (a0->xB << 24) | 0x808080;
        for (i = 0; i < 0x280; i += 0x40) {
            Draw_Sprite(&b);
            b.x0 += 0x400;
            b.x10 += 0x400;
            b.x20 += 0x400;
            b.x30 += 0x400;
        }
    }
    Tex_FlushAll();
}

void ScreenFx_DrawShift(s32 dx, s32 dy) {
    Buf b;
    u32 w;
    s32 step;
    s32 i;
    u8 z;

    {
        s32 v = !(sfx_all_sbss_00201F2C != 0);

        if (v == 0) {
            w = 0;
        } else if (v == 1) {
            w = 0x118000;
        } else {
            w = 0;
        }
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(6, (u64)(w >> 8) | 0x68028000 | ((u64)2 << 32));
    GsPkt_SetReg(0x14, 0);
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x22, 3);
    GsPkt_Flush();
    memset(&b, 0, 0x50);
    b.col = 0xFF808080;
    if (dx <= 0) {
        b.x0 = 0x6C00;
        b.x0 -= 8;
        b.x10 = 0x6E00;
        b.x20 = 0;
        b.x30 = 0x200;
    } else {
        b.x0 = 0x9400;
        b.x10 = 0x9200;
        b.x10 -= 8;
        b.x20 = 0x2800;
        b.x30 = 0x2600;
    }
    if (dy <= 0) {
        b.x4 = 0x7200;
        b.x4 -= 8;
        b.x14 = 0x8E00;
        b.x34 = 0x1C00;
        b.x24 = 0;
    } else {
        b.x4 = 0x8E00;
        b.x14 = 0x7200;
        b.x14 -= 8;
        b.x24 = 0x1C00;
        b.x34 = 0;
    }
    b.x0 += dx;
    b.x10 += dx;
    b.x4 += dy;
    b.x14 += dy;
    if (dx <= 0) {
        step = 0x200;
    } else {
        step = -0x200;
    }
    for (i = 0; i < 20; i++) {
        z = 0;
        b.f4C.b0 = z;
        b.f4C.b1 = 1;
        b.f4C.b2 = z;
        Draw_Sprite(&b);
        b.x0 += step;
        b.x10 += step;
        b.x20 += step;
        b.x30 += step;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x22, 0);
    GsPkt_Flush();
    Tex_FlushAll();
}

void ScreenFx_DrawColorFilter(f32 *c) {
    S s;

    GsPkt_BeginAD();
    GsPkt_SetReg(0x47, 0x31001);
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_SetReg(0x40, 0x2800000 | ((u64)0x1C00000 << 32));
    GsPkt_Flush();
    memset(&s, 0, 0x50);
    s.f.b0 = 1;
    s.f.b1 = 0;
    s.f.b2 = 1;
    s.x0 = 0x6C00;
    s.x4 = 0x7200;
    s.x8 = -1;
    s.x10 = 0x9400;
    s.x14 = 0x8E00;
    s.x18 = -1;
    s.col = ((u32)(255.0f * c[3] / 255.0f) << 24) | ((u32)(255.0f * c[2] / 255.0f) << 16) |
            ((u32)(255.0f * c[1] / 255.0f) << 8) | (u32)(255.0f * c[0] / 255.0f);
    Draw_Sprite(&s);
}

void ScreenFx_ProjectPoint(s32 *arg0, s32 *arg1) {
    Qword c;
    f32 m[16];
    f32 b[4];
    f32 a[4];
    f32 w;

    if (screen_fx_bss_002F20BC[0] == 0.0f) {
        *arg0 = 0;
        *arg1 = 0;
        sceVu0CopyMatrix(screen_fx_bss_002F2080, sound_emitter_bss_002F16C0);
        return;
    }
    c = screen_fx_data_001F2040[0];
    c.f[2] = screen_fx_bss_002F19E0[0];
    sceVu0InversMatrix(m, screen_fx_bss_002F2080);
    sceVu0ApplyMatrix(b, m, c.f);
    sceVu0ApplyMatrix(a, game_main_bss_002F1840, b);
    w = 1.0f / a[3];
    a[0] = a[0] * w - 2048.0f;
    a[1] = a[1] * w - 2048.0f;
    *arg0 = 8.0f * a[0];
    *arg1 = 8.0f * a[1];
    if (*arg0 < -0x80) {
        *arg0 = -0x80;
    }
    if (*arg0 > 0x80) {
        *arg0 = 0x80;
    }
    if (*arg1 < -0x80) {
        *arg1 = -0x80;
    }
    if (*arg1 > 0x80) {
        *arg1 = 0x80;
    }
    sceVu0CopyMatrix(screen_fx_bss_002F2080, sound_emitter_bss_002F16C0);
}

void ScreenFx_SetEnabled(int v) {
    ((View_screen_fx *)screen_fx_bss_002F2078)->f = v;
}

void ScreenFx_SetFlashParams(u8 a0, u8 a1, u8 a2, u8 a3, u16 a4, u8 a5) {
    screen_fx_bss_002F1A64[0] = 0x100;
    D_002F1A66[0] = 0x100;
    screen_fx_bss_002F1A68[0] = a1;
    D_002F1A69[0] = a2;
    D_002F1A6A[0] = a3;
    D_002F1A6B[0] = a0;
    screen_fx_bss_002F1A6C[0] = 0x10;
    D_002F1A6E[0] = 0x10;
    screen_fx_bss_002F1A70[0] = -8;
    D_002F1A72[0] = -8;
    screen_fx_bss_002F1A74[0] = a4;
    D_002F1A76[0] = 0x3C;
    screen_fx_bss_002F1A78[0] = a5;
    D_002F1A7A[0] = 2;
    D_002F1A7B[0] = 0x50;
    D_002F1A7D[0] = 1;
    D_002F1A7E[0] = 0;
    D_002F1A7F[0] = 1;
}

/* Warning: Gap in callee-saved word stack region.
 * Saved: [0x0, 0x10, 0x14, 0x18, 0x1c, 0x20, 0x24], gap at: 0x8. */
void ScreenFx_SetFadeTarget(s32 *arg0, f32 fparg0) {
    sceVu0CopyVector(screen_fx_bss_002F1AC0, screen_fx_bss_002F1AA0);
    sceVu0CopyVector(screen_fx_bss_002F1AB0, arg0);
    (*D_002F1AD4) = fparg0;
    (*screen_fx_bss_002F1AD0) = 0;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */
extern s32 D_002F1A50[];

void ScreenFx_SetFadeColor(f32 *arg0) {
    (*screen_fx_bss_002F1A48) = 2;
    sceVu0CopyVector(D_002F1A50, (void *)arg0);
}

void ScreenFx_InitEntry(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0x182;
    M2C_FIELD(arg0, s8 *, 0x1A) = 2;
    M2C_FIELD(arg0, s8 *, 0x1B) = 0x40;
    M2C_FIELD(arg0, s8 *, 0xB) = 0x10;
    M2C_FIELD(arg0, s8 *, 8) = 8;
    M2C_FIELD(arg0, s8 *, 9) = 0x10;
    M2C_FIELD(arg0, s8 *, 0xA) = 0x10;
    M2C_FIELD(arg0, s16 *, 0x14) = 0x20;
    M2C_FIELD(arg0, s16 *, 0x16) = 0x1E;
    M2C_FIELD(arg0, s16 *, 0x18) = 0x3C;
    M2C_FIELD(arg0, s16 *, 4) = 0x100;
    M2C_FIELD(arg0, s16 *, 6) = 0x80;
    M2C_FIELD(arg0, s16 *, 0xC) = 0;
    M2C_FIELD(arg0, s16 *, 0xE) = 0;
    M2C_FIELD(arg0, s16 *, 0x10) = 0;
    M2C_FIELD(arg0, s16 *, 0x12) = 0;
    M2C_FIELD(arg0, s8 *, 0x1C) = 0;
    M2C_FIELD(arg0, s8 *, 0x1D) = 1;
    M2C_FIELD(arg0, s8 *, 0x1E) = 0;
}

s32 *ScreenFx_EnableWeather(s32 on) {
    s32 v = on != 0;

    if (v && !((View_ScreenFx_EnableWeather *)screen_fx_bss_002F2078)->f) {
        Weather_RespawnParticle(0);
        Weather_RespawnParticle(1);
        screen_fx_bss_002F2070[0] = 0;
    }
    ((View_ScreenFx_EnableWeather *)screen_fx_bss_002F2078)->f = v;
    return screen_fx_bss_002F1AE0;
}

s32 *ScreenFx_GetParamsA(int v) {
    ((View_ScreenFx_GetParamsA *)screen_fx_bss_002F2078)->f = v != 0;
    return screen_fx_bss_002F1A80;
}

s32 *ScreenFx_GetParamsB(int v) {
    ((Rec10G *)screen_fx_bss_002F2078)->f = v != 0;
    return screen_fx_bss_002F1A60;
}

void ScreenFx_SetEnabledB(int v) {
    ((Rec10 *)screen_fx_bss_002F2078)->f = v != 0;
}

s32 *ScreenFx_GetParamsC(int v) {
    ((Rec10H *)screen_fx_bss_002F2078)->f = v != 0;
    return D_002F19CC;
}

s32 *ScreenFx_GetParamsD(int v) {
    ((Rec10B *)screen_fx_bss_002F2078)->f = v != 0;
    return screen_fx_bss_002F19C0;
}

void ScreenFx_DrawAll(void) {
    s32 sp1C;
    s32 sp18;
    f32 temp_f1;

    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x38) >> 0x3F) != 0) {
        GsPkt_SetLayer(weather_state_002F19B0.layer[0], -1);
        if (screen_fx_bss_002F2078[0] & 1) {
            ScreenFx_DrawMotionBlur(screen_fx_bss_002F19C0);
        }
        ScreenFx_DrawFlash();
        ScreenFx_DrawTint(0);
        GsPkt_EndLayer();
        if ((((f32 *)screen_fx_bss_002F1AD0)[0] += 0.033333335f) > D_002F1AD4[0]) {
            D_002F1AD4[0] = 0.0f;
        }
        if (D_002F1AD4[0] == 0.0f) {
            sceVu0CopyVector(screen_fx_bss_002F1AA0, screen_fx_bss_002F1AB0);
        } else {
            sceVu0InterVector(1.0f - (((f32 *)screen_fx_bss_002F1AD0)[0] / D_002F1AD4[0]),
                    screen_fx_bss_002F1AA0, screen_fx_bss_002F1AC0, screen_fx_bss_002F1AB0);
        }
        GsPkt_SetLayer(weather_state_002F19B0.layer[0], 0);
        screen_fx_bss_002F19DC[0] = 0;
        screen_fx_bss_002F1A48[0] = 2;
        screen_fx_bss_002F19D8[0] = 0;
        if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3C) >> 0x3F) != 0) {
            ScreenFx_DrawColorFilter(screen_fx_bss_002F1AA0);
        }
        ScreenFx_DrawFade();
        GsPkt_EndLayer();
        return;
    }
    GsPkt_SetLayer(weather_state_002F19B0.layer[0], -1);
    if (screen_fx_bss_002F2078[0] & 1) {
        ScreenFx_DrawMotionBlur(screen_fx_bss_002F19C0);
    }
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3E) >> 0x3F) != 0) {
        ScreenFx_DrawMotionBlur(D_002F19CC);
    }
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3D) >> 0x3F) != 0) {
        ScreenFx_ProjectPoint(&sp1C, &sp18);
        if (screen_fx_bss_002F1A48[0] != 1) {
            ScreenFx_DrawShift(sp1C, sp18);
        }
    }
    ScreenFx_DrawTint(0);
    GsPkt_EndLayer();
    GsPkt_SetLayer(weather_state_002F19B0.layer[0], 0);
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3B) >> 0x3F) != 0) {
        ScreenFx_DrawRadialBlur(screen_fx_bss_002F1A60);
    }
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3A) >> 0x3F) != 0) {
        ScreenFx_DrawRadialBlur(screen_fx_bss_002F1A80);
    }
    if (screen_fx_bss_002F1A48[0] != 0) {
        screen_fx_bss_002F1A48[0] -= 1;
    }
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x39) >> 0x3F) != 0) {
        Weather_Draw();
    }
    ScreenFx_DrawDistort();
    if (((u64)((s64)screen_fx_bss_002F2078[0] << 0x3C) >> 0x3F) != 0) {
        ScreenFx_DrawColorFilter(screen_fx_bss_002F1AA0);
    }
    ScreenFx_DrawFade();
    GsPkt_EndLayer();
}

/* .bss */
U_WeatherState weather_state_002F19B0;
u64 screen_fx_update_sbss_00201F78;
