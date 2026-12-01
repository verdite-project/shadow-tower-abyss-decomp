#include "m2c.h"
#include "game/data.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/gfx.h"

typedef struct {
    u32 n;
    Rec40f *items;
} List_Credits_DrawFrame;

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9[5];
    u8 xE;
    u8 padF[5];
    Flags8 f14;
} O;

typedef struct {
    u32 n;
    Rec40g *items;
} List_Credits_DrawBg;

typedef struct {
    f32 v0[4];
    f32 v10[4];
    u8 pad20[8];
    s32 x28;
    u32 x2C;
    f32 x30, x34, x38, x3C;
} A;

extern s16 D_00202352;
extern s16 D_00202356;

SpriteRect credits_data_001F39F0[0x1] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
SpriteRect credits_data_001F3A10 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

extern const s32 credits_rodata_001FE730[0x6] __attribute__((aligned(4)));
void CreditsProc_DrawText(A *o, s32 idx, u32 kind);
void TitleProc_DrawPushStart(s8 *a0, s32 a1, s32 a2);
void Credits_HandleEvent(s32 *arg0);
List_Credits_DrawFrame **MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(void *, s32, void (*)(), s32);
void Snd_PlaySe(s32, u8);
void *Msg_GetText(int);
void Text_DrawScaledH(f32 x, s16 h, s8 *str, u32 a, Word1b col, f32 y, f32 sc);
void Text_Draw(s32, s32, f32, u32, f32, f32);
void Color_Pulse(f32, UiColor *);
void Strm_PlayFile(const s32 *, s32, s32);

f32 credits_sbss_00202344;
s32 credits_sbss_00202340;
s16 credits_sbss_0020233C;
f32 credits_sbss_00202338;
f32 credits_sbss_00202334;

/* Credits_DrawFrame__ */

void Credits_DrawFrame(void) {
    u32 i;
    List_Credits_DrawFrame *l;
    s32 base;

    l = *MenuLayout_Get(3);
    base = (s32)MenuLayout_GetSub((s32)(3));
    if (credits_sbss_00202334 > 45.0f && credits_sbss_00202334 < 75.0f) {
        credits_sbss_00202350 = 127.0f * (credits_sbss_00202334 - 45.0f) / 30.0f;
    }
    if (credits_sbss_00202334 > 30.0f && credits_sbss_00202334 < 60.0f) {
        D_00202352 = 127.0f * (credits_sbss_00202334 - 30.0f) / 30.0f;
    }
    if (credits_sbss_00202334 > 75.0f && credits_sbss_00202334 < 105.0f) {
        credits_sbss_00202354 = 127.0f * (credits_sbss_00202334 - 75.0f) / 30.0f;
    }
    if (credits_sbss_00202334 > 90.0f && credits_sbss_00202334 < 120.0f) {
        D_00202356 = 127.0f * (credits_sbss_00202334 - 90.0f) / 30.0f;
    }
    if (credits_sbss_00202334 < 30.0f) {
        credits_sbss_0020233C = 127.0f * credits_sbss_00202334 / 30.0f;
    } else if (credits_sbss_00202334 <= 60.0f) {
        credits_sbss_0020233C += credits_sdata_00201E40;
        if (credits_sbss_0020233C <= 0) {
            credits_sbss_0020233C = 0;
            credits_sdata_00201E40 = 1;
        }
        if (credits_sbss_0020233C >= 0x7F) {
            credits_sbss_0020233C = 0x7F;
            credits_sdata_00201E40 = -1;
        }
    } else if (credits_sbss_00202334 < 1800.0f) {
        credits_sbss_0020233C += credits_sdata_00201E40;
        if (credits_sbss_0020233C <= 0) {
            credits_sbss_0020233C = 0;
            credits_sdata_00201E40 = 1;
        }
        if (credits_sbss_0020233C >= 0x7F) {
            credits_sbss_0020233C = 0x7F;
            credits_sdata_00201E40 = -1;
        }
    } else {
        credits_sbss_0020233C += credits_sdata_00201E40;
        if (credits_sbss_0020233C <= 0) {
            credits_sbss_0020233C = 0;
        }
        if (credits_sbss_0020233C >= 0x7F) {
            credits_sbss_0020233C = 0x7F;
        }
    }
    for (i = 0; i < l->n; i++) {
        Ui_DrawList(&l->items[i], base + l->items[i].idx * 8, TitleProc_DrawPushStart, 0);
    }
}

void Credits_Update(O *o) {
    s16 v;

    Credits_HandleEvent(o);
    if (o->x0 != 0x16) {
        return;
    }
    if (credits_sbss_00202348 != 5) {
        D_00202356 = (127.0f * (15.0f - (credits_sbss_00202334 - credits_sbss_00202338))) / 15.0f;
        if (!(credits_sbss_00202334 < 15.0f + credits_sbss_00202338)) {
            o->x8 = credits_sbss_00202348;
            o->x4 = 0;
            o->x0 = 0x1A;
        }
    } else {
        if (!(credits_sbss_00202334 <= 100.0f) && (o->x4 & 0x6008)) {
            Snd_PlaySe(0x69, o->xE);
            credits_sbss_00202348 = 6;
            credits_sbss_00202338 = credits_sbss_00202334;
            o->x8 = 6;
            o->f14.f.b5 = 0;
            credits_sbss_00202340 = 0;
            o->x4 = 0;
            o->x0 = 0x1F;
            return;
        }
        if (o->x4 & 0x6008) {
            Snd_PlaySe(0x69, o->xE);
            credits_sbss_00202348 = 6;
            credits_sbss_00202338 = credits_sbss_00202334;
            o->x8 = 6;
            o->f14.f.b5 = 1;
            credits_sbss_00202340 = 0;
            o->x4 = 0;
            o->x0 = 0x1F;
            return;
        }
        if (!(credits_sbss_00202334 < 1800.0f)) {
            Strm_SetFadeStep(-0x444);
            credits_sdata_00201E40 = -2;
            if (!(credits_sbss_00202334 < 1830.0f)) {
                o->x8 = 4;
                o->x4 = 0;
                o->x0 = 0x1E;
                Strm_Stop();
            } else {
                v = (127.0f * (1830.0f - credits_sbss_00202334)) / 30.0f;
                D_00202356 = v;
                credits_sbss_00202354 = v;
                D_00202352 = v;
                credits_sbss_00202350 = v;
            }
        }
    }
    credits_sbss_00202334 += 1.0f;
}

void Credits_DrawBg(void) {
    u32 i;
    List_Credits_DrawBg *l;
    s32 base;
    Rec40g *it;

    l = MenuLayout_Get(3)[1];
    base = (s32)MenuLayout_GetSub((s32)(3));
    credits_sdata_00201E48 += 4.0f;
    if (!(credits_sdata_00201E48 <= 128.0f)) {
        credits_sdata_00201E48 = 128.0f;
    }
    credits_sdata_00201E44 += 4.0f;
    if (!(credits_sdata_00201E44 <= 128.0f)) {
        credits_sdata_00201E44 = 128.0f;
    }
    for (i = 0; i < l->n; i++) {
        it = &l->items[i];
        Ui_DrawList(it, base + it->idx * 8, CreditsProc_DrawText, 0);
    }
    Menu_DrawBackground(0);
}

static inline f32 mu(u32 x, f32 k) {
    return x * k / 128.0f;
}

void CreditsProc_DrawText(A *o, s32 idx, u32 kind) {
    f32 f;
    SpriteRect s;
    Word1b col;

    s = credits_data_001F3A10;
    f = credits_sdata_00201E44;
    s.x10 = o->x30;
    s.x14 = o->x34;
    col.w = 0x80808080;
    f = f < 0.0f ? 0.0f : f;
    if (kind < 100) {
        col.w = o->x2C;
        col.c.a = mu(col.c.a, f);
        Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        return;
    }
    switch (kind) {
    case 0x65:
        col.c.a = mu(col.c.a, f);
        Text_DrawScaledH(o->x38, -1, (s8 *)Msg_GetText(0x80), 0, col, o->x3C, 0.75f);
        return;
    case 0x64:
        f = credits_sdata_00201E48;
        col.w = o->x2C;
        f = f < 0.0f ? 0.0f : f;
        col.c.a = mu(col.c.a, f);
        Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        return;
    case 0x66:
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x48);
        GsPkt_Flush();
        col.w = o->x2C;
        col.c.a = col.c.a * credits_sbss_0020233C / 127;
        if (credits_sbss_00202334 < 30.0f) {
            col.c.r = col.c.g = col.c.b = 0x80;
        } else if (credits_sbss_00202334 <= 60.0f) {
            col.c.r = col.c.g = col.c.b = 0x80;
        }
        if (credits_sbss_00202340 == 0) {
            credits_sbss_00202344 = credits_sbss_00202344 - (credits_sbss_00202344 - 32.0f) / 15.0f;
            col.c.a = credits_sbss_00202344;
        } else {
            credits_sbss_00202344 = u2f(col.c.a);
        }
        col.c.r = 0x96;
        col.c.g = 0xAA;
        col.c.b = 0x96;
        Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        Ui_BeginSprites();
        GsPkt_BeginAD();
        GsPkt_SetReg(0x42, 0x44);
        GsPkt_Flush();
        return;
    default:
        col.w = o->x2C;
        col.c.a = mu(col.c.a, f);
        Ui_DrawSprite(o->x28, o->v0, o->v10, &col, &s, kind);
        return;
    }
}

void TitleProc_DrawPushStart(s8 *a0, s32 a1, s32 a2) {
    SpriteRect t;
    Vec v;
    UiColor col;

    t = credits_data_001F39F0[0];
    t.x10 = *(f32 *)(a0 + 0x30);
    t.x14 = *(f32 *)(a0 + 0x34);
    col.x0 = 0x80808080;
    switch (a2) {
    case 0xC8:
        col.x0 = *(u32 *)(a0 + 0x2C);
        col.x0b[3] = col.x0b[3] * D_00202356 / 127;
        v.x = *(f32 *)(a0 + 0x0);
        v.z = *(f32 *)(a0 + 0x8);
        v.y = *(f32 *)(a0 + 0x4);
        v.w = *(f32 *)(a0 + 0xC);
        Color_Pulse(hud_draw_sbss_002020D4, &col);
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), &v, a0 + 0x10, &col, &t, a2);
        break;
    case 0xC9:
        col.x0b[3] = D_00202356;
        Text_Draw(
                credits_sdata_00201E4C, 0, *(f32 *)(a0 + 0x38), col.x0, *(f32 *)(a0 + 0x3C), 1.0f);
        break;
    }
}

void Credits_HandleEvent(s32 *arg0) {
    switch (*arg0) {
    case 25:
        credits_sbss_00202340 = 1;
        (*(s32 *)&credits_sdata_00201E44) = 0xC3000000;
        (*(s32 *)&credits_sdata_00201E48) = 0xC3000000;
        credits_sbss_00202348 = 5;
        credits_sbss_00202334 = 0;
        credits_sbss_0020233C = 0;
        D_00202356 = 0;
        credits_sbss_00202354 = 0;
        D_00202352 = 0;
        credits_sbss_00202350 = 0;
        Strm_PlayFile(credits_rodata_001FE730, 0, 1);
        break;
    case 27:
    case 0:
    case 22:
    case 26:
    case 28:
    case 30:
        break;
    }
}

/* .rodata */
const u8 credits_rodata_001FE714[0x1c] __attribute__((aligned(4))) = { 0, 0, 0, 0, 0x50, 0x55, 0x53,
    0x48, 0x20, 0x53, 0x54, 0x41, 0x52, 0x54, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

const s32 credits_rodata_001FE730[0x6]
        __attribute__((aligned(4))) = { 0x5241545c, 0x5c544547, 0x5f415453, 0x412e4954, 0x5844, 0 };

f32 credits_sdata_00201E44 = -128.0f;
f32 credits_sdata_00201E48 = -128.0f;
s32 credits_sdata_00201E4C = (s32)((u8 *)credits_rodata_001FE714 + 0x4);
