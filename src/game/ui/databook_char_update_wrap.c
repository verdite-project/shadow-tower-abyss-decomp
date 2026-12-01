#include "game/ui.h"
#include "game/data.h"
#include "game/save.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "game/item.h"

InventoryEntry *Inventory_GetEntry(s16);

typedef UiArg Arg;

typedef struct {
    s32 x0;
    u32 n;
    s32 x8;
    s32 xC;
    Word3B e[1];
} Tbl;

extern Qword2 databook_char_update_wrap_data_001F2EC0;

void DbChar_Update(Rec10c *arg0);
s32 UiAnim_SetTarget(f32, s32, s32);
void Snd_PlaySe(s32, u8);

typedef struct {
    u8 pad0[0x54];
    Rec30d *x54;
    u8 pad58[4];
    Rec30d *x5C;
} Sub_DbCharProc_DrawInfo;

typedef struct {
    u8 pad0[0x14];
    f32 x14;
    f32 x18;
    u8 pad1C[0x10];
    f32 x2C;
    f32 x30;
    u8 pad34[8];
    u32 x3C;
} Win_DbCharProc_DrawInfo;

void Text_Draw(f32, f32, f32, s8 *, s32, u32);
Sub_DbCharProc_DrawInfo *MenuLayout_GetSub(s32);

extern u8 db_char_proc_draw_info_bss_004A13A0[0x40];
extern s32 db_char_proc_draw_info_sbss_00202188;

typedef union {
    f32 raw[0x8];
    SpriteRect v;
} U_gDbCharProcDrawInfoData_001F2EE0;

extern U_gDbCharProcDrawInfoData_001F2EE0 db_char_proc_draw_info_data_001F2EE0;

/* .bss */
s32 databook_char_update_wrap_bss_004A13E0[0x4];
u8 db_char_proc_draw_info_bss_004A13A0[0x40];
s32 databook_char_update_wrap_bss_004A11A0[0x80];
s32 databook_char_update_wrap_sbss_0020218C;
s32 db_char_proc_draw_info_sbss_00202188;
u32 databook_char_update_wrap_sbss_00202184;

void DbCharProc_DrawInfo(Rec40h *o, s32 a1, u32 mode, s32 a3) {
    SpriteRect t = db_char_proc_draw_info_data_001F2EE0.v;
    s8 buf[0x100] = { 0 };
    Word1b col;
    Rec30d *r;
    ItemDefinition *e;

    if (mode < 300) {
        t.x10 = o->x30;
        t.x14 = o->x34;
        if (mode == 0) {
            o->x2E = o->x2D = o->x2C = 0x40;
        }
        Ui_DrawSprite(o->x28, o, o->x10, &o->x2C, &t, mode);
        return;
    }
    if (mode == 500) {
        r = &MenuLayout_GetSub(0)->x54[19];
        col.w = 0x30808080;
        t.x10 = o->x38;
        t.x14 = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &col, &t, mode);
    }
    if (mode == 501) {
        col.w = 0x80808080;
        sprintf(buf, "%d \201\223", databook_char_update_wrap_sbss_00202184); /* %d ％ */
        Text_Draw(o->x38, o->x3C, 0.9f, buf, 2, col.w);
    }
    if (mode == 1000) {
        col.w = 0x80808080;
        if (db_char_proc_draw_info_sbss_00202188 != 0) {
            sprintf(buf, "HP %d", db_char_proc_draw_info_sbss_00202188);
        } else {
            sprintf(buf, "HP ----", db_char_proc_draw_info_sbss_00202188);
        }
        Text_Draw(o->x38, o->x3C, 0.9f, buf, 0, col.w);
    }
    switch (mode) {
    case 300:
        r = &MenuLayout_GetSub(0)->x54[a1 + 15];
        col.w = 0x30808080;
        t.x10 = o->x38;
        t.x14 = o->x3C;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &col, &t, mode);
        break;
    case 301:
        r = &MenuLayout_GetSub(0)->x5C[a1 + 15];
        col.w = 0x30808080;
        t.x0[0] = 1.1f;
        t.x0[3] = 1.0f;
        t.x10 = o->x38 - 5.0f;
        t.x14 = o->x3C - 4.0f;
        Ui_DrawSprite(r->x4, r->x10, r->x20, &col, &t, mode);
        break;
    }
    switch (a1) {
    case 0:
        switch (mode) {
        case 10001:
            ((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0)->x2C = o->x38;
            ((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0)->x30 = o->x3C;
            ((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0)->x14 = 1.25f;
            ((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0)->x3C = 0x80FFFFFF;
            ((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0)->x18 = 1.25f;
            Ui_DrawWindow((Win_DbCharProc_DrawInfo *)db_char_proc_draw_info_bss_004A13A0);
            break;
        }
        break;
    case 1:
        switch (mode) {
        case 303:
            col.w = 0x80808080;
            if (a3 > 0) {
                sprintf(buf, "%3d", Inventory_GetEntry(a3)->durability);
                if (Item_GetCategory(a3) == 0) {
                    strcpy(buf, "---");
                } else if (Item_GetCategory(a3) == 1) {
                    u16 k = Item_GetTable()[a3].type;

                    switch (k) {
                    case 5:
                    case 6:
                        strcpy(buf, "---");
                        break;
                    }
                }
            } else {
                strcpy(buf, "---");
            }
            Text_Draw(o->x38, o->x3C, 0.9f, buf, 2, col.w);
            break;
        }
        break;
    case 2:
        switch (mode) {
        case 302:
            if (a3 > 0) {
                e = Item_GetTable() + a3;
                col.w = 0x80808080;
                /* float to double: an fptodp call generated with stale argument
                 * registers (tools/mwcc_state.py, config/game_cflags.txt) */
                sprintf(buf, "%3.1f", e->weight / 10.0f);
                Text_Draw(o->x38 - 20.0f, o->x3C - 4.0f, 0.9f, buf, 2, col.w);
            } else {
                col.w = 0x80808080;
                strcpy(buf, "---");
                Text_Draw(o->x38 - 20.0f, o->x3C - 4.0f, 0.9f, buf, 2, col.w);
            }
            break;
        }
        break;
    }
}

void DbChar_UpdateWrap(s32 arg0) {
    DbChar_Update((void *)arg0);
}

void DbChar_Update(Rec10c *arg0) {
    Qword2 q;
    Arg a;
    Tbl *t2;
    Word3B *e2;
    u32 i2;
    s32 cnt;
    u32 j;
    u32 i;
    Tbl *t;
    Word3B *e;
    s32 n;
    s32 k;

    switch (arg0->x0) {
    case 0x19:
        databook_char_update_wrap_bss_004A13E0[0] = 0;
        t = (Tbl *)DbChar_GetCount();
        databook_char_update_wrap_sbss_0020218C = 0;
        e = t->e;
        for (i = 0; i < t->n; i++, e++) {
            if (Bestiary_IsSeen(e->id)) {
                databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_sbss_0020218C] =
                        e->id;
            } else {
                databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_sbss_0020218C] =
                        -1;
            }
            databook_char_update_wrap_sbss_0020218C++;
        }
        t2 = (Tbl *)DbChar_GetCount();
        if (t2 == 0) {
            break;
        }
        cnt = 0;
        j = 0;
        e2 = t2->e;
        for (i2 = 0; i2 < t2->n; i2++, e2++) {
            if (Bestiary_IsSeen(e2->id)) {
                cnt++;
            }
            j++;
        }
        databook_char_update_wrap_sbss_00202184 = (u32)(cnt * 100) / j;
        q = databook_char_update_wrap_data_001F2EC0;
        a.p = (s32)databook_char_update_wrap_bss_004A11A0;
        a.fn = DbChar_GetListName;
        a.f = -3.0f;
        a.cb = DbCharProc_Pos;
        a.a = 0;
        a.b = 0;
        a.n = databook_char_update_wrap_sbss_0020218C;
        UiAnim_SetColor(0, &q, &a);
        UiAnim_SetVisible(0, 1, 0);
        UiAnim_SetTarget(databook_char_update_wrap_bss_004A13E0[0], 0, 1);
        break;
    case 0x16:
        n = databook_char_update_wrap_bss_004A13E0[0];
        k = n;
        if (arg0->x4 & 0x4000) {
            Snd_PlaySe(0x69, arg0->xE);
            arg0->x8 = 0x18;
            arg0->x4 = 0;
            arg0->x0 = 0x1A;
            UiAnim_SetVisible(0, 0, 1);
            return;
        }
        if (arg0->x4 & 0x10) {
            k = n - 1;
        } else if (arg0->x4 & 0x40) {
            k = n + 1;
        }
        if (databook_char_update_wrap_sbss_0020218C != 0) {
            k = (k + databook_char_update_wrap_sbss_0020218C) %
                databook_char_update_wrap_sbss_0020218C;
        }
        if (UiAnim_SetTarget(n, 0, 0)) {
            if (databook_char_update_wrap_bss_004A13E0[0] != k) {
                Snd_PlaySe(0x66, arg0->xE);
            }
            databook_char_update_wrap_bss_004A13E0[0] = k;
        }
        break;
    }
    Ui_LoadCharImage(
            databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_bss_004A13E0[0]]);
}

/* .rodata */

/* .data */
u8 databook_char_update_wrap_data_001F2E80[0x40] = { 0, 0, 0x40, 0xc0, 0xa6, 0xf, 0, 0, 0, 0, 0,
    0xc0, 0xa5, 0xf, 0, 0, 0, 0, 0x80, 0xbf, 0xa4, 0xf, 0, 0, 0, 0, 0, 0, 0xa3, 0xf, 0, 0, 0, 0,
    0x80, 0x3f, 0xa2, 0xf, 0, 0, 0, 0, 0, 0x40, 0xa1, 0xf, 0, 0, 0, 0, 0x40, 0x40, 0xa0, 0xf, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0 };

Qword2 databook_char_update_wrap_data_001F2EC0 = {
    .w = { 0, 5, 0, (u32)databook_char_update_wrap_data_001F2E80, 7, 0xc0400000, 0, 0 }
};

U_gDbCharProcDrawInfoData_001F2EE0 db_char_proc_draw_info_data_001F2EE0 = { 1.0f, 0.0f, 0.0f, 1.0f,
    0.0f, 0.0f, 0.0f, 0.0f };
