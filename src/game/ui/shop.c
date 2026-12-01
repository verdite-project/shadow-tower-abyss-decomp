#include "m2c.h"
#include "game/ui.h"
#include "game/item.h"
#include "game/player.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef struct {
    u8 p : 2;
    u8 v : 1;
    u8 b3 : 1;
    u8 b4 : 1;
} B;

typedef struct {
    u8 pad[4];
    s16 x4;
} R;

typedef struct {
    u8 pad[4];
    u8 max;
} K_Shop_WithdrawQuantity;

typedef struct {
    u8 pad[7];
    u8 lv;
    u8 pad8[0x88];
} E_Shop_ConfirmSell;

typedef struct {
    u8 pad[6];
    u8 lv;
    u8 pad7[0x89];
} E_Shop_BuyQuantity;

typedef struct {
    u8 pad[2];
    u8 n;
    u8 p3[2];
    u8 kind;
} K_Shop_BuyQuantity;

extern s32 shop_bss_004A32E0[0x4];
extern s32 shop_bss_004A32E4[];
extern s32 shop_bss_004A32E8[];
extern void *shop_bss_004A32EC[];

/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
u16 shop_bss_004A3310[0x8];
s32 D_004A32F0[0x8];

extern s32 shop_bss_004A3328[];
extern B shop_bss_004A332C[];

void ShopProc_BackA(Rec10g *o);
void ShopProc_BackB(Rec10g *o);
ItemDefinition *Item_GetTable(void);
void *PlayerData_Get(void);
void MenuProc_Set(void *, s32, s32, void *, s32, f32);
void Snd_PlaySe(s32, u8);
void *Inventory_GetSlot(s16);

void Shop_ConfirmRepair(s32 arg0_in) {
    Rec10i *arg0 = (Rec10i *)arg0_in;
    s32 id;
    s16 v;
    ItemDefinition *e;
    u8 *q;
    s16 r;

    if (shop_bss_004A332C[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = Notify_DrawItemGet;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        arg0->xA = 1;
        shop_bss_004A332C[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
    } else if (arg0->x4 & 0x2000) {
        id = shop_bss_004A3310[0];
        v = 0;
        e = Item_GetTable();
        q = Inventory_GetEntry(id);
        if (id == -1) {
            r = -1;
        } else {
            switch (e[id].xA) {
            case 1:
                v = e[id].x3D;
                break;
            case 2:
                v = e[id].x3D;
                break;
            }
            if (q[0] <= 0) {
                r = (100 - q[0]) * (v / 5) * 2;
            } else {
                r = (100 - q[0]) * (v / 5);
            }
        }
        if (((R *)PlayerData_Get())->x4 > r) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            shop_bss_004A332C[0].v = 1;
            Snd_PlaySe(0x67, arg0->xE);
        } else {
            MenuProc_Set(shop_bss_004A32E0, 0xA4, 2, ShopProc_BackA, 0, 1.0f);
            MenuProc_Run(shop_bss_004A32E0);
            arg0->xA = 1;
            arg0->xB = 1;
            Snd_PlaySe(0x6B, arg0->xE);
        }
    } else if (arg0->x4 & 0x4000) {
        shop_bss_004A332C[0].v = 1;
        Snd_PlaySe(0x68, arg0->xE);
    }
}

void Shop_Confirm(s32 a0_in) {
    s8 *a0 = (s8 *)a0_in;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = (void *)Notify_DrawItemName;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x2000) {
        if (((s16 *)PlayerData_Get())[2] == ((s16 *)PlayerData_Get())[0] &&
                ((s16 *)PlayerData_Get())[3] == ((s16 *)PlayerData_Get())[1]) {
            Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
            return;
        }
        shop_bss_004A3318[0] = shop_bss_004A331C[0];
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x67, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
    }
}

void Shop_WithdrawQuantity(s32 a0_in) {
    s8 *a0 = (s8 *)a0_in;
    s16 n;
    s32 m;
    u8 c;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = (void *)Notify_DrawItemCount;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (((K_Shop_WithdrawQuantity *)Inventory_GetSlot(shop_bss_004A3310[0]))->max < m) {
            D_004A3312[0] =
                    ((K_Shop_WithdrawQuantity *)Inventory_GetSlot(shop_bss_004A3310[0]))->max;
            return;
        }
        Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x2000) {
        n = D_004A3312[0];
        c = Inventory_GetEntry(shop_bss_004A3310[0])->x2;
        if ((s16)n + c > 99) {
            MenuProc_Set(shop_bss_004A32E0, 0xA2, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(shop_bss_004A32E0);
            a0[0xA] = 1;
            a0[0xB] = 1;
            Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
            return;
        }
        if (n) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, *(u8 *)(a0 + 0xE));
            return;
        }
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
    }
}

void Shop_DepositQuantity(s32 a0_in) {
    s8 *a0 = (s8 *)a0_in;
    s16 n;
    s32 m;
    u8 c;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = (void *)Notify_DrawItemCountB;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (Inventory_GetEntry(shop_bss_004A3310[0])->x2 < m) {
            D_004A3312[0] = Inventory_GetEntry(shop_bss_004A3310[0])->x2;
            return;
        }
        Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x2000) {
        n = D_004A3312[0];
        c = ((K_Shop_WithdrawQuantity *)Inventory_GetSlot(shop_bss_004A3310[0]))->max;
        if ((s16)n + c > 99) {
            MenuProc_Set(shop_bss_004A32E0, 0xA1, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(shop_bss_004A32E0);
            a0[0xA] = 1;
            a0[0xB] = 1;
            Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
            return;
        }
        if (n) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, *(u8 *)(a0 + 0xE));
            return;
        }
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
    }
}

void Shop_ConfirmSell(s32 a0_in) {
    s8 *a0 = (s8 *)a0_in;
    s32 id;
    E_Shop_ConfirmSell *t;
    s16 m;
    s16 r;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = (void *)Notify_DrawGold;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x2000) {
        id = shop_bss_004A3310[0];
        t = Item_GetTable();
        if (((Byte6a *)Inventory_GetSlot(id))->kind == 2) {
            m = 5;
        } else if (Inventory_GetEntry(id)->x0 <= 0) {
            m = 1;
        } else {
            m = t[id].lv;
        }
        r = PlayerData_GetCunes();
        if (r + D_004A3312[0] * m > 99) {
            MenuProc_Set(shop_bss_004A32E0, 0xA5, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(shop_bss_004A32E0);
            a0[0xA] = 1;
            a0[0xB] = 1;
            Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
            return;
        }
        shop_bss_004A3318[0] = shop_bss_004A331C[0];
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x67, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
    }
}

void Shop_BuyQuantity(s32 a0_in) {
    s8 *a0 = (s8 *)a0_in;
    s32 m;
    s32 id;
    E_Shop_BuyQuantity *t;
    s16 k;
    s16 r;

    if (((Rec1d *)shop_bss_004A332C)[0].b4) {
        shop_bss_004A32E0[0] = 0;
        shop_bss_004A32E4[0] = 3;
        shop_bss_004A32EC[0] = (void *)Notify_DrawItemGold;
        D_004A32F0[0] = 0x3F800000;
        shop_bss_004A32E8[0] = 0;
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        ((Rec1d *)shop_bss_004A332C)[0].b4 = 0;
        shop_bss_004A3328[0] = 0x41200000;
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x80) {
        D_004A3312[0]--;
        if (D_004A3312[0] <= 0) {
            D_004A3312[0] = 1;
            return;
        }
        Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        return;
    }
    if (*(s32 *)(a0 + 4) & 0x20) {
        D_004A3312[0]++;
        m = D_004A3312[0];
        if (((K_Shop_BuyQuantity *)Inventory_GetSlot(shop_bss_004A3310[0]))->n < m) {
            D_004A3312[0] = ((K_Shop_BuyQuantity *)Inventory_GetSlot(shop_bss_004A3310[0]))->n;
        } else {
            Snd_PlaySe(0x6A, *(u8 *)(a0 + 0xE));
        }
        if (D_004A3312[0] > 99) {
            D_004A3312[0] = 99;
        }
    } else if (*(s32 *)(a0 + 4) & 0x2000) {
        if (D_004A3312[0] + Inventory_GetEntry(shop_bss_004A3310[0])->x2 > 99) {
            MenuProc_Set(shop_bss_004A32E0, 0xA0, 2, ShopProc_BackB, 0, 1.0f);
            MenuProc_Run(shop_bss_004A32E0);
            a0[0xA] = 1;
            a0[0xB] = 1;
            Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
            return;
        }
        id = (u16)shop_bss_004A3310[0];
        t = Item_GetTable();
        if (((K_Shop_BuyQuantity *)Inventory_GetSlot(id))->kind == 2) {
            k = 5;
        } else {
            k = t[id].lv;
        }
        r = PlayerData_GetCunes();
        if (!(r < D_004A3312[0] * k)) {
            shop_bss_004A3318[0] = shop_bss_004A331C[0];
            ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
            Snd_PlaySe(0x67, *(u8 *)(a0 + 0xE));
            return;
        }
        MenuProc_Set(shop_bss_004A32E0, 0xA3, 2, ShopProc_BackB, 0, 1.0f);
        MenuProc_Run(shop_bss_004A32E0);
        a0[0xA] = 1;
        a0[0xB] = 1;
        Snd_PlaySe(0x6B, *(u8 *)(a0 + 0xE));
    } else if (*(s32 *)(a0 + 4) & 0x4000) {
        ((Rec1d *)shop_bss_004A332C)[0].b2 = 1;
        Snd_PlaySe(0x68, *(u8 *)(a0 + 0xE));
    }
}

void ShopProc_BackA(Rec10g *o) {
    if (o->flags & 0x2000) {
        Snd_PlaySe(0x68, o->bE);
        o->bA = 2;
        ((Rec10 *)shop_bss_004A332C)->f = 1;
    }
    o->flags = 0;
}

void ShopProc_BackB(Rec10g *o) {
    if (o->flags & 0x2000) {
        Snd_PlaySe(0x68, o->bE);
        o->bA = 2;
        ((Rec10G *)shop_bss_004A332C)->f = 1;
    }
    o->flags = 0;
}

/* .bss */
s32 shop_bss_004A32E0[0x4];
