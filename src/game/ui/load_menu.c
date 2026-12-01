#include "m2c.h"
#include "game/data.h"
#include "game/save.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/math.h"

typedef struct {
    Flags8 f;
    u8 pad[3];
} Rec4b;

typedef struct {
    u8 pad[0x50];
    Rec10d e[10];
} Row;

typedef struct {
    u8 pad[0x2C];
    f32 x2C;
    f32 x30;
    u8 pad34[8];
    u8 c[4];
} Ent_LoadMenu_LerpLayout;

typedef struct {
    u32 n;
    Ent_LoadMenu_LerpLayout *tbl;
} Tbl;

typedef struct {
    s32 x0;
    Tbl *t;
} Res;

typedef struct {
    s16 v[8];
} P_LoadMenu_Load;

typedef struct {
    u8 pad0[0xAC];
    Rec30f *xAC;
} P_LoadMenu_DrawSlot;

typedef struct {
    s32 idx;
    u8 pad4[0x14];
    Rec4b e[1];
} Menu;

typedef struct {
    s32 idx;
    u8 pad4[0x14];
    Rec4b e[1];
} Menu193E80;

extern Rec18a load_menu_data_001F2DA0;
extern Row D_004A0900[];

extern const s8 load_menu_rodata_001FD128[0x10] __attribute__((aligned(8)));
extern const s8 load_menu_rodata_001FD138[0x10] __attribute__((aligned(8)));
extern const s8 load_menu_rodata_001FD148[0x10] __attribute__((aligned(8)));

extern s8 load_menu_rodata_001FD158[];

extern const s8 load_menu_rodata_001FD170[0x18] __attribute__((aligned(8)));

extern s8 load_menu_rodata_001FD190[];
/* .bss, from the top down (CodeWarrior writes it in reverse) */
/* .bss */
extern u8 load_menu_bss_004A1194[];

f32 load_menu_bss_004A1190[0x4];
s32 load_menu_bss_004A1180[0x4];
s32 load_menu_bss_004A1150[0xc];
Flags8 load_menu_bss_004A1140[0x10 / sizeof(Flags8)];
s32 load_menu_bss_004A1130[0x4];

extern s32 load_menu_bss_004A1128[];
extern s32 load_menu_bss_004A1124[];

s32 load_menu_bss_004A1120[0x4];
s32 D_004A10F0[0xc];

typedef union {
    f32 raw[0x8];
    Float6 v;
} U_gLoadMenuData_001F2DE0;

extern U_gLoadMenuData_001F2DE0 load_menu_data_001F2DE0;

void LoadMenu_SelectSlot(Rec10e *o);
void LoadMenu_CheckCard(Rec10e *o, s32 a1);
void LoadMenu_ConfirmLoad(Rec10e *o);
void LoadMenu_Load(O_LoadMenu_Load *o);
void LoadMenu_Back(Rec10f *o);
void LoadMenu_Retry(Rec10g *o);
void LoadMenu_DrawSlot(A_LoadMenu_DrawSlot *o, s32 idx, u32 kind);
void LoadMenu_SelectDevice(Rec10h *o);
void LoadMenu_WaitCard(s8 *arg0);
void Text_Draw(f32, void *, f32, f32, s32, u32);
void *Save_GetSlotInfo(s32);
void *Msg_GetText(int);
E_MenuLayout_Get *MenuLayout_Get(s32);
s32 MenuStack_Pop(void);
void MenuProc_Set(void *, s32, s32, void *, s32, f32);
void Snd_PlaySe(s32, u8);
void *PlayerData_Get(void);
void *MenuLayout_GetSub(s32);
void Ui_DrawList(UiElem *, s8 *, void (*)(), s32);
void LoadMenu_BackB(void);

/* MATCH only with MWCC=mwcps2-3.0b38-030307 (b52 emits addiu at the switch range check) */

void LoadMenu_DrawSlotInfo(A_LoadMenu_DrawSlotInfo *o, s32 unused, u32 kind, s32 idx) {
    Rec18a s;
    UiColor col;
    Rec10d *e;
    s32 c;
    s32 f;

    s = load_menu_data_001F2DA0;
    e = &D_004A0900[SaveSys_GetPort()].e[idx];
    c = ((s8 *)Save_GetSlotInfo(0))[idx];
    {
        s8 buf[0x100] = { 0 };
        Rec30e b = { 0 };

        SaveSys_GetSlotCount(&b);
        col.x0 = 0x80808080;
        col.x3 = o->x2C.x3 * 2;
        if (kind < 2000) {
            s.x = o->x30;
            s.y = o->x34;
            Ui_DrawSprite(o->x28, &o->v0, &o->v10, &o->x2C, &s, kind);
            return;
        }
        f = e->xF;
        if (f != 0 && c == 0) {
            switch (kind) {
            case 2001:
                break;
            case 2002:
                if (e->xE) {
                    col.x0b_ = 0x20;
                    col.x1 = 0x20;
                }
                sprintf(buf, load_menu_rodata_001FD128, idx + 1);
                Text_Draw(o->x38, buf, o->x3C, 1.0f, 0, col.x0);
                break;
            case 2003:
                sprintf(buf, load_menu_rodata_001FD138, e->x4, e->x0);
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
                break;
            case 2004:
                sprintf(buf, load_menu_rodata_001FD148, e->x6, e->x2);
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
                break;
            case 2005:
                Text_Draw(o->x38, load_menu_rodata_001FD158, o->x3C, 0.9f, 0, col.x0);
                break;
            case 2006:
                sprintf(buf, load_menu_rodata_001FD170, e->x8, e->xA, e->xB);
                Text_Draw(o->x38, buf, o->x3C, 0.9f, 0, col.x0);
                break;
            case 2007:
                Text_Draw(o->x38, (DbMap_GetLocationName((u8)f / 10)), o->x3C, 0.9f, 0, col.x0);
                break;
            }
        } else {
            switch (kind) {
            case 2001:
                break;
            case 2002:
                if (b.arr[idx] == 2 || b.xC == 2 || c != 0) {
                    col.x0 = 0x80404080;
                    col.x3 = o->x2C.x3 * 2;
                    Text_Draw(o->x38, ((s8 *)Msg_GetText(0x69)), o->x3C, 1.0f, 0, col.x0);
                } else {
                    Text_Draw(o->x38, load_menu_rodata_001FD188, o->x3C, 1.0f, 0, col.x0);
                }
                break;
            case 2005:
                Text_Draw(o->x38, load_menu_rodata_001FD190, o->x3C, 0.9f, 0, col.x0);
                break;
            case 2003:
            case 2004:
            case 2006:
            case 2007:
                Text_Draw(o->x38, load_menu_rodata_001FD190, o->x3C, 0.9f, 0, col.x0);
                break;
            }
        }
    }
}

void LoadMenu_LerpLayout(f32 *a0, f32 *a1, u8 *a2, f32 t) {
    s32 i;
    Tbl *tb;
    Ent_LoadMenu_LerpLayout a;
    Ent_LoadMenu_LerpLayout b;
    f32 f;
    f32 g;
    f32 x;
    f32 y;

    i = (s32)t;
    tb = ((Res *)MenuLayout_Get(4))->t;
    a = tb->tbl[i % tb->n];
    b = tb->tbl[(i + 1) % tb->n];
    f = t - (f32)i;
    g = 1.0f - f;
    *a0 = a.x2C * f + b.x2C * g;
    *a1 = a.x30 * f + b.x30 * g;
    x = u2f(a.c[0]);
    y = u2f(b.c[0]);
    a2[0] = (s32)(x * f + y * g);
    x = u2f(a.c[1]);
    y = u2f(b.c[1]);
    a2[1] = (s32)(x * f + y * g);
    x = u2f(a.c[2]);
    y = u2f(b.c[2]);
    a2[2] = (s32)(x * f + y * g);
    x = u2f(a.c[3]);
    y = u2f(b.c[3]);
    a2[3] = (s32)(x * f + y * g);
    if (a2[0] == 0x7F) {
        a2[0] = 0x80;
    }
    if (a2[1] == 0x7F) {
        a2[1] = 0x80;
    }
    if (a2[2] == 0x7F) {
        a2[2] = 0x80;
    }
    if (a2[3] == 0x7F) {
        a2[3] = 0x80;
    }
}

void LoadMenu_HandleEvent(Word2 *a) {
    switch (a->x0) {
    case 25:
        load_menu_draw_sbss_0020213C = 0.0f;
        load_menu_bss_004A1120[0] = Menu_GetCursor(SaveSys_GetPort());
        load_menu_bss_004A1138[0] = 0.0f;
        load_menu_draw_sbss_0020213C = load_menu_bss_004A1120[0] + 1;
        load_menu_bss_004A1140[0].f.b0 = 1;
        break;
    case 22:
        if (load_menu_bss_004A1140[0].f.b0) {
            LoadMenu_SelectSlot(a);
            a->x4 = 0;
        }
        break;
    }
}

void LoadMenu_SelectSlot(Rec10e *o) {
    Word12B buf = { 0 };
    s32 fl;
    s32 c;
    s32 k;

    LoadMenu_CheckCard(o, 0);
    load_menu_bss_004A1140[0].f.b1 = 1;
    fl = o->x4;
    if (fl & 0x10) {
        load_menu_bss_004A1120[0]--;
        Snd_PlaySe(0x66, o->xE);
        if (load_menu_bss_004A1120[0] < 0) {
            load_menu_bss_004A113C[0] = 10.0f;
            load_menu_bss_004A112C[0] = 1;
            load_menu_bss_004A1140[0].f.b0 = 0;
        }
    } else if (fl & 0x40) {
        load_menu_bss_004A1120[0]++;
        Snd_PlaySe(0x66, o->xE);
        if (load_menu_bss_004A1120[0] > 6) {
            load_menu_bss_004A113C[0] = 10.0f;
            load_menu_bss_004A112C[0] = 3;
            load_menu_bss_004A1140[0].f.b0 = 0;
        }
    } else if (fl & 0x2000) {
        Snd_PlaySe(0x67, o->xE);
        SaveSys_GetSlotCount(&buf);
        switch (buf.arr[load_menu_bss_004A1120[0]]) {
        case 2:
            if ((buf.a[0] == 1) & (buf.a[1] == 1) & (buf.a[2] == 1) & (buf.a[3] == 1)) {
                c = (u32)SaveSys_GetCurSlotState() < 0x24;
                k = 0x89;
            } else {
                c = SaveSys_GetCurSlotState() < 0x6F;
                k = 0x7C;
            }
            if (c) {
                MenuProc_Set(D_004A10F0, k, 2, LoadMenu_Retry, 0, 1.0f);
                MenuProc_Run(D_004A10F0);
                o->xA = 1;
                load_menu_bss_004A1140[0].f.b0 = 0;
                break;
            }
        case 1:
            MenuProc_Set(D_004A10F0, 0x72, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
            MenuProc_Run(D_004A10F0);
            o->xA = 1;
            load_menu_bss_004A1140[0].f.b0 = 0;
            break;
        case 0:
            if ((buf.a[0] == 1) & (buf.a[1] == 1) & (buf.a[2] == 1) & (buf.a[3] == 1)) {
                c = (u32)SaveSys_GetCurSlotState() < 0x24;
                k = 0x89;
            } else {
                c = SaveSys_GetCurSlotState() < 0x6F;
                k = 0x7C;
            }
            if (c) {
                MenuProc_Set(D_004A10F0, k, 2, LoadMenu_Retry, 0, 0.9f);
                MenuProc_Run(D_004A10F0);
                o->xA = 1;
                load_menu_bss_004A1140[0].f.b0 = 0;
            } else if (((s8 *)Save_GetSlotInfo(0))[load_menu_bss_004A1120[0]]) {
                MenuProc_Set(D_004A10F0, 0x72, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
                MenuProc_Run(D_004A10F0);
                o->xA = 1;
                load_menu_bss_004A1140[0].f.b0 = 0;
            } else {
                MenuProc_Set(D_004A10F0, 0x73, 3, LoadMenu_ConfirmLoad, 0, 1.0f);
                MenuProc_Run(D_004A10F0);
                o->xA = 1;
                load_menu_bss_004A1140[0].f.b0 = 0;
            }
            break;
        }
    } else if (fl & 0x4000) {
        o->x8 = MenuStack_Pop();
        o->x4 = 0;
        o->x0 = 0x1A;
        Snd_PlaySe(0x69, o->xE);
    }
}

void LoadMenu_CheckCard(Rec10e *o, s32 a1) {
    s32 k;

    k = 0;
    if (SaveSys_IsCardReady() != 0) {
        if (a1 == 0) {
            k = 0x79;
        } else if (a1 == 1) {
            k = 0x7B;
        }
        MenuProc_Set(D_004A10F0, k, 2, LoadMenu_Back, 0, 1.0f);
        MenuProc_Run(D_004A10F0);
        o->xA = 1;
        load_menu_bss_004A1124[0] = 0;
        load_menu_bss_004A1130[0] = 0;
        load_menu_bss_004A1140[0].f.b0 = 0;
    }
}

void LoadMenu_ConfirmLoad(Rec10e *o) {
    LoadMenu_CheckCard(o, 0);
    if (o->x4 & 0x2000) {
        MenuProc_Set(D_004A10F0, 0x6E, 0, LoadMenu_Load, 0, 1.0f);
        MenuProc_Run(D_004A10F0);
        o->xA = 1;
        load_menu_bss_004A1124[0] = 0;
        load_menu_bss_004A1128[0] = 0;
        load_menu_bss_004A1130[0] = 0;
        load_menu_bss_004A1140[0].f.b0 = 0;
        Snd_PlaySe(0x67, o->xE);
    } else if (o->x4 & 0x4000) {
        load_menu_bss_004A1140[0].f.b0 = 1;
        o->xA = 2;
        Snd_PlaySe(0x68, o->xE);
    }
}

static inline void start(O_LoadMenu_Load *o, s32 s) {
    if (s == 1) {
        MenuProc_Set(D_004A10F0, 0x7B, 2, LoadMenu_Back, 0, 1.0f);
        MenuProc_Run(D_004A10F0);
        o->xA = 1;
        load_menu_bss_004A1124[0] = 0;
        load_menu_bss_004A1130[0] = 0;
        load_menu_bss_004A1140[0].f.b0 = 0;
    }
}

static inline void ok(O_LoadMenu_Load *o) {
    MenuProc_Set(D_004A10F0, 0x6F, 2, LoadMenu_Retry, 0, 1.0f);
    MenuProc_Run(D_004A10F0);
    o->xA = 1;
}

void LoadMenu_Load(O_LoadMenu_Load *o) {
    s32 n;
    s32 s;
    P_LoadMenu_Load *src;
    P_LoadMenu_Load *dst;
    s32 off;
    u8 *p;

    n = SaveSys_GetPort();
    LoadMenu_CheckCard(o, 1);
    load_menu_bss_004A1140[0].f.b1 = 0;
    switch (load_menu_bss_004A1128[0]) {
    case 0:
        if (SaveSys_StartRead(0, 0) == 0) {
            load_menu_bss_004A1128[0]++;
        }
        break;
    case 1:
        SaveSys_GetResult(&s);
        if (s == 0) {
            load_menu_bss_004A1128[0]++;
        }
        start(o, s);
        break;
    case 2:
        ((s8 *)Save_GetSlotInfo(0))[load_menu_bss_004A1120[0]] = 1;
        if (SaveSys_StartLoad(7, Save_GetSlotInfo(0), 8) == 0) {
            load_menu_bss_004A1128[0]++;
            break;
        }
        ok(o);
        break;
    case 3:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1128[0]++;
        }
        start(o, s);
        break;
    case 4:
        Save_WriteOptions();
        Save_ParseGame();
        if (SaveSys_StartLoad(load_menu_bss_004A1120[0], (void *)Save_GetData(), 0x7C20) == 0) {
            load_menu_bss_004A1128[0]++;
            break;
        }
        ok(o);
        break;
    case 5:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1128[0]++;
        }
        start(o, s);
        break;
    case 6:
        off = n * 0xF0;
        p = (u8 *)D_004A0900 + off;
        Option_Store(p + 0x20);
        src = PlayerData_Get();
        dst = (P_LoadMenu_Load *)(load_menu_bss_004A1120[0] * 16 + ((u8 *)D_004A0950 + off));
        *dst = *src;
        if (SaveSys_StartLoad(-1, p, 0xF0) == 0) {
            load_menu_bss_004A1128[0]++;
            break;
        }
        ok(o);
        break;
    case 7:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            load_menu_bss_004A1128[0]++;
        }
        start(o, s);
        break;
    case 8:
        ((s8 *)Save_GetSlotInfo(0))[load_menu_bss_004A1120[0]] = 0;
        if (SaveSys_StartLoad(7, Save_GetSlotInfo(0), 8) == 0) {
            load_menu_bss_004A1128[0]++;
            break;
        }
        ok(o);
        break;
    case 9:
        do {
            SaveSys_Update();
            SaveSys_GetResult(&s);
        } while (s == 2);
        if (s == 0) {
            MenuProc_Set(D_004A10F0, 0x70, 2, LoadMenu_Retry, 0, 1.0f);
            MenuProc_Run(D_004A10F0);
            o->xA = 1;
            Menu_SetCursor(SaveSys_GetPort(), load_menu_bss_004A1120[0]);
        }
        start(o, s);
        break;
    }
}

void LoadMenu_Back(Rec10f *o) {
    if (o->flags & 0x2000) {
        o->bA = 2;
        o->b8 = MenuStack_Pop();
        o->flags = 0;
        o->x0 = 0x1A;
        Snd_PlaySe(0x67, o->bE);
    }
}

void LoadMenu_Retry(Rec10g *o) {
    LoadMenu_CheckCard(o, 0);
    if (o->flags & 0x2000) {
        o->bA = 2;
        ((Rec10B *)load_menu_bss_004A1140)->f = 1;
        Snd_PlaySe(0x67, o->bE);
    }
}

void LoadMenu_SetFromTitle(int v) {
    load_menu_sbss_00202140 = v != 0;
    ((Rec10H *)load_menu_bss_004A1194)->f = 1;
}

void LoadMenu_DrawFrame(Recca *o) {
    u32 i;
    UiList *l;
    s8 *b;

    l = *(UiList **)MenuLayout_Get(4);
    b = MenuLayout_GetSub(4);
    if (o->x8 == 10) {
        load_menu_bss_004A118C[0] += 16.0f;
    } else {
        load_menu_bss_004A118C[0] -= 16.0f;
    }
    Ui_SetAlphaClamped(load_menu_bss_004A118C[0]);
    for (i = 0; i < l->n; i++) {
        Ui_DrawList(&l->items[i], b + l->items[i].x0i * 8, LoadMenu_DrawSlot,
                load_menu_bss_004A1180[0]);
    }
    Menu_DrawBackground(0);
    Ui_BeginSprites();
    Ui_SetAlphaClamped(0x80);
}

void LoadMenu_Open(Obj1939B0 *o) {
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    switch (o->x0) {
    case 0x19:
        load_menu_bss_004A1190[0] = 0.0f;
        load_menu_bss_004A118C[0] = 0;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1180[0] = SaveSys_GetPort();
        if (load_menu_sbss_00202140 != 0 && ((Flags8 *)load_menu_bss_004A1194)[0].f.b1) {
            MenuProc_Set(load_menu_bss_004A1150, 0x2E, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            o->xA = 1;
            o->xB = 1;
            ((Flags8 *)load_menu_bss_004A1194)[0].f.b1 = 0;
        }
        break;
    case 0x16:
        LoadMenu_SelectDevice(o);
        load_menu_bss_004A1190[0] += 0.1f;
        o->x4 = 0;
        break;
    }
}

void LoadMenu_DrawSlot(A_LoadMenu_DrawSlot *o, s32 idx, u32 kind) {
    f32 *py;
    f32 *px;
    Rec30f *e;
    f32 f;
    Float6 s;
    UiColor col;

    s = load_menu_data_001F2DE0.v;
    if (kind < 500) {
        s.x = o->x30;
        s.y = o->x34;
        Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, kind);
        return;
    }
    switch (kind) {
    case 500:
        if (idx == ((Menu *)load_menu_bss_004A1180)[0].idx) {
            o->x2C.x0b_ = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1190[0])));
            o->x2C.x1 = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1190[0])));
            o->x2C.x2 = (s32)(64.0f + fabsf(64.0f * sinf(load_menu_bss_004A1190[0])));
        } else {
            o->x2C.x0b_ = 0x40;
            o->x2C.x1 = 0x40;
            o->x2C.x2 = 0x40;
            o->x2C.x3 = 0x40;
        }
        if (((Menu *)load_menu_bss_004A1180)[0].e[idx].f.f.b0) {
            s.x = o->x30;
            s.y = o->x34;
            Ui_DrawSprite(o->x28, o->v0, o->v10, &o->x2C, &s, kind);
        }
        break;
    case 0x226:
        e = ((P_LoadMenu_DrawSlot *)MenuLayout_GetSub(0))->xAC;
        px = &s.x;
        py = &s.y;
        col.x0 = 0x30808080;
        s.m[0] = 1.0f;
        s.m[3] = 1.0f;
        *px = o->x38;
        *py = o->x3C;
        col.x0 = (idx == ((Menu *)load_menu_bss_004A1180)[0].idx) ? 0x40808000 : 0x30808080;
        Ui_DrawSprite(e->x4, e->v10, e->v20, &col, &s, kind);
        {
            s8 buf[16] = { 0 };

            col.x0 = 0x80808080;
            f = load_menu_bss_004A118C[0];
            if (f <= 0.0f) {
                col.x3 = 0;
            } else if (f < 128.0f) {
                col.x3 = col.x3 * (s32)f / 128.0f;
            }
            sprintf(buf, load_menu_rodata_001FD208, idx + 1);
            Text_Draw(8.0f + *px, buf, 4.0f + *py, 1.0f, 0, col.x0);
        }
        break;
    }
}

void LoadMenu_SelectDevice(Rec10h *o) {
    s32 fl;

    fl = o->x4;
    if (fl & 0x80) {
        ((Menu193E80 *)load_menu_bss_004A1180)[0].idx--;
        if (((Menu193E80 *)load_menu_bss_004A1180)[0].idx < 0) {
            ((Menu193E80 *)load_menu_bss_004A1180)[0].idx = 1;
        }
        load_menu_bss_004A1190[0] = 0.0f;
        Snd_PlaySe(0x66, o->xE);
    } else if (fl & 0x20) {
        ((Menu193E80 *)load_menu_bss_004A1180)[0].idx++;
        if (((Menu193E80 *)load_menu_bss_004A1180)[0].idx > 1) {
            ((Menu193E80 *)load_menu_bss_004A1180)[0].idx = 0;
        }
        load_menu_bss_004A1190[0] = 0.0f;
        Snd_PlaySe(0x66, o->xE);
    } else if (fl & 0x2000) {
        if (((Menu193E80 *)load_menu_bss_004A1180)[0]
                        .e[((Menu193E80 *)load_menu_bss_004A1180)[0].idx]
                        .f.f.b0) {
            SaveSys_SetPort(((Menu193E80 *)load_menu_bss_004A1180)[0].idx);
            if (((Menu193E80 *)load_menu_bss_004A1180)[0]
                            .e[((Menu193E80 *)load_menu_bss_004A1180)[0].idx]
                            .f.f.b1) {
                MenuProc_Set(load_menu_bss_004A1150, 0x7A, 0, LoadMenu_LoadB, 0, 1.0f);
                MenuProc_Run(load_menu_bss_004A1150);
                load_menu_bss_004A1188[0] = 0;
                o->xA = 1;
                o->xB = 1;
            } else {
                MenuProc_Set(load_menu_bss_004A1150, 0x76, 3, LoadMenu_WaitCard, 0, 1.0f);
                MenuProc_Run(load_menu_bss_004A1150);
                load_menu_bss_004A1188[0] = 0;
                o->xA = 1;
                o->xB = 1;
            }
        } else {
            MenuProc_Set(load_menu_bss_004A1150,
                    ((Menu193E80 *)load_menu_bss_004A1180)[0].idx + 0x81, 2, LoadMenu_RetryB, 0,
                    1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            o->xA = 1;
            o->xB = 1;
        }
        Snd_PlaySe(0x67, o->xE);
    } else if (fl & 0x4000) {
        if (load_menu_sbss_00202140 != 0) {
            MenuProc_Set(load_menu_bss_004A1150, 0x2D, 3, LoadMenu_BackB, 0, 1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            o->xA = 1;
            o->xB = 1;
            Snd_PlaySe(0x67, o->xE);
        } else {
            Snd_PlaySe(0x69, o->xE);
            o->x8 = MenuStack_Pop();
            o->x4 = 0;
            o->x0 = 0x1A;
            load_menu_bss_004A118C[0] = 128.0f;
        }
    }
    o->x4 = 0;
}

void LoadMenu_SelectSlotB(Rec10i *o) {
    s32 idx;
    s32 st;
    s32 r;

    idx = SaveSys_GetPort();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuProc_Run(load_menu_bss_004A1150);
        r = 1;
        o->xA = 1;
        o->xB = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
    } else {
        r = 0;
    }
    if (r == 0 && (o->x4 & 0x2000)) {
        Save_BuildOptions(((s8 *)D_004A0900) + idx * 0xF0);
        memset((void *)((s32)Save_GetSlotInfo(0)), 0, 8);
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A118C[0] = 128.0f;
        load_menu_bss_004A1188[0] = 0;
        MenuStack_Push(0xA);
        o->x8 = 0xC;
        o->x4 = 0;
        o->x0 = 0x1A;
        o->xA = 2;
        Snd_PlaySe(0x67, o->xE);
    }
}

void LoadMenu_Format(s8 *arg0) {
    s32 r = 0;

    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    switch (load_menu_bss_004A1188[0]) {
    case 0:
        load_menu_bss_004A1188[0]++;
        break;
    case 1:
        if (SaveSys_StartFormat(load_menu_bss_004A1188[0]) != -1) {
            load_menu_bss_004A1188[0]++;
        }
        break;
    case 2:
        SaveSys_GetResult(&r);
        if (r == 0) {
            MenuProc_Set(load_menu_bss_004A1150, 0x74, 2, LoadMenu_SelectSlotB, 0, 1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        if (r == 1) {
            MenuProc_Set(load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
            load_menu_bss_004A1184[0] = 0;
            load_menu_bss_004A1188[0] = 0;
        }
        break;
    }
}

void LoadMenu_WaitCard(s8 *arg0) {
    s32 st;
    s32 done;
    s32 b;

    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    st = SaveSys_IsCardReady();
    LoadMenu_UpdateCardFlags(0, load_menu_bss_004A1198);
    LoadMenu_UpdateCardFlags(1, load_menu_bss_004A119C);
    if (st == 1) {
        MenuProc_Set(load_menu_bss_004A1150, 0x79, 2, LoadMenu_RetryB, 0, 1.0f);
        MenuProc_Run(load_menu_bss_004A1150);
        arg0[0xA] = 1;
        arg0[0xB] = 1;
        load_menu_bss_004A1184[0] = 0;
        load_menu_bss_004A1188[0] = 0;
        done = 1;
    } else {
        done = 0;
    }
    if (done == 0) {
        b = *(s32 *)(arg0 + 4);
        if (b & 0x2000) {
            MenuProc_Set(load_menu_bss_004A1150, 0x75, 0, LoadMenu_Format, 0, 1.0f);
            MenuProc_Run(load_menu_bss_004A1150);
            arg0[0xA] = 1;
            arg0[0xB] = 1;
            Snd_PlaySe(0x67, *(u8 *)(arg0 + 0xE));
        } else if (b & 0x4000) {
            arg0[0xA] = 2;
            Snd_PlaySe(0x68, *(u8 *)(arg0 + 0xE));
        }
    }
}

/* .data */
U_gLoadMenuData_001F2DE0 load_menu_data_001F2DE0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
    0.0f };
