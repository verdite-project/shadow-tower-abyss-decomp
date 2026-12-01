#include "game/item.h"
#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef UiArg Arg;

typedef struct {
    u32 id;
    s32 x;
    s32 y;
} Ent_DbItem_ResetLayout;

typedef struct {
    s32 h0;
    u32 n;
    s32 h8;
    s32 hC;
    Ent_DbItem_ResetLayout e[1];
} Tbl;

typedef struct {
    u8 pad[0x1C];
    UiList *l;
} O;

typedef struct {
    Vec v0;
    Vec v10;
    u8 pad20[8];
    s32 x28;
    UiColor x2C;
    f32 x30, x34, x38, x3C;
} A;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    Vec x10;
    Vec x20;
} B;

typedef struct {
    u8 pad[0x54];
    u8 *x54;
} P_DbMapProc_DrawInfo;

typedef struct {
    u8 pad[0xE];
    u8 xE;
} G;

typedef struct {
    s32 x0;
    u32 n;
} P_DbMap_ResetLayout;

extern s32 databook_item_draw_sdata_00201D3C;
extern s32 databook_item_reset_sbss_00202190;
extern f32 databook_item_reset_bss_004A1884[];
extern f32 D_004A1888[];
extern u32 sound_sbss_002022B8;
extern s32 databook_item_reset_bss_004A1450[0xc8];
extern s32 databook_item_reset_bss_004A18B0[0x4];
extern s8 databook_item_reset_bss_004A1770[0x100];
extern s8 databook_item_reset_bss_004A1870[0x40];
extern f32 databook_item_reset_bss_004A189C[];
extern f32 databook_item_reset_bss_004A18A0[];
extern u32 databook_item_reset_bss_004A18AC[];
extern f32 databook_item_reset_bss_004A18B8[];

void DbMap_DrawRing(s32 arg, f32 ang);
void DbMapProc_DrawInfo(A *o, s32 mode, u32 kind);
void DbMap_Update(Rec10c *m);
void DbMap_ResetLayout(void);
s8 *DbMap_GetListName(s32 a);
void DbMap_BuildList(void);
void DbMapProc_Pos(s32 arg0, void *arg1, void *arg2);
s32 UiAnim_SetTarget(f32, s32, s32);
void Text_Draw(f32, void *, f32, f32, s32, u32);
void Menu_DrawFrame(f32, s32, s32, s32);
O *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *, s8 *, void (*)(void), s32);
G *PlayerData_Get(void);
void Snd_PlaySe(s32, s32);

/* .rodata */

/* .bss */
s32 databook_item_reset_bss_004A18B0[0x4];
s8 databook_item_reset_bss_004A1870[0x40];
s8 databook_item_reset_bss_004A1770[0x100];
s32 databook_item_reset_bss_004A1450[0xc8];
s32 databook_item_reset_sbss_002021A8;
u32 databook_item_reset_sbss_002021A4;

/* DbItem_ResetLayout___ */

/* DbItem_ResetLayout___ */
/* DbItem_ResetLayout__ */

/* DbItem_ResetLayout__ */

void DbItem_ResetLayout(void) {
    Qword2 q;
    Arg a;
    Tbl *t;
    Ent_DbItem_ResetLayout *e;
    u32 i;
    s32 hit;
    u32 cnt;

    t = (Tbl *)DbItem_GetCount();
    if (t != 0) {
        hit = 0;
        cnt = 0;
        e = t->e;
        for (i = 0; i < t->n; i++, e++) {
            if (e->id >= 100) {
                if (Save_TestItemBit(e->id) != 0) {
                    hit++;
                }
                cnt++;
            }
        }
        databook_item_reset_sbss_00202190 = (u32)(hit * 100) / cnt;
        q = databook_item_reset_data_001F2F40;
        a.fn = DbItem_GetListName;
        a.f = -3.0f;
        a.cb = DbItemProc_Pos;
        a.a = 0;
        a.b = 0;
        a.p = databook_item_draw_sdata_00201D3C;
        a.n = databook_item_draw_sbss_00202198;
        UiAnim_SetColor(databook_item_draw_sdata_00201D38, &q, &a);
        UiAnim_SetVisible(databook_item_draw_sdata_00201D38, 1, 1);
        UiAnim_SetTarget(databook_item_draw_bss_004A1430[0], databook_item_draw_sdata_00201D38, 1);
    }
}

char *DbItem_GetListName(s32 i) {
    if (i < 0) {
        return "\201H\201H\201H\201H"; /* ？？？？ */
    }
    if (Save_TestItemBit(i)) {
        return DbItem_Find(i);
    }
    return "\201H\201H\201H\201H"; /* ？？？？ */
}

void DbItem_LoadEntry(s32 a0) {
    s32 r;
    ItemDefinition *e;
    s32 i;
    ItemDefinition *base;
    s32 v;

    base = Item_GetTable();
    databook_item_draw_sbss_00202198 = 0;
    memset(((s32 *)databook_item_draw_sdata_00201D3C), -1, 4);
    for (i = 100; i < 0x400; i++) {
        Inventory_GetEntry(ItemSort_GetCount(i));
        e = &base[ItemSort_GetCount(i)];
        if (e->weight > 0 && (a0 >= 2 || e->category == 2)) {
            if (a0 < 2 || a0 >= 9 || (e->category == 1 && e->type == a0 - 2)) {
                v = ItemSort_GetCount(i);
                if (v < 0) {
                    r = 0;
                } else {
                    r = Save_TestItemBit(v);
                }
                if (r != 0) {
                    ((s32 *)databook_item_draw_sdata_00201D3C)[databook_item_draw_sbss_00202198] =
                            v;
                } else {
                    ((s32 *)databook_item_draw_sdata_00201D3C)[databook_item_draw_sbss_00202198] =
                            -1;
                }
                databook_item_draw_sbss_00202198++;
            }
        }
    }
}

void DbItemProc_Pos(s32 arg0, void *arg1, void *arg2) {
    void *sp4C;

    UiAnim_Get(0, &sp4C);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32)(M2C_FIELD(arg2, f32 *, 8) - (f32)arg0);
}

void DbMap_Draw(u8 *arg0) {
    ColorWord c;
    s32 s;

    s = databook_item_reset_bss_004A1450[databook_item_reset_bss_004A18B0[0]];
    Menu_SetFlags(0xE);
    if (arg0[8] == 0x19) {
        databook_item_reset_sdata_00201D44 =
                Approachf(databook_item_reset_sdata_00201D44, -0.02f, 3.5f);
    } else {
        databook_item_reset_sdata_00201D44 =
                Approachf(databook_item_reset_sdata_00201D44, -2.99f, 3.5f);
    }
    if (!(databook_item_reset_sdata_00201D44 <= -2.99f)) {
        DbMap_DrawRing(s, databook_item_reset_sdata_00201D44);
    }
    if (s >= 0) {
        s32 h = (s32)DbMap_GetName(s);

        c.w = 0x80FFFFFF;
        Text_Draw(622.0f, (void *)h, 17.0f, 1.0f, 2, *(u32 *)&c);
    }
    UiAnim_UpdateAll();
    Menu_DrawFrame(databook_item_reset_sdata_00201D44, 1, databook_item_reset_sbss_002021A8,
            databook_item_reset_bss_004A18B0[0]);
}

void DbMap_DrawRing(s32 arg, f32 ang) {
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

            if (e.x4 == 100 || e.x4 == 200) {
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
        Ui_DrawList(&e, base + l->items[i].x0 * 8, DbMapProc_DrawInfo, arg);
    }
}

static inline s32 any(u32 k) {
    u32 i;

    for (i = 0; (s32)i < 10; i++) {
        if (!(MapState_IsVisited(k * 10 + i) != 0) == 0) {
            return 1;
        }
    }
    return 0;
}

void DbMapProc_DrawInfo(A *o, s32 mode, u32 kind) {
    SpriteRect s;
    UiColor col;
    s32 n;
    s32 k;
    f32 f;
    u32 c;
    B *b;

    s = databook_item_reset_data_001F2FE0;
    n = databook_item_reset_bss_004A1450[databook_item_reset_bss_004A18B0[0]] * 10;
    {
        s8 buf[0x100] = { 0 };

        if (kind < 300) {
            if (PlayerData_Get()->xE == 0 && mode == 200) {
                return;
            }
            s.x10 = o->x30;
            s.x14 = o->x34;
            if (kind == 0) {
                o->x2C.x0b_ = 0x40;
                o->x2C.x1 = 0x40;
                o->x2C.x2 = 0x40;
            }
            Ui_DrawSprite(o->x28, &o->v0, &o->v10, &o->x2C, &s, kind);
            return;
        }
        if (kind == 500) {
            b = (B *)(((P_DbMapProc_DrawInfo *)MenuLayout_GetSub(0))->x54 + 0x390);
            col.x0 = 0x30808080;
            s.x10 = o->x38;
            s.x14 = o->x3C;
            Ui_DrawSprite(b->x4, &b->x10, &b->x20, &col, &s, kind);
        }
        if (kind == 501) {
            col.x0 = 0x80808080;
            sprintf(buf, "%d \201\223", databook_item_reset_sbss_002021A4); /* %d ％ */
            Text_Draw(o->x38, buf, o->x3C, 0.9f, 2, col.x0);
        }
        if (mode == 100) {
            if (kind == 400) {
                col.x0 = 0x80808080;
                strcpy(buf, "\201@\201@\223G\237r\226\305\227\246"); /* 敵殲滅率 */
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
            }
            if (kind == 401) {
                col.x0 = 0x80808080;
                if (n < 0) {
                    strcpy(databook_item_reset_bss_004A1770,
                            "  \201H\201H\201H\201H"); /* ？？？？ */
                    strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                } else {
                    k = n / 10;
                    if (any(n / 10)) {
                        c = MapState_GetBestKillRate(k * 10);
                        f = 100.0f * (u2f(c) / (f32)DbMap_GetKillRate(k));
                        if (DbMap_GetKillRate(k) == 0) {
                            sprintf(buf, "--- \201\223", (s32)f); /* --- ％ */
                        } else {
                            sprintf(buf, "%3d \201\223", (s32)f); /* %3d ％ */
                        }
                    } else {
                        strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    }
                }
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
            }
        }
        if (PlayerData_Get()->xE != 0 && mode == 200) {
            if (kind == 400) {
                col.x0 = 0x80808080;
                strcpy(buf, "\201@\215\305\215\202\237r\226\305\227\246"); /* 最高殲滅率 */
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
            }
            if (kind == 401) {
                col.x0 = 0x80808080;
                if (n < 0) {
                    strcpy(databook_item_reset_bss_004A1770,
                            "  \201H\201H\201H\201H"); /* ？？？？ */
                    strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                } else {
                    k = n / 10;
                    if (any(n / 10)) {
                        c = MapState_GetKillCount(k * 10);
                        f = 100.0f * (u2f(c) / (f32)DbMap_GetKillRate(k));
                        if (DbMap_GetKillRate(k) == 0) {
                            sprintf(buf, " --- \201\223", (s32)f); /* --- ％ */
                        } else {
                            sprintf(buf, " %3d \201\223", (s32)f); /* %3d ％ */
                        }
                    } else {
                        strcpy(buf, "  \201H\201H\201H\201H"); /* ？？？？ */
                    }
                }
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
            }
        }
        if (kind == 10001) {
            databook_item_reset_bss_004A189C[0] = o->x38;
            databook_item_reset_bss_004A18A0[0] = o->x3C;
            databook_item_reset_bss_004A1884[0] = 1.25f;
            databook_item_reset_bss_004A18AC[0] = 0x80FFFFFF;
            D_004A1888[0] = 1.25f;
            Ui_DrawWindow(databook_item_reset_bss_004A1870);
        }
    }
}

void DbMap_UpdateWrap(s32 arg0) {
    DbMap_Update((void *)arg0);
}

void DbMap_Update(Rec10c *m) {
    s32 sel;
    s32 old;

    switch (m->x0) {
    case 0x19:
        databook_item_reset_bss_004A18B0[0] = 0;
        DbMap_BuildList();
        DbMap_ResetLayout();
        break;
    case 0x16:
        old = databook_item_reset_bss_004A18B0[0];
        sel = old;
        if (m->x4 & 0x4000) {
            Ui_SetOffset(-2, -2);
            Snd_PlaySe(0x69, m->xE);
            m->x8 = 0x18;
            m->x4 = 0;
            m->x0 = 0x1A;
            UiAnim_SetVisible(0, 0, 1);
            return;
        }
        if (m->x4 & 0x10) {
            sel = old - 1;
        } else if (m->x4 & 0x40) {
            sel = old + 1;
        }
        if (databook_item_reset_sbss_002021A8 != 0) {
            sel = (sel + databook_item_reset_sbss_002021A8) % databook_item_reset_sbss_002021A8;
        }
        if (UiAnim_SetTarget(old, 0, 0)) {
            if (databook_item_reset_bss_004A18B0[0] != sel) {
                Snd_PlaySe(0x66, m->xE);
            }
            databook_item_reset_bss_004A18B0[0] = sel;
        } else {
            databook_item_reset_bss_004A18B8[0] = 10.0f;
        }
        break;
    }
    Ui_LoadAreaImage(databook_item_reset_bss_004A1450[databook_item_reset_bss_004A18B0[0]] * 10);
}

void DbMap_ResetLayout(void) {
    Qword2 q;
    Arg a;
    P_DbMap_ResetLayout *p;
    u32 i;
    u32 j;
    s32 cnt;
    s32 found;

    Ui_SetOffset(sound_sbss_002022B8 / 10, -2);
    p = (P_DbMap_ResetLayout *)DbMap_GetCount();
    if (p != 0) {
        cnt = 0;
        for (i = 1; i < p->n + 1; i++) {
            found = 0;
            for (j = 0; j < 10; j++) {
                if (MapState_IsVisited(j + i * 10)) {
                    found = 1;
                }
            }
            if (found) {
                cnt++;
            }
        }
        databook_item_reset_sbss_002021A4 = (u32)(cnt * 100) / p->n;
        q = databook_item_reset_data_001F2FC0;
        a.p = (s32)databook_item_reset_bss_004A1450;
        a.fn = DbMap_GetListName;
        a.f = -3.0f;
        a.cb = DbMapProc_Pos;
        a.a = 0;
        a.b = 0;
        a.n = databook_item_reset_sbss_002021A8;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 1);
        UiAnim_SetTarget(databook_item_reset_bss_004A18B0[0], 0, 1);
    }
}

s8 *DbMap_GetListName(s32 a) {
    s32 i;
    s32 found;
    s32 k;

    if (a < 0) {
        return "  \201H\201H\201H\201H"; /* ？？？？ */
    }
    found = 0;
    for (i = 0, k = a * 10; i < 10; i++, k++) {
        if (MapState_IsVisited(k)) {
            found = 1;
        }
    }
    if (found) {
        sprintf(databook_item_reset_bss_004A1770, "%s", DbMap_GetLocationName(a));
        return databook_item_reset_bss_004A1770;
    }
    return "  \201H\201H\201H\201H"; /* ？？？？ */
}

void DbMap_BuildList(void) {
    s32 *p;
    u32 i;
    u32 j;
    s32 found;
    s32 base;

    p = (P_DbMap_ResetLayout *)DbMap_GetCount();
    if (p != 0) {
        databook_item_reset_sbss_002021A8 = 0;
        for (i = 1; i < (u32)(p[1] + 1); i++) {
            found = 0;
            for (j = 0; j < 10; j++) {
                if (MapState_IsVisited(i * 10 + j) != 0) {
                    found = 1;
                }
            }
            if (found != 0) {
                databook_item_reset_bss_004A1450[databook_item_reset_sbss_002021A8] = i;
            } else {
                databook_item_reset_bss_004A1450[databook_item_reset_sbss_002021A8] = -1;
            }
            databook_item_reset_sbss_002021A8++;
        }
    }
}

void DbMapProc_Pos(s32 arg0, void *arg1, void *arg2) {
    void *sp4C;

    UiAnim_Get(0, &sp4C);
    M2C_FIELD(arg1, f32 *, 0x14) = (f32)(M2C_FIELD(arg2, f32 *, 8) - (f32)arg0);
}

/* .data */
u8 databook_item_reset_data_001F2F00[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0,
    0xa5, 0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80,
    0x3f, 0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0 };

Qword2 databook_item_reset_data_001F2F40 = { .w = { 0, 5, 0, (u32)databook_item_reset_data_001F2F00,
                                                     7, 0xc0400000, 0, 0 } };

f32 databook_item_reset_sdata_00201D44 = -2.99f;
