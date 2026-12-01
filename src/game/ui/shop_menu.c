#include "m2c.h"
#include "game/data.h"
#include "game/item.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/math.h"

typedef struct {
    f32 x0;
    f32 x4;
    Rec1h x8;
    u8 pad9[3];
    s16 xC;
    u8 padE[6];
    f32 x14;
    u8 pad18[8];
    f32 x20;
    f32 x24;
    s8 *x28;
    u8 pad2C[0x10];
} T_Menu_DrawHelpText;

typedef struct {
    u32 n;
    Rec40j *p;
} L_ShopMenu_DrawRingA;

typedef struct {
    u8 pad[0x28];
    L_ShopMenu_DrawRingA *l;
} O_ShopMenu_DrawRingA;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    u8 a[0x10];
    u8 b[0x10];
} Q;

typedef struct {
    u8 pad[0x54];
    Q *q54;
    u8 pad58[4];
    Q *q5C;
} R_ShopProc_DrawItemInfo;

typedef struct {
    u8 pad[0x4];
    L_ShopMenu_DrawRingA *l;
} O_ShopMenu_DrawRingB;

typedef struct {
    s32 x0;
    s32 x4;
    u8 p8[8];
    u8 x10[0x10];
    u8 x20[0x10];
} R_ShopProc_DrawItemStats;

typedef struct {
    u8 p0[0x300];
    R_ShopProc_DrawItemStats r[2];
} Rs;

typedef struct {
    u8 p0[0x54];
    Rs *x54;
    u8 p58[4];
    Rs *x5C;
} G_ShopProc_DrawItemStats;

typedef struct {
    u32 idx;
    s32 f4;
    u8 pad8[0x24];
    f32 x;
    f32 y;
    u8 pad34[0xB];
    s8 b3F;
} Ent_ShopMenu_DrawRingC;

typedef struct {
    u32 n;
    Ent_ShopMenu_DrawRingC *p;
} L_ShopMenu_DrawRingC;

typedef struct {
    L_ShopMenu_DrawRingC *l;
} O_ShopMenu_DrawRingC;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad[8];
    s8 x10[0x10];
    s8 x20[0x10];
} E_ShopProc_DrawCommand;

typedef struct {
    u8 p0[0x34];
    E_ShopProc_DrawCommand *x34;
} G_ShopProc_DrawCommand;

typedef struct {
    f32 x0;
    f32 x4;
    Rec1g x8;
    u8 p9[5];
    s16 xE;
    u8 p10[4];
    f32 x14;
    u8 p18[8];
    f32 x20;
    f32 x24;
    u8 p28[0x14];
} T_Menu_DrawItemDesc;

typedef struct {
    u32 n;
    Rec40l *items;
} List;

typedef struct {
    u8 pad[0x24];
    List *list;
} Res;

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gShopMenuData_001F3A90;

extern U_gShopMenuData_001F3A90 shop_menu_data_001F3A90;
extern s32 shop_menu_bss_004BABB0[0xc];
extern s32 D_004BABC8[];
extern f32 shop_menu_bss_004BABF4[];
extern f32 D_004BABF8[];
extern f32 shop_menu_bss_004BAB84[];
extern f32 D_004BAB88[];

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gShopMenuData_001F3A50;

extern U_gShopMenuData_001F3A50 shop_menu_data_001F3A50;
extern s8 shop_menu_bss_004BABE0[0x40];
extern f32 shop_menu_bss_004BAC0C[];
extern f32 shop_menu_bss_004BAC10[];
extern u32 shop_menu_bss_004BAC1C[];
extern char shop_menu_bss_004BAA70[0x100];
extern u8 shop_menu_bss_004BAB70[0x40];
extern f32 shop_menu_bss_004BAB9C[];
extern f32 shop_menu_bss_004BABA0[];
extern u32 shop_menu_bss_004BABAC[];
extern SpriteRect shop_menu_data_001F3AB0[0x1];

typedef union {
    f32 raw[0x8];
    SpriteRect v;
} U_gShopMenuData_001F3A70;

extern U_gShopMenuData_001F3A70 shop_menu_data_001F3A70;
extern const s8 shop_menu_rodata_001FE748[];
extern const s8 shop_menu_rodata_001FE750[];
extern const s8 shop_menu_rodata_001FE758[];

extern const s8 shop_menu_rodata_001FE760[0x8] __attribute__((aligned(4)));

extern const s8 shop_menu_rodata_001FE768[];

const s8 shop_menu_rodata_001FE748[0x8] __attribute__((aligned(4))) = "%3d";
const s8 shop_menu_rodata_001FE750[0x8] __attribute__((aligned(4))) = "---";
const s8 shop_menu_rodata_001FE758[0x8] __attribute__((aligned(4))) = "/---";
const s8 shop_menu_rodata_001FE760[0x8] __attribute__((aligned(4))) = "/%d\000\000\000\000\000";
const s8 shop_menu_rodata_001FE768[0x8] __attribute__((aligned(4))) = "%3.1f";

void ShopProc_DrawItemInfo(O_ShopProc_DrawItemInfo *o, s32 kind, u32 id, s32 a3);
void ShopProc_DrawItemStats(Rec40k *o, s32 a1, u32 mode, s32 id);
void ShopProc_DrawCommand(O_ShopProc_DrawCommand *o, s32 sel, u32 id, u32 n);
void MenuProc_DrawLabel(Rec40k *o, s32 a1, u32 mode, Rec4c a3);
void TextParam_Init(void *, void *, u64);
s32 Text_Render(void *, Word1b);
void *Msg_GetText(int);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(void *, void *, void *, s32);
void Text_Draw(f32, f32, f32, void *, s32, ColorWord);
void *Inventory_GetSlot(s32);
void *Inventory_GetEntry(s32);
f64 fptodp(f32);
void Color_Pulse(f32, void *);
s16 PlayerData_GetCunes(void);

/* .bss */
s8 shop_menu_bss_004BABE0[0x40];
s32 shop_menu_bss_004BABB0[0xc];
u8 shop_menu_bss_004BAB70[0x40];
char shop_menu_bss_004BAA70[0x100];
f32 shop_menu_sbss_0020236C;
f32 shop_menu_sbss_00202368;
f32 shop_menu_sbss_00202364;
f32 shop_menu_sbss_00202360;
f32 shop_menu_sbss_0020235C;
s32 shop_menu_sbss_00202358;

void Menu_DrawHelpText(s32 a0, s32 a1) {
    Word1b col;
    T_Menu_DrawHelpText t;
    s8 *s;

    col.w = 0x80808080;
    a0 += a1;
    if (shop_menu_sdata_00201E50 != a0) {
        shop_menu_sdata_00201E50 = a0;
        shop_menu_sbss_00202360 = hud_draw_sbss_002020D4;
    }
    s = (void *)Msg_GetText(a0 + 0x12C);
    if (s == 0) {
        return;
    }
    TextParam_Init(&t, s, strlen(s));
    t.x0 = 622.0f;
    t.x4 = 415.0f;
    t.x8.a = 2;
    t.x24 = 1.0f;
    t.x20 = 0.7f;
    t.x14 = 3.0f * (hud_draw_sbss_002020D4 - shop_menu_sbss_00202360);
    Text_Render((void *)(&t), col);
    Menu_DrawBackground(1);
}

void ShopMenu_DrawRingA(s32 arg, s32 arg1, f32 ang) {
    u32 i;
    L_ShopMenu_DrawRingA *l;
    s8 *base;
    Rec40j e;
    Vec2 q;
    f32 d, a, t, dx, dy;

    l = ((O_ShopMenu_DrawRingA *)MenuLayout_Get(2))->l;
    base = MenuLayout_GetSub(2);
    Menu_DrawBackground(0);
    if (arg1 == -1) {
        shop_menu_sbss_00202378 = -1;
    } else {
        shop_menu_sbss_00202378 = arg1;
    }
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
            Vec2 p = { 0 };

            p.x = 735.0f;
            p.y = 129.0f;
            q.x = e.x;
            q.y = e.y;
            dx = e.x - 735.0f;
            dy = e.y - 129.0f;
            d = sqrtf(dx * dx + dy * dy);
            t = Vec2_Angle(&q, &p);
            a = t + ang / 2.0f;
            e.x = 735.0f + d * sinf(a);
            e.y = 129.0f + d * cosf(a);
        }
        Ui_DrawList((void *)(&e), (void *)((base + l->p[i].idx * 8)),
                (void *)(ShopProc_DrawItemInfo), arg);
    }
}

// mwcc=mwcps2-3.0b38-030307
/* MATCH with mwccps2 3.0b38 (addi range check); case 0x12E: ((volatile O_ShopProc_DrawItemInfo *)o)->x38 fixes lwc1/lw order */

void ShopProc_DrawItemInfo(O_ShopProc_DrawItemInfo *o, s32 kind, u32 id, s32 a3) {
    s8 buf[256];
    SpriteRect t;
    ColorWord col;
    s32 n = (s16)a3;
    Q *q;
    s32 flag;
    ItemDefinition *e;
    s32 v;

    t = shop_menu_data_001F3A90.v[0];
    if (id < 300) {
        t.x10 = o->x30;
        t.x14 = o->x34;
        if (id == 0) {
            o->c[0] = 0x40;
            o->c[1] = 0x40;
            o->c[2] = 0x40;
        }
        Ui_DrawSprite(o->x28, o, (u8 *)o + 0x10, o->c, &t, id);
        return;
    }
    switch (id) {
    case 300: {
        SpriteRect t2;

        t2 = shop_menu_data_001F3AB0[0];
        q = &((R_ShopProc_DrawItemInfo *)MenuLayout_GetSub(0))->q54[kind + 15];
        col.w = 0x30808080;
        t2.x10 = o->x38;
        t2.x14 = o->x3C;
        Ui_DrawSprite(q->x4, q->a, q->b, &col, &t2, id);
        break;
    }
    case 301:
        q = &((R_ShopProc_DrawItemInfo *)MenuLayout_GetSub(0))->q5C[kind + 15];
        col.w = 0x30808080U;
        t.x0[0] = 1.1f;
        t.x0[3] = 1.0f;
        t.x10 = o->x38 - 5.0f;
        t.x14 = o->x3C - 4.0f;
        Ui_DrawSprite(q->x4, q->a, q->b, &col, &t, id);
        break;
    }
    switch (kind) {
    case 0:
        switch (id) {
        case 10001:
            shop_menu_bss_004BAC0C[0] = o->x38;
            shop_menu_bss_004BAC10[0] = o->x3C;
            D_004BABF8[0] = shop_menu_bss_004BABF4[0] = 1.25f;
            shop_menu_bss_004BAC1C[0] = 0x80FFFFFF;
            Ui_DrawWindow(shop_menu_bss_004BABE0);
            break;
        }
        break;
    case 1:
        switch (id) {
        case 0x12F:
            if (n > 0) {
                v = 0;
                flag = 0;
                if (n != shop_menu_bss_004BABB0[kind]) {
                    D_004BABC8[kind] = 0;
                    shop_menu_bss_004BABB0[kind] = n;
                }
                if (D_004BABC8[kind] < 0x80) {
                    D_004BABC8[kind] += 0x10;
                }
                col.w = 0x80808080;
                switch (shop_menu_sbss_00202378) {
                case 0:
                    break;
                case 1:
                case 4:
                    v = *(u8 *)Inventory_GetSlot(n);
                    flag = 1;
                    break;
                case -1:
                case 2:
                case 3:
                case 5:
                case 6:
                    v = *(u8 *)Inventory_GetEntry(n);
                    flag = 0;
                    break;
                }
                sprintf(buf, shop_menu_rodata_001FE748, v);
                if (Item_GetCategory(n) == 0) {
                    strcpy(buf, shop_menu_rodata_001FE750);
                } else if (Item_GetCategory(n) == 1) {
                    e = &Item_GetTable()[(s16)n];
                    switch (e->type) {
                    case 5:
                    case 6:
                        strcpy(buf, shop_menu_rodata_001FE750);
                        break;
                    default:
                        Item_GetDurability(n);
                        break;
                    }
                } else {
                    Item_GetDurability(n);
                }
                if (Item_GetStatValue(n, flag)) {
                    col.w = 0x80404080;
                } else {
                    col.w = 0x80808080;
                }
                Text_Draw(o->x38, o->x3C, 0.9f, buf, 2, col);
            }
            break;
        case 0x130:
            v = 0;
            if ((s16)n > 0) {
                e = &Item_GetTable()[a3];
                if (e->category == 1) {
                    v = e->max_durability;
                    switch (e->type) {
                    case 5:
                    case 6:
                        v = 0;
                        break;
                    }
                } else if (e->category == 2) {
                    v = e->max_durability;
                }
                col.w = 0x80808080;
                if (v == 0) {
                    strcpy(buf, shop_menu_rodata_001FE758);
                } else {
                    sprintf(buf, shop_menu_rodata_001FE760, v);
                }
                Text_Draw(o->x38, o->x3C, 0.8f, buf, 0, col);
            }
            break;
        }
        break;
    case 2:
        switch (id) {
        case 0x12E:
            if ((s16)n > 0) {
                ItemDefinition *e2 = &Item_GetTable()[a3];

                if (n != shop_menu_bss_004BABB0[kind]) {
                    D_004BABC8[kind] = 0;
                    shop_menu_bss_004BABB0[kind] = n;
                }
                if (D_004BABC8[kind] < 0x80) {
                    D_004BABC8[kind] += 0x10;
                }
                col.w = 0x80808080;
                sprintf(buf, shop_menu_rodata_001FE768, (double)(u2f(e2->weight) / 10.0f));
                Text_Draw(((volatile O_ShopProc_DrawItemInfo *)o)->x38, o->x3C, 0.9f, buf, 2, col);
            }
            break;
        }
        break;
    }
}

void ShopMenu_DrawRingB(s32 arg, f32 ang) {
    u32 i;
    L_ShopMenu_DrawRingA *l;
    s8 *base;
    Rec40j e;
    Vec2 q;
    f32 d, a, t, dx, dy;

    l = ((O_ShopMenu_DrawRingB *)MenuLayout_Get(6))->l;
    base = MenuLayout_GetSub(6);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
            Vec2 p = { 0 };

            p.x = 735.0f;
            p.y = 129.0f;
            q.x = e.x;
            q.y = e.y;
            dx = e.x - 735.0f;
            dy = e.y - 129.0f;
            d = sqrtf(dx * dx + dy * dy);
            t = Vec2_Angle(&q, &p);
            a = t + ang;
            e.x = 735.0f + d * sinf(a);
            e.y = 129.0f + d * cosf(a);
        }
        Ui_DrawList((void *)(&e), (void *)((base + l->p[i].idx * 8)),
                (void *)(ShopProc_DrawItemStats), arg);
    }
}

/* rodata_001FE790 */
/* rodata_001FE790: the game's data at 0x001FE790..., one object per label. */
/* used by: ShopProc_DrawItemStats, ShopProc_DrawCommand, text_001DE2D0.s */

const char D_001FE790[0x5] = "/%3d\000";
const s32 D_001FE798[0x2] = { 0x43, 0 };
const s32 D_001FE7A0[0x4] = { 0x6425, 0, 0, 0 };

/* round 3 near-miss: 6 words: lw a2 (Col_ShopProc_DrawItemStats stack arg) vs lwc1 f12 order before Text_Draw, 3 sites */

void ShopProc_DrawItemStats(Rec40k *o, s32 a1, u32 mode, s32 id) {
    SpriteRect buf;
    Rec4c c0;
    Rec4c cA;
    Rec4c c9;
    Rec4c c1;
    Rec4c cE;
    Rec4c cD;
    u32 s;

    buf = shop_menu_data_001F3A70.v;
    c0.w = 0x80808080;
    if ((u32)(mode - 1000) <= 1 || mode == 1002) {
        switch (shop_menu_sbss_00202378) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return;
        }
    }
    if (mode < 600) {
        buf.x10 = o->x30;
        buf.x14 = o->x34;
        if (mode == 0) {
            o->x2C[0] = 0x40;
            o->x2C[1] = 0x40;
            o->x2C[2] = 0x40;
        }
        Ui_DrawSprite(o->x28, o, o->x10, o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 0x259:
        break;
    case 0x25A:
        break;
    case 0x25B: {
        R_ShopProc_DrawItemStats *r;
        Rs *q = ((G_ShopProc_DrawItemStats *)MenuLayout_GetSub(0))->x54;

        buf.x10 = o->x38;
        buf.x14 = o->x3C;
        r = &q->r[0];
        Ui_DrawSprite(r->x4, r->x10, r->x20, o->x2C, &buf, 0);
        return;
    }
    case 0x25C: {
        R_ShopProc_DrawItemStats *r;
        Rs *q = ((G_ShopProc_DrawItemStats *)MenuLayout_GetSub(0))->x5C;

        buf.x10 = o->x38;
        buf.x14 = o->x3C;
        r = &q->r[0];
        Ui_DrawSprite(r->x4, r->x10, r->x20, o->x2C, &buf, 0);
        return;
    }
    case 0x25D:
        if (id > 0) {
            f32 f;
            s32 m;

            Item_GetDurability(id);
            m = 0;
            switch (shop_menu_sbss_00202378) {
            case 1:
            case 4:
                f = u2f(*(u8 *)Inventory_GetSlot((s16)id));
                m = 1;
                break;
            case 2:
            case 3:
            case 5:
            case 6:
                f = u2f(*(u8 *)Inventory_GetEntry((s16)id));
                m = 0;
                break;
            case 0:
                break;
            }
            if (Item_GetStatValue(id, m) != 0) {
                cD.w = 0x80404080;
            } else {
                cD.w = 0x80808080;
            }
            sprintf(shop_menu_bss_004BAA70, shop_menu_rodata_001FE748, (s32)f);
            if (Item_GetCategory(id) == 0) {
                strcpy(shop_menu_bss_004BAA70, shop_menu_rodata_001FE750);
            } else if (Item_GetCategory(id) == 1) {
                ItemDefinition *e = &Item_GetTable()[id];

                switch (e->type) {
                case 5:
                case 6:
                    strcpy(shop_menu_bss_004BAA70, shop_menu_rodata_001FE750);
                    break;
                }
            }
            Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 0,
                    *(ColorWord *)&cD);
        }
        break;
    case 0x25E:
        if (id > 0) {
            s32 v = 0;
            ItemDefinition *e = &Item_GetTable()[id];

            if (e != NULL && id != -1) {
                if (e->category == 1) {
                    e = &Item_GetTable()[id];
                    switch (e->type) {
                    case 5:
                    case 6:
                        v = 0;
                        break;
                    default:
                        v = e->max_durability;
                        break;
                    }
                } else if (e->category == 2) {
                    v = e->max_durability;
                }
                cE.w = 0x80808080;
                if (v == 0) {
                    strcpy(shop_menu_bss_004BAA70, shop_menu_rodata_001FE758);
                } else {
                    sprintf(shop_menu_bss_004BAA70, (void *)D_001FE790, v);
                }
                Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 0,
                        *(ColorWord *)&cE);
                return;
            }
        }
        break;
    case 0x25F: {
        R_ShopProc_DrawItemStats *r;
        Rs *q = ((G_ShopProc_DrawItemStats *)MenuLayout_GetSub(0))->x54;

        buf.x10 = o->x38;
        buf.x14 = o->x3C;
        r = &q->r[1];
        Ui_DrawSprite(r->x4, r->x10, r->x20, o->x2C, &buf, 0);
        return;
    }
    case 0x260: {
        R_ShopProc_DrawItemStats *r;
        Rs *q = ((G_ShopProc_DrawItemStats *)MenuLayout_GetSub(0))->x5C;

        buf.x10 = o->x38;
        buf.x14 = o->x3C;
        r = &q->r[1];
        Ui_DrawSprite(r->x4, r->x10, r->x20, o->x2C, &buf, 0);
        return;
    }
    case 0x261:
        if (id > 0) {
            ItemDefinition *e = &Item_GetTable()[id];

            c1.w = 0x80808080;
            sprintf(shop_menu_bss_004BAA70, shop_menu_rodata_001FE768,
                    fptodp(u2f(e->weight) / 10.0f));
            Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 0,
                    *(ColorWord *)&c1);
            return;
        }
        break;
    case 0x2711:
        shop_menu_bss_004BAB9C[0] = o->x38;
        shop_menu_bss_004BABA0[0] = o->x3C;
        shop_menu_bss_004BAB84[0] = 1.0f;
        shop_menu_bss_004BABAC[0] = 0x80FFFFFF;
        D_004BAB88[0] = 1.0f;
        Ui_DrawWindow(shop_menu_bss_004BAB70);
        return;
    case 0x3E8:
        buf.x10 = o->x30;
        buf.x14 = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, o->x2C, &buf, mode);
        return;
    case 0x3E9: {
        c9.w = 0x80808080;
        Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, (void *)D_001FE798, 2,
                *(ColorWord *)&c9);
        return;
    }
    case 0x3EA:
        if (id > 0) {
            ItemDefinition *e = &Item_GetTable()[id];
            u8 *r = Inventory_GetSlot((s16)id);

            cA.w = 0x80808080;
            if (r[5] == 2) {
                sprintf(shop_menu_bss_004BAA70, (void *)D_001FE7A0, 5);
            } else {
                sprintf(shop_menu_bss_004BAA70, (void *)D_001FE7A0, e->unk_06);
            }
            Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 2,
                    *(ColorWord *)&cA);
            return;
        }
        sprintf(shop_menu_bss_004BAA70, shop_menu_rodata_001FE750);
        Text_Draw(((volatile Rec40k *)o)->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 2,
                *(ColorWord *)&c0);
        break;
    }
}

void ShopMenu_DrawRingC(s32 arg, s32 arg1, f32 ang) {
    u32 i;
    L_ShopMenu_DrawRingC *l;
    s8 *base;
    Ent_ShopMenu_DrawRingC e;
    Vec2 q;
    f32 d, a, t, dx, dy;
    s32 c;

    l = ((O_ShopMenu_DrawRingC *)MenuLayout_Get(6))->l;
    base = MenuLayout_GetSub(6);
    Menu_DrawBackground(0);
    shop_menu_sbss_00202378 = arg1;
    shop_menu_sbss_0020237C = arg;
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
            Vec2 p = { 0 };

            p.x = 108.0f;
            p.y = 72.0f;
            q.x = e.x;
            q.y = e.y;
            dx = e.x - 108.0f;
            dy = e.y - 72.0f;
            d = sqrtf(dx * dx + dy * dy);
            t = Vec2_Angle(&q, &p);
            a = t + ang;
            c = (s32)(256.0f * (ang / -2.99f)) + 0x80;
            if (c < 0) {
                c = 0;
            }
            if (c > 0x80) {
                c = 0x80;
            }
            e.b3F = c;
            e.x = 108.0f + d * sinf(a);
            e.y = 72.0f + d * cosf(a);
        }
        Ui_DrawList((void *)(&e), (void *)((base + l->p[i].idx * 8)),
                (void *)(ShopProc_DrawCommand), arg);
    }
}

/* rodata_001FE7CC */
/* rodata_001FE7CC: the game's data at 0x001FE7CC..., one object per label. */
/* used by: ShopProc_DrawCommand */

const s32 D_001FE7CC[0x1] = { 0 };
const s8 D_001FE7D0[0x8] = "BUY\000\000\000\000\000";
const s8 D_001FE7D8[0x5] = "SELL\000";
const s8 D_001FE7E0[0x8] = "PUT\000\000\000\000\000";
const s8 D_001FE7E8[0x5] = "DRAW\000";
const s8 D_001FE7F0[0x8] = "HEALING\000";
const s8 D_001FE7F8[0x8] = "REPAIR";

void ShopProc_DrawCommand(O_ShopProc_DrawCommand *o, s32 sel, u32 id, u32 n) {
    ColorWord c1;
    ColorWord c2;
    SpriteRect t;
    E_ShopProc_DrawCommand *e;
    s32 k;

    t = shop_menu_data_001F3A50.v[0];
    shop_menu_sbss_0020235C += 0.1f;
    if (id < 2000) {
        t.x10 = o->x30;
        t.x14 = o->x34;
        if (id == 0) {
            o->c.b[0xC - 0xC] = 0x40;
            o->c.b[0xD - 0xC] = 0x40;
            o->c.b[0xE - 0xC] = 0x40;
        }
        switch (shop_menu_sbss_00202378) {
        case 0:
        case 1:
            break;
        case 2:
            if (id == 0x1FD) {
                return;
            }
            break;
        case 3:
            if (sel == 100) {
                return;
            }
            break;
        case 4:
            if (sel == 100) {
                return;
            }
            break;
        case 5:
            if (id == 0x1FD) {
                return;
            }
            if (sel == 100) {
                return;
            }
            break;
        case 6:
            if (id == 0x1FB) {
                return;
            }
            if (id == 0x1FC) {
                return;
            }
            if (id == 0x1FD) {
                return;
            }
            if (sel == 100) {
                return;
            }
            break;
        }
        Ui_DrawSprite(o->x28, (s8 *)o, o->x10, &o->c, &t, id);
    }
    if (n == id - 1500) {
        shop_menu_sbss_00202368 = 32.0f + o->x38 + 75.0f * sinf(0.1f * shop_menu_sbss_0020235C);
        shop_menu_sbss_00202364 = 32.0f + o->x3C + 75.0f * cosf(0.1f * shop_menu_sbss_0020235C);
        e = ((G_ShopProc_DrawCommand *)MenuLayout_GetSub(6))->x34;
        t.x10 = o->x38;
        t.x14 = o->x3C;
        t.x0[3] = 1.0f;
        t.x0[0] = 1.0f;
        Color_Pulse(hud_draw_sbss_002020D4, &o->c);
        Ui_DrawSprite(e->x4, e->x10, e->x20, &o->c, &t, id);
    }
    if (n == id - 500) {
        shop_menu_sbss_00202370 =
                32.0f + o->x38 + 75.0f * sinf(3.14f + 0.1f * shop_menu_sbss_0020235C);
        shop_menu_sbss_0020236C =
                32.0f + o->x3C + 75.0f * cosf(3.14f + 0.1f * shop_menu_sbss_0020235C);
        if (n != 4) {
            shop_menu_sbss_00202368 = 32.0f + o->x38 + 75.0f * sinf(0.1f * shop_menu_sbss_0020235C);
            shop_menu_sbss_00202364 = 32.0f + o->x3C + 75.0f * cosf(0.1f * shop_menu_sbss_0020235C);
        }
        k = 0;
        switch (n) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            k = 0;
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            k = 1;
            break;
        }
        e = &((G_ShopProc_DrawCommand *)MenuLayout_GetSub(6))->x34[k];
        t.x10 = o->x38;
        t.x14 = o->x3C;
        t.x0[3] = 1.0f;
        t.x0[0] = 1.0f;
        Color_Pulse(hud_draw_sbss_002020D4, &o->c);
        Ui_DrawSprite(e->x4, e->x10, e->x20, &o->c, &t, id);
    }
    if (id == 5000) {
        c1.w = 0x80808080;
        c1.b[3] = o->c.b[3] * 2;
        switch (shop_menu_sbss_00202378) {
        case 0:
            break;
        case 1:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7D0);
            break;
        case 2:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7D8);
            break;
        case 3:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7E0);
            break;
        case 4:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7E8);
            break;
        case 5:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7F0);
            break;
        case 6:
            strcpy(shop_menu_bss_004BAA70, (s8 *)D_001FE7F8);
            break;
        }
        Text_Draw(o->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 0, c1);
    }
    if (sel == 100) {
        c2.w = 0x80808080;
        c2.b[3] = o->c.b[3] * 2;
        if (id == 100) {
            Text_Draw(o->x38, o->x3C, 0.9f, (void *)D_001FE798, 0, c2);
        }
        if (id == 0x65) {
            sprintf(shop_menu_bss_004BAA70, (void *)D_001FE7A0, PlayerData_GetCunes());
            Text_Draw(o->x38, o->x3C, 0.9f, shop_menu_bss_004BAA70, 2, c2);
        }
    }
}

void Menu_DrawItemDesc(s32 on, s32 id) {
    T_Menu_DrawItemDesc t;
    Word1b col;
    s8 *s = (s8 *)DbItem_FindA(id);

    if (s == NULL) {
        return;
    }
    TextParam_Init(&t, s, strlen(s));
    t.x0 = 598.0f;
    t.x4 = 286.0f;
    t.x8.a = 2;
    t.x24 = 1.0f;
    t.x20 = 1.1f;
    t.x14 = 4096.0f;
    t.xE = 100;
    col.w = 0x80808080;
    if (on) {
        shop_menu_sbss_00202358 += 0x10;
        if (shop_menu_sbss_00202358 > 0x80) {
            shop_menu_sbss_00202358 = 0x80;
        }
    } else {
        shop_menu_sbss_00202358 = 0;
    }
    col.c.a = shop_menu_sbss_00202358;
    Text_Render((void *)(&t), col);
}

void Menu_ResetDescScroll(void) {
    shop_menu_sbss_00202358 = 0;
}

void Menu_DrawItemFrame(f32 f, s32 a0) {
    Rec40l it;
    u32 i;
    List *l;
    s32 base;

    l = ((Res *)MenuLayout_Get(0))->list;
    base = (s32)MenuLayout_GetSub(0);
    for (i = 0; i < l->n; i++) {
        it = l->items[i];
        it.f2C -= 80.0f * f;
        Ui_DrawList((void *)(&it), (void *)((void *)(base + l->items[i].idx * 8)),
                (void *)(MenuProc_DrawLabel), a0);
    }
}

SpriteRect D_001F3A30 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

void MenuProc_DrawLabel(Rec40k *o, s32 a1, u32 mode, Rec4c a3) {
    SpriteRect buf;
    Rec4c col;
    s32 id = a3.w;

    if (mode < 0x2BC) {
        buf = D_001F3A30;
        buf.x10 = o->x30;
        buf.x14 = o->x34;
        Ui_DrawSprite(o->x28, o, o->x10, o->x2C, &buf, mode);
        return;
    }
    switch (mode) {
    case 0x2BC:
        if (id == 100) {
            id = 10;
        }
        col.w = 0x80808080;
        Text_Draw(o->x38, o->x3C, 0.8f, (void *)((s32)(void *)Msg_GetText(id + 0x50)), 1,
                *(ColorWord *)&col);
        break;
    case 0x2BD:
        break;
    }
}

/* .data */
U_gShopMenuData_001F3A50 shop_menu_data_001F3A50 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };

U_gShopMenuData_001F3A70 shop_menu_data_001F3A70 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };

U_gShopMenuData_001F3A90 shop_menu_data_001F3A90 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };

SpriteRect shop_menu_data_001F3AB0[0x1] = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };
s32 shop_menu_sdata_00201E50 = -1;
