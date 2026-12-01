#include "game/core.h"
#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"

typedef struct {
    s32 buf, size, n, cur;
    s32 stk[16];
    s32 x50, x54, x58, x5C, x60, x64, x68, x6C;
} G_GsPkt_DrawFadeRect;

typedef union Q_GsPkt_PushTag {
    u128 q;
    struct {
        u32 a;
        u32 b;
        union Q_GsPkt_PushTag *p;
        u32 d;
    } s;
} Q_GsPkt_PushTag;

typedef struct {
    s32 pad0[2];
    s32 n;
    s32 c;
    s32 arr[17];
    s32 x54;
    s32 pad58[4];
    s32 base;
} G_GsPkt_SetLayerRange;

typedef struct {
    s32 pad0[3];
    s8 *c;
    s32 pad10[16];
    u32 x50;
    Q_GsPkt_PushTag *x54;
} G_GsPkt_CloseChain;

typedef struct {
    u32 w0, w1, w2, w3;
} T4;

extern s32 gs_packet_bss_002F1990[];
extern s32 gs_packet_bss_002F1994[];
extern volatile s32 gs_packet_bss_002F1998[];
extern volatile u64 gs_packet_bss_002F1500[0x2];
extern volatile u64 gs_packet_bss_002F1410[0x2];

typedef union {
    G_GsPkt_DrawFadeRect a;
    G_GsPkt_SetLayerRange b;
} U_gGameMainBss_002F1940;

extern U_gGameMainBss_002F1940 game_main_bss_002F1940;
extern s32 gs_packet_sdata_00201C5C;
extern Mtx matrix_from_data_001F2170;
extern Vec gfx_build_view_matrices_bss_004B4BD0;
extern s32 gs_packet_bss_002F19AC[];
extern s32 gs_packet_bss_002F1120[], gs_packet_bss_002F1124[], gs_packet_bss_002F1128[],
        gs_packet_bss_002F112C[];
extern s32 gs_packet_bss_002F1130[], gs_packet_bss_002F1134[], gs_packet_bss_002F1138[],
        gs_packet_bss_002F113C[];
extern u64 gs_packet_bss_002F1140[], gs_packet_bss_002F1148[], gs_packet_bss_002F1150[],
        gs_packet_bss_002F1158[];
extern u8 game_main_bss_002F1840[];
extern u32 gs_packet_bss_002F19A8[];
extern volatile u64 gs_packet_bss_002F14E0[0x2];
extern volatile u64 gs_packet_bss_002F13F0[0x2];
extern u64 gs_packet_bss_002F1490[0xa];
extern u64 gs_packet_bss_002F1580[0x8];
extern s8 gs_packet_bss_002F1390[0x10];
extern s8 gs_packet_bss_002F1160[0x10];

void Dma_SprCopy(u32, u32, u32);
void Gfx_BuildViewMatrices(void);
void sceGsSwapDBuff(s8 *, s32);

/* .bss */
/* .bss */
Mtx sound_emitter_bss_002F16C0;
Mtx game_main_bss_002F1680;
Mtx gs_packet_bss_002F1640;
Mtx gs_packet_bss_002F1600;
Mtx mdl_draw_with_overlay_bss_002F15C0;

static inline void push_GsPkt_ResetFrame(u64 v, u64 r) {
    Qword q;
    s32 p;

    q.d[0] = v;
    q.d[1] = r;
    p = (gs_packet_bss_002F1994[0] += 0x10) - 0x10;
    *(Qword *)p = q;
}

static inline void end(void) {
    Qword a;
    Qword b;
    s32 n;
    s32 p;

    p = gs_packet_bss_002F1998[0];
    n = (gs_packet_bss_002F1994[0] - p) / 16 - 2;
    a.q = 0;
    a.w[1] = 0;
    a.w[0] = (n + 1) | 0x10000000;
    a.w[3] = (n + 1) | 0x51000000;
    *(Qword *)p = a;
    b.q = 0;
    b.d[0] = (u64)(u32)n | (0x8000 | ((u64)0x10000000 << 32));
    b.d[1] = 0xE;
    *(Qword *)(gs_packet_bss_002F1998[0] + 0x10) = b;
}

void GsPkt_ResetFrame(void) {
    if (gs_packet_bss_002F1994[0] == 0) {
        gs_packet_bss_002F1994[0] = gs_packet_bss_002F1990[0];
    }
    gs_packet_bss_002F1998[0] = gs_packet_bss_002F1994[0];
    gs_packet_bss_002F1994[0] += 0x20;
    if (sfx_all_sbss_00201F2C) {
        push_GsPkt_ResetFrame(gs_packet_bss_002F14E0[0], 0x4C);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1510[0], 0x40);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1500[0], 0x18);
        push_GsPkt_ResetFrame(gs_packet_bss_002F14E0[0], 0x4D);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1510[0], 0x41);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1500[0], 0x19);
    } else {
        push_GsPkt_ResetFrame(gs_packet_bss_002F13F0[0], 0x4C);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1420[0], 0x40);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1410[0], 0x18);
        push_GsPkt_ResetFrame(gs_packet_bss_002F13F0[0], 0x4D);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1420[0], 0x41);
        push_GsPkt_ResetFrame(gs_packet_bss_002F1410[0], 0x19);
    }
    push_GsPkt_ResetFrame(0x50000, 0x48);
    push_GsPkt_ResetFrame(0, 9);
    push_GsPkt_ResetFrame(0x48, 0x43);
    end();
}

static inline void chk_GsPkt_DrawFadeRect(void) {
    if ((u32)((game_main_bss_002F1940.a.cur - game_main_bss_002F1940.a.x68) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

static inline void push_GsPkt_DrawFadeRect(s32 off) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.x68 + off;
    game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n] = game_main_bss_002F1940.a.cur;
    game_main_bss_002F1940.a.n++;
    chk_GsPkt_DrawFadeRect();
}

static inline void pop_GsPkt_DrawFadeRect(void) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.n--;
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n];
    chk_GsPkt_DrawFadeRect();
}

void GsPkt_DrawFadeRect(s32 a0) {
    Qword a;
    Qword b;
    s32 p;

    push_GsPkt_DrawFadeRect(0x1C0);
    if (game_main_bss_002F1940.a.x54 == 0) {
        game_main_bss_002F1940.a.x54 = game_main_bss_002F1940.a.x50;
    }
    game_main_bss_002F1940.a.x58 = game_main_bss_002F1940.a.x54;
    game_main_bss_002F1940.a.x54 += 0x20;
    a.d[0] = 0x30000;
    a.d[1] = 0x47;
    p = game_main_bss_002F1940.a.x54;
    game_main_bss_002F1940.a.x54 = p + 0x10;
    *(Qword *)p = a;
    b.d[0] = 0x3A000118;
    b.d[1] = 0x4E;
    p = game_main_bss_002F1940.a.x54;
    game_main_bss_002F1940.a.x54 = p + 0x10;
    *(Qword *)p = b;
    GsPkt_Flush();
    Draw_Rect(0, 0, 0x280, 0x1C0, a0);
    pop_GsPkt_DrawFadeRect();
    Fx_ResetSpriteCount();
}

static inline void chk_GsPkt_DrawClearRect(void) {
    if ((u32)((game_main_bss_002F1940.a.cur - game_main_bss_002F1940.a.x68) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

static inline void push_GsPkt_DrawClearRect(s32 off) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.x68 + off;
    game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n] = game_main_bss_002F1940.a.cur;
    game_main_bss_002F1940.a.n++;
    chk_GsPkt_DrawClearRect();
}

static inline void pop_GsPkt_DrawClearRect(void) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.n--;
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n];
    chk_GsPkt_DrawClearRect();
}

static inline void begin(void) {
    if (game_main_bss_002F1940.a.x54 == 0) {
        game_main_bss_002F1940.a.x54 = game_main_bss_002F1940.a.x50;
    }
    game_main_bss_002F1940.a.x58 = game_main_bss_002F1940.a.x54;
    game_main_bss_002F1940.a.x54 += 0x20;
}

static inline void set(s32 reg, u64 data) {
    Qword q;
    Qword *p;

    q.d[0] = data;
    q.d[1] = reg;
    p = (Qword *)game_main_bss_002F1940.a.x54;
    game_main_bss_002F1940.a.x54 = (s32)(p + 1);
    *p = q;
}

void GsPkt_DrawClearRect(void) {
    push_GsPkt_DrawClearRect(0x1C0);
    begin();
    set(0x47, 0x30000);
    set(0x4E, 0x3A000118);
    GsPkt_Flush();
    Draw_Rect(0, 0, 0x280, 0x1C0, gs_packet_sdata_00201C5C);
    pop_GsPkt_DrawClearRect();
    Fx_ResetSpriteCount();
}

s32 Gfx_SphereInFrustum(Vec *s_in) {
    f32 *s = (f32 *)s_in;
    f32 v[4];
    f32 *w;
    f32 r;
    f32 p0, p1, p2, p3, p4, p5, p6, p7;

    r = s[3];
    sceVu0CopyVector(v, s);
    w = &v[3];
    *w = 1.0f;
    if (gs_packet_sbss_00201F28 != 0) {
        sceVu0ApplyMatrix(v, &gs_packet_bss_002F1600, v);
    } else {
        sceVu0ApplyMatrix(v, &gs_packet_bss_002F1640, v);
    }
    p0 = v[0] * gfx_build_view_matrices_sbss_00201F70 + *w * gfx_build_view_matrices_sbss_00201F74;
    p1 = v[0] * -gfx_build_view_matrices_sbss_00201F70 + *w * gfx_build_view_matrices_sbss_00201F74;
    p2 = v[1] * gfx_build_view_matrices_sbss_00201F68 + *w * gfx_build_view_matrices_sbss_00201F6C;
    p3 = v[1] * -gfx_build_view_matrices_sbss_00201F68 + *w * gfx_build_view_matrices_sbss_00201F6C;
    p4 = v[0] * gfx_build_view_matrices_sbss_00201F60 + *w * gfx_build_view_matrices_sbss_00201F64;
    p5 = v[0] * -gfx_build_view_matrices_sbss_00201F60 + *w * gfx_build_view_matrices_sbss_00201F64;
    p6 = v[1] * gfx_build_view_matrices_sbss_00201F58 + *w * gfx_build_view_matrices_sbss_00201F5C;
    p7 = v[1] * -gfx_build_view_matrices_sbss_00201F58 + *w * gfx_build_view_matrices_sbss_00201F5C;
    if (p0 + r < 0.0f) {
        return -1;
    }
    if (p1 + r < 0.0f) {
        return -1;
    }
    if (p2 + r < 0.0f) {
        return -1;
    }
    if (p3 + r < 0.0f) {
        return -1;
    }
    if (*w + r < 0.0f) {
        return -1;
    }
    if (!(*w - r <= gs_packet_sdata_00201C60)) {
        return -1;
    }
    if (!(p0 - r <= 0.0f || p1 - r <= 0.0f || p2 - r <= 0.0f || p3 - r <= 0.0f)) {
        return 0;
    }
    if (!(p4 - r <= 0.0f || p5 - r <= 0.0f || p6 - r <= 0.0f || p7 - r <= 0.0f)) {
        return 1;
    }
    return 2;
}

void Gfx_SetFogScale(f32 fparg0) {
    gs_packet_sdata_00201C60 = fparg0;
}

void GsPkt_AddRegData(u32 a, u64 b) {
    Rec10F t;
    Rec10F *p;

    t.d[0] = b;
    t.d[1] = a;
    p = ((Rec10F **)gs_packet_bss_002F1994)[0];
    ((Rec10F **)gs_packet_bss_002F1994)[0] = p + 1;
    *p = t;
}

void GsPkt_EndADDirect(void) {
    Qword a;
    Qword b;
    s32 n;
    s32 p;

    p = gs_packet_bss_002F1998[0];
    n = (gs_packet_bss_002F1994[0] - p) / 16 - 2;
    a.q = 0;
    a.w[1] = 0;
    a.w[0] = (n + 1) | 0x10000000;
    a.w[3] = (n + 1) | 0x51000000;
    *(Qword *)p = a;
    b.q = 0;
    b.d[0] = (u64)(u32)n | (0x8000 | ((u64)0x10000000 << 32));
    b.d[1] = 0xE;
    *(Qword *)(gs_packet_bss_002F1998[0] + 0x10) = b;
}

void GsPkt_BeginADDirect(void) {
    if ((*gs_packet_bss_002F1994) == 0) {
        (*gs_packet_bss_002F1994) = (*gs_packet_bss_002F1990);
    }
    (*gs_packet_bss_002F1998) = (*gs_packet_bss_002F1994);
    (*gs_packet_bss_002F1994) += 0x20;
}

void GsPkt_PushTag(s32 a_in) {
    Q_GsPkt_PushTag *a = (Q_GsPkt_PushTag *)a_in;
    Q_GsPkt_PushTag tag;

    tag.q = 0;
    tag.s.a = 0x20000000;
    tag.s.b = gs_packet_bss_002F1990[0] & 0x0FFFFFFF;
    *a = tag;
    tag.q = 0;
    tag.s.a = 0x20000000;
    tag.s.b = (u32)(a + 1) & 0x0FFFFFFF;
    *((Q_GsPkt_PushTag **)gs_packet_bss_002F1994)[0] = tag;
    gs_packet_bss_002F1990[0] =
            (u32)(*(Q_GsPkt_PushTag *volatile *)((Q_GsPkt_PushTag **)gs_packet_bss_002F1994) + 1);
    ((Q_GsPkt_PushTag **)gs_packet_bss_002F1994)[0] = 0;
}

void GsPkt_Nop(void) {}

s32 GsPkt_AllocDirect(s32 arg0) {
    s32 v = gs_packet_bss_002F1994[0];

    if (v == 0) {
        v = gs_packet_bss_002F1990[0];
        gs_packet_bss_002F1994[0] = v;
    }
    gs_packet_bss_002F1994[0] += arg0 * 0x10;
    return v;
}

void GsPkt_SetReg(s32 a_in, u64 b) {
    u32 a = (u32)a_in;
    Rec10F q;
    Rec10F *p;

    q.d[0] = b;
    q.d[1] = a;
    p = (Rec10F *)gs_packet_bss_002F1994[0];
    gs_packet_bss_002F1994[0] = (s32)(p + 1);
    *p = q;
}

void GsPkt_EndAD(void) {
    Qword a;
    Qword b;
    s32 n;
    s32 p;

    p = gs_packet_bss_002F1998[0];
    n = (gs_packet_bss_002F1994[0] - p) / 16 - 2;
    a.q = 0;
    a.w[1] = 0;
    a.w[0] = (n + 1) | 0x10000000;
    a.w[3] = (n + 1) | 0x51000000;
    *(Qword *)p = a;
    b.q = 0;
    b.d[0] = (u64)(u32)n | (0x8000 | ((u64)0x10000000 << 32));
    b.d[1] = 0xE;
    *(Qword *)(gs_packet_bss_002F1998[0] + 0x10) = b;
}

typedef union Q_GsPkt_Flush {
    u128 q;
    struct {
        u32 a;
        u32 b;
        union Q_GsPkt_Flush *p;
        u32 d;
    } s;
    u64 d[2];
    u32 w[4];
} Q_GsPkt_Flush;

void GsPkt_Flush(void) {
    s32 n;
    Q_GsPkt_Flush tag;
    Q_GsPkt_Flush save;
    s8 *c;

    n = (game_main_bss_002F1940.a.x54 - game_main_bss_002F1940.a.x58) / 16 - 2;
    c = (s8 *)game_main_bss_002F1940.a.cur;
    save.q = *(u128 *)(c + 0x10);
    tag.q = 0;
    tag.s.a = (n + 1) | 0x20000000;
    tag.s.b = save.s.d;
    tag.w[3] = (n + 1) | 0x51000000;
    *(Q_GsPkt_Flush *)game_main_bss_002F1940.a.x58 = tag;
    tag.q = 0;
    tag.d[0] = (u64)(u32)n | (0x8000 | ((u64)0x10000000 << 32));
    tag.d[1] = 0xE;
    *(Q_GsPkt_Flush *)(game_main_bss_002F1940.a.x58 + 0x10) = tag;
    tag = *save.s.p;
    tag.s.b = game_main_bss_002F1940.a.x50 & 0x0FFFFFFF;
    *save.s.p = tag;
    save.s.p = (Q_GsPkt_Flush *)game_main_bss_002F1940.a.x50;
    *(u128 *)(c + 0x10) = save.q;
    game_main_bss_002F1940.a.x58 = 0;
    game_main_bss_002F1940.a.x50 = game_main_bss_002F1940.a.x54;
}

void GsPkt_BeginAD(void) {
    if ((*gs_packet_bss_002F1994) == 0) {
        (*gs_packet_bss_002F1994) = (*gs_packet_bss_002F1990);
    }
    (*gs_packet_bss_002F1998) = (*gs_packet_bss_002F1994);
    (*gs_packet_bss_002F1994) += 0x20;
}

static inline void chk_GsPkt_SetLayerB(void) {
    if ((u32)((game_main_bss_002F1940.a.cur - game_main_bss_002F1940.a.x68) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

static inline void push_GsPkt_SetLayerB(s32 off) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.x68 + off;
    game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n] = game_main_bss_002F1940.a.cur;
    game_main_bss_002F1940.a.n++;
    chk_GsPkt_SetLayerB();
}

void GsPkt_SetLayerB(s32 a0, s32 a1) {
    push_GsPkt_SetLayerB(((a1 + 0x10) + a0 * 0x220) * 32);
}

static inline void chk_GsPkt_SetLayer(void) {
    if ((u32)((game_main_bss_002F1940.a.cur - game_main_bss_002F1940.a.x68) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

static inline void push_GsPkt_SetLayer(s32 off) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.x68 + off;
    game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n] = game_main_bss_002F1940.a.cur;
    game_main_bss_002F1940.a.n++;
    chk_GsPkt_SetLayer();
}

static inline void pop_GsPkt_SetLayer(void) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.n--;
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n];
    chk_GsPkt_SetLayer();
}

void GsPkt_SetLayer(s32 a0, s32 a1) {
    push_GsPkt_SetLayer((a1 + 0x210 + a0 * 0x220) * 32);
}

void GsPkt_SetLayerRange(s32 a0, s32 a1) {
    if (game_main_bss_002F1940.b.x54 != 0) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.b.c = game_main_bss_002F1940.b.base + (0xE - a1 + a0 * 0x220) * 32;
    game_main_bss_002F1940.b.arr[game_main_bss_002F1940.b.n] = game_main_bss_002F1940.b.c;
    game_main_bss_002F1940.b.n++;
    if ((u32)((game_main_bss_002F1940.b.c - game_main_bss_002F1940.b.base) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

void GsPkt_SetLayerTop(s32 a0) {
    if (game_main_bss_002F1940.b.x54 != 0) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.b.c = game_main_bss_002F1940.b.base + (a0 * 0x220 + 0xF) * 32;
    game_main_bss_002F1940.b.arr[game_main_bss_002F1940.b.n] = game_main_bss_002F1940.b.c;
    game_main_bss_002F1940.b.n++;
    if ((u32)((game_main_bss_002F1940.b.c - game_main_bss_002F1940.b.base) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

void GsPkt_CloseChain(void) {
    s8 *c;
    Q_GsPkt_PushTag tag;
    Q_GsPkt_PushTag save;
    G_GsPkt_CloseChain *g = ((G_GsPkt_CloseChain *)&game_main_bss_002F1940.a);
    Q_GsPkt_PushTag *n;

    if (gs_packet_bss_002F1994[0] != 0) {
        c = g->c;
        save.q = *(u128 *)(c + 0x10);
        tag.q = 0;
        tag.s.a = 0x20000000;
        tag.s.b = save.s.d;
        *g->x54 = tag;
        tag = *save.s.p;
        tag.s.b = g->x50 & 0x0FFFFFFF;
        *save.s.p = tag;
        save.s.p = g->x54;
        *(u128 *)(c + 0x10) = save.q;
        n = g->x54 + 1;
        g->x54 = n;
        g->x50 = (u32)n;
        g->x54 = 0;
    }
}

void GsPkt_Commit(void) {}

s32 GsPkt_Alloc(s32 arg0) {
    s32 v = gs_packet_bss_002F1994[0];

    if (v == 0) {
        v = gs_packet_bss_002F1990[0];
        gs_packet_bss_002F1994[0] = v;
    }
    gs_packet_bss_002F1994[0] += arg0 * 0x10;
    return v;
}

s32 GsPkt_GetUsedQw(void) {
    return (gs_packet_bss_002F1990[0] - gs_packet_bss_002F19AC[0]) / 16;
}

void GsPkt_ResetLayer(void) {
    (*game_main_bss_002F1948) = -1;
}

void GsPkt_SetBaseTex(void *arg0_in) {
    s32 arg0 = (s32)arg0_in;
    T4 t;
    u128 *p = (u128 *)gs_packet_bss_002F1994[0];

    if (p == 0) {
        p = (u128 *)gs_packet_bss_002F1990[0];
        gs_packet_bss_002F1994[0] = (s32)p;
    }
    *(u128 *)&t = 0;
    gs_packet_bss_002F1994[0] += 0x10;
    t.w0 = 0x30000010;
    t.w1 = arg0;
    t.w3 = 0x6C100000;
    *p = *(u128 *)&t;
    GsPkt_CloseChain();
}

static inline void chk_Gfx_KickFrame(void) {
    if ((u32)((game_main_bss_002F1940.a.cur - game_main_bss_002F1940.a.x68) / 32) < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

static inline void push_Gfx_KickFrame(s32 off) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.x68 + off;
    game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n] = game_main_bss_002F1940.a.cur;
    game_main_bss_002F1940.a.n++;
    chk_Gfx_KickFrame();
}

static inline void pop_Gfx_KickFrame(void) {
    if (game_main_bss_002F1940.a.x54) {
        GsPkt_CloseChain();
    }
    game_main_bss_002F1940.a.n--;
    game_main_bss_002F1940.a.cur = game_main_bss_002F1940.a.stk[game_main_bss_002F1940.a.n];
    chk_Gfx_KickFrame();
}

void Gfx_KickFrame(void) {
    u128 *p;
    Qword t;

    game_main_bss_002F1940.a.x6C = (s32)((u128 *)game_main_bss_002F1940.a.x68 + 0x1982);
    FlushCache(0);
    Dma_SprCopy(game_main_bss_002F1940.a.x68 & 0x0FFFFFFF,
            (game_main_bss_002F1940.a.x68 - 0x19820) & 0x0FFFFFFF, 0x1982);
    game_main_bss_002F1940.a.x54 = 0;
    game_main_bss_002F1940.a.x58 = 0;
    game_main_bss_002F1940.a.n = 0;
    game_main_bss_002F1940.a.x50 = game_main_bss_002F1940.a.x6C;
    push_Gfx_KickFrame(0x1E0);
    push_Gfx_KickFrame(0x40);
    if (!(p = (u128 *)game_main_bss_002F1940.a.x54)) {
        p = (u128 *)game_main_bss_002F1940.a.x50;
        game_main_bss_002F1940.a.x54 = (s32)p;
    }
    game_main_bss_002F1940.a.x54 += 0x50;
    t.q = 0;
    t.w[0] = 0x30000010;
    t.w[1] = (u32)game_main_bss_002F1840;
    t.w[3] = 0x6C100000;
    p[0] = t.q;
    t.q = 0;
    t.w[0] = 0x30000004;
    t.w[1] = (u32)&sound_emitter_bss_002F16C0;
    t.w[3] = 0x6C040010;
    p[1] = t.q;
    if (!Game_IsNotFlag19A790()) {
        gs_packet_sbss_00201F30 += 0.02f;
    }
    if (!(gs_packet_sbss_00201F30 <= 1.0f)) {
        gs_packet_sbss_00201F30 -= 1.0f;
    }
    gs_packet_bss_002F1120[0] = *(s32 *)&gs_packet_sbss_00201F30;
    gs_packet_bss_002F1124[0] = gs_packet_sdata_00201C64;
    gs_packet_bss_002F1128[0] = gs_packet_sdata_00201C68;
    gs_packet_bss_002F112C[0] = gs_packet_sdata_00201C6C;
    t.q = 0;
    t.w[0] = 0x30000001;
    t.w[1] = (u32)gs_packet_bss_002F1120;
    t.w[3] = 0x6C01005B;
    p[2] = t.q;
    if (!Game_IsNotFlag19A790()) {
        gs_packet_sbss_00201F34 += 0.02f;
    }
    if (!(gs_packet_sbss_00201F34 <= 1.0f)) {
        gs_packet_sbss_00201F34 -= 1.0f;
    }
    gs_packet_bss_002F1130[0] = *(s32 *)&gs_packet_sbss_00201F34;
    gs_packet_bss_002F1134[0] = gs_packet_sdata_00201C70;
    gs_packet_bss_002F1138[0] = gs_packet_sdata_00201C74;
    gs_packet_bss_002F113C[0] = gs_packet_sdata_00201C78;
    t.q = 0;
    t.w[0] = 0x30000001;
    t.w[1] = (u32)gs_packet_bss_002F1130;
    t.w[3] = 0x6C01005E;
    p[3] = t.q;
    gs_packet_bss_002F1140[0] = 0x8001 | ((u64)0x10000000 << 32);
    gs_packet_bss_002F1148[0] = 6 | ((u64)-1 << 32);
    gs_packet_bss_002F1150[0] = 0x20016BC0 | ((u64)0xE << 32);
    gs_packet_bss_002F1158[0] = 0;
    t.q = 0;
    t.w[0] = 0x30000002;
    t.w[1] = (u32)gs_packet_bss_002F1140;
    t.w[3] = 0x6C02005C;
    p[4] = t.q;
    GsPkt_CloseChain();
    Gfx_BuildViewMatrices();
    pop_Gfx_KickFrame();
    Fx_ResetSpriteCount();
}

static inline void setFrustumPlane(f32 extent, f32 projection, f32 *depth, f32 *axis) {
    f32 inverseLength;

    *depth = extent / projection;
    inverseLength = 1.0f / sqrtf(1.0f + *depth * *depth);
    *axis = inverseLength;
    *depth *= inverseLength;
}

static inline void removeProjectionScaleAndOffset(Mtx *projection) {
    projection->m[0].x = 1.0f;
    projection->m[1].y = 1.0f;
    projection->m[2].x = 0.0f;
    projection->m[2].y = 0.0f;
}

void Gfx_BuildViewMatrices(void) {
    Mtx projection;
    Mtx clipProjection;
    Mtx view;
    Mtx alternateView;
    Mtx translation;

    sceVu0CopyMatrix(&projection, &game_main_bss_002F1900);
    setFrustumPlane(320.0f, projection.m[0].x, &gfx_build_view_matrices_sbss_00201F74,
            &gfx_build_view_matrices_sbss_00201F70);
    setFrustumPlane(224.0f, projection.m[1].y, &gfx_build_view_matrices_sbss_00201F6C,
            &gfx_build_view_matrices_sbss_00201F68);
    setFrustumPlane(2000.0f, projection.m[0].x, &gfx_build_view_matrices_sbss_00201F64,
            &gfx_build_view_matrices_sbss_00201F60);
    setFrustumPlane(2000.0f, projection.m[1].y, &gfx_build_view_matrices_sbss_00201F5C,
            &gfx_build_view_matrices_sbss_00201F58);
    sceVu0CopyMatrix(&view, &sound_emitter_bss_002F16C0);
    sceVu0CopyMatrix(&alternateView, &game_main_bss_002F1680);
    if (gfx_build_view_matrices_sbss_002022C0 == -1) {
        sceVu0CopyMatrix(&translation, &matrix_from_data_001F2170);
        sceVu0ScaleVector(&translation.m[3], &gfx_build_view_matrices_bss_004B4BD0, 1.0f);
        translation.m[3].w = 1.0f;
        sceVu0MulMatrix(&view, &view, &translation);
        sceVu0MulMatrix(&alternateView, &alternateView, &translation);
        gfx_build_view_matrices_sbss_002022C0 = 0;
    }
    sceVu0CopyMatrix(&mdl_draw_with_overlay_bss_002F15C0, &view);
    sceVu0CopyMatrix(&clipProjection, &game_main_bss_002F1900);
    removeProjectionScaleAndOffset(&clipProjection);
    sceVu0MulMatrix(&gs_packet_bss_002F1640, &clipProjection, &view);
    sceVu0CopyMatrix(&clipProjection, &game_main_bss_002F1740);
    removeProjectionScaleAndOffset(&clipProjection);
    sceVu0MulMatrix(&gs_packet_bss_002F1600, &clipProjection, &alternateView);
}

void Gfx_WaitDraw(void) {
    if (gs_packet_bss_002F1990[0] != 0) {
        FlushCache(0);
        sceGsSyncPath(0, 0);
        while (*(volatile u32 *)0x10009000 & 0x100) {
        }
        FlushCache(0);
        *(volatile u32 *)0x10009020 = 0;
        *(volatile u32 *)0x10009010 = 0;
        *(volatile u32 *)0x10009030 = gs_packet_bss_002F19A8[0] & 0x0FFFFFFF;
        *(volatile u32 *)0x10009000 = 0x145;
        if (*(volatile u32 *)gs_packet_bss_002F19A8 == gs_packet_bss_002F199C[0]) {
            gs_packet_bss_002F19A8[0] = gs_packet_bss_002F19A0[0];
        } else {
            gs_packet_bss_002F19A8[0] = gs_packet_bss_002F199C[0];
        }
        gs_packet_sdata_00201C58 = 1;
    }
}

void Gfx_FlipBuffers(void) {
    Task_InitWrap();
    if (gs_packet_sdata_00201C58 == 1) {
        gs_packet_sdata_00201C58 = 0;
        sceGsSyncPath(0, 0);
        while (*(volatile u32 *)0x10009000 & 0x100) {
        }
        sceGsSyncPath(0, 0);
        Timer_GetTicks();
        while (sceGsSyncV(0) != 1) {
        }
        gs_packet_bss_002F1580[0] = gs_packet_bss_002F1490[0] = (*(u32 *)&gs_packet_sdata_00201C5C);
        FlushCache(0);
        sceGsSwapDBuff(gs_packet_bss_002F1390, sfx_all_sbss_00201F2C);
        FlushCache(0);
        sceGsSwapDBuff(gs_packet_bss_002F1160, sfx_all_sbss_00201F2C);
        sfx_all_sbss_00201F2C = !(sfx_all_sbss_00201F2C != 0);
        FlushCache(0);
    }
}

/* .bss */
u64 gs_packet_bss_002F1580[0x8];
volatile u64 gs_packet_bss_002F1510[0xe];
volatile u64 gs_packet_bss_002F1500[0x2];
unsigned char gs_packet_bss_002F14F0[0x10];
volatile u64 gs_packet_bss_002F14E0[0x2];
u64 gs_packet_bss_002F1490[0xa];
volatile u64 gs_packet_bss_002F1420[0xe];
volatile u64 gs_packet_bss_002F1410[0x2];
unsigned char gs_packet_bss_002F1400[0x10];
volatile u64 gs_packet_bss_002F13F0[0x2];
unsigned char gs_packet_bss_002F13D0[0x20];
unsigned char gs_packet_bss_002F13A0[0x30 / sizeof(unsigned char)];
s8 gs_packet_bss_002F1390[0x10];
u8 gs_packet_bss_002F1340[0x50];
u8 gs_packet_bss_002F12D0[0x70];
u8 gs_packet_bss_002F12C0[0x10];
u8 gs_packet_bss_002F12B0[0x10];
u8 gs_packet_bss_002F1250[0x60];
u8 gs_packet_bss_002F11E0[0x70];
u8 gs_packet_bss_002F11D0[0x10];
u8 gs_packet_bss_002F11C0[0x10];
u8 gs_packet_bss_002F1170[0x50];
s8 gs_packet_bss_002F1160[0x10];
u64 gs_packet_bss_002F1150[0x10 / sizeof(u64)];
u64 gs_packet_bss_002F1140[0x10 / sizeof(u64)];
s32 gs_packet_bss_002F1130[0x4];
s32 gs_packet_bss_002F1120[0x4];
