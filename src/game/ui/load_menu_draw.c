#include "game/data.h"
#include "game/ui.h"
#include "game/math.h"

typedef struct {
    s32 v[5];
} T5;

T5 D_001F2DC0 = { -1, 0, 0, 0, 0 };

void LoadMenu_DrawList(Recca *o) {
    f32 x;
    f32 y;
    UiColor z;
    T5 tbl;
    UiElem ob;
    UiList *l;
    UiSpriteGroup *t;
    s32 off;
    u32 j;
    s32 i;
    s32 n;
    s32 v;

    tbl = D_001F2DC0;
    l = MenuLayout_Get(4)->lists[1];
    t = MenuLayout_GetGroups(4);
    Menu_SetFlags(8);
    Ui_BeginSprites();
    if (o->x0 == 0x16) {
        load_menu_bss_004A1138[0] += 8.0f;
    }
    Ui_SetAlphaClamped((s32)load_menu_bss_004A1138[0]);
    switch (load_menu_bss_004A112C[0]) {
    case 1:
        load_menu_draw_sbss_0020213C = Approachf(load_menu_draw_sbss_0020213C, 2.0f, 2.0f);
        if (load_menu_bss_004A113C[0] < 0.0f) {
            load_menu_bss_004A113C[0] = 10.0f;
            load_menu_bss_004A112C[0] = 10;
            load_menu_bss_004A1120[0] = 6;
            load_menu_draw_sbss_0020213C = 15.0f;
        } else {
            load_menu_bss_004A113C[0] -= 1.0f;
        }
        break;
    case 3:
        load_menu_draw_sbss_0020213C = Approachf(load_menu_draw_sbss_0020213C, 13.0f, 2.0f);
        if (load_menu_bss_004A113C[0] < 0.0f) {
            load_menu_bss_004A113C[0] = 10.0f;
            load_menu_draw_sbss_0020213C = 0.0f;
            load_menu_bss_004A112C[0] = 10;
            load_menu_bss_004A1120[0] = 0;
        } else {
            load_menu_bss_004A113C[0] -= 1.0f;
        }
        break;
    case 10:
        load_menu_draw_sbss_0020213C =
                Approachf(load_menu_draw_sbss_0020213C, load_menu_bss_004A1120[0] + 4, 5.0f);
        if (load_menu_bss_004A113C[0] < 0.0f) {
            load_menu_bss_004A112C[0] = 0;
            load_menu_bss_004A1140[0].f.b0 = 1;
        } else {
            load_menu_bss_004A113C[0] -= 1.0f;
        }
        break;
    default:
        load_menu_draw_sbss_0020213C =
                load_menu_draw_sbss_0020213C -
                (load_menu_draw_sbss_0020213C - (f32)(load_menu_bss_004A1120[0] + 4)) / 4.0f;
        break;
    }
    n = (s32)load_menu_draw_sbss_0020213C;
    for (i = 0; i < 5; i++) {
        v = n - 5;
        if (v >= 0 && v < 7) {
            tbl.v[i] = v;
        } else {
            tbl.v[i] = -1;
        }
        n++;
    }
    j = 0;
    if (j < l->count) {
        off = 0;
        do {
            {
                u32 k;

                ob = *(UiElem *)((u8 *)l->elems + off);
                LoadMenu_LerpLayout(&x, &y, &z.c.r, load_menu_draw_sbss_0020213C + (f32)(s32)j);
                ob.x = x;
                ob.y = y;
                ob.color = z;
                if (tbl.v[k = ((s32)load_menu_draw_sbss_0020213C + j) % l->count] != -1) {
                    Ui_DrawList(&ob, &t[ob.group], LoadMenu_DrawSlotInfo, tbl.v[k]);
                }
            }
            j++;
            off += 0x40;
        } while (j < l->count);
    }
    Ui_DrawItemIconEx(
            o->x8 == 0xC, load_menu_bss_004A1140[0].f.b1, 1, 7, load_menu_bss_004A1120[0]);
    Menu_DrawBackground(0);
    Ui_SetAlphaClamped(0x80);
}
