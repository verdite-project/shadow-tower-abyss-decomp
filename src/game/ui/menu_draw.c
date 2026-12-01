#include "game/ui.h"
#include "game/gfx.h"
#include "game/data.h"

typedef struct {
    s32 n;
    f32 f[4];
    s16 h[4];
    UiColor col;
} E;

extern E menu_draw_bss_0048DB60[];
extern const Vec menu_draw_rodata_001FCBA0[0x9];
extern const Vec menu_draw_rodata_001FCC30[0x9];

void Ui_DrawSpriteRotated(s32, f32, Vec *, Vec *, UiColor *, s32);

void Menu_DrawBackground(s32 mode) {
    Vec a;
    Vec b;
    UiColor col;
    s32 i;
    s32 k;
    s32 n;
    E *e;
    Vec *p;
    Vec *q;

    Ui_BeginSprites();
    if (menu_draw_sbss_002020C0 <= 0) {
        return;
    }
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x46);
    GsPkt_Flush();
    switch (mode) {
    case 0:
    case 1:
    case 2:
        for (i = 0; i < menu_draw_sbss_002020C0; i++) {
            e = &menu_draw_bss_0048DB60[i];
            a.x = 1.0f + e->f[0];
            a.y = 1.0f + e->f[1];
            a.z = 1.0f + e->f[2];
            a.w = 1.0f + e->f[3];
            b.x = e->h[0];
            b.y = e->h[1];
            b.z = e->h[2];
            b.w = e->h[3];
            col = e->col;
            if (mode == 1) {
                col.b[3] = e->col.b[3] / (9 - (s32)((u32)col.b[3] >> 4));
            } else if (mode == 2) {
                col.b[3] = e->col.b[3] / (9 - (s32)((u32)col.b[3] >> 4));
            } else {
                col.b[3] >>= 1;
            }
            Ui_DrawSpriteRotated(e->n, 0.0f, &a, &b, &col, 0);
        }
        break;
    }
    Ui_BeginSprites();
    GsPkt_BeginAD();
    GsPkt_SetReg(0x42, 0x44);
    GsPkt_Flush();
    for (i = 0; i < menu_draw_sbss_002020C0; i++) {
        e = &menu_draw_bss_0048DB60[i];
        n = (e->col.b[3] > 0x80) ? 1 : 9 - (s32)((u32)e->col.b[3] >> 4);
        for (k = 0; k < n; k++) {
            p = &((Vec *)menu_draw_rodata_001FCBA0)[k];
            q = &((Vec *)menu_draw_rodata_001FCC30)[k];
            if (mode == 1) {
                a.x = e->f[0] + p->x;
                a.y = e->f[1] + p->y;
                a.z = e->f[2] + p->z;
                a.w = e->f[3] + p->w;
            } else if (mode == 2) {
                a.x = e->f[0] + q->x;
                a.y = e->f[1] + q->y;
                a.z = e->f[2] + q->z;
                a.w = e->f[3] + q->w;
            } else {
                a.x = e->f[0];
                a.y = e->f[1];
                a.z = e->f[2];
                a.w = e->f[3];
            }
            b.x = e->h[0];
            b.y = e->h[1];
            b.z = e->h[2];
            b.w = e->h[3];
            col = e->col;
            if (mode == 1) {
                col.b[3] = e->col.b[3] / ((9 - (s32)((u32)col.b[3] >> 4)) * 2);
            } else if (mode == 2) {
                col.b[3] = e->col.b[3] / ((9 - (s32)((u32)col.b[3] >> 4)) * 2);
            } else {
                col.b[3] >>= 1;
            }
            Ui_DrawSpriteRotated(e->n, 0.0f, &a, &b, &col, 0);
            if (mode == 0) {
                break;
            }
        }
    }
    Ui_BeginSprites();
    menu_draw_sbss_002020C0 = 0;
}

/* .rodata */
const Vec menu_draw_rodata_001FCBA0[0x9] = { 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 2.0f,
    2.0f, 2.0f, 2.0f, 3.2f, 3.2f, 3.2f, 3.2f, 4.6f, 4.6f, 4.6f, 4.6f, 6.2f, 6.2f, 6.2f, 6.2f, 8.0f,
    8.0f, 8.0f, 8.0f, 10.0f, 10.0f, 10.0f, 10.0f, 12.0f, 12.0f, 12.0f, 12.0f };

const Vec menu_draw_rodata_001FCC30[0x9] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -3.0f, 0.0f, 3.0f, 0.0f,
    -6.0f, 0.0f, 6.0f, 0.0f, -9.6f, 0.0f, 9.6f, 0.0f, -13.799999f, 0.0f, 13.799999f, 0.0f,
    -18.599998f, 0.0f, 18.599998f, 0.0f, -24.0f, 0.0f, 24.0f, 0.0f, -30.0f, 0.0f, 30.0f, 0.0f,
    -36.0f, 0.0f, 36.0f };
