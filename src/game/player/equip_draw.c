#include "m2c.h"
#include "game/data.h"
#include "game/item.h"
#include "game/player.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"

extern u8 equip_draw_bss_00496B60[0x1000];
extern u8 equip_draw_bss_00495B60[0x1000];

InventoryEntry *Inventory_GetEntry(s16);

typedef union {
    s32 w;
    Flags8 f;
} FW;

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9[3];
    u8 xC;
    u8 xD;
    u8 xE;
} S;

typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
} P;

typedef struct {
    s16 v[10];
} Ids;

typedef struct {
    u8 pad[0x14];
    f32 x14;
} A;

typedef struct {
    u8 pad[8];
    f32 x8;
} B;

extern Qword2 equip_draw_data_001F3040;
extern FW equip_draw_bss_004A28D0[];
extern s32 equip_draw_bss_004A28C4[];
extern s32 equip_draw_bss_004A28C8[];
extern f32 equip_draw_bss_004A28CC[];

void Equip_DrawStatus(Byte9 *o, f32 f);
void Equip_Update(S *a0);
void Equip_BuildList(s32 arg0);
void Player_CalcStats(s32 a0, s32 a1, u32 *a2, u32 *a3, u32 *t0, s32 t1, s32 t2, s32 t3);
void EquipProc_Pos(s32 i, A *a, B *b);
void *PlayerData_Get(void);
void Menu_DrawStatRing(f32, Half8 *, Half8 *, Half8 *, Half8 *);
void Menu_DrawRingD(f32, s8 *);
void Menu_DrawRingE(f32, s8 *);
void Menu_DrawFrame(f32, s32, s32, s32);
s16 Equip_GetSlotItem(s32);
s32 UiAnim_SetTarget(f32, s32, s32);
void Ui_LoadItemImage(s32 *);
void Ui_LoadItemImageSmall(s32, s32);
void Player_RecalcStats(s32);
void Snd_PlaySe(s32, u8);
void *Inventory_GetSlot(s16);
void Player_CalcStatsFor(s32, s32, s32, s32, Ids *, Byte4 *, s32);

FW equip_draw_bss_004A28D0[0x10 / sizeof(FW)];
s32 equip_draw_bss_004A28C0[0x4];

u8 equip_draw_bss_004A1A50[0xe70] __attribute__((aligned(4)));
unsigned char item_menu_draw_bss_004A1A4C[0x4] __attribute__((section(".bss")));

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_004A18C0[0x63];
f32 equip_draw_sbss_002021BC;
f32 equip_draw_sbss_002021B8;
s32 equip_draw_sbss_002021B4;
s32 equip_draw_sbss_002021B0;
s32 equip_draw_sbss_002021AC;

void Equip_Draw(u8 *arg0) {
    Menu_SetFlags(-1);
    if (arg0[8] == 0x16) {
        equip_draw_sdata_00201D5C = Approachf(equip_draw_sdata_00201D5C, -0.02f, 3.5f);
    } else {
        equip_draw_sdata_00201D5C = Approachf(equip_draw_sdata_00201D5C, -2.99f, 3.5f);
    }
    if (!equip_draw_bss_004A28D0[0].f.f.b3) {
        UiAnim_UpdateAll();
    }
    if (!(equip_draw_sdata_00201D5C <= -2.99f)) {
        Equip_DrawStatus(arg0, equip_draw_sdata_00201D5C);
    }
}

void Equip_DrawStatus(Byte9 *o, f32 f) {
    s32 eC;
    s32 e8;
    s32 e4;
    s32 e0;
    s32 dC;
    Half8 c0;
    Half8 b0;
    Half8 a0;
    Half8 x90;
    Half8 x80;
    Half8 x70;
    s8 *s3;
    s8 *s2;
    s8 *s1;
    s32 id;
    s32 i;

    s3 = PlayerData_Get();
    s2 = PlayerData_Get();
    s1 = (s8 *)Player_GetBodyState();
    id = equip_draw_sdata_00201D4C[equip_draw_bss_004A28C0[0]];
    if (equip_draw_sbss_002021B4 <= 0) {
        id = -1;
    }
    if (o->x8 == 0x16) {
        if (equip_draw_bss_004A28D0[0].f.f.b3) {
            equip_draw_sdata_00201D54 = Approachf(equip_draw_sdata_00201D54, -0.02f, 3.5f);
            equip_draw_sdata_00201D58 = Approachf(equip_draw_sdata_00201D58, -2.99f, 3.5f);
        } else {
            equip_draw_sdata_00201D54 = Approachf(equip_draw_sdata_00201D54, -2.99f, 3.5f);
            equip_draw_sdata_00201D58 = Approachf(equip_draw_sdata_00201D58, -0.02f, 3.5f);
        }
    } else {
        equip_draw_sdata_00201D54 -= (equip_draw_sdata_00201D54 - -2.99f) / 3.5f;
        equip_draw_sdata_00201D58 -= (equip_draw_sdata_00201D58 - -2.99f) / 3.5f;
    }
    ShopMenu_DrawRingA(id, -1, equip_draw_sdata_00201D54);
    Menu_DrawItemDesc(equip_draw_bss_004A28D0[0].f.f.b3, id);
    Menu_DrawRingC(equip_draw_sdata_00201D48, -equip_draw_sdata_00201D58 / 2.0f);
    Menu_DrawRingA(id, equip_draw_sdata_00201D58);
    Menu_DrawRingB(s3 + 0x80, -equip_draw_sdata_00201D58 / 2.0f);
    if (equip_draw_bss_004A28D0[0].f.f.b2) {
        Equip_CalcStatBars(&a0, &x90, &x80, &x70, id);
        Menu_DrawStatRing(f, &a0, &x90, &x80, &x70);
        Menu_SetOffset(0, 0);
    } else {
        if (Player_Exists()) {
            Player_CalcStats((s32)&c0, (s32)&b0, &eC, &e8, &e4, -1, -1, 0);
        }
        if (equip_draw_sbss_002021B4 <= 0) {
            Player_CalcStats((s32)&x80, (s32)&x70, &eC, &e0, &dC, -1, -1, 0);
        } else {
            Player_CalcStats((s32)&x80, (s32)&x70, &eC, &e0, &dC, equip_draw_sdata_00201D48, id, 0);
        }
        for (i = 0; i < 8; i++) {
            x80.v[7 - i] -= c0.v[7 - i];
            x70.v[7 - i] -= b0.v[7 - i];
        }
        if (id == Equip_GetSlotItem(equip_draw_sdata_00201D48)) {
            Menu_SetOffset(0, 0);
            Menu_DrawStatRing(f, &c0, &b0, 0, 0);
        } else {
            Menu_SetOffset(e0 - e8, dC - e4);
            Menu_DrawStatRing(f, &c0, &b0, &x80, &x70);
        }
    }
    Menu_DrawRingD(f, s2);
    Menu_DrawRingE(f, s1);
    if (equip_draw_bss_004A28C4[0] == 1) {
        equip_draw_sbss_002021BC = 10.0f;
    }
    if (!(equip_draw_sbss_002021BC <= 0.0f)) {
        equip_draw_sbss_002021BC -= 1.0f;
        equip_draw_sbss_002021B8 = Approachf(equip_draw_sbss_002021B8, -2.99f, 3.5f);
    } else {
        equip_draw_sbss_002021B8 = Approachf(equip_draw_sbss_002021B8, -0.02f, 3.5f);
    }
    Menu_DrawFrame(
            f + equip_draw_sbss_002021B8, 1, equip_draw_sbss_002021B4, equip_draw_bss_004A28C0[0]);
    Menu_DrawItemFrame(f + equip_draw_sbss_002021B8, equip_draw_sdata_00201D48);
}

static inline void setup_Equip_Open(void) {
    Qword2 q;
    Rec1ca a;

    q = equip_draw_data_001F3040;
    a.fn = DbItem_Find;
    a.f = -3.0f;
    a.cb = EquipProc_Pos;
    a.a = 0;
    a.b = 0;
    a.p = (s32 *)((s32 **)equip_draw_sdata_00201D4C);
    a.n = equip_draw_sbss_002021B4;
    UiAnim_SetColor(equip_draw_sdata_00201D48, &q, &a);
    UiAnim_SetVisible(equip_draw_sdata_00201D48, 1, 1);
    equip_draw_sbss_002021AC = 2;
    UiAnim_SetTarget(equip_draw_bss_004A28C0[0], equip_draw_sdata_00201D48, 1);
}

void Equip_Open(s32 *arg0) {
    s32 *p;
    s32 i;

    p = ((s32 **)equip_draw_sdata_00201D4C)[equip_draw_bss_004A28C0[0]];
    if (equip_draw_bss_004A28CC[0] > 0.0f) {
        equip_draw_bss_004A28CC[0] -= 1.0f;
        equip_draw_bss_004A28D0[0].f.f.b1 = 0;
    } else {
        switch (equip_draw_bss_004A28C4[0]) {
        case 1:
            UiAnim_SetVisible(equip_draw_sdata_00201D48, 0, 1);
            equip_draw_bss_004A28C0[0] = 0;
            equip_draw_sdata_00201D48 = equip_draw_bss_004A28C8[0];
            Equip_BuildList(equip_draw_sdata_00201D48);
            setup_Equip_Open();
        }
        equip_draw_bss_004A28C4[0] = 0;
        equip_draw_bss_004A28C8[0] = 0;
        equip_draw_bss_004A28D0[0].f.f.b1 = 1;
    }
    Ui_LoadItemImage(p);
    for (i = 0; i < 10; i++) {
        Ui_LoadItemImageSmall(Equip_GetSlotItem(i), i);
    }
    switch (*arg0) {
    case 0x19:
        equip_draw_bss_004A28C0[0] = 0;
        equip_draw_bss_004A28D0[0].w = 0;
        Equip_BuildList(equip_draw_sdata_00201D48);
        Player_RecalcStats(3);
        for (i = 0; i < 10; i++) {
            Ui_LoadItemImageSmall(Equip_GetSlotItem(i), i);
        }
        setup_Equip_Open();
        Menu_ResetDescScroll();
        equip_draw_bss_004A28D0[0].f.f.b1 = 1;
        Equip_SelectBest(0);
        break;
    case 0x16:
        if (equip_draw_bss_004A28D0[0].f.f.b1) {
            Equip_Update(arg0);
        }
        break;
    }
}

static inline void setup_Equip_Update(void) {
    Qword2 q;
    Rec1ca a;

    q = equip_draw_data_001F3040;
    a.fn = DbItem_Find;
    a.f = -3.0f;
    a.cb = EquipProc_Pos;
    a.a = 0;
    a.b = 0;
    a.p = (s32 *)equip_draw_sdata_00201D4C;
    a.n = equip_draw_sbss_002021B4;
    UiAnim_SetColor(equip_draw_sdata_00201D48, &q, &a);
    UiAnim_SetVisible(equip_draw_sdata_00201D48, 1, 1);
    equip_draw_sbss_002021AC = 2;
    UiAnim_SetTarget(equip_draw_bss_004A28C0[0], equip_draw_sdata_00201D48, 1);
}

static inline void toggle(S *a0, s32 v) {
    UiAnim_SetVisible(equip_draw_sdata_00201D48, v, 1);
    if (equip_draw_bss_004A28D0[0].f.f.b3) {
        Qword2 q;
        Rec1ca a;

        q = equip_draw_data_001F3040;
        a.fn = DbItem_Find;
        a.f = -3.0f;
        a.cb = EquipProc_Pos;
        a.a = 0;
        a.b = 0;
        a.p = (s32 *)equip_draw_sdata_00201D4C;
        a.n = equip_draw_sbss_002021B4;
        UiAnim_SetColor(equip_draw_sdata_00201D48, &q, &a);
        UiAnim_SetVisible(equip_draw_sdata_00201D48, 1, 1);
        equip_draw_sbss_002021AC = 2;
        UiAnim_SetTarget(equip_draw_bss_004A28C0[0], equip_draw_sdata_00201D48, 1);
    }
    equip_draw_bss_004A28D0[0].f.f.b3 = !equip_draw_bss_004A28D0[0].f.f.b3;
    a0->xC = equip_draw_bss_004A28D0[0].f.f.b3;
    equip_draw_sbss_002021AC = 2;
    equip_draw_bss_004A28CC[0] = 15.0f;
    Snd_PlaySe(0x67, a0->xE);
}

void Equip_Update(S *a0) {
    s32 cur;
    s32 id;
    s32 flags;
    u8 t;

    cur = equip_draw_bss_004A28C0[0];
    id = (s32)equip_draw_sdata_00201D4C[cur];
    Ui_SetOffset(Equip_GetSlotItem(equip_draw_sdata_00201D48), -2);
    flags = a0->x4;
    if (flags & 0x10) {
        cur--;
        if (cur < 0) {
            cur = equip_draw_sbss_002021B4 - 1;
            if (cur < 0) {
                cur = 0;
            }
        }
        a0->x4 = 0;
    } else if (flags & 0x40) {
        cur++;
        if (!(cur < equip_draw_sbss_002021B4)) {
            cur = 0;
        }
        a0->x4 = 0;
    } else if (flags & 0x480) {
        UiAnim_SetVisible(equip_draw_sdata_00201D48, 0, 1);
        equip_draw_sbss_002021B0--;
        equip_draw_bss_004A28C4[0] = 1;
        equip_draw_bss_004A28C8[0] = ItemSort_GetEntry(0, &equip_draw_sbss_002021B0);
        equip_draw_sbss_002021AC = 2;
        Snd_PlaySe(0x66, a0->xE);
        Menu_ResetDescScroll();
        a0->x4 = 0;
        return;
    } else if (flags & 0x820) {
        UiAnim_SetVisible(equip_draw_sdata_00201D48, 0, 1);
        equip_draw_sbss_002021B0++;
        equip_draw_bss_004A28C4[0] = 1;
        equip_draw_bss_004A28C8[0] = ItemSort_GetEntry(0, &equip_draw_sbss_002021B0);
        equip_draw_sbss_002021AC = 2;
        Snd_PlaySe(0x66, a0->xE);
        Menu_ResetDescScroll();
        a0->x4 = 0;
        return;
    } else if (flags & 0x2000) {
        if (id > 0 && equip_draw_sbss_002021B4 > 0) {
            if (!Item_GetCategory(id)) {
                Equip_SetSlot(equip_draw_sdata_00201D48, (s16)id);
                Player_RefreshEquipModel(1);
                Snd_PlaySe(0x67, a0->xE);
            } else if (Inventory_GetEntry(id)->x0 > 0) {
                Equip_SetSlot(equip_draw_sdata_00201D48, (s16)id);
                Player_RefreshEquipModel(1);
                Snd_PlaySe(0x67, a0->xE);
            } else {
                Snd_PlaySe(0x6B, a0->xE);
            }
            Inventory_Recount();
            Player_RecalcStats(3);
        }
        a0->x4 = 0;
    } else if (flags & 0x1000) {
        toggle(a0, equip_draw_bss_004A28D0[0].f.f.b3);
        a0->x4 = 0;
    } else if (flags & 0x8000) {
        equip_draw_bss_004A28D0[0].f.f.b2 = !equip_draw_bss_004A28D0[0].f.f.b2;
        Snd_PlaySe(0x67, a0->xE);
        a0->x4 = 0;
    } else if (flags & 0x4000) {
        t = equip_draw_bss_004A28D0[0].f.f.b3;
        if (t) {
            toggle(a0, t);
            a0->x4 = 0;
        } else {
            a0->x8 = 0x14;
            a0->x4 = 0;
            a0->x0 = 0x1A;
            UiAnim_SetVisible(equip_draw_sdata_00201D48, 0, 1);
            Ui_SetOffset(-2, -2);
            Ui_SetOffsetA(0, 0);
            Snd_PlaySe(0x69, a0->xE);
            a0->x4 = 0;
        }
    }
    if (UiAnim_SetTarget(equip_draw_bss_004A28C0[0], equip_draw_sdata_00201D48, 0) ||
            equip_draw_bss_004A28D0[0].f.f.b3) {
        if (equip_draw_bss_004A28C0[0] != cur) {
            Snd_PlaySe(0x66, a0->xE);
        }
        equip_draw_bss_004A28C0[0] = cur;
        equip_draw_sbss_002021AC = 0;
    }
}

void Equip_SelectBest(s32 arg0) {
    s32 i;

    for (i = 99; i >= 0; i--) {
        D_004A18C0[i] = 0;
    }
    for (i = 100; i < 0x400; i++) {
        Item_GetTable();
        D_004A18C0[i] = 0;
        if (DbItem_Find(i) && Item_GetStatValue(i, arg0)) {
            D_004A18C0[i] = 1;
        }
    }
    Ui_SetOffsetA((s32)D_004A18C0, 0);
}

void Equip_BuildList(s32 arg0) {
    s32 i;
    ItemDefinition *base;
    P *p;
    ItemDefinition *e;
    s32 v;

    base = Item_GetTable();
    equip_draw_sbss_002021B4 = 0;
    memset(equip_draw_sdata_00201D4C, -1, 0x1000);
    for (i = 0; i < 0x400; i++) {
        p = (u8 *)Inventory_GetEntry(ItemSort_GetCount(i));
        if (!(p->x2 > 0)) {
            if (ItemMenu_IsUsable(ItemSort_GetCount(i)) == 0) {
                continue;
            }
            if (!(p->x3 > 0)) {
                continue;
            }
        }
        e = &base[ItemSort_GetCount(i)];
        if (arg0 < 2 && e->category != 2) {
            continue;
        }
        if (!(arg0 < 2) && arg0 < 9) {
            if (e->category != 1) {
                continue;
            }
            if (e->type != arg0 - 2) {
                continue;
            }
        }
        if (arg0 == 9) {
            if (e->category != 0) {
                continue;
            }
            if (ItemSort_GetCount(i) == 0) {
                continue;
            }
        }
        v = ItemSort_GetCount(i);
        equip_draw_sdata_00201D4C[equip_draw_sbss_002021B4] = v;
        if (v == Equip_GetSlotItem(arg0)) {
            equip_draw_bss_004A28C0[0] = equip_draw_sbss_002021B4;
        }
        equip_draw_sbss_002021B4++;
    }
}

void Equip_CalcStatBars(u16 *a0, u16 *a1, void *a2, Half8 *a3, s32 t0) {
    ItemDefinition *e = &Item_GetTable()[t0];

    memset(a1, 0, 0x10);
    memset(a0, 0, 0x10);
    memset(a3, 0, 0x10);
    memset(a2, 0, 0x10);
    if (t0 >= 0) {
        switch (Item_GetCategory(t0)) {
        case 1:
            a0[0] = e->armour.stat_bonus[0];
            a0[1] = e->armour.stat_bonus[1];
            a0[2] = e->armour.stat_bonus[2];
            a0[3] = e->armour.stat_bonus[3];
            a0[4] = e->armour.stat_bonus[4];
            a0[5] = e->armour.stat_bonus[5];
            a0[6] = e->armour.stat_bonus[6];
            a0[7] = e->armour.stat_bonus[7];
            a1[0] = e->armour_ex.defense[0];
            a1[1] = e->armour_ex.defense[1];
            a1[2] = e->armour_ex.defense[2];
            a1[3] = e->armour_ex.defense[3];
            a1[4] = e->armour_ex.defense[4];
            a1[5] = e->armour_ex.defense[5];
            break;
        case 2:
            a1[0] = e->weapon.attack[0];
            a1[1] = e->weapon.attack[1];
            a1[2] = e->weapon.attack[2];
            a1[3] = e->weapon.attack[3];
            a1[4] = e->weapon.attack[4];
            a1[5] = e->weapon.attack[5];
            break;
        }
    }
}

void Player_CalcStats(s32 a0, s32 a1, u32 *a2, u32 *a3, u32 *t0, s32 t1, s32 t2, s32 t3) {
    s8 *base;
    s32 i;
    Ids ids;
    Byte4 col[10];

    base = PlayerData_Get();
    ids = *(Ids *)(base + 0x80);
    memset(col, 0, 0x28);
    if (t1 >= 0) {
        Equip_Assign(&ids, t1, t2);
    }
    for (i = 0; i < 10; i++) {
        if (ids.v[i] != -1) {
            col[i] = *(Byte4 *)(base + 0xA0 + ids.v[i] * 4);
            if (i == t1 && t3 != 0) {
                col[i].b[0] = *(u8 *)Inventory_GetSlot(ids.v[i]);
            }
        }
    }
    Player_CalcStatsFor(a0, 0, a1, 0, &ids, col, 3);
    *a2 = Stats_CalcWeight();
    *a3 = Stats_CalcMaxHp(a0);
    *t0 = Stats_CalcMaxMp(a0);
}

void EquipProc_Pos(s32 i, A *a, B *b) {
    s32 t;

    UiAnim_Get(equip_draw_sdata_00201D48, &t);
    switch (equip_draw_sbss_002021AC) {
    case 0:
        a->x14 = b->x8 - (f32)i;
        break;
    case 2:
        if (i >= equip_draw_bss_004A28C0[0] - 3 && i <= equip_draw_bss_004A28C0[0] + 3) {
            a->x14 = equip_draw_sdata_00201D50[i] = b->x8 - (f32)i;
        } else {
            a->x14 = equip_draw_sdata_00201D50[i] = -5.0f;
        }
        break;
    }
}

/* .data */
u8 equip_draw_data_001F3000[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5, 0xf,
    0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f, 0xa2,
    0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0 };

Qword2 equip_draw_data_001F3040 = { .w = { 0, 5, 0, (u32)equip_draw_data_001F3000, 7, 0xc0400000, 0,
                                            0 } };

s32 equip_draw_sdata_00201D48 = 6;
s32 *equip_draw_sdata_00201D4C = (s32 *)equip_draw_bss_00495B60;
f32 *equip_draw_sdata_00201D50 = (f32 *)equip_draw_bss_00496B60;
f32 equip_draw_sdata_00201D54 = -2.99f;
f32 equip_draw_sdata_00201D58 = -2.99f;
f32 equip_draw_sdata_00201D5C = -2.99f;
