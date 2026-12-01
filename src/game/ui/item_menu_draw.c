#include "game/item.h"
#include "m2c.h"
#include "game/player.h"
#include "game/sound.h"
#include "game/ui.h"
#include "game/math.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"
#include "game/data.h"

extern u8 equip_draw_bss_00496B60[0x1000];
extern u8 equip_draw_bss_00495B60[0x1000];

typedef void (*Fn)(void);

typedef struct {
    s32 idx;
    s32 x4;
    s32 x8[9];
    f32 f2C;
    s32 x30[4];
} A;

typedef struct {
    s32 idx;
    s32 x4;
    s32 x8;
    f32 fC;
    s32 x10[12];
} B;

typedef struct {
    u32 n;
    A *e;
} LA;

typedef struct {
    u32 n;
    B *e;
} LB;

typedef struct {
    u32 n;
    Rec40j *p;
} L;

typedef struct {
    L *l;
} O;

typedef UiArg Arg;

typedef struct {
    u8 b0 : 1;
} F;

typedef struct {
    s32 state;
    s32 buttons;
    u8 next;
    u8 pad[5];
    u8 pad_e;
} Menu;

typedef struct {
    u8 pad[2];
    u8 x2;
    u8 x3;
} C_ItemMenu_Open;

extern Fn item_menu_draw_data_001F28D0[];
extern Qword item_menu_draw_data_001F3120[0x1];
extern Qword item_menu_draw_data_001F3130[0x1];

typedef union {
    f32 raw[0x8];
    SpriteRect v[1];
} U_gItemMenuDrawData_001F3100;

extern U_gItemMenuDrawData_001F3100 item_menu_draw_data_001F3100;
extern u8 item_menu_draw_bss_004A329C[];
extern Qword2 item_menu_draw_data_001F30C0;
extern s32 item_menu_draw_bss_004A3294[];
extern f32 item_menu_draw_bss_004A3298[];

void ItemMenu_DrawStats(u8 *unused, f32 f);
void ItemMenuProc_DrawGauge(s8 *a0, s32 a1, u32 a2);
void ItemMenu_DrawRing(f32 ang, s32 arg);
void ItemMenu_Update(Menu *m);
void ItemMenu_UseItem(Menu *m);
void ItemMenu_BuildList(void);
void ItemMenuProc_Pos(s32 i, s8 *a1, s8 *a2);
void Text_Draw(f32, f32, f32, void *, s32, Color);
void Menu_DrawFrame(f32, s32, s32, s32);
void Ui_DrawSpriteRotated(s32, f32, Qword *, Qword *, UiColor *, s32);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(void *, void *, void *, s32);
void Inventory_ChangeCount(s16, s32, s32);
void *PlayerData_Get(void);
void ItemMenuProc_DrawInfo(s8 *a0, s32 a1, u32 a2, s32 a3);
s32 UiAnim_SetTarget(f32, s32, s32);
void Ui_LoadItemImage(s32);
void Snd_PlaySe(s32, u8);
void Player_RecalcStats(s32);
s16 Player_UseItem(s16);
C_ItemMenu_Open *Inventory_GetEntry(s16);

s8 item_menu_proc_draw_info_bss_004A3150[0x100];
s32 item_menu_draw_sbss_00202200;
s32 item_menu_draw_sbss_002021FC;
s32 item_menu_draw_sbss_002021F8;
s32 item_menu_draw_sbss_002021F4;
s32 item_menu_draw_sbss_002021F0;
s32 item_menu_draw_sbss_002021EC;
s32 item_menu_draw_sbss_002021E8;
s32 item_menu_draw_sbss_002021E4;
s32 item_menu_draw_sbss_002021E0;

/* func_0019C6D0_ */
/* .rodata */

static inline s32 get(s32 id) {
    s32 t = (s32)DbItem_GetCount();

    if (id == 0) {
        return 0;
    }
    if (id == -1) {
        return 0;
    }
    if (t == 0) {
        return 0;
    }
    return (s32)DbTable_FindA(t, id);
}

void ItemMenu_Draw(u8 *arg0) {
    UiColor c;
    UiColor col;
    Qword a;
    Qword b;
    s32 id;
    s32 k;
    f32 f;

    item_menu_draw_data_001F28D0[0]();
    Menu_SetFlags(0xC);
    if (arg0[8] == 0x15) {
        item_menu_draw_sdata_00201D70 = Approachf(item_menu_draw_sdata_00201D70, -0.02f, 3.5f);
        id = item_menu_draw_sdata_00201D68[item_menu_draw_bss_004A3290[0]];
        if (id > 0) {
            c.x0 = 0x80808080;
            Text_Draw(622.0f, 17.0f, 1.1f, (void *)(get(id)), 2, *(Color *)&c);
        }
    } else {
        item_menu_draw_sdata_00201D70 = Approachf(item_menu_draw_sdata_00201D70, -2.99f, 3.5f);
    }
    if (!(item_menu_draw_sdata_00201D70 <= -2.89f)) {
        UiAnim_UpdateAll();
        item_menu_draw_sbss_002021E4 = 0;
        f = -item_menu_draw_sdata_00201D70 / 1.5f;
        k = item_menu_draw_sdata_00201D68[item_menu_draw_bss_004A3290[0]];
        if (item_menu_draw_sbss_002021F8 <= 0) {
            k = -1;
        }
        ItemMenu_DrawRing(f, k);
        Menu_DrawFrame(-f, 1, item_menu_draw_sbss_002021F8 - 1, item_menu_draw_bss_004A3290[0]);
    }
    a = item_menu_draw_data_001F3120[0];
    b = item_menu_draw_data_001F3130[0];
    if (item_menu_draw_sbss_002021E8 == 1) {
        item_menu_draw_sdata_00201D74 =
                item_menu_draw_sdata_00201D74 - (item_menu_draw_sdata_00201D74 - 10.0f) / 4.0f;
        item_menu_draw_sbss_00202200 =
                item_menu_draw_sbss_00202200 - (item_menu_draw_sbss_00202200 - 64.0f) / 4.0f;
    } else {
        item_menu_draw_sdata_00201D74 =
                item_menu_draw_sdata_00201D74 - (item_menu_draw_sdata_00201D74 + 300.0f) / 4.0f;
        item_menu_draw_sbss_00202200 =
                item_menu_draw_sbss_00202200 - item_menu_draw_sbss_00202200 / 4.0f;
    }
    col.x0 = 0;
    col.x0b[3] = item_menu_draw_sbss_00202200;
    Ui_DrawSpriteRotated(0, 0.0f, &a, &b, &col, 0);
    ItemMenu_DrawStats(arg0, item_menu_draw_sdata_00201D74);
}

void ItemMenu_DrawStats(u8 *unused, f32 f) {
    A a;
    B b;
    LB *lb;
    s32 base2;
    u32 i;
    LA *la;
    s32 t;
    s32 base;

    la = *(LA **)((s8 *)MenuLayout_Get(2) + 4);
    base = (s32)MenuLayout_GetSub((s32)(2));
    Menu_DrawBackground(0);
    for (i = 0; i < la->n; i++) {
        a = la->e[i];
        a.f2C = f;
        Ui_DrawList((void *)(&a), (void *)(base + la->e[i].idx * 8),
                (void *)((void (*)())ItemMenuProc_DrawGauge), (s32)(0));
    }
    lb = *(LB **)((s8 *)MenuLayout_Get(0) + 0x2C);
    base2 = (s32)MenuLayout_GetSub((s32)(0));
    t = (s32)PlayerData_Get();
    Menu_DrawBackground(0);
    for (i = 0; i < lb->n; i++) {
        b = lb->e[i];
        b.fC = f;
        Ui_DrawList((void *)(&b), (void *)(base2 + lb->e[i].idx * 8),
                (void *)(MenuProc_DrawStatValue),
                (s32)Menu_CalcStatBar(b.x4, (u16 *)(t + 0x20), (u16 *)(0),
                        (u16 *)((s8 *)item_menu_draw_bss_004A32A0), (u16 *)(0)));
    }
}

void ItemMenuProc_DrawGauge(s8 *a0, s32 a1, u32 a2) {
    SpriteRect t;
    Color col;

    if (a2 < 300) {
        t = item_menu_draw_data_001F3100.v[0];
        t.x10 = *(f32 *)(a0 + 0x30);
        t.x14 = *(f32 *)(a0 + 0x34);
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
        return;
    }
    if ((item_menu_draw_bss_004A329C[0] & 1) && item_menu_draw_sbss_002021E0 + 300 == a2) {
        Ui_DrawGauge(*(f32 *)(a0 + 0x38) - 6.0f, *(f32 *)(a0 + 0x3C), 171.0f + *(f32 *)(a0 + 0x38),
                *(f32 *)(a0 + 0x3C), 0.0f, 0.0f, 128.0f);
    }
    if (a2 == 500) {
        sprintf(item_menu_proc_draw_info_bss_004A3150, ("+%d"), item_menu_draw_sbss_002021EC);
        *(u32 *)&col = 0x80808080;
        Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 1.1f,
                item_menu_proc_draw_info_bss_004A3150, 2, col);
    }
}

void ItemMenu_DrawRing(f32 ang, s32 arg) {
    u32 i;
    L *l;
    s8 *base;
    Rec40j e;
    Vec2 q;
    f32 d, a, t, dx, dy;

    l = ((O *)MenuLayout_Get(2))->l;
    base = (s8 *)(s32)MenuLayout_GetSub((s32)(2));
    Menu_DrawBackground(0);
    for (i = 0; i < l->n; i++) {
        e = l->p[i];
        {
            Vec2 p = { 0 };

            p.x = -70.0f;
            p.y = 276.0f;
            q.x = e.x;
            q.y = e.y;
            dx = e.x - -70.0f;
            dy = e.y - 276.0f;
            d = sqrtf(dx * dx + dy * dy);
            t = Vec2_Angle(&q, &p);
            a = t + ang;
            e.x = -70.0f + d * sinf(a);
            e.y = 276.0f + d * cosf(a);
        }
        Ui_DrawList((void *)(&e), (void *)((s32)(base + l->p[i].idx * 8)),
                (void *)(ItemMenuProc_DrawInfo), arg);
    }
}

typedef struct {
    u8 p0[0x14];
    f32 x14;
    f32 x18;
    u8 p1C[0x10];
    f32 x2C;
    f32 x30;
    u8 p34[8];
    u32 x3C;
} Win_ItemMenuProc_DrawInfo;

typedef union {
    f32 raw[0x8];
    SpriteRect v;
} U_gItemMenuProcDrawInfoData_001F30E0;

extern U_gItemMenuProcDrawInfoData_001F30E0 item_menu_proc_draw_info_data_001F30E0;
extern Win_ItemMenuProc_DrawInfo item_menu_proc_draw_info_bss_004A3250;

static inline s32 isStackable(ItemDefinition *e) {
    if (e->category == 0 && e->use.use_type == 5) {
        return 1;
    }
    return 0;
}

void ItemMenuProc_DrawInfo(s8 *a0, s32 a1, u32 a2, s32 a3) {
    SpriteRect t;
    Color col;
    Color col2;
    s8 *q;
    ItemDefinition *e;

    t = item_menu_proc_draw_info_data_001F30E0.v;
    if (a2 < 300) {
        t.x10 = *(f32 *)(a0 + 0x30);
        t.x14 = *(f32 *)(a0 + 0x34);
        if (a2 == 0) {
            a0[0x2C] = 0x40;
            a0[0x2D] = 0x40;
            a0[0x2E] = 0x40;
        }
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, a0 + 0x2C, &t, a2);
        return;
    }
    switch (a2) {
    case 300:
        if (a3 > 0) {
            *(u32 *)&col = 0x80808080;
            if (isStackable(&Item_GetTable()[a3])) {
                sprintf(item_menu_proc_draw_info_bss_004A3150, ("%3d"), Inventory_GetEntry(a3)->x2);
                Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f,
                        item_menu_proc_draw_info_bss_004A3150, 2, col);
                sprintf(item_menu_proc_draw_info_bss_004A3150, ("(+%d)"),
                        Inventory_GetEntry(a3)->x3);
                Text_Draw(8.0f + *(f32 *)(a0 + 0x38), 3.0f + *(f32 *)(a0 + 0x3C), 0.7f,
                        item_menu_proc_draw_info_bss_004A3150, 0, col);
            } else {
                sprintf(item_menu_proc_draw_info_bss_004A3150, ("%3d"), Inventory_GetEntry(a3)->x2);
                Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f,
                        item_menu_proc_draw_info_bss_004A3150, 2, col);
            }
        }
        break;
    case 10001:
        item_menu_proc_draw_info_bss_004A3250.x2C = *(f32 *)(a0 + 0x38);
        item_menu_proc_draw_info_bss_004A3250.x30 = *(f32 *)(a0 + 0x3C);
        item_menu_proc_draw_info_bss_004A3250.x14 = 1.25f;
        item_menu_proc_draw_info_bss_004A3250.x18 = 1.25f;
        item_menu_proc_draw_info_bss_004A3250.x3C = 0x80FFFFFF;
        Ui_DrawWindow(&item_menu_proc_draw_info_bss_004A3250);
        break;
    case 400:
        if (a3 > 0) {
            e = &Item_GetTable()[a3];
            *(u32 *)&col2 = 0x80808080;
            /* the float goes to sprintf as a double: an fptodp call that mwccps2
             * generates with the argument registers of the soft-double helpers
             * before it in the run, here Quat_Slerp's compare (see
             * tools/mwcc_state.py and this unit's line in config/game_cflags.txt) */
            sprintf(item_menu_proc_draw_info_bss_004A3150, ("%3.1f"), e->weight / 10.0f);
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9f,
                    item_menu_proc_draw_info_bss_004A3150, 0, col2);
        }
        break;
    case 500:
        q = *(s8 **)((s32)MenuLayout_GetSub((s32)(0)) + 0x54) + 0x330;
        t.x10 = *(f32 *)(a0 + 0x38);
        t.x14 = *(f32 *)(a0 + 0x3C);
        Ui_DrawSprite(*(s32 *)(q + 4), q + 0x10, q + 0x20, a0 + 0x2C, &t, 0);
        break;
    }
}

/* func_0019D290_ */

void ItemMenu_Open(s32 *arg0) {
    Qword2 q;
    Arg a;

    if (*arg0 == 0x19) {
        item_menu_draw_bss_004A3290[0] = 0;
        ItemMenu_BuildList();
        q = item_menu_draw_data_001F30C0;
        a.fn = DbItem_Find;
        a.f = -3.0f;
        a.cb = ItemMenuProc_Pos;
        a.a = 0;
        a.b = 0;
        a.p = (s32)item_menu_draw_sdata_00201D68;
        a.n = item_menu_draw_sbss_002021F8;
        UiAnim_SetColor(1, &q, &a);
        UiAnim_SetVisible(1, 1, 1);
        item_menu_draw_sbss_002021F4 = 2;
        UiAnim_SetTarget(item_menu_draw_bss_004A3290[0], 1, 1);
    }
    Ui_LoadItemImage(item_menu_draw_sdata_00201D68[item_menu_draw_bss_004A3290[0]]);
    if (((F *)item_menu_draw_bss_004A329C)[0].b0) {
        switch (item_menu_draw_sbss_002021E8) {
        case 0:
            ItemMenu_UseItem(arg0);
            break;
        case 1:
            ItemMenu_Update(arg0);
            break;
        }
    }
    if (!((F *)item_menu_draw_bss_004A329C)[0].b0) {
        item_menu_draw_bss_004A3298[0] -= 1.0f;
        if (item_menu_draw_bss_004A3298[0] < 0.0f) {
            ((F *)item_menu_draw_bss_004A329C)[0].b0 = 1;
            switch (item_menu_draw_bss_004A3294[0]) {
            case 1:
                item_menu_draw_sbss_002021E8 = 0;
                item_menu_draw_bss_004A3298[0] = 15.0f;
                ((F *)item_menu_draw_bss_004A329C)[0].b0 = 0;
                break;
            case 2:
                item_menu_draw_sbss_002021E8 = 1;
                break;
            }
            item_menu_draw_bss_004A3294[0] = -1;
            return;
        }
        ((F *)item_menu_draw_bss_004A329C)[0].b0 = 0;
        return;
    }
}

void *DbItem_FindA(s32 id) {
    void *h = (void *)(s32)DbItem_GetCount();

    if (!id) {
        return NULL;
    }
    if (id == -1) {
        return NULL;
    }
    if (h) {
        return (void *)(s32)DbTable_FindA((s32)h, id);
    }
    return NULL;
}

char *DbItem_Find(s32 id) {
    void *h = (void *)(s32)DbItem_GetCount();

    if (!id) {
        return NULL;
    }
    if (id == -1) {
        return NULL;
    }
    if (h) {
        return (void *)DbTable_FindB(h, id);
    }
    return NULL;
}

void ItemMenu_Update(Menu *m) {
    s32 n;

    (s32) PlayerData_Get();
    if (m->buttons & 0x10) {
        item_menu_draw_sbss_002021E0--;
        item_menu_draw_sbss_002021FC = 0;
        if (item_menu_draw_sbss_002021E0 < 0) {
            item_menu_draw_sbss_002021E0 = 0;
        } else {
            Snd_PlaySe(0x66, m->pad_e);
        }
    } else if (m->buttons & 0x40) {
        item_menu_draw_sbss_002021E0++;
        item_menu_draw_sbss_002021FC = 0;
        if (item_menu_draw_sbss_002021E0 > 7) {
            item_menu_draw_sbss_002021E0 = 7;
        } else {
            Snd_PlaySe(0x66, m->pad_e);
        }
    } else if (m->buttons & 0x20) {
        if (item_menu_draw_sbss_002021EC > 0) {
            switch (item_menu_draw_sbss_002021E0) {
            case 0:
                item_menu_draw_bss_004A32A0[0]++;
                break;
            case 1:
                item_menu_draw_bss_004A32A0[1]++;
                break;
            case 2:
                item_menu_draw_bss_004A32A0[2]++;
                break;
            case 3:
                item_menu_draw_bss_004A32A0[3]++;
                break;
            case 4:
                item_menu_draw_bss_004A32A0[4]++;
                break;
            case 5:
                item_menu_draw_bss_004A32A0[5]++;
                break;
            case 6:
                item_menu_draw_bss_004A32A0[6]++;
                break;
            case 7:
                item_menu_draw_bss_004A32A0[7]++;
                break;
            }
            item_menu_draw_sbss_002021EC--;
            Snd_PlaySe(0x6A, m->pad_e);
        }
    } else if (m->buttons & 0x80) {
        n = item_menu_draw_sbss_002021EC;
        if (n < item_menu_draw_sbss_002021F0) {
            switch (item_menu_draw_sbss_002021E0) {
            case 0:
                if (item_menu_draw_bss_004A32A0[0] > 0) {
                    item_menu_draw_bss_004A32A0[0]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 1:
                if (item_menu_draw_bss_004A32A0[1] > 0) {
                    item_menu_draw_bss_004A32A0[1]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 2:
                if (item_menu_draw_bss_004A32A0[2] > 0) {
                    item_menu_draw_bss_004A32A0[2]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 3:
                if (item_menu_draw_bss_004A32A0[3] > 0) {
                    item_menu_draw_bss_004A32A0[3]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 4:
                if (item_menu_draw_bss_004A32A0[4] > 0) {
                    item_menu_draw_bss_004A32A0[4]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 5:
                if (item_menu_draw_bss_004A32A0[5] > 0) {
                    item_menu_draw_bss_004A32A0[5]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 6:
                if (item_menu_draw_bss_004A32A0[6] > 0) {
                    item_menu_draw_bss_004A32A0[6]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            case 7:
                if (item_menu_draw_bss_004A32A0[7] > 0) {
                    item_menu_draw_bss_004A32A0[7]--;
                    item_menu_draw_sbss_002021EC = n + 1;
                    Snd_PlaySe(0x6A, m->pad_e);
                }
                break;
            }
        }
    } else if (m->buttons & 0x2000) {
        if (item_menu_draw_sbss_002021EC == 0) {
            Player_AddBaseStats(item_menu_draw_bss_004A32A0);
            memset(item_menu_draw_bss_004A32A0, 0, 0x10);
            Player_RecalcStats(3);
            Player_RefreshEquipModel(1);
            item_menu_draw_bss_004A3298[0] = 15.0f;
            ((F *)item_menu_draw_bss_004A329C)[0].b0 = 0;
            item_menu_draw_bss_004A3294[0] = 1;
            Inventory_ChangeCount(
                    item_menu_draw_sdata_00201D68[item_menu_draw_bss_004A3290[0]], -1, -1);
            ItemMenu_BuildList();
            Snd_PlaySe(0x67, m->pad_e);
        } else {
            Snd_PlaySe(0x68, m->pad_e);
        }
    } else if (m->buttons & 0x4000) {
        item_menu_draw_sbss_002021E8 = 0;
        Snd_PlaySe(0x68, m->pad_e);
    }
    m->buttons = 0;
}

static inline s32 UiAnim_SetTargetTo(s32 i, s32 k, f32 v) {
    return UiAnim_SetTarget(v, i, k);
}

void ItemMenu_UseItem(Menu *m) {
    s32 sel = item_menu_draw_bss_004A3290[0];
    s32 v;

    if (m->state != 0x16) {
        return;
    }
    if (m->buttons & 0x10) {
        sel--;
    } else if (m->buttons & 0x40) {
        sel++;
    } else if (m->buttons & 0x2000) {
        if (item_menu_draw_sbss_002021F8 > 0) {
            v = item_menu_draw_sdata_00201D68[sel];
            if (v == 2 || v == 0x50) {
                (s32) PlayerData_Get();
                item_menu_draw_bss_004A3298[0] = 15.0f;
                item_menu_draw_sbss_002021E0 = 0;
                ((F *)item_menu_draw_bss_004A329C)[0].b0 = 0;
                item_menu_draw_bss_004A3294[0] = 2;
                item_menu_draw_sbss_002021E8 = 1;
                memset(item_menu_draw_bss_004A32A0, 0, 0x10);
                if (item_menu_draw_sdata_00201D68[item_menu_draw_bss_004A3290[0]] == 0x50) {
                    item_menu_draw_sbss_002021EC = 0x14;
                    item_menu_draw_sbss_002021F0 = 0x14;
                } else {
                    item_menu_draw_sbss_002021EC = 5;
                    item_menu_draw_sbss_002021F0 = 5;
                }
            } else {
                Player_UseItem(v);
                ItemMenu_BuildList();
                m->next = 0x12;
                m->buttons = 0;
                m->state = 0x1A;
                UiAnim_SetVisible(1, 0, 0);
                SndEmit_SetEnabled(1);
                SndCh_ResumePaused();
            }
            Snd_PlaySe(0x67, m->pad_e);
        }
    } else if (m->buttons & 0x4000) {
        Snd_PlaySe(0x69, m->pad_e);
        m->next = 0x14;
        m->buttons = 0;
        m->state = 0x1A;
        UiAnim_SetVisible(1, 0, 0);
        return;
    }
    if (sel < 0) {
        if (item_menu_draw_sbss_002021F8 > 0) {
            sel = item_menu_draw_sbss_002021F8 - 1;
        } else {
            sel = 0;
        }
    }
    if (sel >= item_menu_draw_sbss_002021F8) {
        sel = 0;
    }
    if (UiAnim_SetTargetTo(1, 0, item_menu_draw_bss_004A3290[0]) != 0) {
        if (item_menu_draw_bss_004A3290[0] != sel) {
            Snd_PlaySe(0x66, m->pad_e);
        }
        item_menu_draw_bss_004A3290[0] = sel;
        item_menu_draw_sbss_002021F4 = 0;
    }
}

static inline s32 is5(s32 id) {
    ItemDefinition *e = &Item_GetTable()[id];

    if (e->category == 0 && e->use.use_type == 5) {
        return 1;
    }
    return 0;
}

void ItemMenu_BuildList(void) {
    s32 i;
    ItemDefinition *t;
    C_ItemMenu_Open *c;

    t = Item_GetTable();
    item_menu_draw_sbss_002021F8 = 0;
    memset(item_menu_draw_sdata_00201D68, -1, 0x1000);
    for (i = 0; i < 0x400; i++) {
        c = Inventory_GetEntry(ItemSort_GetCount(i));
        if (c->x2 > 0 || (is5(ItemSort_GetCount(i)) && c->x3 > 0)) {
            if (t[ItemSort_GetCount(i)].category == 0) {
                item_menu_draw_sdata_00201D68[item_menu_draw_sbss_002021F8] = ItemSort_GetCount(i);
                item_menu_draw_sbss_002021F8++;
            }
        }
    }
}

s32 ItemMenu_IsUsable(s32 i) {
    ItemDefinition *e = Item_GetTable();
    ItemDefinition *p = &e[i];

    if (p->category == 0 && p->use.use_type == 5) {
        return 1;
    }
    return 0;
}

void ItemMenuProc_Pos(s32 i, s8 *a1, s8 *a2) {
    s32 t;
    f32 f;

    UiAnim_Get(1, &t);
    switch (item_menu_draw_sbss_002021F4) {
    case 0:
        *(f32 *)(a1 + 0x14) = *(f32 *)(a2 + 8) - (f32)i;
        break;
    case 2:
        if (i >= item_menu_draw_bss_004A3290[0] - 3 && i <= item_menu_draw_bss_004A3290[0] + 3) {
            f = *(f32 *)(a2 + 8) - (f32)i;
            item_menu_draw_sdata_00201D6C[i] = f;
            *(f32 *)(a1 + 0x14) = f;
        } else {
            item_menu_draw_sdata_00201D6C[i] = -5.0f;
            *(f32 *)(a1 + 0x14) = -5.0f;
        }
        break;
    }
}

/* .data */
u8 item_menu_draw_data_001F3080[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0, 0xc0, 0xa5,
    0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0, 0x80, 0x3f,
    0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0 };

Qword2 item_menu_draw_data_001F30C0 = { .w = { 0, 5, 0, (u32)item_menu_draw_data_001F3080, 7,
                                                0xc0400000, 0, 0 } };

U_gItemMenuProcDrawInfoData_001F30E0 item_menu_proc_draw_info_data_001F30E0 = { 1.0f, 0.0f, 0.0f,
    1.0f, 0.0f, 0.0f, 0.0f, 0.0f };

U_gItemMenuDrawData_001F3100 item_menu_draw_data_001F3100 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f };

Qword item_menu_draw_data_001F3120[0x1] = { { .w = { 0, 0, 0x44200000, 0x43f00000 } } };
Qword item_menu_draw_data_001F3130[0x1] = { { .w = { 0, 0, 0x44200000, 0x43f00000 } } };
/* .bss */
s32 *item_menu_draw_sdata_00201D68 = (s32 *)equip_draw_bss_00495B60;
f32 *item_menu_draw_sdata_00201D6C = (f32 *)equip_draw_bss_00496B60;
f32 item_menu_draw_sdata_00201D70 = -2.99f;
f32 item_menu_draw_sdata_00201D74 = -300.0f;
