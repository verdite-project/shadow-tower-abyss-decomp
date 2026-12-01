#include "m2c.h"
#include "game/data.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/item.h"
#include "game/player.h"
#include "game/save.h"

typedef struct {
    u8 pad[0x20];
    UiList *l;
} O;

typedef UiArg Arg;

typedef struct {
    s32 state;
    s32 btn;
    s8 x8;
    s8 pad[5];
    u8 xE;
} P;

extern s32 *databook_item_draw_sdata_00201D3C;
extern Flags8 D_004A1444[];
extern s32 databook_item_draw_bss_004A1434[];
extern s32 databook_item_draw_bss_004A1438[];
extern f32 databook_item_draw_bss_004A143C[];

void Menu_DrawFrame(f32, s32, s32, s32);
void Menu_DrawStatRing(f32, f32 *, f32 *, f32 *, f32 *);
O *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void DbItemProc_DrawInfo(s8 *o, s32 sel, u32 id, s32 n);
void Ui_DrawList(UiElem *, s8 *, void (*)(void), s32);
s32 UiAnim_SetTarget(f32, s32, s32);
void Ui_LoadItemImage(s32);
void Snd_PlaySe(s32, u8);

void DbItem_DrawStats(f32 arg0) {
    f32 a[4];
    f32 b[4];
    f32 c[4];
    f32 d[4];
    s32 id;
    s32 ok;
    s32 m;
    f32 t;

    Equip_CalcStatBars(
            a, b, c, d, databook_item_draw_sdata_00201D3C[databook_item_draw_bss_004A1430[0]]);
    id = databook_item_draw_sdata_00201D3C[databook_item_draw_bss_004A1430[0]];
    if (id < 0) {
        ok = 0;
    } else {
        ok = Save_TestItemBit(id);
    }
    if (ok != 0) {
        Menu_DrawStatRing(arg0, a, b, c, d);
    } else {
        memset(a, -1, 0x10);
        memset(b, -1, 0x10);
        Menu_DrawStatRing(arg0, a, b, NULL, NULL);
    }
    if (databook_item_draw_bss_004A1434[0] == 1) {
        databook_item_draw_sbss_002021A0 = 10.0f;
    }
    if (!(databook_item_draw_sbss_002021A0 <= 0.0f)) {
        databook_item_draw_sbss_002021A0 -= 1.0f;
        databook_item_draw_sbss_0020219C =
                Approachf(databook_item_draw_sbss_0020219C, -2.99f, 3.5f);
    } else {
        databook_item_draw_sbss_0020219C =
                Approachf(databook_item_draw_sbss_0020219C, -0.02f, 3.5f);
    }
    Menu_DrawFrame(arg0 + databook_item_draw_sbss_0020219C, 1, databook_item_draw_sbss_00202198,
            databook_item_draw_bss_004A1430[0]);
    t = arg0 + databook_item_draw_sbss_0020219C;
    m = databook_item_draw_sdata_00201D38;
    Menu_DrawItemFrame(t, m == 1 ? -1 : m);
}

void DbItem_DrawRing(s32 arg, f32 ang) {
    u32 i;
    UiList *l;
    s8 *base;
    UiElem e;
    Vec2 q;
    f32 d, a, t, dx, dy;

    l = MenuLayout_Get(2)->l;
    base = MenuLayout_GetSub(2);
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        e = l->items[i];
        {
            Vec2 p = { 0 };

            if (e.x4 == 100) {
                p.x = -70.0f;
                p.y = 276.0f;
                q.x = e.x2C;
                q.y = e.x30;
                dx = e.x2C - -70.0f;
                dy = e.x30 - 276.0f;
                d = sqrtf(dx * dx + dy * dy);
                t = Vec2_Angle(&q, &p);
                a = t + ang;
                e.x2C = -70.0f + d * sinf(a);
                e.x30 = 276.0f + d * cosf(a);
            } else {
                p.x = 735.0f;
                p.y = 129.0f;
                q.x = e.x2C;
                q.y = e.x30;
                dx = e.x2C - 735.0f;
                dy = e.x30 - 129.0f;
                d = sqrtf(dx * dx + dy * dy);
                t = Vec2_Angle(&q, &p);
                a = t + ang;
                e.x2C = 735.0f + d * sinf(a);
                e.x30 = 129.0f + d * cosf(a);
            }
        }
        Ui_DrawList(&e, base + l->items[i].x0 * 8, DbItemProc_DrawInfo, arg);
    }
}

typedef struct {
    u8 pad[4];
    s32 x4;
    u8 pad8[8];
    u8 x10[0x10];
    u8 x20[0x10];
} Sprite_DbItemProc_DrawInfo;

typedef struct {
    u8 p0[0x54];
    Sprite_DbItemProc_DrawInfo *x54;
    u8 p58[4];
    Sprite_DbItemProc_DrawInfo *x5C;
} Sub_DbItemProc_DrawInfo;

extern s32 databook_item_reset_sbss_00202190;
extern u8 db_item_proc_draw_info_bss_004A13F0[0x40];

void Text_Draw(f32, f32, f32, s8 *, s32, u32);
ItemDefinition *Item_GetTable(void);

void DbItemProc_DrawInfo(s8 *o, s32 sel, u32 id, s32 n) {
    s32 k = (s16)n;
    SpriteRect t = db_item_proc_draw_info_data_001F2F60[0];
    s8 buf[0x100] = { 0 };
    ColorWord col;
    Sprite_DbItemProc_DrawInfo *q;
    ItemDefinition *e;
    ItemDefinition *r;

    if (id < 300) {
        t.x10 = *(f32 *)(o + 0x30);
        t.x14 = *(f32 *)(o + 0x34);
        if (id == 0) {
            o[0x2C] = 0x40;
            o[0x2D] = 0x40;
            o[0x2E] = 0x40;
        }
        Ui_DrawSprite(*(s32 *)(o + 0x28), o, o + 0x10, o + 0x2C, &t, id);
        return;
    }
    if (id == 500) {
        q = &((Sub_DbItemProc_DrawInfo *)MenuLayout_GetSub(0))->x54[19];
        col.w = 0x30808080;
        t.x10 = *(f32 *)(o + 0x38);
        t.x14 = *(f32 *)(o + 0x3C);
        Ui_DrawSprite(q->x4, q->x10, q->x20, &col, &t, id);
    }
    if (id == 0x1F5) {
        col.w = 0x80808080;
        sprintf(buf, "%d \201\223", databook_item_reset_sbss_00202190); /* %d ％ */
        Text_Draw(*(f32 *)(o + 0x38), *(f32 *)(o + 0x3C), 0.9f, buf, 2, col.w);
    }
    switch (id) {
    case 0x12C:
        q = &((Sub_DbItemProc_DrawInfo *)MenuLayout_GetSub(0))->x54[sel + 15];
        col.w = 0x30808080;
        t.x10 = *(f32 *)(o + 0x38);
        t.x14 = *(f32 *)(o + 0x3C);
        Ui_DrawSprite(q->x4, q->x10, q->x20, &col, &t, id);
        break;
    case 0x12D:
        q = &((Sub_DbItemProc_DrawInfo *)MenuLayout_GetSub(0))->x5C[sel + 15];
        col.w = 0x30808080;
        t.x0[0] = 1.1f;
        t.x0[3] = 1.0f;
        t.x10 = *(f32 *)(o + 0x38) - 5.0f;
        t.x14 = *(f32 *)(o + 0x3C) - 4.0f;
        Ui_DrawSprite(q->x4, q->x10, q->x20, &col, &t, id);
        break;
    }
    switch (sel) {
    case 0:
        switch (id) {
        case 0x2711:
            ((Rec40i *)db_item_proc_draw_info_bss_004A13F0)->x2C = *(f32 *)(o + 0x38);
            ((Rec40i *)db_item_proc_draw_info_bss_004A13F0)->x30 = *(f32 *)(o + 0x3C);
            ((Rec40i *)db_item_proc_draw_info_bss_004A13F0)->x14 = 1.25f;
            ((Rec40i *)db_item_proc_draw_info_bss_004A13F0)->x18 = 1.25f;
            ((Rec40i *)db_item_proc_draw_info_bss_004A13F0)->x3C = 0x80FFFFFF;
            Ui_DrawWindow((Rec40i *)db_item_proc_draw_info_bss_004A13F0);
            break;
        }
        break;
    case 1:
        switch (id) {
        case 0x12F:
            if (n > 0) {
                e = Item_GetTable() + n;
                if (Item_GetCategory((s16)k) == 0) {
                    strcpy(buf, "---");
                } else if (Item_GetCategory((s16)k) == 1) {
                    r = Item_GetTable() + (s16)k;
                    sprintf(buf, "%d", r->x3C);
                    switch (r->x20) {
                    case 5:
                    case 6:
                        strcpy(buf, "---");
                        break;
                    }
                } else {
                    sprintf(buf, "%d", e->x3C);
                }
                col.w = 0x80808080;
                Text_Draw(
                        *(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 0, col.w);
            }
            break;
        case 0x130:
            break;
        }
        break;
    case 2:
        switch (id) {
        case 0x12E:
            if (n > 0) {
                e = Item_GetTable() + n;
                col.w = 0x80808080;
                /* float to double: an fptodp call generated with stale argument
                 * registers (tools/mwcc_state.py, config/game_cflags.txt) */
                sprintf(buf, "%3.1f", e->x4 / 10.0f);
                Text_Draw(
                        *(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 2, col.w);
            } else {
                col.w = 0x80808080;
                strcpy(buf, "---");
                Text_Draw(
                        *(f32 *)(o + 0x38) - 20.0f, *(f32 *)(o + 0x3C) - 4.0f, 0.9f, buf, 2, col.w);
            }
            break;
        }
        break;
    }
}

void DbItem_Update();

void DbItem_Open(s32 arg0) {
    Qword2 q;
    Arg a;

    if (!(databook_item_draw_bss_004A143C[0] <= 0.0f)) {
        databook_item_draw_bss_004A143C[0] -= 1.0f;
        D_004A1444[0].f.b1 = 0;
    } else {
        switch (databook_item_draw_bss_004A1434[0]) {
        case 1:
            databook_item_draw_bss_004A1430[0] = 0;
            databook_item_draw_sdata_00201D38 = databook_item_draw_bss_004A1438[0];
            DbItem_LoadEntry(databook_item_draw_sdata_00201D38);
            q = databook_item_reset_data_001F2F40;
            a.fn = DbItem_GetListName;
            a.f = -3.0f;
            a.cb = DbItemProc_Pos;
            a.a = 0;
            a.b = 0;
            a.p = (s32)databook_item_draw_sdata_00201D3C;
            a.n = databook_item_draw_sbss_00202198;
            UiAnim_SetColor(databook_item_draw_sdata_00201D38, &q, &a);
            UiAnim_SetVisible(databook_item_draw_sdata_00201D38, 1, 1);
            UiAnim_SetTarget(
                    databook_item_draw_bss_004A1430[0], databook_item_draw_sdata_00201D38, 1);
        }
        databook_item_draw_bss_004A1434[0] = 0;
        databook_item_draw_bss_004A1438[0] = 0;
        D_004A1444[0].f.b1 = 1;
        databook_item_draw_bss_004A1440[0] += 8.0f;
        if (!(databook_item_draw_bss_004A1440[0] <= 128.0f)) {
            databook_item_draw_bss_004A1440[0] = 128.0f;
        }
    }
    if (D_004A1444[0].f.b1) {
        DbItem_Update(arg0);
    }
}

void DbItem_Update(P *p) {
    s32 sel;

    switch (p->state) {
    case 25:
        databook_item_draw_sdata_00201D38 = 6;
        databook_item_draw_bss_004A1430[0] = 0;
        databook_item_draw_sbss_00202194 = 0;
        DbItem_LoadEntry(6);
        DbItem_ResetLayout();
        break;
    case 22:
        sel = databook_item_draw_bss_004A1430[0];
        if (p->btn & 0x4000) {
            Snd_PlaySe(0x69, p->xE);
            p->x8 = 0x18;
            p->btn = 0;
            p->state = 0x1A;
            UiAnim_SetVisible(databook_item_draw_sdata_00201D38, 0, 1);
            return;
        }
        if (p->btn & 0x10) {
            sel--;
        } else if (p->btn & 0x40) {
            sel++;
        } else if (p->btn & 0x480) {
            databook_item_draw_bss_004A1430[0] = 0;
            databook_item_draw_bss_004A1434[0] = 1;
            databook_item_draw_sbss_00202194--;
            databook_item_draw_bss_004A1438[0] =
                    ItemSort_GetEntry(7, &databook_item_draw_sbss_00202194);
            *(s32 *)databook_item_draw_bss_004A1440 = 0;
            UiAnim_SetVisible(databook_item_draw_sdata_00201D38, 0, 1);
            Snd_PlaySe(0x66, p->xE);
            p->btn = 0;
        } else if (p->btn & 0x820) {
            databook_item_draw_bss_004A1430[0] = 0;
            databook_item_draw_bss_004A1434[0] = 1;
            databook_item_draw_sbss_00202194++;
            databook_item_draw_bss_004A1438[0] =
                    ItemSort_GetEntry(7, &databook_item_draw_sbss_00202194);
            *(s32 *)databook_item_draw_bss_004A1440 = 0;
            UiAnim_SetVisible(databook_item_draw_sdata_00201D38, 0, 1);
            Snd_PlaySe(0x66, p->xE);
            p->btn = 0;
        }
        if (databook_item_draw_sbss_00202198 != 0) {
            sel = (sel + databook_item_draw_sbss_00202198) % databook_item_draw_sbss_00202198;
        }
        if (UiAnim_SetTarget(databook_item_draw_bss_004A1430[0], databook_item_draw_sdata_00201D38,
                    0) != 0) {
            if (databook_item_draw_bss_004A1430[0] != sel) {
                Snd_PlaySe(0x66, p->xE);
            }
            databook_item_draw_bss_004A1430[0] = sel;
        }
        p->btn = 0;
        break;
    }
    Ui_LoadItemImage(databook_item_draw_sdata_00201D3C[databook_item_draw_bss_004A1430[0]]);
}

/* .rodata */

/* .bss */
f32 databook_item_draw_bss_004A1440[0x4];
s32 databook_item_draw_bss_004A1430[0x4];
u8 db_item_proc_draw_info_bss_004A13F0[0x40];
