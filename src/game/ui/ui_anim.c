#include "m2c.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/sound.h"
#include "game/input.h"
#include "sdk/math.h"
#include "sdk/eekernel.h"
#include "game/core.h"

typedef struct {
    u32 n;
    Rec40l *items;
} List_Ui_DrawItemIconEx;

typedef struct {
    u8 pad[0x10];
    List_Ui_DrawItemIconEx *list;
} Res_Ui_DrawItemIconEx;

typedef struct {
    s32 idx;
    u8 pad4[0x28];
    f32 f2C;
    u8 pad30[0x10];
} Item_Ui_DrawItemIcon;

typedef struct {
    u32 n;
    Item_Ui_DrawItemIcon *items;
} List_Ui_DrawItemIcon;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 st : 4;
    u8 b6 : 2;
} BF_Ui_DrawItemIconEx;

typedef struct {
    u8 pad[0x28];
    f32 b8;
    u8 pad2[0x14];
    f32 d0;
    f32 d4;
    BF_Ui_DrawItemIconEx bf;
    u8 pad3[3];
} E_UiAnim_SetTarget;

typedef struct Node {
    s32 key;
    s32 x4;
    struct Node *val;
} Node;

typedef struct Obj_UiAnim_Bind {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    f32 x14;
    Node *x18;
} Obj_UiAnim_Bind;

typedef struct Desc Desc;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 4;
    u8 b6 : 2;
} B;

/* a view of UiAnim, not merged */
typedef struct {
    char p[0x48];
    B b;
    char q[3];
} E_UiAnim_SetVisible;

typedef struct {
    Float8a a;
    Float8a b;
    f32 c;
    u8 pad[0x4C - 0x44];
} E_UiAnim_SetColor;

typedef struct {
    s32 idx;
    s32 id;
    u8 pad8[0x24];
    f32 f2C;
    f32 f30;
    u8 pad34[8];
    ColorWord c;
} Item_UiAnim_Draw;

typedef struct {
    u32 n;
    Item_UiAnim_Draw *items;
} List_UiAnim_Draw;

typedef struct {
    f32 t;
    s32 id;
} Key;

typedef struct {
    s32 x0;
    s32 id;
} Obj_UiAnim_Draw;

typedef struct {
    s32 res;
    s32 lst;
    s32 item;
    Key *keys;
    s32 n;
    f32 t;
    Obj_UiAnim_Draw *obj;
    void (*fn)();
} Anim;

typedef struct {
    s32 pad[3];
    s32 f0C;
    s32 f10[7];
    s32 pad2[1];
} St;

typedef struct {
    u8 p0 : 1;
    u8 b1 : 1;
    u8 st : 4;
} BF_UiAnim_Step;

typedef struct {
    s32 x0;
    s32 x4;
    s8 *x8;
} P;

typedef struct {
    u8 pad0[0x9C];
    Rec30d *x9C;
    u8 padA0[0x24];
    Rec30d *xC4;
} G;

extern f32 ui_gauge_bss_004869D0[];
extern s32 ui_anim_bss_00486980[0x4];
extern f32 ui_anim_bss_00486984[];
extern f32 ui_anim_bss_00486988[];
extern Qword ui_anim_data_001F25E0[0x1];
extern Qword ui_anim_data_001F25D0[0x1];

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gUiAnimData_001F25B0;

extern U_gUiAnimData_001F25B0 ui_anim_data_001F25B0;

typedef union {
    UiAnim a;
    E_UiAnim_SetTarget b;
    E_UiAnim_SetColor c;
} U_gUiGaugeBss_00486990;

extern U_gUiGaugeBss_00486990 ui_gauge_bss_00486990[];
extern Float2 *ui_gauge_bss_0048699C[];
extern s32 ui_gauge_bss_004869B4[];
extern f32 D_004869B8[];
extern f32 D_004869D4[];

void UiAnim_Bind(Obj_UiAnim_Bind *o, Desc *d);
void UiAnim_Draw(Anim *s);
void UiProc_DrawIcon(s8 *o, s32 unused, u32 id, s32 up);
void Ui_DrawCursor(f32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void UiAnim_Step(s32 i);
void UiProc_DrawText(Rec40h *o, s32 a1, u32 mode, P *p);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(void *, void *, void *, s32);
void Tex_UploadQueuedWrap(void);
void *Pool_Alloc(void *, s32);
void Movie_Start(s32, s32, s32, void (*)(void), s32, s32, s32, s32);
void Pool_Free(void *, void *);
void Ui_DrawSpriteRotated(f32, s32, f32 *, s8 *, s32 *, s32);
void Text_Draw(f32, f32, f32, s8 *, s32, u32);
void Color_PulseB(f32, u8 *, s32);

/* .bss */
s32 ui_anim_bss_00486980[0x4];
f32 ui_anim_sbss_0020205C;
f32 ui_anim_sbss_00202058;
f32 ui_anim_sbss_00202054;
f32 ui_anim_sbss_00202050;
s32 ui_anim_sbss_0020204C;
s32 ui_anim_sbss_00202048;
s32 ui_anim_sbss_00202044;
s32 ui_anim_sbss_00202040;
s32 ui_anim_sbss_0020203C;

void Ui_DrawItemIconEx(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) {
    Rec40l it;
    Qword v;
    s32 base;
    u32 i;
    List_Ui_DrawItemIconEx *l;
    f32 t;
    f32 d;

    l = ((Res_Ui_DrawItemIconEx *)MenuLayout_Get(5))->list;
    base = (s32)MenuLayout_GetSub((s32)(5));
    if (a0) {
        t = 1.0f;
    } else {
        ui_anim_bss_00486980[0] = 0;
        t = 0.0f;
        ui_anim_bss_00486988[0] = 0.0f;
        ui_anim_bss_00486984[0] = 0.0f;
    }
    d = 0.25f * (t - ui_anim_sbss_0020205C);
    ui_anim_bss_00486980[0] += 5;
    ui_anim_bss_00486980[0] %= 180;
    ui_anim_bss_00486984[0] = 10.0f * sinf(PI * ui_anim_bss_00486980[0] / 180.0f);
    ui_anim_bss_00486988[0] = -10.0f * sinf(PI * ui_anim_bss_00486980[0] / 180.0f);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        it = l->items[i];
        it.f2C -= 80.0f * (1.0f - ui_anim_sbss_0020205C);
        it.f30 = 166.0f;
        Ui_DrawList(
                (void *)(&it), (void *)(base + l->items[i].idx * 8), (void *)(UiProc_DrawIcon), a1);
    }
    v = ui_anim_data_001F25E0[0];
    v.f[0] -= 80.0f * (1.0f - ui_anim_sbss_0020205C);
    v.f[2] -= 80.0f * (1.0f - ui_anim_sbss_0020205C);
    Ui_DrawCursor(&v, a2, a3, a4);
    ui_anim_sbss_0020205C += d;
    if (ui_anim_sbss_0020205C > 1.0f) {
        ui_anim_sbss_0020205C = 1.0f;
    }
    if (ui_anim_sbss_0020205C < 0.0f) {
        ui_anim_sbss_0020205C = 0.0f;
    }
}

void Ui_DrawItemIcon(s32 a0, s32 a1, s32 a2, s32 a3) {
    Item_Ui_DrawItemIcon it;
    Qword v;
    s32 base;
    u32 i;
    List_Ui_DrawItemIcon *l;
    f32 t;
    f32 d;

    l = ((Res_Ui_DrawItemIconEx *)MenuLayout_Get(5))->list;
    base = (s32)MenuLayout_GetSub((s32)(5));
    if (a0) {
        t = 1.0f;
    } else {
        ui_anim_bss_00486980[0] = 0;
        t = 0.0f;
        ui_anim_bss_00486988[0] = 0.0f;
        ui_anim_bss_00486984[0] = 0.0f;
    }
    d = 0.25f * (t - ui_anim_sbss_00202058);
    ui_anim_bss_00486980[0] += 5;
    ui_anim_bss_00486980[0] %= 180;
    ui_anim_bss_00486984[0] = 10.0f * sinf(PI * ui_anim_bss_00486980[0] / 180.0f);
    ui_anim_bss_00486988[0] = -10.0f * sinf(PI * ui_anim_bss_00486980[0] / 180.0f);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        it = l->items[i];
        it.f2C -= 80.0f * (1.0f - ui_anim_sbss_00202058);
        Ui_DrawList((void *)(&it), (void *)(base + l->items[i].idx * 8), (void *)(UiProc_DrawIcon),
                (s32)(1));
    }
    v = ui_anim_data_001F25D0[0];
    v.f[0] -= 80.0f * (1.0f - ui_anim_sbss_00202058);
    v.f[2] -= 80.0f * (1.0f - ui_anim_sbss_00202058);
    Ui_DrawCursor(&v, a1, a2, a3);
    ui_anim_sbss_00202058 += d;
    if (ui_anim_sbss_00202058 > 1.0f) {
        ui_anim_sbss_00202058 = 1.0f;
    }
    if (ui_anim_sbss_00202058 < 0.0f) {
        ui_anim_sbss_00202058 = 0.0f;
    }
}

s32 UiAnim_IsDone(s32 i) {
    s32 r = fabsf(ui_gauge_bss_00486990[i].a.x40 - ui_gauge_bss_00486990[i].a.x28) < 0.01f;

    if (r) {
        UiAnim *e = &ui_gauge_bss_00486990[i].a;

        r = (e->x48 & 1) != 0;
    }
    return r;
}

s32 UiAnim_SetTarget(s32 arg0, s32 arg1, f32 val) {
    s32 i = arg0 % 24;
    BF_Ui_DrawItemIconEx *p = &ui_gauge_bss_00486990[i].b.bf;

    if (p->st == 0) {
        ui_gauge_bss_00486990[i].b.d0 = val;
        ui_gauge_bss_00486990[i].b.d4 = 0.25f * (val - ui_gauge_bss_00486990[i].b.b8);
        p->b1 |= arg1 & 1;
        return 1;
    } else if (p->st == 3) {
        ui_gauge_bss_00486990[i].b.d0 = val;
        ui_gauge_bss_00486990[i].b.d4 = 0.25f * (val - ui_gauge_bss_00486990[i].b.b8);
        p->b1 |= arg1 & 1;
        return 0;
    }
    return 0;
}

void UiAnim_UpdateAll(void) {
    s32 (*temp_2)(s32);
    s32 var_17;
    u8 *var_16;

    var_17 = 0;
    var_16 = (UiAnim *)ui_gauge_bss_00486990;
    do {
        if (M2C_FIELD(var_16, u8 *, 0x48) & 1) {
            temp_2 = M2C_FIELD(var_16, s32(**)(s32), 0x34);
            if (temp_2 != NULL) {
                temp_2(var_17);
            } else {
                UiAnim_Step(var_17);
            }
            UiAnim_Bind(var_16, var_16 + 0x20);
        }
        var_17 += 1;
        var_16 += 0x4C;
    } while (var_17 < 0x18);
}

struct Desc {
    s32 *list;
    s32 n;
    f32 x8;
    Node *(*get)(s32);
    s32 (*f10)(s32);
    s32 x14;
    void (*f18)(s32, Obj_UiAnim_Bind *, Desc *);
};

void UiAnim_Bind(Obj_UiAnim_Bind *o, Desc *d) {
    Node *old;
    s32 i;
    s32 key;
    s32 off;
    Node n;
    Node *np;
    Node **pv;

    if (o == NULL || d == NULL) {
        return;
    }
    old = o->x18;
    i = 0;
    if (i < d->n) {
        off = 0;
        pv = &n.val;
        np = &n;
        do {
            if (d->get != NULL) {
                if (d->list == NULL) {
                    goto next;
                }
                key = *(s32 *)((s8 *)d->list + off);
                *pv = d->get(key);
                n.key = key;
                if (*pv == NULL) {
                    goto next;
                }
                o->x18 = np;
            } else {
                *pv = old;
                o->x18 = np;
            }
            if (d->f10 != NULL) {
                if (d->list == NULL) {
                    goto next;
                }
                o->x8 = d->f10(*(s32 *)((s8 *)d->list + off));
            }
            if (d->f18 != NULL) {
                d->f18(i, o, d);
            } else {
                o->x14 = d->x8 - (f32)i;
            }
            UiAnim_Draw(o);
next:
            i++;
            off += 4;
        } while (i < d->n);
    }
}

void UiAnim_SetVisible(s32 i, s32 on, s32 f) {
    B *b;

    i %= 24;
    b = &((E_UiAnim_SetVisible *)ui_gauge_bss_00486990)[i].b;
    b->b0 = on & 1;
    if (f) {
        b->b2 = 3;
    }
}

void UiAnim_Get(s32 i, UiAnim **out) {
    i %= 24;
    if (out) {
        *out = &ui_gauge_bss_00486990[i].a;
    }
}

void UiAnim_SetColor(s32 arg0, void *a1_in, void *a2_in) {
    Float8a *a1 = (Float8a *)a1_in;
    Float8a *a2 = (Float8a *)a2_in;

    arg0 %= 24;
    if (a1 != NULL) {
        ui_gauge_bss_00486990[arg0].c.a = *a1;
    }
    if (a2 != NULL) {
        ui_gauge_bss_00486990[arg0].c.b = *a2;
        ui_gauge_bss_00486990[arg0].c.c = a2->v[2];
    }
}

void UiAnim_Draw(Anim *s) {
    Item_UiAnim_Draw it;
    ColorWord c;
    List_UiAnim_Draw *l;
    s32 base;
    f32 t;
    s32 n;
    Key *keys;
    s32 i;
    s32 hi;
    s32 lo;
    f32 f;
    Item_UiAnim_Draw *pB;
    Item_UiAnim_Draw *pA;
    Obj_UiAnim_Draw *o;

    if (s == 0) {
        return;
    }
    l = ((List_UiAnim_Draw **)MenuLayout_Get(s->res))[s->lst];
    base = (s32)MenuLayout_GetSub(s->res);
    keys = s->keys;
    t = s->t;
    n = s->n;
    if (l == 0 || base == 0 || keys == 0 || n == 0) {
        return;
    }
    if (t < keys[0].t) {
        return;
    }
    if (keys[n - 1].t < t) {
        return;
    }
    for (i = 0; i < n - 1; i++) {
        if (keys[i].t <= t && t <= keys[i + 1].t) {
            lo = i;
            hi = i + 1;
            break;
        }
    }
    f = (t - keys[lo].t) / (keys[hi].t - keys[lo].t);
    lo = keys[lo].id;
    hi = keys[hi].id;
    pA = 0;
    pB = 0;
    for (i = 0; i < l->n; i++) {
        if (hi == l->items[i].id) {
            pB = &l->items[i];
        }
        if (lo == l->items[i].id) {
            pA = &l->items[i];
        }
    }
    if (pB == 0 || pA == 0) {
        return;
    }
    o = s->obj;
    o->id = f < 0.5f ? lo : (lo = hi);
    it = l->items[s->item];
    it.f2C = pB->f2C * f + pA->f2C * (1.0f - f);
    it.f30 = pB->f30 * f + pA->f30 * (1.0f - f);
    c.b[0] = u2fScale(pB->c.b[0], f) + u2fScale(pA->c.b[0], (1.0f - f));
    c.b[1] = u2fScale(pB->c.b[1], f) + u2fScale(pA->c.b[1], (1.0f - f));
    c.b[2] = u2fScale(pB->c.b[2], f) + u2fScale(pA->c.b[2], (1.0f - f));
    c.b[3] = u2fScale(pB->c.b[3], f) + u2fScale(pA->c.b[3], (1.0f - f));
    if (c.b[0] == 0x7F) {
        c.b[0] = 0x80;
    }
    if (c.b[1] == 0x7F) {
        c.b[1] = 0x80;
    }
    if (c.b[2] == 0x7F) {
        c.b[2] = 0x80;
    }
    if (c.b[3] == 0x7F) {
        c.b[3] = 0x80;
    }
    it.c = c;
    if (s->fn == 0) {
        Ui_DrawList(
                (void *)(&it), (void *)(base + it.idx * 8), (void *)(UiProc_DrawText), (s32)s->obj);
    } else {
        Ui_DrawList((void *)(&it), (void *)(base + it.idx * 8), (void *)(s->fn), (s32)s->obj);
    }
}

void Movie_Play(s32 arg0) {
    s32 *blk;
    s32 vol;

    GsPkt_EndLayer();
    GsPkt_ResetLayer();
    Tex_UploadQueuedWrap();
    Gfx_FlipBuffers();
    Gfx_WaitDraw();
    Gfx_KickFrame();
    GsPkt_DrawClearRect();
    GsPkt_ResetLayer();
    Gfx_FlipBuffers();
    Gfx_WaitDraw();
    vol = (Option_GetSeVolume() & 0xFF) * 2;
    if (vol > 0x7F) {
        vol = 0x7F;
    }
    SndDrv_CallRpcSyncWaitB();
    DisableIntc(9);
    blk = (s32 *)Pool_Alloc((void *)(game_main_bss_00222AF0), (s32)(0xA00000));
    Movie_SetParams(0, 0, 0, 0x1E);
    Movie_Start(arg0, *blk, 0xA00000, Pad_AnyButtonPressed, vol * 129, 2, 0, 0);
    EnableIntc(9);
    Pool_Free((void *)(game_main_bss_00222AF0), (void *)(blk));
    SndDrv_CallRpcSyncWait();
    Gfx_Nop();
    Gfx_KickFrame();
    Tex_BeginFrame();
    GsPkt_SetLayer(5, -2);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x40, 0x027F0000 | ((s64)0x01BF0000 << 32));
    GsPkt_SetReg(0x41, 0x027F0000 | ((s64)0x01BF0000 << 32));
    GsPkt_SetReg(0x49, 0);
    GsPkt_Flush();
}

s32 Movie_Stop(void) {
    s32 r = 0;

    SaveSys_SetPort(0);
    switch (SaveSys_IsCardReady()) {
    case 1:
        r &= ~0xF;
        break;
    case 0:
        r |= 3;
        break;
    case 2:
        r |= 1;
        break;
    }
    SaveSys_SetPort(1);
    switch (SaveSys_IsCardReady()) {
    case 1:
        r &= ~0xF0;
        break;
    case 0:
        r |= 0x30;
        break;
    case 2:
        r |= 0x10;
        break;
    }
    return r;
}

s32 Movie_Update(s32 arg0) {
    s32 s;
    St st = { 0 };
    s32 r;

    r = -1;
    switch (ui_anim_sbss_0020203C) {
    case 0:
        if (SaveSys_SetPort(arg0) != 0) {
            ui_anim_sbss_0020203C++;
        } else {
            r = 0;
            break;
        }
    case 1:
        if (SaveSys_StartRead(0, 0) == 0) {
            r = 0;
            ui_anim_sbss_0020203C++;
        } else {
            ui_anim_sbss_0020203C = 0;
        }
        break;
    case 2:
        if (arg0 != SaveSys_GetPort()) {
            ui_anim_sbss_0020203C = 0;
            break;
        }
        SaveSys_GetResult(&s);
        if (s == 2) {
            r = 0;
        } else if (s == 0) {
            SaveSys_GetSlotCount(&st);
            if (st.f10[0] != 0 || st.f10[1] != 0 || st.f10[2] != 0 || st.f10[3] != 0 ||
                    st.f10[4] != 0 || st.f10[5] != 0 || st.f10[6] != 0) {
                r = 2;
            } else {
                r = 1;
            }
            if (st.f0C == 1) {
                r |= 4;
            }
            ui_anim_sbss_0020203C = 0;
        } else {
            ui_anim_sbss_0020203C = 0;
            r = 0x40000000;
        }
        break;
    default:
        ui_anim_sbss_0020203C = 0;
        break;
    }
    return r;
}

void Ui_SetOffsetA(s32 arg0, s32 arg1) {
    ui_anim_sbss_00202048 = arg0;
    ui_anim_sbss_0020204C = arg1;
}

void Ui_SetOffsetB(s32 *arg0_in, s32 arg1) {
    s32 arg0 = (s32)arg0_in;

    ui_anim_sbss_00202040 = arg0;
    ui_anim_sbss_00202044 = arg1;
}

void Ui_SetOffset(s32 arg0, s32 arg1) {
    ui_anim_sdata_00201CC8 = arg0;
    ui_anim_sdata_00201CCC = arg1;
}

void UiProc_DrawIcon(s8 *o, s32 unused, u32 id, s32 up) {
    SpriteRect t;
    Color col;
    s8 *p;

    t = ui_anim_data_001F25B0.v[0];
    col.b = 0x80;
    col.g = 0x80;
    col.r = 0x80;
    col.a = 0x40;
    if (id < 200) {
        t.x10 = *(f32 *)(o + 0x30);
        t.x14 = *(f32 *)(o + 0x34);
        Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, id);
        return;
    }
    if (up) {
        ui_anim_sbss_00202054 += 4.0f;
        if (!(ui_anim_sbss_00202054 <= 64.0f)) {
            ui_anim_sbss_00202054 = 64.0f;
        }
    } else {
        ui_anim_sbss_00202054 -= 4.0f;
        if (ui_anim_sbss_00202054 < 0.0f) {
            ui_anim_sbss_00202054 = 0.0f;
        }
    }
    col.a = ui_anim_sbss_00202054;
    switch (id) {
    case 200:
        p = *(s8 **)((s32)MenuLayout_GetSub((s32)(0)) + 0x8C) + 0x30;
        t.x10 = *(f32 *)(o + 0x38);
        t.x14 = *(f32 *)(o + 0x3C) + ui_anim_bss_00486988[0];
        Ui_DrawSprite(*(s32 *)(p + 4), p + 0x10, p + 0x20, &col, &t, 1);
        break;
    case 201:
        p = *(s8 **)((s32)MenuLayout_GetSub((s32)(0)) + 0x8C);
        t.x10 = *(f32 *)(o + 0x38);
        t.x14 = *(f32 *)(o + 0x3C) + ui_anim_bss_00486984[0];
        Ui_DrawSprite(*(s32 *)(p + 4), p + 0x10, p + 0x20, &col, &t, 1);
        break;
    }
}

void Ui_DrawCursor(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 col;
    f32 c[4];
    f32 b[4];
    f32 a[4];
    f32 inv, h, step, d;
    Byte108 *s0;
    s32 n;

    s0 = (Byte108 *)(s32)MenuLayout_GetSub((s32)(0));
    col = 0x80404040;
    inv = 1.0f / (f32)(arg2 - (arg1 - 1));
    d = arg0[3] - arg0[1];
    h = inv * d;
    if (arg1 == arg2) {
        ui_anim_sbss_00202050 = 0.0f;
    } else {
        step = h;
        if (h < 10.0f) {
            step = inv * (d - 10.0f);
            h = 10.0f;
        }
        if (arg2 < arg3 + arg1) {
            ui_anim_sbss_00202050 = step * (f32)(arg2 - arg1);
        } else {
            if (arg3 < 0) {
                arg3 = 0;
            }
            ui_anim_sbss_00202050 = (f32)arg3 * step;
        }
    }
    b[0] = arg0[0];
    b[1] = (f32)(s32)ui_anim_sbss_00202050 + arg0[1];
    b[2] = arg0[2];
    b[3] = 4.0f + ((f32)(s32)ui_anim_sbss_00202050 + arg0[1]);
    c[0] = arg0[0];
    c[1] = 4.0f + ((f32)(s32)ui_anim_sbss_00202050 + arg0[1]);
    c[2] = arg0[2];
    c[3] = (f32)(s32)h + ((f32)(s32)ui_anim_sbss_00202050 + arg0[1]);
    a[0] = arg0[0];
    a[1] = (f32)(s32)h + ((f32)(s32)ui_anim_sbss_00202050 + arg0[1]);
    a[2] = arg0[2];
    a[3] = (f32)(s32)h + (4.0f + ((f32)(s32)ui_anim_sbss_00202050 + arg0[1]));
    Menu_DrawBackground(0);
    n = M2C_FIELD(s0->p, s32 *, 4);
    Ui_DrawSpriteRotated(0.0f, n, b, s0->p + 0x20, &col, 0);
    Ui_DrawSpriteRotated(0.0f, n, c, s0->p + 0x50, &col, 0);
    Ui_DrawSpriteRotated(0.0f, n, a, s0->p + 0x80, &col, 0);
}

void UiAnim_Step(s32 i) {
    f32 *cur;
    f32 *dst;
    f32 d;
    f32 st;
    BF_UiAnim_Step *fl;
    s32 k = i * 19;

    cur = &D_004869B8[k];
    dst = &ui_gauge_bss_004869D0[k];
    d = fabsf(*dst - *cur);
    D_004869D4[k] = 0.25f * (*dst - *cur);
    fl = (BF_UiAnim_Step *)((u8 *)&((s32 *)ui_gauge_bss_00486990)[k] + 0x48);
    switch (fl->st) {
    case 0:
        if (!(d <= ui_gauge_bss_004869A0[k] / 2.0f) && !fl->b1) {
            if (D_004869D4[k] < 0.0f) {
                *dst = (f32)ui_gauge_bss_004869B4[k] +
                       ui_gauge_bss_0048699C[k][ui_gauge_bss_004869A0[k] - 1].a - 1.0f;
            } else {
                ui_gauge_bss_004869D0[k] = ui_gauge_bss_004869D0[k] = ui_gauge_bss_0048699C[k][0].a;
            }
            fl->st = 1;
        } else if (!(d <= 0.01f)) {
            st = D_004869D4[k];
            if (d <= st) {
                *cur = *dst;
            } else if (!(d <= 0.0f)) {
                *cur += st;
            }
        } else {
            fl->b1 = 0;
        }
        break;
    case 1:
        if (!(d <= 0.01f)) {
            st = D_004869D4[k];
            if (d <= st) {
                *cur = *dst;
            } else if (!(d <= 0.0f)) {
                *cur += st;
            }
        } else {
            if (!(*cur <= 0.0f)) {
                *cur = ui_gauge_bss_0048699C[k][0].a;
                *dst = 0.0f;
            } else {
                s32 *z = &ui_gauge_bss_004869B4[k];

                *cur = (f32)*z + ui_gauge_bss_0048699C[k][ui_gauge_bss_004869A0[k] - 1].a - 1.0f;
                *dst = (f32)*z - 1.0f;
            }
            fl->st = 2;
        }
        break;
    case 2:
        if (!(d <= 1.0f)) {
            st = D_004869D4[k];
            if (d <= st) {
                *cur = *dst;
            } else {
                *cur += st;
            }
        } else {
            fl->st = 0;
            fl->b1 = 0;
        }
        break;
    case 3:
        if (!(d <= 1.0f)) {
            st = D_004869D4[k];
            if (d <= st) {
                *cur = *dst;
            } else if (!(d <= 0.0f)) {
                *cur += st;
            }
        } else {
            fl->st = 0;
            fl->b1 = 0;
        }
        break;
    }
}

SpriteRect D_001F2590 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

static inline s32 get(s32 *tbl, s32 i) {
    if (tbl != 0 && i > 0) {
        return tbl[i];
    }
    return 0;
}

void UiProc_DrawText(Rec40h *o, s32 a1, u32 mode, P *p) {
    SpriteRect buf;
    Color col;
    s8 *str;
    Rec30d *r;

    str = p->x8;
    buf = D_001F2590;
    if (str == 0) {
        return;
    }
    if (mode < 200) {
        buf.x10 = o->x30;
        buf.x14 = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &buf, mode);
        if (get(((s32 *)ui_anim_sbss_00202040), p->x0) == 0) {
            return;
        }
        r = ((G *)(s32)MenuLayout_GetSub((s32)(0)))->xC4;
        buf.x10 = o->x38;
        buf.x14 = o->x3C - 4.0f;
        o->x2C = 0x50;
        o->x2D = 0x80;
        o->x2E = 0x40;
        Color_PulseB(hud_draw_sbss_002020D4, &o->x2C, 0x50);
        Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 200:
        if (p->x0 == ui_anim_sdata_00201CC8 || p->x0 == ui_anim_sdata_00201CCC) {
            r = ((G *)(s32)MenuLayout_GetSub((s32)(0)))->x9C;
            buf.x10 = o->x38;
            buf.x14 = o->x3C;
            Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, mode);
        }
        break;
    case 201:
        if (get(((s32 *)ui_anim_sbss_00202048), p->x0) != 0) {
            *(u32 *)&col = 0x80404080;
        } else {
            *(u32 *)&col = 0x80808080;
        }
        col.a = o->x2F * 2;
        o->x38 += 96.0f;
        Text_Draw(o->x38, o->x3C, 1.0f, str, 1, *(u32 *)&col);
        break;
    }
}

/* .data */
U_gUiAnimData_001F25B0 ui_anim_data_001F25B0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
Qword ui_anim_data_001F25D0[0x1] = { { .f = { 40.0f, 83.0f, 52.0f, 157.0f } } };
Qword ui_anim_data_001F25E0[0x1] = { { .f = { 40.0f, 180.0f, 52.0f, 254.0f } } };
s32 ui_anim_sdata_00201CC8 = -2;
s32 ui_anim_sdata_00201CCC = -2;
