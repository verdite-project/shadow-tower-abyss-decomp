#include "game/data.h"
#include "game/ui.h"
#include "sdk/string.h"
#include "sdk/stdio.h"

typedef struct {
    u32 n;
    s32 *list;
} Lst;

typedef struct {
    f32 v[9];
} M;

typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[8];
    f32 x10;
    f32 x14;
    f32 x18;
    s32 x1C;
} P;

extern s32 menu_proc_bss_004A0F90[0xc];

extern void (*D_004A0F9C[])(s8 *);

extern u8 menu_proc_bss_004A0F98[];

void MenuProc_DrawConfirm(s8 *a0, s32 a1, u32 a2, P *a3);
void Ui_DrawList(s32 *, s32, void (*)(), s32 *);
E_MenuLayout_Get *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void Text_Draw(f32, f32, f32, s8 *, s32, UiColor);
void *Msg_GetText(int);

void MenuProc_Set(void *arg0, s32 arg1, s32 arg2, void *arg3_in, s32 arg4, f32 fparg0) {
    s32 arg3 = (s32)arg3_in;

    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 8) = arg3;
    M2C_FIELD(arg0, s32 *, 0xC) = arg4;
    M2C_FIELD(arg0, f32 *, 0x10) = fparg0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}

void MenuProc_DrawList(s8 *arg0) {
    u32 i;
    Lst *l;
    s32 base;
    s32 off;
    s32 *d;
    s32 *e;

    l = *(Lst **)((s8 *)MenuLayout_Get((s32)(0)) + 0x28);
    base = (s32)MenuLayout_GetSub((s32)(0));
    if (*(u8 *)(arg0 + 0xA) == 2) {
        D_004A0FAC[0] -= 0xC;
        if (D_004A0FAC[0] < 0) {
            *(u8 *)(arg0 + 0xA) = 0;
            *(u8 *)(arg0 + 0xB) = 0;
        }
    } else {
        D_004A0FAC[0] += 0xC;
    }
    if ((s16)D_004A0FAC[0] < 0) {
        D_004A0FAC[0] = 0;
    }
    if ((s16)D_004A0FAC[0] > 0x7F) {
        D_004A0FAC[0] = 0x7F;
    }
    i = 0;
    if (i < l->n) {
        d = menu_proc_bss_004A0F90;
        off = 0;
        do {
            e = (s32 *)((s8 *)l->list + off);
            Ui_DrawList(e, base + *e * 8, MenuProc_DrawConfirm, d);
            i++;
            off += 0x40;
        } while (i < l->n);
    }
    if (D_004A0F9C[0] != NULL) {
        D_004A0F9C[0](arg0);
    }
}

void MenuProc_CheckReady(s32 a) {
    if (((void (**)(s32))menu_proc_bss_004A0F98)[0] && D_004A0FAC[0] > 0x74) {
        ((void (**)(s32))menu_proc_bss_004A0F98)[0](a);
    }
}

void MenuProc_Run(s32 *m_in) {
    M *m = (M *)m_in;

    if (m) {
        (*(M *)menu_proc_bss_004A0F90) = *m;
    }
}

SpriteRect D_001F29F0 = { 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f };

static inline void cat(s8 *d, s8 *s) {
    s32 n = strlen(s);

    memcpy(d + strlen(d), s, n + 1);
}

void MenuProc_DrawConfirm(s8 *a0, s32 a1, u32 a2, P *a3) {
    s8 buf[0x400];
    SpriteRect t;
    UiColor col;
    s8 *s;

    col.x0 = 0x80808080;
    col.x3 = col.x3 * a3->x1C / 127;
    if (a2 < 500) {
        t = D_001F29F0;
        t.x10 = *(f32 *)(a0 + 0x30);
        t.x14 = *(f32 *)(a0 + 0x34);
        col = *(UiColor *)(a0 + 0x2C);
        col.x3 = col.x3 * a3->x1C / 127;
        Ui_DrawSprite(*(s32 *)(a0 + 0x28), a0, a0 + 0x10, &col, &t, a2);
        return;
    }
    if (a3->x1C < 64) {
        return;
    }
    switch (a2) {
    case 500:
        sprintf(buf, "\201\233\201F"); /* ○： */
        s = (s8 *)Msg_GetText(a3->x0);
        if (s != 0) {
            cat(buf, s);
        }
        Text_Draw(*(f32 *)(a0 + 0x38) + a3->x14, *(f32 *)(a0 + 0x3C) + a3->x18, a3->x10, s, 1, col);
        break;
    case 501:
        sprintf(buf, "\201\233\201F"); /* ○： */
        if (a3->x4 == 1) {
            cat(buf, (s8 *)Msg_GetText(100));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        } else if (a3->x4 == 3 || a3->x4 == 4) {
            cat(buf, (s8 *)Msg_GetText(0x67));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        }
        break;
    case 502:
        sprintf(buf, "\201~\201F"); /* ×： */
        if (a3->x4 == 1) {
            cat(buf, (s8 *)Msg_GetText(0x65));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        } else if (a3->x4 == 3) {
            cat(buf, (s8 *)Msg_GetText(0x66));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        }
        if (a3->x4 == 4) {
            cat(buf, (s8 *)Msg_GetText(0x68));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        }
        break;
    case 503:
        if (a3->x4 == 2) {
            sprintf(buf, "\201\233\201F"); /* ○： */
            cat(buf, (s8 *)Msg_GetText(0x67));
            Text_Draw(*(f32 *)(a0 + 0x38), *(f32 *)(a0 + 0x3C), 0.9166667f, buf, 1, col);
        }
        break;
    }
}

s32 Menu_GetCursor(s32 i) {
    return menu_proc_sbss_00202120[i];
}

void Menu_SetCursor(s32 i, s32 v) {
    menu_proc_sbss_00202120[i] = v;
}

/* .rodata */

/* .bss */
s32 menu_proc_bss_004A0F90[0xc];
