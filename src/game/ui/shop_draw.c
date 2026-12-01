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

typedef struct {
    u64 a : 6;
    u64 b : 2;
} BF;

extern s32 D_004A4334[];
extern f32 shop_bss_004A3328[];

/* .data */
u8 pause_menu_open_data_001F3220[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5,
    0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f,
    0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0 };

Qword2 pause_menu_open_data_001F3260 = { .w = { 0, 5, 0, (u32)pause_menu_open_data_001F3220, 7,
                                                 0xc0400000, 0, 0 } };

extern Flags8 shop_bss_004A332C[];
extern f32 shop_draw_bss_004A433C[];

void Shop_DrawStatus(u8 *a0, f32 f);
void Shop_Update(In *in);
void Shop_BuildList(s32 a0, s32 a1);
void Shop_LoadIcons(u32 a0);
void ShopProc_Pos(s32 i, s8 *o, s8 *p);
void *PlayerData_Get(void);
void Player_CalcStats(Half8 *, Half8 *, s32 *, s32 *, s32 *, s32, s32, s32);
void Menu_DrawStatRing(f32, Half8 *, Half8 *, Half8 *, Half8 *);
void Menu_DrawRingD(f32, Half8 *);
void Menu_DrawRingE(f32, s8 *);
s32 Equip_GetSlotItem(s32);
void Menu_DrawFrame(f32, s32, s32, s32);
void Ui_LoadItemImage(s32);
s32 UiAnim_SetTarget(f32, s32, s32);
void Player_RecalcStats(s32);
void *Inventory_GetSlot(s16);
void Snd_PlaySe(s32, s32);
s32 MenuStack_Pop(void);
void Ui_LoadItemImageSmall(s16, s32);

Flags8_6x2 shop_draw_bss_004A4340[0x10 / sizeof(Flags8_6x2)];
s32 shop_draw_bss_004A4330[0x4];
s32 shop_draw_bss_004A3330[0x400];
/* .bss */
s32 shop_draw_bss_004A3320[4];
s32 shop_draw_sbss_00202238;
s32 shop_draw_sbss_00202234;
s32 shop_draw_sbss_00202230;
f32 shop_draw_sbss_0020222C;
f32 shop_draw_sbss_00202228;
s32 shop_draw_sbss_00202224;
s32 shop_draw_sbss_00202220;

void Shop_Draw(u8 *a) {
    Menu_SetFlags(-1);
    if (a[8] == 0x22) {
        shop_draw_sdata_00201D8C = Approachf(shop_draw_sdata_00201D8C, -0.02f, 3.5f);
    } else {
        shop_draw_sdata_00201D8C = Approachf(shop_draw_sdata_00201D8C, -2.99f, 3.5f);
    }
    if (!((Flags8 *)shop_draw_bss_004A4340)[0].f.b2) {
        UiAnim_UpdateAll();
    }
    if (!(shop_draw_sdata_00201D8C <= -2.99f)) {
        Shop_DrawStatus(a, shop_draw_sdata_00201D8C);
    }
    Ui_BeginSprites();
    Menu_DrawBackground(0);
    if (shop_bss_004A331C[0]) {
        Notify_DrawBackground(a);
    }
}

static inline s32 cls_Shop_DrawStatus(s32 x) {
    s32 r;

    switch (x) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 2;
        break;
    case 4:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 2;
        break;
    default:
        r = -1;
        break;
    }
    return r;
}

static inline s32 mp(s32 x) {
    if (x == 1) {
        return 1;
    }
    if (x == 9) {
        return 100;
    }
    return x;
}

void Shop_DrawStatus(u8 *a0, f32 f) {
    s32 rFC;
    s32 rF8;
    s32 rF4;
    s32 rF0;
    s32 rEC;
    Half8 d0;
    Half8 c0;
    Half8 b0;
    Half8 a0_;
    Half8 m90;
    Half8 m80;
    s32 mode;
    Half8 *s2;
    Half8 *s1;
    s8 *s5;
    s32 id;
    s32 i;
    s32 x;
    f32 hi;
    f32 lo;

    mode = shop_draw_bss_004A3320[0];
    s2 = PlayerData_Get();
    s1 = PlayerData_Get();
    s5 = (s8 *)Player_GetBodyState();
    id = shop_draw_sdata_00201D7C[shop_draw_bss_004A4330[0]];
    if (shop_draw_sbss_00202224 <= 0) {
        id = -1;
    }
    if (a0[8] == 0x22) {
        if (((Flags8 *)shop_draw_bss_004A4340)[0].f.b2) {
            hi = 3.5f;
            shop_draw_sdata_00201D84 = Approachf(shop_draw_sdata_00201D84, -0.02f, hi);
            lo = -2.99f;
            shop_draw_sdata_00201D88 = Approachf(shop_draw_sdata_00201D88, lo, 3.5f);
        } else {
            hi = 3.5f;
            lo = -2.99f;
            shop_draw_sdata_00201D84 = Approachf(shop_draw_sdata_00201D84, lo, hi);
            shop_draw_sdata_00201D88 = Approachf(shop_draw_sdata_00201D88, -0.02f, 3.5f);
        }
    } else {
        hi = 3.5f;
        lo = -2.99f;
        shop_draw_sdata_00201D84 = Approachf(shop_draw_sdata_00201D84, lo, hi);
        shop_draw_sdata_00201D88 = Approachf(shop_draw_sdata_00201D88, -2.99f, 3.5f);
    }
    ShopMenu_DrawRingA(id, mode, shop_draw_sdata_00201D84);
    Menu_DrawItemDesc(((Flags8 *)shop_draw_bss_004A4340)[0].f.b2, id);
    ShopMenu_DrawRingC(shop_draw_sbss_00202238, mode, -shop_draw_sdata_00201D88 / 2.0f);
    Menu_DrawRingB((s8 *)s2 + 0x80, -shop_draw_sdata_00201D88 / 2.0f);
    ShopMenu_DrawRingB(id, shop_draw_sdata_00201D88);
    if (((Flags8 *)shop_draw_bss_004A4340)[0].f.b3) {
        Equip_CalcStatBars(&m90, &m80, &b0, &a0_, id);
        Menu_DrawStatRing(f, &m90, &m80, &b0, &a0_);
        Menu_SetOffset(0, 0);
    } else {
        if (Player_Exists()) {
            Player_CalcStats(&d0, &c0, &rFC, &rF8, &rF4, -1, -1, 0);
        }
        if (shop_draw_sbss_00202224 <= 0) {
            Player_CalcStats(&b0, &a0_, &rFC, &rF0, &rEC, -1, -1, 0);
        } else {
            Player_CalcStats(&b0, &a0_, &rFC, &rF0, &rEC, shop_draw_sbss_00202238, id,
                    cls_Shop_DrawStatus(mode) != 2);
        }
        for (i = 0; i < 8; i++) {
            b0.v[7 - i] -= d0.v[7 - i];
            a0_.v[7 - i] -= c0.v[7 - i];
        }
        if (id == (s16)Equip_GetSlotItem(shop_draw_sbss_00202238)) {
            Menu_SetOffset(0, 0);
            Menu_DrawStatRing(f, &d0, &c0, NULL, NULL);
        } else {
            Menu_SetOffset(rF0 - rF8, rEC - rF4);
            Menu_DrawStatRing(f, &d0, &c0, &b0, &a0_);
        }
    }
    Menu_DrawRingD(f, s1);
    Menu_DrawRingE(f, s5);
    if (D_004A4334[0] == 1) {
        shop_draw_sbss_0020222C = 10.0f;
    }
    if (shop_draw_sbss_0020222C > 0.0f) {
        shop_draw_sbss_0020222C -= 1.0f;
        shop_draw_sbss_00202228 = Approachf(shop_draw_sbss_00202228, lo, hi);
    } else {
        shop_draw_sbss_00202228 = Approachf(shop_draw_sbss_00202228, -0.02f, hi);
    }
    Menu_DrawFrame(
            f + shop_draw_sbss_00202228, 1, shop_draw_sbss_00202224, shop_draw_bss_004A4330[0]);
    Menu_DrawItemFrame(f + shop_draw_sbss_00202228, mp(shop_draw_sbss_00202238));
}

void Shop_Open(s32 a0) {
    s32 id;
    s32 x;

    x = shop_draw_bss_004A3320[0];
    id = shop_draw_sdata_00201D7C[shop_draw_bss_004A4330[0]];
    if (shop_draw_sbss_00202224 <= 0) {
        id = -1;
    }
    D_004A4334[0] = 0;
    Shop_LoadIcons(x);
    Ui_LoadItemImage(id);
    if (shop_bss_004A3328[0] > 0.0f) {
        shop_bss_004A3328[0] -= 1.0f;
        return;
    }
    switch (shop_bss_004A331C[0]) {
    case 0:
        Shop_Update((void *)a0);
        break;
    case 1:
        Shop_BuyQuantity(a0);
        break;
    case 2:
        Shop_ConfirmSell(a0);
        break;
    case 3:
        Shop_DepositQuantity(a0);
        break;
    case 4:
        Shop_WithdrawQuantity(a0);
        break;
    case 5:
        Shop_Confirm(a0);
        break;
    case 6:
        Shop_ConfirmRepair(a0);
        break;
    }
}

static inline s32 cls_Shop_Update(s32 x) {
    s32 r;

    switch (x) {
    case 0:
        r = 0;
        break;
    case 1:
        r = 0;
        break;
    case 2:
        r = 2;
        break;
    case 3:
        r = 2;
        break;
    case 4:
        r = 1;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 2;
        break;
    default:
        r = -1;
        break;
    }
    return r;
}

static inline s32 nx(s32 x) {
    s32 r;

    switch (x) {
    case 1:
        r = ItemSort_GetEntry(1, &shop_draw_sbss_00202220);
        break;
    case 2:
        r = ItemSort_GetEntry(2, &shop_draw_sbss_00202220);
        break;
    case 3:
        r = ItemSort_GetEntry(3, &shop_draw_sbss_00202220);
        break;
    case 4:
        r = ItemSort_GetEntry(4, &shop_draw_sbss_00202220);
        break;
    case 5:
        r = ItemSort_GetEntry(5, &shop_draw_sbss_00202220);
        break;
    case 6:
        r = ItemSort_GetEntry(6, &shop_draw_sbss_00202220);
        break;
    case 0:
    default:
        r = -1;
        break;
    }
    return r;
}

static inline void setupn(s32 n) {
    Qword2 q;
    Rec1ca a;

    q = pause_menu_open_data_001F3260;
    a.fn = DbItem_Find;
    a.n = n;
    a.f = -3.0f;
    a.cb = ShopProc_Pos;
    a.a = 0;
    a.b = 0;
    a.p = shop_draw_sdata_00201D7C;
    UiAnim_SetColor(shop_draw_sbss_00202238, &q, &a);
    UiAnim_SetVisible(shop_draw_sbss_00202238, 1, 1);
    shop_draw_sbss_00202230 = 2;
    UiAnim_SetTarget(shop_draw_bss_004A4330[0], shop_draw_sbss_00202238, 1);
}

static inline void setup(void) {
    Qword2 q;
    Rec1ca a;

    q = pause_menu_open_data_001F3260;
    a.fn = DbItem_Find;
    a.f = -3.0f;
    a.cb = ShopProc_Pos;
    a.a = 0;
    a.b = 0;
    a.p = shop_draw_sdata_00201D7C;
    a.n = shop_draw_sbss_00202224;
    UiAnim_SetColor(shop_draw_sbss_00202238, &q, &a);
    UiAnim_SetVisible(shop_draw_sbss_00202238, 1, 1);
    shop_draw_sbss_00202230 = 2;
    UiAnim_SetTarget(shop_draw_bss_004A4330[0], shop_draw_sbss_00202238, 1);
}

void Shop_Update(In *in) {
    s32 mode;
    u8 k;
    s32 sel;
    s32 i;
    s32 btn;
    s32 *p;
    s32 id;
    ItemDefinition *e;
    s32 ok;
    u8 b;
    s32 t;

    mode = shop_draw_bss_004A3320[0];
    t = shop_draw_sbss_00202238;
    if (mode == 1) {
        Ui_SetOffset(-2, -2);
    } else {
        Ui_SetOffset((s16)Equip_GetSlotItem(t), -2);
    }
    if (shop_bss_004A332C[0].f.b2) {
        Inventory_Sort();
        Shop_BuildList(shop_draw_sbss_00202238, cls_Shop_Update(mode));
        shop_draw_bss_004A4340[0].f.b5 = shop_draw_sbss_00202234 != shop_draw_sbss_00202224;
        if (shop_draw_bss_004A4340[0].f.b5) {
            setupn(shop_draw_sbss_00202224);
            shop_draw_bss_004A4340[0].f.b5 = 0;
        }
        Inventory_Recount();
        Player_RecalcStats(3);
        Player_RefreshEquipModel(1);
        shop_bss_004A332C[0].f.b2 = 0;
    }
    if (shop_bss_004A332C[0].f.b3) {
        Shop_BuildList(shop_draw_sbss_00202238, cls_Shop_Update(mode));
        shop_bss_004A332C[0].f.b3 = 0;
        shop_draw_bss_004A433C[0] = 10.0f;
    }
    if (!(shop_draw_bss_004A4330[0] < shop_draw_sbss_00202224)) {
        shop_draw_bss_004A4330[0] = shop_draw_sbss_00202224 - 1;
    }
    sel = shop_draw_bss_004A4330[0];
    id = shop_draw_sdata_00201D7C[sel];
    if (shop_draw_sbss_00202224 <= 0) {
        sel = 0;
        shop_draw_bss_004A4330[0] = 0;
        id = -1;
    }
    if (in->ev == 0x19) {
        shop_draw_bss_004A4330[0] = 0;
        shop_draw_bss_004A4340[0].f.b3 = 0;
        shop_draw_bss_004A4340[0].f.b2 = 0;
        Menu_ResetDescScroll();
        Equip_SelectBest(cls_Shop_Update(mode) != 2);
        if (mode == 1) {
            p = shop_draw_bss_004A3330;
            for (i = 0; i < 0x400; i++, p++) {
                *p = 0;
                if (((Byte6a *)Inventory_GetSlot(i))->kind == 3) {
                    Item_GetTable();
                    *p = 1;
                }
            }
            shop_draw_bss_004A4340[0].f.b6 = 1;
            Ui_SetOffsetB(shop_draw_bss_004A3330, 0);
        } else {
            Ui_SetOffsetB(NULL, 0);
        }
        shop_draw_sbss_00202220 = 0;
        shop_draw_sbss_00202238 = 6;
        Shop_BuildList(6, cls_Shop_Update(mode));
        setup();
    }
    if (in->ev != 0x16) {
        return;
    }
    btn = in->btn;
    if (btn & 0x10) {
        sel--;
        if (sel < 0) {
            sel = shop_draw_sbss_00202224 - 1;
            if (sel < 0) {
                sel = 0;
            }
        }
        in->btn = 0;
    } else if (btn & 0x40) {
        sel++;
        if (!(sel < shop_draw_sbss_00202224)) {
            sel = 0;
        }
        in->btn = 0;
    } else if (btn & 0x480) {
        UiAnim_SetVisible(shop_draw_sbss_00202238, 0, 1);
        Menu_ResetDescScroll();
        shop_draw_bss_004A4330[0] = 0;
        D_004A4334[0] = 1;
        shop_draw_sbss_00202230 = 2;
        shop_draw_sbss_00202220--;
        shop_draw_sbss_00202238 = nx(shop_draw_bss_004A3320[0]);
        Shop_BuildList(shop_draw_sbss_00202238, cls_Shop_Update(mode));
        setup();
        Snd_PlaySe(0x66, in->xE);
        in->btn = 0;
        return;
    } else if (btn & 0x820) {
        UiAnim_SetVisible(shop_draw_sbss_00202238, 0, 1);
        Menu_ResetDescScroll();
        shop_draw_bss_004A4330[0] = 0;
        D_004A4334[0] = 1;
        shop_draw_sbss_00202230 = 2;
        shop_draw_sbss_00202220++;
        shop_draw_sbss_00202238 = nx(shop_draw_bss_004A3320[0]);
        Shop_BuildList(shop_draw_sbss_00202238, cls_Shop_Update(mode));
        setup();
        Snd_PlaySe(0x66, in->xE);
        in->btn = 0;
        return;
    } else if (btn & 0x1000) {
        UiAnim_SetVisible(shop_draw_sbss_00202238, shop_draw_bss_004A4340[0].f.b2, 1);
        if (shop_draw_bss_004A4340[0].f.b2) {
            setup();
        }
        shop_draw_sbss_00202230 = 2;
        shop_draw_bss_004A4340[0].f.b2 = !shop_draw_bss_004A4340[0].f.b2;
        shop_draw_bss_004A433C[0] = 15.0f;
        in->xC = shop_draw_bss_004A4340[0].f.b2;
        Snd_PlaySe(0x67, in->xE);
        in->btn = 0;
    } else if (btn & 0x8000) {
        shop_draw_bss_004A4340[0].f.b3 = !shop_draw_bss_004A4340[0].f.b3;
        Snd_PlaySe(0x67, in->xE);
        in->btn = 0;
    } else if (btn & 0x2000) {
        if (shop_draw_sbss_00202224 > 0) {
            ok = 0;
            if (mode == 6) {
                e = &Item_GetTable()[id];
                if (e->category == 1) {
                    k = e->max_durability;
                    if (k == Inventory_GetEntry(id)->x0) {
                        ok = 1;
                    }
                } else if (e->category == 2) {
                    k = e->max_durability;
                    if (k == Inventory_GetEntry(id)->x0) {
                        ok = 1;
                    }
                }
            }
            if (ok) {
                Snd_PlaySe(0x68, in->xE);
            } else {
                shop_bss_004A3310[0] = id;
                shop_bss_004A332C[0].f.b4 = 1;
                shop_bss_004A331C[0] = mode;
                shop_draw_bss_004A433C[0] = 10.0f;
                D_004A3312[0] = 1;
                shop_draw_sbss_00202234 = shop_draw_sbss_00202224;
                Snd_PlaySe(0x67, in->xE);
            }
            in->btn = 0;
        }
    } else if (btn & 0x4000) {
        b = shop_draw_bss_004A4340[0].f.b2;
        if (b) {
            UiAnim_SetVisible(shop_draw_sbss_00202238, b, 1);
            if (shop_draw_bss_004A4340[0].f.b2) {
                setup();
            }
            shop_draw_sbss_00202230 = 2;
            shop_draw_bss_004A4340[0].f.b2 = !shop_draw_bss_004A4340[0].f.b2;
            shop_draw_bss_004A433C[0] = 15.0f;
            in->xC = shop_draw_bss_004A4340[0].f.b2;
            Snd_PlaySe(0x67, in->xE);
            in->btn = 0;
        } else {
            in->x8 = MenuStack_Pop();
            UiAnim_SetVisible(shop_draw_sbss_00202238, 0, 1);
            if (shop_draw_sbss_00202238 > 4) {
                in->x9 = shop_draw_sbss_00202238 + 1;
            } else {
                in->x9 = shop_draw_sbss_00202238;
            }
            Ui_SetOffsetB(NULL, 0);
            Ui_SetOffsetA(0, 0);
            in->btn = 0;
            in->ev = 0x1A;
            Snd_PlaySe(0x69, in->xE);
            in->btn = 0;
        }
    }
    if (UiAnim_SetTarget(shop_draw_bss_004A4330[0], shop_draw_sbss_00202238, 0) != 0 ||
            shop_draw_bss_004A4340[0].f.b2) {
        if (shop_draw_bss_004A4330[0] != sel) {
            Snd_PlaySe(0x66, in->xE);
        }
        shop_draw_bss_004A4330[0] = sel;
        shop_draw_sbss_00202230 = 0;
        shop_draw_bss_004A4340[0].f.b4 = 0;
    }
}

void Shop_BuildList(s32 a0, s32 a1) {
    ItemDefinition *e;
    s32 i;
    ItemDefinition *base;
    u8 *c;

    base = Item_GetTable();
    shop_draw_sbss_00202224 = 0;
    memset(shop_draw_sdata_00201D7C, -1, 0x1000);
    for (i = 0; i < 0x400; i++) {
        c = Inventory_GetEntry(ItemSort_GetCount(i));
        switch (a1) {
        case 0:
            if (((u8 *)Inventory_GetSlot(ItemSort_GetCount(i)))[5] == 0) {
                continue;
            }
            if ((s32)((u8 *)Inventory_GetSlot(ItemSort_GetCount(i)))[2] <= 0) {
                continue;
            }
            break;
        case 1:
            if ((s32)((u8 *)Inventory_GetSlot(ItemSort_GetCount(i)))[4] <= 0) {
                continue;
            }
            break;
        case 2:
            if ((s32)c[2] <= 0) {
                continue;
            }
            break;
        }
        e = &base[ItemSort_GetCount(i)];
        if (a0 >= 2 || e->category == 2) {
            if (a0 < 2 || a0 >= 9 || (e->category == 1 && e->type == a0 - 2)) {
                if (a0 != 9 || e->category == 0) {
                    shop_draw_sdata_00201D7C[shop_draw_sbss_00202224] = ItemSort_GetCount(i);
                    shop_draw_sbss_00202224++;
                }
            }
        }
    }
}

void Shop_ResetPrices(void) {
    s32 i;

    if (((BF *)shop_draw_bss_004A4340)[0].b) {
        for (i = 0; i < 0x400; i++) {
            shop_draw_bss_004A3330[i] = 0;
            if (((u8 *)Inventory_GetSlot(i))[5] == 3) {
                ((u8 *)Inventory_GetSlot(i))[5] = 1;
            }
        }
    }
    ((BF *)shop_draw_bss_004A4340)[0].b = 0;
}

void Shop_RecalcPrices(void) {
    s32 i;
    s32 *p = shop_draw_bss_004A3330;

    for (i = 0; i < 0x400; i++, p++) {
        *p = 0;
        if (((u8 *)Inventory_GetSlot(i))[5] == 3) {
            ((u8 *)Inventory_GetSlot(i))[5] = 1;
        }
    }
}

void Shop_LoadIcons(u32 a0) {
    s32 n = 10;
    s32 i;

    switch (a0) {
    case 1:
    case 3:
    case 4:
        n = 10;
        break;
    case 2:
    case 5:
        n = 9;
        break;
    case 6:
        n = 7;
        break;
    }
    for (i = 0; i < n; i++) {
        Ui_LoadItemImageSmall(Equip_GetSlotItem(i), i);
    }
    for (; n < 10; n++) {
        Ui_LoadItemImageSmall(-1, n);
    }
}

void ShopProc_Pos(s32 i, s8 *o, s8 *p) {
    void *info;

    UiAnim_Get(shop_draw_sbss_00202238, &info);
    switch (shop_draw_sbss_00202230) {
    case 0:
        *(f32 *)(o + 0x14) = *(f32 *)(p + 8) - (f32)i;
        break;
    case 2:
        if (i >= shop_draw_bss_004A4330[0] - 3 && i <= shop_draw_bss_004A4330[0] + 3) {
            *(f32 *)(o + 0x14) = shop_draw_sdata_00201D80[i] = *(f32 *)(p + 8) - (f32)i;
        } else {
            *(f32 *)(o + 0x14) = shop_draw_sdata_00201D80[i] = -5.0f;
        }
        break;
    }
}

const int storage_draw_rodata_001FD82C[0x1] = { 0 };
s32 *shop_draw_sdata_00201D7C = (s32 *)equip_draw_bss_00495B60;
f32 *shop_draw_sdata_00201D80 = (f32 *)equip_draw_bss_00496B60;
f32 shop_draw_sdata_00201D84 = -2.99f;
f32 shop_draw_sdata_00201D88 = -2.99f;
f32 shop_draw_sdata_00201D8C = -2.99f;
