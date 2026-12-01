#include "game/ui.h"
#include "game/math.h"
#include "game/data.h"
#include "game/save.h"
#include "sdk/string.h"
#include "sdk/math.h"

typedef struct {
    u8 pad[4];
    u16 x4;
} R;

typedef struct {
    u8 pad[0x24];
    UiList *l;
} O;

extern f32 databook_char_draw_sdata_00201D34;
extern s32 db_char_proc_draw_info_sbss_00202188;

void DbChar_DrawStats(f32 f);
void DbChar_DrawRing(s32 arg, f32 ang);
void Text_Draw(s32, s32, ColorWord, f32, f32, f32);
void Menu_DrawFrame(f32, s32, s32, s32);
void Menu_DrawStatRing(f32, Float4 *, Float4 *, Float4 *, Float4 *);
O *MenuLayout_Get(s32);
void *MenuLayout_GetSub(s32);
void DbCharProc_DrawInfo(void);
void Ui_DrawList(UiElem *, s8 *, void (*)(void), s32);

void DbChar_Draw(u8 *arg0) {
    ColorWord c;
    s32 h;
    s32 id;

    id = databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_bss_004A13E0[0]];
    Menu_SetFlags(0xE);
    if (arg0[8] == 0x1A) {
        databook_char_draw_sdata_00201D34 =
                Approachf(databook_char_draw_sdata_00201D34, -0.02f, 3.5f);
    } else {
        databook_char_draw_sdata_00201D34 =
                Approachf(databook_char_draw_sdata_00201D34, -2.99f, 3.5f);
    }
    UiAnim_UpdateAll();
    if (!(databook_char_draw_sdata_00201D34 <= -2.99f)) {
        DbChar_DrawRing(id, databook_char_draw_sdata_00201D34);
        DbChar_DrawStats(databook_char_draw_sdata_00201D34);
    }
    h = (s32)DbChar_FindEntry(id);
    c.w = 0x80FFFFFF;
    if (Bestiary_IsSeen(id)) {
        Text_Draw(h, 2, c, 622.0f, 17.0f, 1.0f);
    }
}

void DbChar_DrawStats(f32 f) {
    Float4 a;
    Float4 b;
    Float4 c;
    Float4 d;
    R *r;
    s32 id;

    id = databook_char_update_wrap_bss_004A11A0[databook_char_update_wrap_bss_004A13E0[0]];
    r = (R *)DbChar_Find(id);
    DbChar_CalcStatBars(&a, &b, &c, &d, r);
    if (Bestiary_IsSeen(id)) {
        Menu_DrawStatRing(f, &a, &b, &c, &d);
        db_char_proc_draw_info_sbss_00202188 = r->x4;
    } else {
        memset(&a, -1, 0x10);
        memset(&b, -1, 0x10);
        Menu_DrawStatRing(f, &a, &b, 0, 0);
        db_char_proc_draw_info_sbss_00202188 = 0;
    }
    Menu_DrawFrame(f, 1, databook_char_update_wrap_sbss_0020218C,
            databook_char_update_wrap_bss_004A13E0[0]);
}

void DbChar_DrawRing(s32 arg, f32 ang) {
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
                t = Vec2_Angle((f32 *)(&q), (f32 *)(&p));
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
                t = Vec2_Angle((f32 *)(&q), (f32 *)(&p));
                a = t + ang;
                e.x2C = 735.0f + d * sinf(a);
                e.x30 = 129.0f + d * cosf(a);
            }
        }
        Ui_DrawList(&e, base + l->items[i].x0 * 8, DbCharProc_DrawInfo, arg);
    }
}

f32 databook_char_draw_sdata_00201D34 = -2.99f;
