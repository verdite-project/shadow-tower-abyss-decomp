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
    s32 pad[3];
    s32 f0C;
    s32 f10[7];
    s32 pad2[1];
} St;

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
extern Float2 *ui_gauge_bss_0048699C[];
extern s32 ui_gauge_bss_004869B4[];
extern f32 D_004869B8[];
extern f32 D_004869D4[];

void UiAnim_Bind(UiAnimDraw *o, UiAnimList *d);
void UiAnim_Draw(UiAnimDraw *s);
void UiProc_DrawIcon(UiSpriteDraw *o, s32 unused, u32 id, s32 up);
void Ui_DrawCursor(f32 *arg0, s32 arg1, s32 arg2, s32 arg3);
void UiAnim_Step(s32 i);
void UiProc_DrawText(UiSpriteDraw *o, s32 a1, u32 mode, UiAnimEntry *p);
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
    UiElem it;
    Qword v;
    UiSpriteGroup *base;
    u32 i;
    UiList *l;
    f32 t;
    f32 d;

    l = MenuLayout_Get(5)->lists[4];
    base = MenuLayout_GetSub(5);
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
    for (i = 0; i < l->count; i++) {
        it = l->elems[i];
        it.x -= 80.0f * (1.0f - ui_anim_sbss_0020205C);
        it.y = 166.0f;
        Ui_DrawList(&it, &base[l->elems[i].group], UiProc_DrawIcon, a1);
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
    UiElem it;
    Qword v;
    UiSpriteGroup *base;
    u32 i;
    UiList *l;
    f32 t;
    f32 d;

    l = MenuLayout_Get(5)->lists[4];
    base = MenuLayout_GetSub(5);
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
    for (i = 0; i < l->count; i++) {
        it = l->elems[i];
        it.x -= 80.0f * (1.0f - ui_anim_sbss_00202058);
        Ui_DrawList(&it, &base[l->elems[i].group], UiProc_DrawIcon, (s32)(1));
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
    s32 r = fabsf(ui_anims[i].target - ui_anims[i].list.pos) < 0.01f;

    if (r) {
        UiAnim *e = &ui_anims[i];

        r = e->flags.visible != 0;
    }
    return r;
}

s32 UiAnim_SetTarget(s32 arg0, s32 arg1, f32 val) {
    s32 i = arg0 % 24;
    UiAnimFlags *p = &ui_anims[i].flags;

    if (p->state == 0) {
        ui_anims[i].target = val;
        ui_anims[i].delta = 0.25f * (val - ui_anims[i].list.pos);
        p->direct |= arg1 & 1;
        return 1;
    } else if (p->state == 3) {
        ui_anims[i].target = val;
        ui_anims[i].delta = 0.25f * (val - ui_anims[i].list.pos);
        p->direct |= arg1 & 1;
        return 0;
    }
    return 0;
}

void UiAnim_UpdateAll(void) {
    void (*step)(s32);
    s32 i;
    UiAnim *a;

    i = 0;
    a = ui_anims;
    do {
        if (a->flags.visible) {
            step = a->list.step;
            if (step != NULL) {
                step(i);
            } else {
                UiAnim_Step(i);
            }
            UiAnim_Bind(&a->draw, &a->list);
        }
        i += 1;
        a++;
    } while (i < 24);
}

void UiAnim_Bind(UiAnimDraw *o, UiAnimList *d) {
    UiAnimEntry *old;
    s32 i;
    s32 key;
    s32 off;
    UiAnimEntry n;
    UiAnimEntry *np;
    UiAnimEntry **pv;

    if (o == NULL || d == NULL) {
        return;
    }
    old = o->entry;
    i = 0;
    if (i < d->count) {
        off = 0;
        pv = &n.data;
        np = &n;
        do {
            if (d->lookup != NULL) {
                if (d->keys == NULL) {
                    goto next;
                }
                key = *(s32 *)((s8 *)d->keys + off);
                *pv = d->lookup(key);
                n.key = key;
                if (*pv == NULL) {
                    goto next;
                }
                o->entry = np;
            } else {
                *pv = old;
                o->entry = np;
            }
            if (d->elem_of != NULL) {
                if (d->keys == NULL) {
                    goto next;
                }
                o->elem = d->elem_of(*(s32 *)((s8 *)d->keys + off));
            }
            if (d->place != NULL) {
                d->place(i, o, d);
            } else {
                o->t = d->pos - (f32)i;
            }
            UiAnim_Draw(o);
next:
            i++;
            off += 4;
        } while (i < d->count);
    }
}

void UiAnim_SetVisible(s32 i, s32 on, s32 f) {
    UiAnimFlags *b;

    i %= 24;
    b = &ui_anims[i].flags;
    b->visible = on & 1;
    if (f) {
        b->state = 3;
    }
}

void UiAnim_Get(s32 i, UiAnim **out) {
    i %= 24;
    if (out) {
        *out = &ui_anims[i];
    }
}

void UiAnim_Set(s32 i, UiAnimDraw *draw, UiAnimList *list) {
    i %= 24;
    if (draw != NULL) {
        ui_anims[i].draw = *draw;
    }
    if (list != NULL) {
        ui_anims[i].list = *list;
        ui_anims[i].target = list->pos;
    }
}

void UiAnim_Draw(UiAnimDraw *s) {
    UiElem it;
    UiColor c;
    UiList *l;
    UiSpriteGroup *base;
    f32 t;
    s32 n;
    UiAnimKey *keys;
    s32 i;
    s32 hi;
    s32 lo;
    f32 f;
    UiElem *pB;
    UiElem *pA;
    UiAnimEntry *o;

    if (s == 0) {
        return;
    }
    l = ((UiList **)MenuLayout_Get(s->layout))[s->list];
    base = MenuLayout_GetSub(s->layout);
    keys = s->keys;
    t = s->t;
    n = s->key_count;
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
    for (i = 0; i < l->count; i++) {
        if (hi == l->elems[i].id) {
            pB = &l->elems[i];
        }
        if (lo == l->elems[i].id) {
            pA = &l->elems[i];
        }
    }
    if (pB == 0 || pA == 0) {
        return;
    }
    o = s->entry;
    o->id = f < 0.5f ? lo : (lo = hi);
    it = l->elems[s->elem];
    it.x = pB->x * f + pA->x * (1.0f - f);
    it.y = pB->y * f + pA->y * (1.0f - f);
    c.b[0] = u2fScale(pB->color.b[0], f) + u2fScale(pA->color.b[0], (1.0f - f));
    c.b[1] = u2fScale(pB->color.b[1], f) + u2fScale(pA->color.b[1], (1.0f - f));
    c.b[2] = u2fScale(pB->color.b[2], f) + u2fScale(pA->color.b[2], (1.0f - f));
    c.b[3] = u2fScale(pB->color.b[3], f) + u2fScale(pA->color.b[3], (1.0f - f));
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
    it.color = c;
    if (s->proc == 0) {
        Ui_DrawList(&it, &base[it.group], UiProc_DrawText, (s32)s->entry);
    } else {
        Ui_DrawList(&it, &base[it.group], s->proc, (s32)s->entry);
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

void UiProc_DrawIcon(UiSpriteDraw *o, s32 unused, u32 id, s32 up) {
    SpriteRect t;
    Color col;
    s8 *p;

    t = ui_anim_data_001F25B0.v[0];
    col.b = 0x80;
    col.g = 0x80;
    col.r = 0x80;
    col.a = 0x40;
    if (id < 200) {
        t.x10 = o->x;
        t.x14 = o->y;
        Ui_DrawSprite(o->tex, &o->rect, &o->uv, &o->color, &t, id);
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
        p = *(s8 **)((s32)MenuLayout_GetSub(0) + 0x8C) + 0x30;
        t.x10 = o->left;
        t.x14 = o->top + ui_anim_bss_00486988[0];
        Ui_DrawSprite(*(s32 *)(p + 4), p + 0x10, p + 0x20, &col, &t, 1);
        break;
    case 201:
        p = *(s8 **)((s32)MenuLayout_GetSub(0) + 0x8C);
        t.x10 = o->left;
        t.x14 = o->top + ui_anim_bss_00486984[0];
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
    UiSpriteGroup *s0;
    s32 n;

    s0 = MenuLayout_GetSub(0);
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
    n = s0[13].sprites[0].tex;
    Ui_DrawSpriteRotated(0.0f, n, b, s0[13].sprites[0].uv.v, &col, 0);
    Ui_DrawSpriteRotated(0.0f, n, c, s0[13].sprites[1].uv.v, &col, 0);
    Ui_DrawSpriteRotated(0.0f, n, a, s0[13].sprites[2].uv.v, &col, 0);
}

void UiAnim_Step(s32 i) {
    f32 *cur;
    f32 *dst;
    f32 d;
    f32 st;
    UiAnimFlags *fl;
    s32 k = i * 19;

    cur = &D_004869B8[k];
    dst = &ui_gauge_bss_004869D0[k];
    d = fabsf(*dst - *cur);
    D_004869D4[k] = 0.25f * (*dst - *cur);
    fl = (UiAnimFlags *)((u8 *)&((s32 *)ui_anims)[k] + 0x48);
    switch (fl->state) {
    case 0:
        if (!(d <= ui_gauge_bss_004869A0[k] / 2.0f) && !fl->direct) {
            if (D_004869D4[k] < 0.0f) {
                *dst = (f32)ui_gauge_bss_004869B4[k] +
                       ui_gauge_bss_0048699C[k][ui_gauge_bss_004869A0[k] - 1].a - 1.0f;
            } else {
                ui_gauge_bss_004869D0[k] = ui_gauge_bss_004869D0[k] = ui_gauge_bss_0048699C[k][0].a;
            }
            fl->state = 1;
        } else if (!(d <= 0.01f)) {
            st = D_004869D4[k];
            if (d <= st) {
                *cur = *dst;
            } else if (!(d <= 0.0f)) {
                *cur += st;
            }
        } else {
            fl->direct = 0;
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
            fl->state = 2;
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
            fl->state = 0;
            fl->direct = 0;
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
            fl->state = 0;
            fl->direct = 0;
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

void UiProc_DrawText(UiSpriteDraw *o, s32 a1, u32 mode, UiAnimEntry *p) {
    SpriteRect buf;
    Color col;
    s8 *str;
    UiSprite *r;

    str = p->data;
    buf = D_001F2590;
    if (str == 0) {
        return;
    }
    if (mode < 200) {
        buf.x10 = o->x;
        buf.x14 = o->y;
        Ui_DrawSprite(o->tex, &o->rect, &o->uv, &o->color, &buf, mode);
        if (get(((s32 *)ui_anim_sbss_00202040), p->key) == 0) {
            return;
        }
        r = MenuLayout_GetSub(0)[24].sprites;
        buf.x10 = o->left;
        buf.x14 = o->top - 4.0f;
        o->color.b[0] = 0x50;
        o->color.b[1] = 0x80;
        o->color.b[2] = 0x40;
        Color_PulseB(hud_draw_sbss_002020D4, &o->color.b[0], 0x50);
        Ui_DrawSprite(r->tex, r->rect, r->uv.v, &o->color.b[0], &buf, mode);
        return;
    }
    switch (mode) {
    case 200:
        if (p->key == ui_anim_sdata_00201CC8 || p->key == ui_anim_sdata_00201CCC) {
            r = MenuLayout_GetSub(0)[19].sprites;
            buf.x10 = o->left;
            buf.x14 = o->top;
            Ui_DrawSprite(r->tex, r->rect, r->uv.v, &o->color.b[0], &buf, mode);
        }
        break;
    case 201:
        if (get(((s32 *)ui_anim_sbss_00202048), p->key) != 0) {
            *(u32 *)&col = 0x80404080;
        } else {
            *(u32 *)&col = 0x80808080;
        }
        col.a = o->color.b[3] * 2;
        o->left += 96.0f;
        Text_Draw(o->left, o->top, 1.0f, str, 1, *(u32 *)&col);
        break;
    }
}

/* .data */
U_gUiAnimData_001F25B0 ui_anim_data_001F25B0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
Qword ui_anim_data_001F25D0[0x1] = { { .f = { 40.0f, 83.0f, 52.0f, 157.0f } } };
Qword ui_anim_data_001F25E0[0x1] = { { .f = { 40.0f, 180.0f, 52.0f, 254.0f } } };
s32 ui_anim_sdata_00201CC8 = -2;
s32 ui_anim_sdata_00201CCC = -2;
