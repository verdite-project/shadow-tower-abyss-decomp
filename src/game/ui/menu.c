#include "m2c.h"
#include "game/core.h"
#include "game/data.h"
#include "game/gfx.h"
#include "game/save.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "game/player.h"
#include "sdk/math.h"

typedef struct {
    s32 n;
    u8 *p;
} Word1c;

typedef struct {
    char pad[0x40];
    char sub[0x210];
} E_MenuLayout_GetSub;

typedef struct {
    s32 pad0;
    s32 a0;
    u8 pad8[0x28];
} Item;

typedef struct {
    u32 n;
    Item *items;
} Grp;

typedef struct {
    u32 n;
    Rec40f *e;
} List;

typedef struct {
    Word1c *x[16];
    Word1c e[64];
    u8 **a;
    s32 pad;
    u32 n;
} Tbl;

typedef struct {
    s32 f0;
    s32 f4;
    u64 f8;
    u8 pad[0x28];
} E_MenuLayout_BindTextures;

typedef struct {
    u32 n;
    E_MenuLayout_BindTextures *e;
} T;

typedef struct {
    u32 idx;
    u8 pad[0x3C];
} I;

typedef struct {
    u32 n;
    I *i;
} A;

typedef struct {
    u8 pad[0x14];
    Rec1e x14;
} Arg;

extern u32 D_004A01D8[];
extern s32 D_004A01DC[];
extern u32 D_0049FF88[];
extern u32 D_0049FD38[];
extern s32 D_004A08C4[];
extern s32 D_0049FD3C[];
extern s32 D_0049FF8C[];
extern s32 D_004A08CC[];
extern u32 D_0049FAE8[];
extern s32 D_0049FAEC[];
extern u32 D_004A0428[];
extern s32 D_004A042C[];
extern u32 D_004A0678[];
extern s32 D_004A067C[];
extern s32 menu_data_001F27B0[];
extern s32 menu_data_001F27C0[];
extern Rec1d D_004A0B34[];
extern u8 D_004A0B2A[];
extern s8 menu_bss_004A0B2C[];
extern s32 D_004A0AE8[];
extern s32 D_004A0AEC[];

extern void (*menu_data_001F2930[])(void *);

extern u8 D_004A0B2B[];
extern u8 menu_bss_004A0B28[];
extern s8 D_004A0B2F[];
extern s8 D_004A0B29[];
extern s8 D_004A0B2E[];
extern volatile u32 menu_bss_004A0B0C[];
extern s32 menu_bss_00497B60[0x8];
extern f32 menu_bss_004A0B14[];
extern f32 menu_bss_004A0B18[];
extern f32 menu_bss_004A0B1C[];
extern s32 menu_bss_004A0B24[];
extern f32 menu_data_001F29E0[4];
extern f32 menu_data_001F29E4[];
extern f32 menu_data_001F29E8[];
extern f32 menu_data_001F29EC[];
extern u16 menu_bss_00317230[];
extern u16 D_0031723A[];

s32 MenuLayout_BindTextures(A *a, T *t, s32 k);
void Menu_Update(void);
void Menu_SetParam(s32 arg0);
void Menu_HandleEvent(s32 *a0);
void Menu_DrawSlider(s32 arg0, f32 *arg1, f32 min, f32 max, f32 step);
void Pause_Update(Arg *arg0);
void Menu_UpdateFades(void);
void Menu_WaitLoad(s32 *arg0);
void Pool_Free(void *, void *);
s16 Tex_Release(void *);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);
void *Tex_Find(u64, s32 **);
void Ui_DrawSpriteRotated(f32, s32, void *, void *, void *, s32);
void Menu_SaveOptions(void);
void Menu_RestoreOptions(void);

/* .bss from 0x00497B80, defined from the top down (CodeWarrior writes
   uninitialised objects in reverse order) */
/* .bss */
s32 menu_bss_004A0B30[0x8];
s8 menu_bss_004A0B20[0x10];
f32 menu_bss_004A0B10[0x4];
s16 D_004A0AF0[0x10];
s32 D_004A0AE0[0x4]; /* also D_004A0AE8, D_004A0AEC */
u8 D_004A0950[0x190];
u8 D_004A0900[0x50];
u8 D_004A06C0[0x240];
s32 D_004A0680[0x10];
s32 D_004A0470[0x84];
s32 D_004A0430[0x10];
s32 D_004A0220[0x84];
s32 D_004A01E0[0x10];
u8 D_0049FFD0[0x210];
s32 D_0049FF90[0x10];
u8 D_0049FD80[0x210];
s32 D_0049FD40[0x10];
u8 D_0049FB30[0x210];
s32 D_0049FAF0[0x10];
s32 D_0049F8E0[0x84];
/* 0x0049F8E0..0x004A06C0 is six 0x250-byte records, likely one
   struct { u8 buf[0x204]; s32 a; u32 b; s32 c; s32 d[0x10]; } [6]
   (buf at +0, a/b/c at +0x204, d at +0x210); the code still names each
   field of each record, so the objects stay separate until it is
   rewritten to index the records. */
u8 D_0049F8A0[0x40];
s32 D_00497C80[0x1f08];
s32 D_00497B80[0x40];
/* .bss */
s32 menu_bss_00497B60[0x8];
s32 menu_sbss_002020DC;
f32 menu_sbss_002020D8;
f32 hud_draw_sbss_002020D4;

extern u32 D_004A08C8[];
extern s32 D_004A0674[];
extern s32 D_004A0424[];
extern s32 D_004A01D4[];
extern s32 D_0049FF84[];
extern s32 D_0049FD34[];
extern s32 D_0049FAE4[];

void Menu_ResetTimers(void) {
    menu_bss_004A0B0C[0] = 60;
    hud_draw_sbss_002020D4 += 60.0f / menu_bss_004A0B0C[0];
    Menu_Update();
}

s32 *Save_GetSlotInfo(void) {
    return &menu_sbss_002020E8;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

s32 *Menu_GetStateBuf(s32 arg0) {
    if (arg0 != 0) {
        return D_00497B80;
    }
    return D_00497C80;
}

void *MenuLayout_GetSub(s32 i) {
    return ((E_MenuLayout_GetSub *)D_0049F8A0)[i].sub;
}

E_MenuLayout_Get *MenuLayout_Get(s32 i) {
    return &((E_MenuLayout_Get *)D_0049F8A0)[i];
}

void Menu_FreeSystemRes(void) {
    List **pl;
    Grp *grps;
    u32 i;
    List *l;
    u32 j;
    u32 k;
    Grp *g;

    i = 0;
    if (i < D_004A01D8[0]) {
        pl = D_0049F8A0;
        grps = D_0049FFD0;
        do {
            l = pl[0x1BC];
            if (l != NULL) {
                for (j = 0; j < l->n; j++) {
                    g = &grps[l->e[j].idx];
                    for (k = 0; k < g->n; k++) {
                        if (g->items[k].a0 != 0) {
                            Tex_Release((void *)(g->items[k].a0));
                        }
                    }
                }
            }
            i++;
            pl++;
        } while (i < D_004A01D8[0]);
    }
    Pool_Free((void *)(menu_sbss_002020DC), (void *)(D_004A01D4[0]));
}

void Menu_LoadSystemRes(void) {
    u32 i;
    s32 *pl;
    s32 *g;
    s32 a;
    s32 b;

    a = 0;
    b = 0;
    Arc_LoadFile((s32)(0x45E87010), (s8 *)(menu_sbss_002020DC), (s8 ***)(&a), (u32 *)(&b));
    i = 0;
    if (i < D_004A01D8[0]) {
        pl = D_0049F8A0;
        g = D_0049FFD0;
        do {
            MenuLayout_BindTextures((void *)pl[0x1BC], g, a);
            i++;
            pl++;
        } while (i < D_004A01D8[0]);
    }
    D_004A01D4[0] = a;
    D_004A01DC[0] = b;
}

void Menu_FreeRes(void) {
    {
        List **pl;
        Grp *grps;
        u32 i;
        List *l;
        u32 j;
        u32 k;
        Grp *g;

        i = 0;
        if (i < D_0049FF88[0]) {
            pl = D_0049F8A0;
            grps = D_0049FD80;
            do {
                l = pl[0x128];
                if (l != NULL) {
                    for (j = 0; j < l->n; j++) {
                        g = &grps[l->e[j].idx];
                        for (k = 0; k < g->n; k++) {
                            if (g->items[k].a0 != 0) {
                                Tex_Release((void *)(g->items[k].a0));
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < D_0049FF88[0]);
        }
    }
    Pool_Free((void *)(menu_sbss_002020DC), (void *)(D_0049FF84[0]));
    {
        List **pl;
        Grp *grps;
        u32 i;
        List *l;
        u32 j;
        u32 k;
        Grp *g;

        i = 0;
        if (i < D_0049FD38[0]) {
            pl = D_0049F8A0;
            grps = D_0049FB30;
            do {
                l = pl[0x94];
                if (l != NULL) {
                    for (j = 0; j < l->n; j++) {
                        g = &grps[l->e[j].idx];
                        for (k = 0; k < g->n; k++) {
                            if (g->items[k].a0 != 0) {
                                Tex_Release((void *)(g->items[k].a0));
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < D_0049FD38[0]);
        }
    }
    Pool_Free((void *)(menu_sbss_002020DC), (void *)(D_0049FD34[0]));
    {
        List **pl;
        Grp *grps;
        u32 i;
        List *l;
        u32 j;
        u32 k;
        Grp *g;

        i = 0;
        if (i < D_004A08C8[0]) {
            pl = D_0049F8A0;
            grps = D_004A06C0;
            do {
                l = pl[0x378];
                if (l != NULL) {
                    for (j = 0; j < l->n; j++) {
                        g = &grps[l->e[j].idx];
                        for (k = 0; k < g->n; k++) {
                            if (g->items[k].a0 != 0) {
                                Tex_Release((void *)(g->items[k].a0));
                            }
                        }
                    }
                }
                i++;
                pl++;
            } while (i < D_004A08C8[0]);
        }
    }
    Pool_Free((void *)(menu_sbss_002020DC), (void *)(D_004A08C4[0]));
}

void Menu_LoadTitleRes(void) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    u32 i;
    s32 *p;
    s32 *q;

    a = 0;
    b = 0;
    Arc_LoadFile(
            (s32)(0x0EBC6141), (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&a), (u32 *)(&b));
    i = 0;
    if (i < D_0049FF88[0]) {
        p = D_0049F8A0;
        q = D_0049FD80;
        do {
            MenuLayout_BindTextures((void *)p[0x128], q, a);
            i++;
            p++;
        } while (i < D_0049FF88[0]);
    }
    c = 0;
    d = 0;
    D_0049FF84[0] = a;
    D_0049FF8C[0] = b;
    Arc_LoadFile(0xF732041D, (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&c), (u32 *)(&d));
    i = 0;
    if (i < D_0049FD38[0]) {
        p = D_0049F8A0;
        q = D_0049FB30;
        do {
            MenuLayout_BindTextures((void *)p[0x94], q, c);
            i++;
            p++;
        } while (i < D_0049FD38[0]);
    }
    e = 0;
    f = 0;
    D_0049FD34[0] = c;
    D_0049FD3C[0] = d;
    Arc_LoadFile(0x90BC19D0, (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&e), (u32 *)(&f));
    i = 0;
    if (i < D_004A08C8[0]) {
        p = D_0049F8A0;
        q = D_004A06C0;
        do {
            MenuLayout_BindTextures((void *)p[0x378], q, e);
            i++;
            p++;
        } while (i < D_004A08C8[0]);
    }
    D_004A08C4[0] = e;
    D_004A08CC[0] = f;
}

static inline u8 *hdr2(Tbl *t, u32 j, u8 *p) {
    u8 *q;

    t->x[j] = (Word1c *)p;
    q = p + 0x10;
    t->x[j]->p = q;
    return q + t->x[j]->n * 0x40;
}

void Menu_LoadLayout(Tbl *t, u64 key) {
    s32 b;
    u8 **a;
    u32 i;
    u32 n;
    u8 *p;
    u32 j;
    u32 m;

    b = 0;
    a = 0;
    Arc_LoadFile((s32)key, (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&a), (u32 *)(&b));
    p = *a;
    n = *(u32 *)p;
    p += 0x10;
    for (i = 0; i < n; i++) {
        t->e[i].n = *(s32 *)p;
        t->e[i].p = p + 0x10;
        p += t->e[i].n * 0x30 + 0x10;
    }
    m = *(u32 *)p;
    p += 0x10;
    for (j = 0; j < m; j++) {
        p = hdr2(t, j, p);
    }
    t->n = m;
    t->a = a;
}

void Menu_LoadGameRes(s32 *arg0) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    u32 i;
    s32 *p;
    s32 *r;
    s32 *q;
    u32 j;

    (*(s32 **)&menu_sbss_002020DC) = arg0;
    Menu_LoadLayout(D_0049F8A0, 0x13BCC6E4);
    a = 0;
    b = 0;
    Arc_LoadFile(
            (s32)(0x13BD5472), (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&a), (u32 *)(&b));
    i = 0;
    if (i < D_0049FAE8[0]) {
        p = D_0049F8A0;
        do {
            MenuLayout_BindTextures((void *)p[0], D_0049F8E0, a);
            i++;
            p++;
        } while (i < D_0049FAE8[0]);
    }
    D_0049FAE4[0] = a;
    D_0049FAEC[0] = b;
    Menu_LoadLayout(D_004A0430, 0x9D2D9756);
    c = 0;
    d = 0;
    Arc_LoadFile(0x9D2C05C0, (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&c), (u32 *)(&d));
    j = 0;
    if (j < D_004A0678[0]) {
        r = D_0049F8A0;
        q = D_004A0470;
        do {
            MenuLayout_BindTextures((void *)r[0x2E4], q, c);
            j++;
            r++;
        } while (j < D_004A0678[0]);
    }
    D_004A0674[0] = c;
    D_004A067C[0] = d;
    Menu_LoadLayout(D_004A01E0, 0x0178F67D);
    e = 0;
    f = 0;
    Arc_LoadFile(
            (s32)(0x017964EB), (s8 *)((s32)((s32 *)menu_sbss_002020DC)), (s8 ***)(&e), (u32 *)(&f));
    j = 0;
    if (j < D_004A0428[0]) {
        r = D_0049F8A0;
        q = D_004A0220;
        do {
            MenuLayout_BindTextures((void *)r[0x250], q, e);
            j++;
            r++;
        } while (j < D_004A0428[0]);
    }
    D_004A0424[0] = e;
    D_004A042C[0] = f;
    Menu_LoadLayout(D_0049FD40, 0x0EBDF3D7);
    Menu_LoadLayout(D_0049FAF0, 0xF733968B);
    Menu_LoadLayout(D_004A0680, 0x90BD8B46);
    Menu_LoadLayout(D_0049FF90, 0x45E9E286);
    Ui_SetGlobalFlag(((s32 *)menu_sbss_002020DC));
    Menu_SetParam((s32)((s32 *)menu_sbss_002020DC));
    Msg_SetParam(((s32 *)menu_sbss_002020DC));
    Ui_Nop();
    ImageLoader_SetFlag(((s32 *)menu_sbss_002020DC));
}

s32 MenuLayout_BindTextures(A *a, T *t, s32 k) {
    u32 i, j;

    if (a == 0) {
        return 1;
    }
    for (i = 0; i < a->n; i++) {
        T *tt = &t[a->i[i].idx];

        for (j = 0; j < tt->n; j++) {
            E_MenuLayout_BindTextures *e = (E_MenuLayout_BindTextures *)((u8 *)tt->e + j * 0x30);

            e->f4 = 0;
            if (e->f8 != -1 && e->f8 != 0) {
                if (k) {
                    e->f4 = (s32)Tex_Find(e->f8, (s32 **)(k));
                } else {
                    e->f4 = (s32)Tex_FindByHash(e->f8);
                }
            }
        }
    }
    return 0;
}

void MenuStack_Clear(void) {
    menu_sbss_002020E0 = 0;
}

s32 MenuStack_Pop(void) {
    menu_sbss_002020E0--;
    return menu_bss_00497B60[menu_sbss_002020E0];
}

void MenuStack_Push(s32 v) {
    menu_bss_00497B60[menu_sbss_002020E0] = v;
    menu_sbss_002020E0++;
}

void Camera_SetShake(void *arg0) {
    (*menu_bss_004A0B10) = M2C_FIELD(arg0, f32 *, 0);
    (*menu_bss_004A0B14) = M2C_FIELD(arg0, f32 *, 4);
    (*menu_bss_004A0B18) = M2C_FIELD(arg0, f32 *, 8);
    (*menu_bss_004A0B1C) = M2C_FIELD(arg0, f32 *, 0xC);
}

void Menu_Draw(void) {
    Byte4 s;

    GsPkt_SetLayer(5, 0);
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    Menu_DrawSlider(menu_sdata_00201CF0 != 0x12 && menu_sdata_00201CF0 != 0x28, &menu_sbss_0020210C,
            0.0f, 64.0f, 4.0f);
    Menu_DrawSlider(D_004A0B34[0].b4, &menu_sbss_00202114, 0.0f, 128.0f, 2.0f);
    if (menu_data_001F2930[menu_sdata_00201CF0] != NULL) {
        D_004A0AE8[0] = 0;
        D_004A0AEC[0] = 0;
        menu_data_001F2930[menu_sdata_00201CF0](menu_bss_004A0B20);
        Ui_BeginSprites();
    }
    Menu_UpdateFades();
    Menu_DrawHelpText(menu_sdata_00201CF0, menu_bss_004A0B2C[0]);
    Ui_BeginSprites();
    if (menu_data_001F2880[menu_sdata_00201CF0] != NULL) {
        D_004A0AE8[0] = 0;
        D_004A0AEC[0] = 0;
        menu_data_001F2880[menu_sdata_00201CF0](menu_bss_004A0B20);
        Ui_BeginSprites();
    }
    if (!D_004A0B34[0].b3) {
        Menu_DrawSlider(D_004A0B2A[0], &menu_sbss_00202110, 0.0f, 64.0f, 4.0f);
        if (D_004A0B2A[0]) {
            menu_data_001F2880[0](menu_bss_004A0B20);
            Menu_DrawBackground(0);
            Ui_BeginSprites();
        }
        Pause_Update(menu_bss_004A0B20);
        Menu_DrawBackground(0);
        Ui_BeginSprites();
        ScreenFx_DrawBars((Option_GetSoundMode() - 0x20) * 2 + 0x80);
        if (!(menu_bss_004A0B1C[0] <= 0.0f)) {
            s.b[0] = (s32)(menu_bss_004A0B10[0] / 2.0f);
            s.b[1] = (s32)(menu_bss_004A0B14[0] / 2.0f);
            s.b[2] = (s32)(menu_bss_004A0B18[0] / 2.0f);
            s.b[3] = (s32)(menu_bss_004A0B1C[0] / 2.0f);
            Ui_DrawSpriteRotated(0.0f, 0, menu_data_001F27B0, menu_data_001F27C0, &s, 0);
            Ui_BeginSprites();
        }
    } else {
        D_004A0B34[0].b3 = 0;
    }
    GsPkt_EndLayer();
}

void Menu_Update(void) {
    Menu_SaveOptions();
    Menu_WaitLoad((s32 *)menu_bss_004A0B20);
    switch (((s32 *)menu_bss_004A0B20)[0]) {
    case 0:
        menu_bss_004A0B24[0] = 0;
        break;
    case 31:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        break;
    }
    if (D_004A0B2B[0] == 0) {
        menu_data_001F27D0[menu_sdata_00201CF0]((s32 *)menu_bss_004A0B20);
    }
    if (D_004A0B2A[0] != 0) {
        menu_data_001F27D0[0]((s32 *)menu_bss_004A0B20);
    }
    menu_bss_004A0B24[0] = 0;
    Menu_HandleEvent((s32 *)menu_bss_004A0B20);
    Strm_Update();
    Menu_RestoreOptions();
}

void Menu_SetFlags(s32 arg0) {
    menu_sbss_002020F0 |= arg0;
}

s32 Menu_GetMode(void) {
    return (*menu_bss_004A0B28);
}

void Menu_SetSubMode(s32 arg0) {
    if (menu_sdata_00201CF0 == 0x12) {
        (*D_004A0B2F) = arg0;
    }
}

void Menu_Open(u8 arg0) {
    (*menu_bss_004A0B28) = arg0;
    (*D_004A0B29) = 0;
    (*((s32 *)menu_bss_004A0B20)) = 0x1F;
    (*D_004A0B2E) = 0x7F;
    (*D_004A0B2F) = 0;
    (*menu_bss_004A0B2C) = 0;
    (*((s32 *)D_004A0B34)) = 0;
    Ui_SetAlphaClamped(0x80);
    Hud_Reset((s32 *)menu_bss_004A0B20);
    GameOver_Reset((s32 *)menu_bss_004A0B20);
    ItemMenu_Reset((s32 *)menu_bss_004A0B20);
    Equip_Reset((s32 *)menu_bss_004A0B20);
    Msg_Close();
    (*menu_bss_004A0B10) = 0;
    (*menu_bss_004A0B14) = 0;
    (*menu_bss_004A0B18) = 0;
    (*menu_bss_004A0B1C) = 0;
}

void Menu_SetParam(s32 arg0) {
    (*menu_bss_004A0B30) = arg0;
}

/* .bss, from the top down (CodeWarrior writes it in reverse) */

void Menu_HandleEvent(s32 *a0) {
    switch (*a0) {
    case 0:
        *a0 = 0x16;
        break;
    case 0x19:
        if (menu_sdata_00201CF4 != *a0) {
            D_004A0AE0[0] = 0;
            D_004A0AF0[0] = 3;
            menu_sbss_002020D8 = hud_draw_sbss_002020D4;
        }
        *a0 = 0x1B;
        break;
    case 0x1A:
        *a0 = 0x1C;
        break;
    case 0x1B:
        if (!(menu_sbss_00202108 <= 5.0f)) {
            menu_sbss_00202108 = 0.0f;
            *a0 = 0;
        } else {
            menu_sbss_00202108 += 1.0f;
        }
        break;
    case 0x1C:
        if (!(menu_sbss_00202108 <= 12.0f)) {
            menu_sbss_00202108 = 0.0f;
            *a0 = 0x1E;
        } else {
            menu_sbss_00202108 += 1.0f;
        }
        break;
    case 0x1E:
        *a0 = 0x1F;
        break;
    case 0x21:
        menu_sbss_002020D8 = hud_draw_sbss_002020D4;
        *a0 = 0x16;
        break;
    case 0x20:
        break;
    }
    menu_sdata_00201CF4 = *a0;
}

void Menu_DrawSlider(s32 arg0, f32 *arg1, f32 min, f32 max, f32 step) {
    f32 v = *arg1;
    Byte4 s = { 0 };

    if (arg0 != 0) {
        v += step;
        if (v > max) {
            v = max;
        }
    } else {
        v -= step;
        if (v < min) {
            v = min;
        }
    }
    s.b[3] = (s32)v;
    *arg1 = v;
    if (s.b[3] > 0) {
        Ui_DrawSpriteRotated(0.0f, 0, menu_data_001F27B0, menu_data_001F27C0, &s, 0);
        Ui_BeginSprites();
    }
}

void Pause_Update(Arg *arg0) {
    Byte4 s = { 0 };

    if (arg0->x14.b2) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Save_ParseOptions((s32)Menu_GetStateBuf(1));
            Save_ParseOptionsB((s32)Menu_GetStateBuf(0));
            Game_RequestMode12A();
            Strm_Stop();
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            D_004A0B34[0].b2 = 0;
        }
    } else if (D_004A0B34[0].b0) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(0);
            Save_InitOptions();
            Strm_Stop();
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            D_004A0B34[0].b0 = 0;
        }
    } else if (D_004A0B34[0].b1) {
        menu_sbss_00202104 += 4.0f;
        if (menu_sbss_00202104 > 128.0f) {
            MenuStack_Clear();
            Game_RequestExit(1);
            menu_data_001F29EC[0] = -2.89f;
            menu_data_001F29E8[0] = -2.89f;
            menu_data_001F29E4[0] = -2.89f;
            menu_data_001F29E0[0] = -2.89f;
            D_004A0B34[0].b0 = 0;
        }
    } else {
        menu_sbss_00202104 -= 4.0f;
        if (menu_sbss_00202104 < 0.0f) {
            menu_sbss_00202104 = 0.0f;
        }
    }
    s.b[3] = (s32)menu_sbss_00202104;
    if (s.b[3] > 0) {
        Ui_DrawSpriteRotated(0.0f, 0, menu_data_001F27B0, menu_data_001F27C0, &s, 0);
        Ui_BeginSprites();
    }
}

void Menu_UpdateFades(void) {
    s32 bit;
    f32 *p;

    bit = 1;
    p = menu_data_001F29E0;
    do {
        if (menu_sbss_002020F0 & bit) {
            *p = Approachf(*p, -0.01f, 3.5f);
        } else {
            *p = Approachf(*p, -2.89f, 3.5f);
        }
        bit += bit;
        p++;
    } while (bit < 0x10);
    if (!(fabsf(menu_data_001F29E0[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListB(0.7f + menu_data_001F29E0[0]);
    }
    if (!(fabsf(menu_data_001F29E4[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListA(-menu_data_001F29E4[0]);
    }
    if (!(fabsf(menu_data_001F29E8[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListD(menu_data_001F29E8[0]);
    }
    if (!(fabsf(menu_data_001F29EC[0] - -2.89f) <= 0.005f)) {
        Menu_FadeListC(-menu_data_001F29EC[0]);
    }
    menu_sbss_002020F0 = 0;
}

void Menu_WaitLoad(s32 *arg0) {
    s64 v;

    if (arg0[0] == 0x1F) {
        if (Ui_IsImageLoading() != 0) {
            return;
        }
        arg0[0] = 0x19;
        menu_sdata_00201CF0 = ((u8 *)arg0)[8];
    }
    arg0[1] = D_0031723A[0] | map_command_bss_00317238[0];
    v = 0;
    if (player_bss_00317244[0] < -0.9f && !(menu_bss_00317230[0] & 0x80)) {
        v |= 0x80;
    }
    if (!(player_bss_00317244[0] <= 0.9f) && !(menu_bss_00317230[0] & 0x20)) {
        v |= 0x20;
    }
    if (player_bss_00317248[0] < -0.9f && !(menu_bss_00317230[0] & 0x10)) {
        v |= 0x10;
    }
    if (!(player_bss_00317248[0] <= 0.9f) && !(menu_bss_00317230[0] & 0x40)) {
        v |= 0x40;
    }
    if (v != 0) {
        if (menu_sbss_002020F8 == v) {
            menu_sbss_00202100++;
        } else {
            menu_sbss_002020F8 = v;
            menu_sbss_00202100 = 0;
        }
        if (menu_sbss_00202100 != 0) {
            if (menu_sbss_00202100 > 0xC) {
                goto f;
            }
        } else {
f:
            if (menu_sbss_00202100 % 4 == 0) {
                arg0[1] |= (s32)v;
            }
        }
    } else {
        menu_sbss_002020F8 = v;
    }
}

/* .data */
void (*menu_data_001F2930[0x2c])(void *) = { 0, 0, 0, 0, 0, (void *)Credits_DrawBg,
    (void *)Credits_DrawBg, 0, 0, (void *)Option_DrawFrame, 0, (void *)Option_DrawFrame, 0,
    (void *)Option_DrawFrame, 0, 0, 0, (void *)Hud_DrawMain, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

f32 menu_data_001F29E0[4] = { -2.89f, -2.89f, -2.89f, -2.89f };
s32 menu_sdata_00201CF0 = -1;
s32 menu_sdata_00201CF4 = -1;
