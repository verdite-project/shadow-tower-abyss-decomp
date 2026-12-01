#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/gfx.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/item.h"
#include "game/player.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef union {
    f32 raw[0x8];
    Float6 v;
} U_GaugeFrame;

typedef struct {
    s32 a;
    s8 *b;
} S_Ui_DrawElemAt __attribute__((aligned(16)));

typedef struct {
    s32 first;
    s32 x;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
} O_Ui_LoadItemImageSmall;

typedef struct {
    s32 a;
    s8 *p;
    s32 b[2];
    f32 f[8];
} Ent;

typedef struct {
    u8 b[0x100];
} Buf_Ui_LoadItemImageSmall;

typedef struct {
    s32 a;
    void *b;
} Buf_Ui_DrawWindow;

typedef struct {
    u8 a : 1;
    u8 b : 1;
    u8 c : 1;
} BF_Ui_DrawGauge;

typedef struct {
    s32 x0;
    s32 x4;
    Flags8 f8;
} Res;

typedef struct {
    s32 idx;
    u8 pad[0x28];
    f32 x, z;
    u8 pad2[0xC];
} Obj;

typedef struct {
    u32 n;
    Obj *e;
} L;

typedef struct {
    u8 pad[0x14];
    L *l;
} R_Ui_DrawGauge;

typedef struct {
    u8 pad[0x10];
    L *l;
} R_Menu_DrawRingB;

typedef struct {
    u8 pad0[0x7C];
    Rec30d *x7C;
} G_MenuProc_DrawGauge;

typedef struct {
    s32 idx;
    u8 pad[0x28];
    f32 x2C;
    u8 pad30[0x10];
} Elem_Menu_DrawFrame;

typedef struct {
    u32 n;
    Elem_Menu_DrawFrame *e;
} List_Menu_DrawFrame;

typedef struct {
    u8 pad[0x1C];
    List_Menu_DrawFrame *list;
} Ctx_Menu_DrawFrame;

typedef struct {
    s32 idx;
    u8 pad[0x28];
    f32 x2C;
    f32 x30;
    u8 pad34[0xC];
} Elem_Menu_DrawRingD;

typedef struct {
    u32 n;
    Elem_Menu_DrawRingD *e;
} List_Menu_DrawRingD;

typedef struct {
    u8 pad[0x18];
    List_Menu_DrawRingD *list;
} Ctx_Menu_DrawRingD;

typedef struct {
    f32 x;
    f32 y;
    Rec1g f8;
    u8 pad9[0xB];
    f32 x14;
    u8 pad18[8];
    f32 x20;
    f32 x24;
    u8 pad28[8];
} T_Item_GetDurability;

typedef struct {
    u8 pad[0x20];
    List_Menu_DrawRingD *list;
} Ctx_Menu_DrawRingE;

typedef struct {
    s32 idx;
    s32 x4;
    u8 pad[0x24];
    f32 x2C;
    f32 x30;
    u8 pad34[0xC];
} Elem;

typedef struct {
    u32 n;
    Elem *e;
} List;

typedef struct {
    u8 pad[0x10];
    List *list;
} Ctx;

typedef struct {
    f32 x0;
    f32 x4;
    Rec1g x8;
    u8 pad9[0xB];
    f32 x14;
    u8 pad18[8];
    f32 x20;
    f32 x24;
    s8 *x28;
} T_Menu_DrawStatRing;

typedef struct {
    u8 pad0[0x54];
    Rec30d *x54;
    u8 pad58[4];
    Rec30d *x5C;
} G;

extern U_GaugeFrame ui_gauge_data_001F2770;
extern u8 D_0048D141[];
extern u8 D_0048D142[];
extern u8 D_0048D143[];
extern O_Ui_LoadItemImageSmall *ui_gauge_bss_0048D110[];
extern Color ui_gauge_sbss_002020A8;
extern s32 ui_gauge_bss_0048D0E0[0x4];
extern s32 D_0048D0E4[];
extern s8 *ui_gauge_sbss_002020AC;
extern s32 ui_gauge_bss_0048D0F0[0x4];
extern s32 ui_gauge_bss_0048D0F4[];
extern s32 ui_gauge_bss_0048D0F8[];
extern s32 ui_gauge_bss_0048D0FC[];
extern s32 ui_gauge_bss_0048D100[0x4];
extern s32 ui_gauge_bss_0048D104[];
extern s32 ui_gauge_bss_0048D108[];
extern s32 ui_gauge_bss_0048D10C[];
extern Rec40i ui_gauge_bss_0048D060;
extern char ui_gauge_bss_0048CE40[0x100];
extern s32 ui_gauge_bss_0048CF40[0x10];
extern s32 ui_gauge_bss_0048CFC0[0x10];
extern s32 ui_gauge_bss_0048CF80[0x10];
extern s32 ui_gauge_bss_0048D000[0x10];
extern f32 ui_gauge_sbss_002020A4;
extern f32 ui_gauge_sbss_002020A0;
extern s32 ui_gauge_sdata_00201CDC;
extern s32 ui_gauge_sdata_00201CE0;
extern s32 ui_gauge_sdata_00201CE4;
extern s32 ui_gauge_sdata_00201CE8;
extern f32 ui_gauge_sbss_00202084;
extern f32 ui_gauge_sbss_002020B0;
extern f32 ui_gauge_sbss_002020B4;
extern f32 ui_gauge_sbss_002020B8;
extern f32 ui_gauge_sbss_002020BC;
extern s32 ui_gauge_sbss_0020207C;
extern s32 ui_gauge_sbss_00202080;
extern f32 ui_gauge_sbss_00202088;
extern f32 ui_gauge_sbss_0020208C;
extern f32 ui_gauge_sbss_00202090;
extern f32 ui_gauge_sbss_00202094;
extern f32 ui_gauge_sbss_00202098;
extern f32 ui_gauge_sbss_0020209C;

void MenuProc_DrawScrolled(s8 *a0, s32 a1, u32 n);
void MenuProc_DrawGauge(Rec40h *o, s32 a1, u32 mode, u32 a3);
void MenuProc_DrawHpMp(Rec40h *o, s32 a1, u32 mode, s16 *a3);
void *MenuLayout_GetSub(s32);
void Ui_DrawSpriteRotated(f32, s32, f32 *, s8 *, s32 *, s32);
void Ui_DrawElem(u8 *, UiElementList *);
void *ImageLoader_Request(void *, s32);
s16 Tex_Release(void *);
void *Tex_Find(s32, s32);
s32 Tex_HashName(void *);
E_MenuLayout_Get *MenuLayout_Get(s32);
void Ui_DrawList(void *, void *, void *, s32);
void MenuProc_DrawItemStats(Rec40h *o, s32 a1, u32 mode, s32 id);
ItemDefinition *Item_GetTable(void);
void TextParam_Init(void *, void *, u64);
s32 Text_Render(void *, Color);

typedef struct {
    u8 pad[0x360];
    Rec30d r;
} Sprites_MenuProc_DrawWeight;

typedef struct {
    u8 pad0[0x54];
    Sprites_MenuProc_DrawWeight *x54;
    u8 pad58[4];
    Sprites_MenuProc_DrawWeight *x5C;
} Sub_MenuProc_DrawWeight;

void MenuProc_DrawWeight(Rec40h *o, s32 a1, u32 mode, Stats_MenuProc_DrawWeight *a3);

/* .bss */
/* .data */
/* .rodata */
/* .rodata */

U_GaugeFrame ui_gauge_data_001F2630 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_GaugeFrame ui_gauge_data_001F2650 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
U_GaugeFrame ui_gauge_data_001F2670 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

s8 *menu_proc_draw_weight_data_001F2690[0x8] = { "Poison", "Paralyze", "Darkness", "Gravity",
    "Curse", "Seal", 0, 0 };

U_GaugeFrame menu_proc_draw_weight_data_001F26B0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };

U_GaugeFrame ui_gauge_data_001F26D0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
Qword ui_gauge_data_001F26F0[0x1] = { { .f = { 615.0f, 275.0f, 619.0f, 399.0f } } };
U_GaugeFrame ui_gauge_data_001F2700 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

U_GaugeFrame menu_proc_draw_item_stats_data_001F2720 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };

s8 ui_gauge_bss_0048D170[0x1e0];

void Ui_DrawGauge(s32 x0, s32 y0, s32 x1, s32 y1, f32 u0, f32 u1, f32 alpha) {
    Float6 t;
    Color col;
    s8 *o;

    t = ui_gauge_data_001F2770.v;
    o = *(s8 **)((s8 *)MenuLayout_GetSub(0) + 0x84);
    col.r = 0x80;
    col.g = 0x80;
    col.b = 0x80;
    ui_gauge_sbss_002020A4 += 0.1f;
    col.a = alpha / 2.0f;
    t.x = (f32)x0 + 6.0f * sinf(ui_gauge_sbss_002020A4);
    t.y = (f32)y0;
    Ui_DrawSprite(*(s32 *)(o + 4), o + 0x10, o + 0x20, &col, &t, 0);
    t.x = (f32)x1 - 6.0f * sinf(ui_gauge_sbss_002020A4);
    t.y = (f32)y1;
    Ui_DrawSprite(*(s32 *)(o + 4), o + 0x10, o + 0x20, &col, &t, 1);
}

void Ui_DrawCursorB(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 col;
    f32 c[4];
    f32 b[4];
    f32 a[4];
    f32 h, step, d;
    Byte108 *s0;
    s32 n;

    s0 = MenuLayout_GetSub(0);
    col = 0x80404040;
    if (arg2 != 0) {
        d = arg0[3] - arg0[1];
        h = 1.0f / (f32)(arg2 - (arg1 - 1));
        h *= d;
        if (arg1 == arg2) {
            ui_gauge_sbss_002020A0 = 0.0f;
        } else {
            step = h;
            if (h < 10.0f) {
                h = 10.0f;
                step = (d - 10.0f) / (f32)(arg2 - arg1);
            }
            if (arg2 < arg3 + arg1) {
                ui_gauge_sbss_002020A0 = step * (f32)(arg2 - arg1);
            } else {
                if (arg3 < 0) {
                    arg3 = 0;
                }
                ui_gauge_sbss_002020A0 = (f32)arg3 * step;
            }
        }
        b[0] = arg0[0];
        b[1] = ui_gauge_sbss_002020A0 + arg0[1];
        b[2] = arg0[2];
        b[3] = 4.0f + (ui_gauge_sbss_002020A0 + arg0[1]);
        c[0] = arg0[0];
        c[1] = 4.0f + (ui_gauge_sbss_002020A0 + arg0[1]);
        c[2] = arg0[2];
        c[3] = h + (ui_gauge_sbss_002020A0 + arg0[1]);
        a[0] = arg0[0];
        a[1] = h + (ui_gauge_sbss_002020A0 + arg0[1]);
        a[2] = arg0[2];
        a[3] = h + (4.0f + (ui_gauge_sbss_002020A0 + arg0[1]));
        Menu_DrawBackground(0);
        n = M2C_FIELD(s0->p, s32 *, 4);
        Ui_DrawSpriteRotated(0.0f, n, b, s0->p + 0x20, &col, 0);
        Ui_DrawSpriteRotated(0.0f, n, c, s0->p + 0x50, &col, 0);
        Ui_DrawSpriteRotated(0.0f, n, a, s0->p + 0x80, &col, 0);
    }
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */
u8 D_0048D140[0x30];

void Ui_DrawElemAt(s8 *arg0, s32 arg1, s32 arg2) {
    S_Ui_DrawElemAt s = { 0 };
    s8 *t1;
    u8 *a3;
    u8 *a1;

    t1 = ui_gauge_bss_0048D170 + (arg1 * 0x30);
    *((s32 *)t1) = arg2;
    s.a = 1;
    a3 = D_0048D140 + (arg1 * 4);
    s.b = t1;
    *((f32 *)(((s8 *)arg0) + 0x34)) = 1.0f;
    *((f32 *)(((s8 *)arg0) + 0x38)) = 1.0f;
    *a3 = 0xFF;
    D_0048D141[arg1 * 4] = 0xFF;
    D_0048D142[arg1 * 4] = 0xFF;
    a1 = D_0048D143 + (arg1 * 4);
    if ((*a1) > 0xD0) {
        *a1 = 0xFF;
    } else {
        *a1 += 0x20;
    }
    *((f32 *)(((s8 *)arg0) + 0x3C)) = *((f32 *)(D_0048D140 + (arg1 * 4)));
    if ((*((s32 *)(((s8 *)t1) + 4))) != 0) {
        Ui_DrawElem(arg0, &s);
    } else {
        *((s32 *)(D_0048D140 + (arg1 * 4))) = 0;
    }
}

s32 D_001F2740[0xc] = { -0x1 };

static inline O_Ui_LoadItemImageSmall **getp(s32 i) {
    return &ui_gauge_bss_0048D110[i];
}

void Ui_LoadItemImageSmall(s32 arg0, s32 arg1) {
    Ent *e;
    O_Ui_LoadItemImageSmall *o;
    s32 x;
    s32 *cur;
    O_Ui_LoadItemImageSmall **pp;

    e = &((Ent *)ui_gauge_bss_0048D170)[arg1];
    if (arg0 <= 0) {
        pp = getp(arg1);
        if (*pp != NULL && (*pp)->b2) {
            if (e->p != NULL) {
                Tex_Release((void *)(e->p));
                e->p = NULL;
                D_001F2740[arg1] = -1;
                *pp = NULL;
            }
        }
        return;
    }
    cur = &D_001F2740[arg1];
    if (arg0 != *cur) {
        pp = getp(arg1);
        o = *pp;
        if (o != NULL && o->b1) {
            return;
        }
        *cur = arg0;
        if (o != NULL && o->b2) {
            if (e->p != NULL) {
                Tex_Release((void *)(e->p));
                e->p = NULL;
            }
        }
        {
            Buf_Ui_LoadItemImageSmall s = { 0 };

            sprintf(&s, ("item/imgs%04d.tdc"), *cur);
            *pp = (O_Ui_LoadItemImageSmall *)ImageLoader_Request((void *)(&s), arg1);
        }
        e->f[0] = 4.0f;
        e->f[1] = 4.0f;
        e->f[2] = 50.0f;
        e->f[3] = 50.0f;
        e->f[4] = 0.0f;
        e->f[5] = 0.0f;
        e->f[6] = 64.0f;
        e->f[7] = 64.0f;
    }
    pp = getp(arg1);
    o = *pp;
    if (o != NULL && !o->b1 && !o->b2 && o->b0) {
        u8 buf2[16];

        sprintf(buf2, ("imgs%04d"), *cur);
        if ((x = (*pp)->first) != 0) {
            e->p = Tex_Find(Tex_HashName(buf2), x);
            (*(O_Ui_LoadItemImageSmall **)((s8 *)ui_gauge_bss_0048D110 + arg1 * 4))->b2 = 1;
        }
    }
}

void Ui_DrawWindow(void *arg0_in) {
    s8 *arg0 = (s8 *)arg0_in;
    Buf_Ui_DrawWindow s __attribute__((aligned(16))) = { 0 };

    if (D_0048D0E4[0] != 0) {
        if (ui_gauge_sbss_002020A8.a > 0xD0) {
            ui_gauge_sbss_002020A8.a = 0xFF;
        } else {
            ui_gauge_sbss_002020A8.a += 0x20;
        }
        s.a = 1;
        s.b = ui_gauge_bss_0048D0E0;
        *(s32 *)(arg0 + 0x34) = 0x3F800000;
        *(s32 *)(arg0 + 0x38) = 0x3F800000;
        ui_gauge_sbss_002020A8.r = 0xFF;
        ui_gauge_sbss_002020A8.g = 0xFF;
        ui_gauge_sbss_002020A8.b = 0xFF;
        arg0[0x3C] = ui_gauge_sbss_002020A8.r;
        arg0[0x3D] = ui_gauge_sbss_002020A8.g;
        arg0[0x3E] = ui_gauge_sbss_002020A8.b;
        arg0[0x3F] = (ui_gauge_sbss_002020A8.a * (u8)arg0[0x3F]) / 128;
        Ui_DrawElem(arg0, &s);
        return;
    }
    *(u32 *)&ui_gauge_sbss_002020A8 = 0;
}

void Ui_LoadMapSheet(s32 arg0) {
    s32 temp_s0;
    u8 temp_a0;

    if (arg0 <= 0) {
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
            ui_gauge_sdata_00201CE8 = -1;
        }
        return;
    }
    if (ui_gauge_sdata_00201CE8 != arg0) {
        if (ui_gauge_sbss_002020AC != NULL &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3E) >> 0x3F) != 0)) {
            return;
        }
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
        }
        ui_gauge_sdata_00201CE8 = arg0;
        ui_gauge_sdata_00201CE0 = -1;
        ui_gauge_sdata_00201CDC = -1;
        ui_gauge_sdata_00201CE4 = -1;
        {
            Byte256 s = { 0 };

            sprintf(s.b, "mapsheet/ms%04d.tdc", ui_gauge_sdata_00201CE8);
            ui_gauge_sbss_002020AC =
                    (O_Ui_LoadItemImageSmall *)ImageLoader_Request((void *)(s.b), (s32)(0xA));
            ui_gauge_bss_0048D0F0[0] = 0;
            ui_gauge_bss_0048D0F4[0] = 0;
            (*(s32 *)&ui_gauge_sbss_002020A8) = 0;
            ui_gauge_bss_0048D0F8[0] = 0x43800000;
            ui_gauge_bss_0048D0FC[0] = 0x43800000;
            ui_gauge_bss_0048D100[0] = 0;
            ui_gauge_bss_0048D104[0] = 0;
            ui_gauge_bss_0048D108[0] = 0x43800000;
            ui_gauge_bss_0048D10C[0] = 0x43800000;
        }
    }
    {
        u8 name[16];

        if (ui_gauge_sbss_002020AC != NULL) {
            temp_a0 = M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8);
            if ((((u64)((s64)temp_a0 << 0x3E) >> 0x3F) == 0) &&
                    (((u64)((s64)temp_a0 << 0x3D) >> 0x3F) == 0) && (temp_a0 & 1)) {
                sprintf(name, "ms%04d", ui_gauge_sdata_00201CE8);
                temp_s0 = M2C_FIELD(ui_gauge_sbss_002020AC, s32 *, 0);
                if (temp_s0 != 0) {
                    ((s8 **)D_0048D0E4)[0] = (s8 *)Tex_Find(Tex_HashName(name), temp_s0);
                    ((BF_Ui_DrawGauge *)(ui_gauge_sbss_002020AC + 8))->c = 1;
                }
            }
        }
    }
}

void Ui_LoadAreaImage(s32 arg0) {
    s32 temp_s0;
    u8 temp_a0;

    if (arg0 <= 0) {
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
            ui_gauge_sdata_00201CE4 = -1;
        }
        return;
    }
    if (ui_gauge_sdata_00201CE4 != arg0) {
        if (ui_gauge_sbss_002020AC != NULL &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3E) >> 0x3F) != 0)) {
            return;
        }
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
        }
        ui_gauge_sdata_00201CE4 = arg0;
        ui_gauge_sdata_00201CE0 = -1;
        ui_gauge_sdata_00201CDC = -1;
        ui_gauge_sdata_00201CE8 = -1;
        {
            Byte256 s = { 0 };

            sprintf(s.b, "area/m%04d.tdc", ui_gauge_sdata_00201CE4);
            ui_gauge_sbss_002020AC =
                    (O_Ui_LoadItemImageSmall *)ImageLoader_Request((void *)(s.b), (s32)(0xA));
            ui_gauge_bss_0048D0F0[0] = 0;
            ui_gauge_bss_0048D0F4[0] = 0;
            (*(s32 *)&ui_gauge_sbss_002020A8) = 0;
            ui_gauge_bss_0048D0F8[0] = 0x43000000;
            ui_gauge_bss_0048D0FC[0] = 0x43000000;
            ui_gauge_bss_0048D100[0] = 0;
            ui_gauge_bss_0048D104[0] = 0;
            ui_gauge_bss_0048D108[0] = 0x43000000;
            ui_gauge_bss_0048D10C[0] = 0x43000000;
        }
    }
    {
        u8 name[16];

        if (ui_gauge_sbss_002020AC != NULL) {
            temp_a0 = M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8);
            if ((((u64)((s64)temp_a0 << 0x3E) >> 0x3F) == 0) &&
                    (((u64)((s64)temp_a0 << 0x3D) >> 0x3F) == 0) && (temp_a0 & 1)) {
                sprintf(name, "m%04d", ui_gauge_sdata_00201CE4);
                temp_s0 = M2C_FIELD(ui_gauge_sbss_002020AC, s32 *, 0);
                if (temp_s0 != 0) {
                    ((s8 **)D_0048D0E4)[0] = (s8 *)Tex_Find(Tex_HashName(name), temp_s0);
                    ((BF_Ui_DrawGauge *)(ui_gauge_sbss_002020AC + 8))->c = 1;
                }
            }
        }
    }
}

void Ui_LoadCharImage(s32 id) {
    s32 r;

    if (id == -1 || id == 0) {
        if (((Res *)ui_gauge_sbss_002020AC) && ((Res *)ui_gauge_sbss_002020AC)->f8.f.b2 &&
                D_0048D0E4[0]) {
            Tex_Release((void *)((void *)D_0048D0E4[0]));
            D_0048D0E4[0] = 0;
            ui_gauge_sdata_00201CE0 = -1;
        }
        return;
    }
    if (ui_gauge_sdata_00201CE0 != id) {
        if (((Res *)ui_gauge_sbss_002020AC) && ((Res *)ui_gauge_sbss_002020AC)->f8.f.b1) {
            return;
        }
        if (((Res *)ui_gauge_sbss_002020AC) && ((Res *)ui_gauge_sbss_002020AC)->f8.f.b2 &&
                D_0048D0E4[0]) {
            Tex_Release((void *)((void *)D_0048D0E4[0]));
            D_0048D0E4[0] = 0;
        }
        ui_gauge_sdata_00201CE0 = id;
        ui_gauge_sdata_00201CE4 = -1;
        ui_gauge_sdata_00201CDC = -1;
        ui_gauge_sdata_00201CE8 = -1;
        {
            s8 buf[0x100] = { 0 };

            sprintf(buf, ("chrimg/cimg%04d.tdc"), ui_gauge_sdata_00201CE0);
            ((Res *)ui_gauge_sbss_002020AC) =
                    (O_Ui_LoadItemImageSmall *)ImageLoader_Request((void *)(buf), (s32)(10));
            ui_gauge_bss_0048D0F0[0] = 0.0f;
            ui_gauge_bss_0048D0F4[0] = 0.0f;
            (*(s32 *)&ui_gauge_sbss_002020A8) = 0;
            ((f32 *)ui_gauge_bss_0048D0F8)[0] = 128.0f;
            ((f32 *)ui_gauge_bss_0048D0FC)[0] = 128.0f;
            ui_gauge_bss_0048D100[0] = 0.0f;
            ui_gauge_bss_0048D104[0] = 0.0f;
            ((f32 *)ui_gauge_bss_0048D108)[0] = 128.0f;
            ((f32 *)ui_gauge_bss_0048D10C)[0] = 128.0f;
        }
    }
    if (((Res *)ui_gauge_sbss_002020AC) && !((Res *)ui_gauge_sbss_002020AC)->f8.f.b1 &&
            !((Res *)ui_gauge_sbss_002020AC)->f8.f.b2 && ((Res *)ui_gauge_sbss_002020AC)->f8.f.b0) {
        s8 name[16];

        sprintf(name, ("cimg%04d"), ui_gauge_sdata_00201CE0);
        r = ((Res *)ui_gauge_sbss_002020AC)->x0;
        if (r) {
            D_0048D0E4[0] = (s32)Tex_Find(Tex_HashName(name), r);
            ((Res *)ui_gauge_sbss_002020AC)->f8.f.b2 = 1;
        }
    }
}

void Ui_LoadItemImage(s32 arg0) {
    s32 temp_s0;
    u8 temp_a0;

    if (arg0 == -1 || arg0 == 0) {
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
            ui_gauge_sdata_00201CDC = -1;
        }
        return;
    }
    if (ui_gauge_sdata_00201CDC != arg0) {
        if (ui_gauge_sbss_002020AC != NULL &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3E) >> 0x3F) != 0)) {
            return;
        }
        if ((ui_gauge_sbss_002020AC != NULL) &&
                (((u64)((s64)M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8) << 0x3D) >> 0x3F) != 0) &&
                (((s8 **)D_0048D0E4)[0] != NULL)) {
            Tex_Release((void *)(((s8 **)D_0048D0E4)[0]));
            ((s8 **)D_0048D0E4)[0] = NULL;
        }
        ui_gauge_sdata_00201CDC = arg0;
        ui_gauge_sdata_00201CE4 = -1;
        ui_gauge_sdata_00201CE0 = -1;
        ui_gauge_sdata_00201CE8 = -1;
        {
            Byte256 s = { 0 };

            sprintf(s.b, "item/img%04d.tdc", ui_gauge_sdata_00201CDC);
            ui_gauge_sbss_002020AC =
                    (O_Ui_LoadItemImageSmall *)ImageLoader_Request((void *)(s.b), (s32)(0xA));
            ui_gauge_bss_0048D0F0[0] = 0;
            ui_gauge_bss_0048D0F4[0] = 0;
            (*(s32 *)&ui_gauge_sbss_002020A8) = 0;
            ui_gauge_bss_0048D0F8[0] = 0x43000000;
            ui_gauge_bss_0048D0FC[0] = 0x43000000;
            ui_gauge_bss_0048D100[0] = 0;
            ui_gauge_bss_0048D104[0] = 0;
            ui_gauge_bss_0048D108[0] = 0x43000000;
            ui_gauge_bss_0048D10C[0] = 0x43000000;
        }
    }
    {
        u8 name[16];

        if (ui_gauge_sbss_002020AC != NULL) {
            temp_a0 = M2C_FIELD(ui_gauge_sbss_002020AC, u8 *, 8);
            if ((((u64)((s64)temp_a0 << 0x3E) >> 0x3F) == 0) &&
                    (((u64)((s64)temp_a0 << 0x3D) >> 0x3F) == 0) && (temp_a0 & 1)) {
                sprintf(name, "img%04d", ui_gauge_sdata_00201CDC);
                temp_s0 = M2C_FIELD(ui_gauge_sbss_002020AC, s32 *, 0);
                if (temp_s0 != 0) {
                    ((s8 **)D_0048D0E4)[0] = (s8 *)Tex_Find(Tex_HashName(name), temp_s0);
                    ((BF_Ui_DrawGauge *)(ui_gauge_sbss_002020AC + 8))->c = 1;
                }
            }
        }
    }
}

s32 Ui_IsImageLoading(void) {
    if (((Res *)ui_gauge_sbss_002020AC) == NULL) {
        return 0;
    }
    goto test;
one:
    return 1;
test:
    if (((Res *)ui_gauge_sbss_002020AC)->f8.f.b1) {
        goto one;
    }
    ui_gauge_sdata_00201CDC = -1;
    ui_gauge_sdata_00201CE0 = -1;
    ui_gauge_sdata_00201CE4 = -1;
    ui_gauge_sdata_00201CE8 = -1;
    return 0;
}

void Menu_DrawRingA(s32 a0, f32 ang) {
    u32 i;
    L *l;
    u8 *t;
    Obj o;

    l = ((R_Ui_DrawGauge *)MenuLayout_Get(2))->l;
    t = MenuLayout_GetSub(2);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        o = l->e[i];
        {
            Rec8b c = { 0 };
            f32 d, dx, dz, a, r;
            f32 ox, oz;
            f32 fx, fz;

            c.x = 735.0f;
            c.z = 129.0f;
            fx = o.x;
            fz = o.z;
            ox = fx - 735.0f;
            oz = fz - 129.0f;
            d = sqrtf(ox * ox + oz * oz);
            dx = fx - c.x;
            dz = fz - c.z;
            if (dx == 0.0f) {
                a = 0.0f;
            } else {
                a = atanf(dx / dz);
            }
            if (dz < 0.0f) {
                a += 3.141592f;
            }
            r = a + ang;
            o.x = 735.0f + d * sinf(r);
            o.z = 129.0f + d * cosf(r);
        }
        Ui_DrawList((void *)(&o), (void *)((t + (l->e[i].idx << 3))),
                (void *)(MenuProc_DrawItemStats), a0);
    }
}

typedef struct {
    u8 pad0[0x300];
    Rec30d r[2];
} Sprites_MenuProc_DrawItemStats;

typedef struct {
    u8 pad0[0x54];
    Sprites_MenuProc_DrawItemStats *x54;
    u8 pad58[4];
    Sprites_MenuProc_DrawItemStats *x5C;
} Sub_MenuProc_DrawItemStats;

typedef struct {
    u8 pad0[4];
    u16 weight;
    u8 pad6[0x1A];
    u16 x20;
    u8 pad22[0x6E];
} E_MenuProc_DrawItemStats;

extern s8 ui_gauge_bss_0048D0A0[0x30];
extern f32 ui_gauge_bss_0048D0CC[];
extern f32 ui_gauge_bss_0048D0D0[0x4];
extern s32 ui_gauge_bss_0048D0DC[];
extern f32 ui_gauge_bss_0048D0B4[];
extern f32 D_0048D0B8[];

static inline void txt_MenuProc_DrawItemStats(
        s8 *s, f32 x, f32 y, Color *c, T_Item_GetDurability *t) {
    if (s == 0) {
        return;
    }
    TextParam_Init(t, s, strlen(s));
    t->x24 = 1.0f;
    t->f8.a = 0;
    t->x20 = 0.9f;
    t->x14 = 4096.0f;
    t->x = x;
    t->y = y;
    Text_Render(t, *c);
}

void MenuProc_DrawItemStats(Rec40h *o, s32 a1, u32 mode, s32 id) {
    Float6 buf;
    T_Item_GetDurability t1;
    T_Item_GetDurability t2;
    T_Item_GetDurability t3;
    Color c1;
    Color c3;
    Color c2;
    Rec30d *r;
    E_MenuProc_DrawItemStats *e;
    s32 k;

    buf = menu_proc_draw_item_stats_data_001F2720.v;
    if (mode < 600) {
        buf.x = o->x30;
        buf.y = o->x34;
        if (mode == 0) {
            o->x2C = 0x40;
            o->x2D = 0x40;
            o->x2E = 0x40;
        }
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 0x259:
        break;
    case 0x25A:
        break;
    case 0x25B:
        r = &((Sub_MenuProc_DrawItemStats *)MenuLayout_GetSub(0))->x54->r[0];
        buf.x = o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, 0);
        break;
    case 0x25C:
        r = &((Sub_MenuProc_DrawItemStats *)MenuLayout_GetSub(0))->x5C->r[0];
        buf.x = o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, 0);
        break;
    case 0x25D:
        if (id > 0) {
            Item_GetDurability(id);
            (u8 *)Inventory_GetEntry(id);
            if (Item_GetStatValue(id, 0)) {
                *(u32 *)&c1 = 0x80404080;
            } else {
                *(u32 *)&c1 = 0x80808080;
            }
            sprintf(ui_gauge_bss_0048CE40, ("%3d"), Inventory_GetEntry(id)->x0);
            k = (s16)id;
            if (Item_GetCategory(k) == 0) {
                strcpy(ui_gauge_bss_0048CE40, ("---"));
            } else if (Item_GetCategory(k) == 1) {
                e = Item_GetTable();
                switch (((E_MenuProc_DrawItemStats *)((s32)e + id * 0x90))->x20) {
                case 5:
                case 6:
                    strcpy(ui_gauge_bss_0048CE40, ("---"));
                }
            }
            txt_MenuProc_DrawItemStats(ui_gauge_bss_0048CE40, o->x38, o->x3C, &c1, &t1);
        }
        break;
    case 0x25E:
        if (id > 0) {
            k = Item_GetDurability(id);
            *(u32 *)&c2 = 0x80808080;
            if (k == 0) {
                strcpy(ui_gauge_bss_0048CE40, ("/---"));
            } else {
                sprintf(ui_gauge_bss_0048CE40, ("/%3d"), k);
            }
            txt_MenuProc_DrawItemStats(ui_gauge_bss_0048CE40, o->x38, o->x3C, &c2, &t2);
        }
        break;
    case 0x25F:
        r = &((Sub_MenuProc_DrawItemStats *)MenuLayout_GetSub(0))->x54->r[1];
        buf.x = o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, 0);
        break;
    case 0x260:
        r = &((Sub_MenuProc_DrawItemStats *)MenuLayout_GetSub(0))->x5C->r[1];
        buf.x = o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, &buf, 0);
        break;
    case 0x261:
        if (id > 0) {
            e = &Item_GetTable()[id];
            *(u32 *)&c3 = 0x80808080;
            /* float to double: an fptodp call generated with stale argument
             * registers (tools/mwcc_state.py, config/game_cflags.txt) */
            sprintf(ui_gauge_bss_0048CE40, ("%3.1f"), e->weight / 10.0f);
            txt_MenuProc_DrawItemStats(ui_gauge_bss_0048CE40, o->x38, o->x3C, &c3, &t3);
        }
        break;
    case 0x2711:
        ui_gauge_bss_0048D0CC[0] = o->x38;
        ui_gauge_bss_0048D0D0[0] = o->x3C;
        ui_gauge_bss_0048D0B4[0] = 1.0f;
        D_0048D0B8[0] = 1.0f;
        ui_gauge_bss_0048D0DC[0] = 0x80FFFFFF;
        Ui_DrawWindow(ui_gauge_bss_0048D0A0);
        break;
    }
}

s32 Item_GetDurability(s32 a) {
    s32 r = 0;
    ItemDefinition *e = Item_GetTable() + a;

    if (e == NULL || a == -1) {
        return -1;
    }
    if (e->xA == 1) {
        switch (e->x20) {
        case 5:
        case 6:
            r = 0;
            break;
        default:
            r = e->x3C;
            break;
        }
    } else if (e->xA == 2) {
        r = e->x3C;
    }
    return r;
}

void Menu_DrawRingB(s8 *a0_in, f32 ang) {
    s32 a0 = (s32)a0_in;
    u32 i;
    L *l;
    u8 *t;
    Obj o;
    f32 v;

    l = ((R_Menu_DrawRingB *)MenuLayout_Get(2))->l;
    t = MenuLayout_GetSub(2);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        o = l->e[i];
        {
            Rec8b c = { 0 };
            f32 d, dx, dz, a, r;
            f32 ox, oz;
            f32 fx, fz;

            c.x = 108.0f;
            c.z = 72.0f;
            fx = o.x;
            fz = o.z;
            ox = fx - 108.0f;
            oz = fz - 72.0f;
            d = sqrtf(ox * ox + oz * oz);
            dx = fx - c.x;
            dz = fz - c.z;
            if (dx == 0.0f) {
                a = 0.0f;
            } else {
                a = atanf(dx / dz);
            }
            if (dz < 0.0f) {
                a += 3.141592f;
            }
            r = a + ang;
            o.x = 108.0f + d * sinf(r);
            o.z = 72.0f + d * cosf(r);
        }
        Ui_DrawList((void *)(&o), (void *)((t + (l->e[i].idx << 3))),
                (void *)(MenuProc_DrawScrolled), a0);
    }
    Ui_BeginSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x48);
    GsPkt_Flush();
    MenuLayout_GetSub(0);
    v = ui_gauge_sbss_0020208C;
    ui_gauge_sbss_00202088 += v;
    ui_gauge_sbss_0020208C = v - (v - (v - 1.0f) / 10.0f);
    ui_gauge_sbss_00202090 = Approachf(ui_gauge_sbss_00202090, ui_gauge_sbss_002020BC, 10.0f);
    ui_gauge_sbss_00202094 = Approachf(ui_gauge_sbss_00202094, ui_gauge_sbss_002020B8, 10.0f);
    if (!(fabsf(ui_gauge_sbss_002020BC - ui_gauge_sbss_00202090) <= 5.0f)) {
        ui_gauge_sbss_0020208C = 0.0f;
    }
    cosf(ui_gauge_sbss_00202088);
    sinf(ui_gauge_sbss_00202088);
    ui_gauge_sbss_00202098 = Approachf(ui_gauge_sbss_00202098, ui_gauge_sbss_002020B4, 10.0f);
    ui_gauge_sbss_0020209C = Approachf(ui_gauge_sbss_0020209C, ui_gauge_sbss_002020B0, 10.0f);
    cosf(3.14f + ui_gauge_sbss_00202088);
    sinf(3.14f + ui_gauge_sbss_00202088);
    Ui_BeginSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
}

void MenuProc_DrawScrolled(s8 *a0, s32 a1, u32 n) {
    if (n >= 500) {
        ui_gauge_bss_0048D060.x2C = *(f32 *)(a0 + 0x38);
        ui_gauge_bss_0048D060.x30 = *(f32 *)(a0 + 0x3C);
        ui_gauge_bss_0048D060.x14 = 1.0f;
        ui_gauge_bss_0048D060.x18 = 1.0f;
        ui_gauge_bss_0048D060.x3C = 0x80FFFFFF;
        switch (n - 500) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            ui_gauge_bss_0048D060.x2C = 3.0f + *(f32 *)(a0 + 0x38);
            ui_gauge_bss_0048D060.x30 = 3.0f + *(f32 *)(a0 + 0x3C);
            break;
        }
        if (n > 1000) {
            Ui_DrawElemAt(&ui_gauge_bss_0048D060, n - 1500, 1);
        } else {
            Ui_DrawElemAt(&ui_gauge_bss_0048D060, n - 500, 0);
        }
    }
}

void Menu_DrawRingC(s32 a0, f32 ang) {
    u32 i;
    L *l;
    u8 *t;
    Obj o;

    l = ((R_Menu_DrawRingB *)MenuLayout_Get(2))->l;
    t = MenuLayout_GetSub(2);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        o = l->e[i];
        {
            Rec8b c = { 0 };
            f32 d, dx, dz, a, r;
            f32 ox, oz;
            f32 fx, fz;

            c.x = 108.0f;
            c.z = 72.0f;
            fx = o.x;
            fz = o.z;
            ox = fx - 108.0f;
            oz = fz - 72.0f;
            d = sqrtf(ox * ox + oz * oz);
            dx = fx - c.x;
            dz = fz - c.z;
            if (dx == 0.0f) {
                a = 0.0f;
            } else {
                a = atanf(dx / dz);
            }
            if (dz < 0.0f) {
                a += 3.141592f;
            }
            r = a + ang;
            o.x = 108.0f + d * sinf(r);
            o.z = 72.0f + d * cosf(r);
        }
        Ui_DrawList(
                (void *)(&o), (void *)((t + (l->e[i].idx << 3))), (void *)(MenuProc_DrawGauge), a0);
    }
}

static inline void glow(Rec40h *o, Rec30d *r, Float6 *buf, u32 mode) {
    s32 k;

    buf->x = o->x38;
    buf->y = o->x3C;
    buf->m[3] = 1.0f;
    buf->m[0] = 1.0f;
    k = 96.0f + fabsf(128.0f * sinf(0.05f * hud_draw_sbss_002020D4));
    o->x2C = o->x2C * k / 128;
    o->x2D = o->x2D * k / 128;
    o->x2E = o->x2E * k / 128;
    Ui_DrawSprite(r->x4, r->x10, r->x20, &o->x2C, buf, mode);
}

void MenuProc_DrawGauge(Rec40h *o, s32 a1, u32 mode, u32 a3) {
    Float6 buf;
    Rec30d *r;
    s32 n;

    buf = ui_gauge_data_001F2700.v;
    ui_gauge_sbss_00202084 += 0.01f;
    if (mode < 2000) {
        buf.x = o->x30;
        buf.y = o->x34;
        if (mode == 0) {
            o->x2C = 0x40;
            o->x2D = 0x40;
            o->x2E = 0x40;
        }
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &buf, mode);
    }
    if (a3 == mode - 1500) {
        ui_gauge_sbss_002020B4 = o->x38;
        ui_gauge_sbss_002020B0 = o->x3C;
        r = ((G_MenuProc_DrawGauge *)MenuLayout_GetSub(0))->x7C;
        glow(o, r, &buf, mode);
    }
    if (a3 == mode - 500) {
        ui_gauge_sbss_002020BC = o->x38;
        ui_gauge_sbss_002020B8 = o->x3C;
        if (a3 != 4) {
            ui_gauge_sbss_002020B4 = o->x38;
            ui_gauge_sbss_002020B0 = o->x3C;
        }
        n = 0;
        switch (a3) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            ui_gauge_sbss_002020BC -= 4.0f;
            ui_gauge_sbss_002020B8 -= 4.0f;
            ui_gauge_sbss_002020B4 -= 4.0f;
            ui_gauge_sbss_002020B0 -= 4.0f;
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            n = 1;
            break;
        }
        r = ((G_MenuProc_DrawGauge *)MenuLayout_GetSub(0))->x7C + n;
        glow(o, r, &buf, mode);
    }
}

void Menu_DrawFrame(s32 a0, s32 a1, s32 a2, f32 f) {
    Elem_Menu_DrawFrame el;
    Qword v;
    u32 i;
    List_Menu_DrawFrame *list;
    s32 base;

    list = ((Ctx_Menu_DrawFrame *)MenuLayout_Get(0))->list;
    base = (s32)MenuLayout_GetSub(0);
    Menu_DrawBackground(0);
    for (i = 0; i < list->n; i++) {
        el = list->e[i];
        el.x2C -= 40.0f * f;
        Ui_DrawElem(&el, (void *)(base + list->e[i].idx * 8));
    }
    v = ui_gauge_data_001F26F0[0];
    v.f[0] -= 40.0f * f;
    v.f[2] -= 40.0f * f;
    Ui_DrawCursorB(&v, a0, a1, a2);
}

static inline f32 d2d_Menu_DrawRingD(f32 x, f32 y, f32 cx, f32 cy) {
    f32 u = x - cx;
    f32 v = y - cy;

    return sqrtf(u * u + v * v);
}

void Menu_DrawRingD(s32 a0, f32 f) {
    Elem_Menu_DrawRingD el;
    u32 i;
    List_Menu_DrawRingD *list;
    s32 base;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 ang;
    f32 px;
    f32 py;

    list = ((Ctx_Menu_DrawRingD *)MenuLayout_Get(0))->list;
    base = (s32)MenuLayout_GetSub(0);
    for (i = 0; i < list->n; i++) {
        el = list->e[i];
        {
            Vec2 c = { 0 };

            c.x = -70.0f;
            c.y = 276.0f;
            px = el.x2C;
            py = el.x30;
            dist = d2d_Menu_DrawRingD(px, py, -70.0f, 276.0f);
            dx = px - c.x;
            dy = py - c.y;
            if (dx == 0.0f) {
                ang = 0.0f;
            } else {
                ang = atanf(dx / dy);
            }
            if (dy < 0.0f) {
                ang += 3.141592f;
            }
            dy = ang + f;
            el.x2C = -70.0f + dist * sinf(dy);
            el.x30 = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList((void *)(&el), (void *)((void *)(base + list->e[i].idx * 8)),
                (void *)(MenuProc_DrawHpMp), a0);
    }
}

static inline void draw_Item_GetDurability(char *s, f32 x, f32 y, Color *c) {
    T_Item_GetDurability t;

    if (s) {
        TextParam_Init(&t, s, strlen(s));
        t.f8.a = 0;
        t.x24 = 1.0f;
        t.x20 = 0.9f;
        t.x14 = 4096.0f;
        t.x = x;
        t.y = y;
        Text_Render(&t, *c);
    }
}

void MenuProc_DrawHpMp(Rec40h *o, s32 a1, u32 mode, s16 *a3) {
    Color c8;
    Color cb;
    Color ca;
    Color c9;
    f32 x;
    f32 y;
    s32 v;

    if (mode < 200) {
        Float6 buf;

        buf = ui_gauge_data_001F26D0.v;
        buf.x = o->x30;
        buf.y = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 200:
        *(u32 *)&c8 = 0x80808080;
        sprintf(ui_gauge_bss_0048CE40, "HP %4d/%4d", a3[2], a3[0]);
        *(f32 *)((s32)o + 0x38) += 4.0f;
        draw_Item_GetDurability(ui_gauge_bss_0048CE40, o->x38, o->x3C, &c8);
        break;
    case 201:
        *(u32 *)&c9 = 0x80808080;
        sprintf(ui_gauge_bss_0048CE40, "MP %4d/%4d", a3[3], a3[1]);
        draw_Item_GetDurability(ui_gauge_bss_0048CE40, o->x38, o->x3C, &c9);
        break;
    case 202:
        v = ui_gauge_sbss_0020207C;
        if (v == 0) {
            break;
        }
        if (v < 0) {
            *(u32 *)&ca = 0x80404080;
            sprintf(ui_gauge_bss_0048CE40, " %d", v);
        } else {
            *(u32 *)&ca = 0x80804040;
            sprintf(ui_gauge_bss_0048CE40, " +%d", v);
        }
        x = o->x38 + 10.0f;
        y = o->x3C;
        draw_Item_GetDurability(ui_gauge_bss_0048CE40, x, y, &ca);
        break;
    case 203:
        v = ui_gauge_sbss_00202080;
        if (v == 0) {
            break;
        }
        if (v < 0) {
            *(u32 *)&cb = 0x80404080;
            sprintf(ui_gauge_bss_0048CE40, " %d", v);
        } else {
            *(u32 *)&cb = 0x80804040;
            sprintf(ui_gauge_bss_0048CE40, " +%d", v);
        }
        x = o->x38 + 10.0f;
        y = o->x3C;
        draw_Item_GetDurability(ui_gauge_bss_0048CE40, x, y, &cb);
        break;
    }
}

void Menu_SetOffset(s32 arg0, s32 arg1) {
    ui_gauge_sbss_0020207C = arg0;
    ui_gauge_sbss_00202080 = arg1;
}

static inline f32 d2d_Menu_DrawRingE(f32 x, f32 y, f32 cx, f32 cy) {
    f32 u = x - cx;
    f32 v = y - cy;

    return sqrtf(u * u + v * v);
}

void Menu_DrawRingE(s32 a0, f32 f) {
    Elem_Menu_DrawRingD el;
    u32 i;
    List_Menu_DrawRingD *list;
    s32 base;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 ang;
    f32 px;
    f32 py;

    list = ((Ctx_Menu_DrawRingE *)MenuLayout_Get(0))->list;
    base = (s32)MenuLayout_GetSub(0);
    for (i = 0; i < list->n; i++) {
        el = list->e[i];
        {
            Vec2 c = { 0 };

            c.x = -70.0f;
            c.y = 276.0f;
            px = el.x2C;
            py = el.x30;
            dist = d2d_Menu_DrawRingE(px, py, -70.0f, 276.0f);
            dx = px - c.x;
            dy = py - c.y;
            if (dx == 0.0f) {
                ang = 0.0f;
            } else {
                ang = atanf(dx / dy);
            }
            if (dy < 0.0f) {
                ang += 3.141592f;
            }
            dy = ang + f;
            el.x2C = -70.0f + dist * sinf(dy);
            el.x30 = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList((void *)(&el), (void *)((void *)(base + list->e[i].idx * 8)),
                (void *)(MenuProc_DrawWeight), a0);
    }
}

extern f32 ui_gauge_bss_0048D040[0x8];
extern s32 menu_proc_draw_weight_sbss_00202078;
extern s32 menu_proc_draw_weight_sbss_00202074;

static inline void txt_MenuProc_DrawWeight(s8 *s, Word1b c, Rec40h *o, s32 k, f32 sc) {
    T_Item_GetDurability t;
    f32 x;
    f32 y;

    y = o->x3C;
    x = o->x38;
    if (s) {
        TextParam_Init(&t, s, strlen(s));
        t.x = x;
        t.y = y;
        t.f8.a = k;
        t.x24 = 1.0f;
        t.x20 = sc;
        t.x14 = 4096.0f;
        Text_Render(&t, *(Color *)&c);
    }
}

void MenuProc_DrawWeight(Rec40h *o, s32 a1, u32 mode, Stats_MenuProc_DrawWeight *a3) {
    Float6 buf;
    Word1b col;
    s32 i;
    s32 r;
    Rec30d *g;

    buf = menu_proc_draw_weight_data_001F26B0.v;
    if (mode < 300) {
        buf.x = o->x30;
        buf.y = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 300:
        if (a3 == NULL) {
            break;
        }
        ui_gauge_bss_0048CE40[0] = 0;
        for (i = 0; i < 6; i++) {
            r = PlayerData_GetStatusLevel(i);
            if (r == 0) {
                ui_gauge_bss_0048D040[i] = 0.0f;
                if (menu_proc_draw_weight_sbss_00202078 == i) {
                    menu_proc_draw_weight_sbss_00202078 =
                            (menu_proc_draw_weight_sbss_00202078 + 1) % 6;
                }
            } else if (menu_proc_draw_weight_sbss_00202078 == i) {
                strcpy(ui_gauge_bss_0048CE40, menu_proc_draw_weight_data_001F2690[i]);
                if (r == 1) {
                    col.w = 0x80808080;
                } else if (r == 2) {
                    col.w = 0x80404080;
                }
                if (menu_proc_draw_weight_sbss_00202074) {
                    ui_gauge_bss_0048D040[i] -= 16.0f;
                    if (ui_gauge_bss_0048D040[i] < 0.0f) {
                        ui_gauge_bss_0048D040[i] = 0.0f;
                        menu_proc_draw_weight_sbss_00202074 = 0;
                        menu_proc_draw_weight_sbss_00202078 =
                                (menu_proc_draw_weight_sbss_00202078 + 1) % 6;
                    }
                } else {
                    ui_gauge_bss_0048D040[i] += 12.0f;
                    if (!(ui_gauge_bss_0048D040[i] <= 250.0f)) {
                        menu_proc_draw_weight_sbss_00202074 = 1;
                    }
                }
                col.c.a =
                        (ui_gauge_bss_0048D040[i] > 192.0f) ? 0xC0 : (s32)ui_gauge_bss_0048D040[i];
                txt_MenuProc_DrawWeight(ui_gauge_bss_0048CE40, col, o, 1, 0.9f);
            }
        }
        break;
    case 301:
        g = &((Sub_MenuProc_DrawWeight *)MenuLayout_GetSub(0))->x54->r;
        col.w = 0x30808080;
        buf.x = o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(g->x4, g->x10, g->x20, &col, &buf, 0);
        break;
    case 302:
        if (a3->max < 0) {
            a3->max = 0;
        }
        if (a3->max > 999) {
            a3->max = 999;
        }
        if (a3->hp < 0) {
            a3->hp = 0;
        }
        if (a3->hp > 999) {
            a3->hp = 999;
        }
        if ((u16)a3->max > (u16)a3->hp) {
            col.w = 0x80404080;
        } else {
            col.w = 0x80808080;
        }
        /* float to double: fptodp calls generated with stale argument registers
         * (tools/mwcc_state.py, config/game_cflags.txt); here that reaches back
         * to the function's entry, where a0 and a1 stay unused */
        sprintf(ui_gauge_bss_0048CE40, ("%3.1f"), (u16)a3->max / 10.0f);
        txt_MenuProc_DrawWeight(ui_gauge_bss_0048CE40, col, o, 2, 0.8f);
        break;
    case 303:
        if (a3->max < 0) {
            a3->max = 0;
        }
        if (a3->max > 999) {
            a3->max = 999;
        }
        if (a3->hp < 0) {
            a3->hp = 0;
        }
        if (a3->hp > 999) {
            a3->hp = 999;
        }
        col.w = 0x80808080;
        sprintf(ui_gauge_bss_0048CE40, "/%3.1f", (u16)a3->hp / 10.0f);
        txt_MenuProc_DrawWeight(ui_gauge_bss_0048CE40, col, o, 0, 0.8f);
        break;
    case 304:
        g = &((Sub_MenuProc_DrawWeight *)MenuLayout_GetSub(0))->x5C->r;
        col.w = 0x30808080;
        buf.m[0] = 1.1f;
        buf.m[3] = 1.0f;
        buf.x = 30.0f + o->x38;
        buf.y = o->x3C;
        Ui_DrawSprite(g->x4, g->x10, g->x20, &col, &buf, 0);
        break;
    }
}

/* rodata_001FCB08 */
/* rodata_001FCB08: the game's data at 0x001FCB08..., one object per label. */
/* used by: MenuProc_DrawHpMp, text_00185740.s */

/* func_00186440_ */

static inline f32 d2d(f32 x, f32 y, f32 cx, f32 cy) {
    f32 u = x - cx;
    f32 v = y - cy;

    return sqrtf(u * u + v * v);
}

void Menu_DrawStatRing(s32 a0, s32 a1, s32 a2, s32 a3, f32 f) {
    Elem el;
    u32 i;
    List *list;
    s32 base;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 ang;
    f32 px;
    f32 py;

    list = ((Ctx *)MenuLayout_Get(0))->list;
    base = (s32)MenuLayout_GetSub(0);
    for (i = 0; i < list->n; i++) {
        el = list->e[i];
        {
            Vec2 c = { 0 };

            c.x = -70.0f;
            c.y = 276.0f;
            px = el.x2C;
            py = el.x30;
            dist = d2d(px, py, -70.0f, 276.0f);
            dx = px - c.x;
            dy = py - c.y;
            if (dx == 0.0f) {
                ang = 0.0f;
            } else {
                ang = atanf(dx / dy);
            }
            if (dy < 0.0f) {
                ang += 3.141592f;
            }
            dy = ang + f;
            el.x2C = -70.0f + dist * sinf(dy);
            el.x30 = 276.0f + dist * cosf(dy);
        }
        Ui_DrawList((void *)(&el), (void *)((void *)(base + list->e[i].idx * 8)),
                (void *)(MenuProc_DrawStatValue),
                Menu_CalcStatBar(el.x4, (void *)a0, (void *)a1, (void *)a2, (void *)a3));
    }
}

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */
static inline u32 get(u16 *p, s32 i) {
    return p ? p[i] : 0;
}

static inline u32 mk(u32 lo, u32 hi) {
    return (u16)lo | ((u16)hi << 16);
}

u32 Menu_CalcStatBar(s32 a0, u16 *a1, u16 *a2, u16 *a3, u16 *t0) {
    u32 t;
    u16 lo, hi;

    switch (a0) {
    case 3001:
        return mk(get(a1, 0), get(a3, 0));
    case 3002:
        return mk(get(a1, 1), get(a3, 1));
    case 3003:
        return mk(get(a1, 2), get(a3, 2));
    case 3004:
        return mk(get(a1, 3), get(a3, 3));
    case 3005:
        return mk(get(a1, 4), get(a3, 4));
    case 3006:
        return mk(get(a1, 5), get(a3, 5));
    case 3007:
        return mk(get(a1, 6), get(a3, 6));
    case 3008:
        return mk(get(a1, 7), get(a3, 7));
    case 3011:
        return mk(get(a2, 0), get(t0, 0));
    case 3012:
        return mk(get(a2, 1), get(t0, 1));
    case 3013:
        return mk(get(a2, 2), get(t0, 2));
    case 3014:
        return mk(get(a2, 3), get(t0, 3));
    case 3015:
        return mk(get(a2, 4), get(t0, 4));
    case 3016:
        return mk(get(a2, 5), get(t0, 5));
    case 3009:
    case 3010:
    default:
        return 0;
    }
}

static inline void draw_Menu_DrawStatRing(f32 x, f32 y, s8 *str, Word1b col, f32 sc) {
    T_Menu_DrawStatRing t;

    if (str == 0) {
        return;
    }
    TextParam_Init(&t, str, strlen(str));
    t.x8.a = 0;
    t.x24 = 1.0f;
    t.x20 = sc;
    t.x14 = 4096.0f;
    t.x0 = x;
    t.x4 = y;
    Text_Render(&t, *(Color *)&col);
}

void MenuProc_DrawStatValue(Rec40k *o, s32 id, u32 mode, u32 p) {
    Float6 buf;
    Word1b col;
    s32 lo;
    s32 hi;
    s32 idx;
    s32 *cnt;

    buf = ui_gauge_data_001F2630.v;
    lo = (s16)(p & 0xFFFF);
    hi = (s16)((p >> 16) & 0xFFFF);
    idx = id - 0xBB9;
    if (mode < 100) {
        Float6 b2;

        b2 = ui_gauge_data_001F2650.v;
        b2.x = o->x30;
        b2.y = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, o->x2C, &b2, mode);
        return;
    }
    switch (mode) {
    case 100: {
        Float6 b3;
        Rec30d *r;

        b3 = ui_gauge_data_001F2670.v;
        r = &((G *)MenuLayout_GetSub(0))->x54[id - 0xBB9];
        col.w = (0x30808080);
        b3.x = o->x38;
        b3.y = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &col, &b3, mode);
        break;
    }
    case 101: {
        Rec30d *r;

        r = &((G *)MenuLayout_GetSub(0))->x5C[id - 0xBB9];
        col.w = 0x30808080;
        buf.m[0] = 1.1f;
        buf.m[3] = 1.0f;
        buf.x = o->x38 - 5.0f;
        buf.y = o->x3C - 4.0f;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &col, &buf, mode);
        break;
    }
    case 102: {
        s32 v = (s16)lo;

        if (v != ui_gauge_bss_0048CF40[idx]) {
            ui_gauge_bss_0048CFC0[idx] = 0;
            ui_gauge_bss_0048CF40[idx] = v;
        }
        if (ui_gauge_bss_0048CFC0[idx] < 0x80) {
            ui_gauge_bss_0048CFC0[idx] += 0x10;
        }
        col.w = 0x80808080;
        col.c.a = ui_gauge_bss_0048CFC0[idx];
        if (v >= 0) {
            sprintf(ui_gauge_bss_0048CE40, ("%3d"), v);
        } else {
            sprintf(ui_gauge_bss_0048CE40, ("---"), v);
        }
        draw_Menu_DrawStatRing(o->x38, o->x3C, ui_gauge_bss_0048CE40, col, 0.9f);
        break;
    }
    case 103: {
        s32 v = (s16)hi;

        if (v != ui_gauge_bss_0048CF80[idx]) {
            ui_gauge_bss_0048D000[idx] = 0;
            ui_gauge_bss_0048CF80[idx] = v;
        }
        cnt = &ui_gauge_bss_0048D000[idx];
        if (*cnt < 0x80) {
            *cnt += 0x10;
        }
        if (v < 0) {
            col.w = 0x80404080;
            sprintf(ui_gauge_bss_0048CE40, ("%d"), v);
        } else if (v > 0) {
            col.w = 0x80804040;
            sprintf(ui_gauge_bss_0048CE40, ("+%d"), v);
        } else {
            col.w = 0x80808080;
            sprintf(ui_gauge_bss_0048CE40, (" "), v);
        }
        col.c.a = *cnt;
        draw_Menu_DrawStatRing(o->x38, o->x3C, ui_gauge_bss_0048CE40, col, 0.8f);
        break;
    }
    }
}

/* .bss */
O_Ui_LoadItemImageSmall *ui_gauge_bss_0048D110[0xc];
s32 ui_gauge_bss_0048D100[0x4];
s32 ui_gauge_bss_0048D0F0[0x4];
s32 ui_gauge_bss_0048D0E0[0x4];
f32 ui_gauge_bss_0048D0D0[0x4];
s8 ui_gauge_bss_0048D0A0[0x30];
Rec40i ui_gauge_bss_0048D060;
f32 ui_gauge_bss_0048D040[0x8];
s32 ui_gauge_bss_0048D000[0x10];
s32 ui_gauge_bss_0048CFC0[0x10];
s32 ui_gauge_bss_0048CF80[0x10];
s32 ui_gauge_bss_0048CF40[0x10];
char ui_gauge_bss_0048CE40[0x100];
u8 ui_gauge_bss_0048C4B0[0x990];
u8 ui_gauge_bss_004884B0[0x4000];
u8 ui_gauge_bss_004880B0[0x400];
s8 ui_gauge_bss_004870B0[0x1000];
u8 ui_gauge_bss_004869D0[0x6e0];
u8 ui_gauge_bss_004869B0[0x20];
s32 ui_gauge_bss_004869A0[0x4];
u8 ui_gauge_bss_00486990[0x10];
/* .data */
U_GaugeFrame ui_gauge_data_001F2770 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

/* .rodata */
