#include "game/sound.h"
#include "game/ui.h"
#include "game/data.h"

typedef struct {
    s32 x0;
    s32 x4;
    s8 x8;
} T;

typedef struct {
    s32 x0;
    u8 pad[0x10];
    Flags8 f14;
} A;

void func_00100000(void);

extern s32 menu_data_001F27B0[];
extern s32 menu_data_001F27C0[];
extern const s32 ending_draw_rodata_00201A70[0x44];

void Text_Draw(s32, s32, u32, f32, f32, f32);
void *Msg_GetText(int);
void Ui_DrawSpriteRotated(f32, s32, s32 *, s32 *, UiColor *, s32);
s32 Strm_PlayFile(const s32 *, s32, s32);

f32 ending_draw_sbss_0020241C;
f32 ending_draw_sbss_00202418;
f32 ending_draw_sbss_00202414;
s32 ending_draw_sbss_00202410;
f32 ending_draw_sbss_0020240C;
f32 ending_draw_sbss_00202408;

void Ending_DrawText(void) {
    Rec4c col;
    u32 i;
    UiList *l;
    UiSpriteGroup *base;

    col.w = 0x80808080;
    col.b[3] = (s32)ending_draw_sbss_00202408;
    l = MenuLayout_Get(0)->lists[14];
    base = MenuLayout_GetSub(0);
    for (i = 0; i < l->count; i++) {
        l->elems[i].color.b[3] = 1.95f * (f32)(s32)ending_draw_sbss_00202408;
        Ui_DrawElemWrap(&l->elems[i], &base[l->elems[i].group]);
    }
    Text_Draw((s32)Msg_GetText(0x190), 1, col.w, 320.0f, 120.0f, 1.0f);
    Menu_DrawBackground(0);
    Ui_BeginSprites();
}

void Ending_Update(T *a) {
    if (a->x0 == 0x19) {
        ending_draw_sbss_00202408 = 0.0f;
        ending_draw_sbss_0020240C = 0.0f;
        ending_draw_sbss_00202410 = 0;
    }
    if (a->x0 == 0x16) {
        switch (ending_draw_sbss_00202410) {
        case 0:
            ending_draw_sbss_00202408 += 4.0f;
            if (!(ending_draw_sbss_00202408 <= 128.0f)) {
                ending_draw_sbss_00202408 = 128.0f;
                ending_draw_sbss_00202410 = 3;
            }
            break;
        case 1:
            break;
        case 3:
            ending_draw_sbss_0020240C += 1.0f;
            if (!(ending_draw_sbss_0020240C <= 450.0f)) {
                ending_draw_sbss_00202410 = 4;
            }
            break;
        case 4:
            ending_draw_sbss_00202408 -= 4.0f;
            if (ending_draw_sbss_00202408 < 0.0f) {
                ending_draw_sbss_00202408 = 0.0f;
                ending_draw_sbss_00202410 = 5;
            }
            break;
        case 5:
            a->x8 = 4;
            a->x4 = 0;
            a->x0 = 0x1A;
            break;
        }
    }
}

void Ending_Draw(void) {
    UiColor c2;
    UiColor c1;
    u32 i;
    UiList *list;
    UiSpriteGroup *base;

    c2.w = 0;
    c2.b[3] = ending_draw_sbss_00202414;
    Ui_DrawSpriteRotated(0.0f, 0, menu_data_001F27B0, menu_data_001F27C0, &c2, 0);
    Ui_BeginSprites();
    list = MenuLayout_Get(0)->lists[15];
    base = MenuLayout_GetSub(0);
    for (i = 0; i < list->count; i++) {
        list->elems[i].color.b[3] = 1.95f * ending_draw_sbss_00202418;
        Ui_DrawElemWrap(&list->elems[i], &base[list->elems[i].group]);
    }
    c1.w = 0x80808080;
    c1.b[3] = ending_draw_sbss_00202418;
    Text_Draw((s32)Msg_GetText(0x191), 1, *(u32 *)&c1, 320.0f, 200.0f, 1.1f);
}

void Ending_HandleEvent(A *a) {
    if (a->x0 == 0x19) {
        ending_draw_sbss_00202414 = 0.0f;
        ending_draw_sbss_00202418 = 0.0f;
        ending_draw_sbss_0020241C = 0.0f;
        ending_draw_sbss_00202420 = 0;
        Snd_StopAll();
        Strm_PlayFile(ending_draw_rodata_00201A70, 0, 0);
    }
    if (a->x0 == 0x16) {
        switch (ending_draw_sbss_00202420) {
        case 0:
            ending_draw_sbss_00202414 += 4.0f;
            if (ending_draw_sbss_00202414 > 128.0f) {
                ending_draw_sbss_00202414 = 128.0f;
                ending_draw_sbss_00202420 = 1;
            }
            break;
        case 1:
            ending_draw_sbss_00202418 += 4.0f;
            if (ending_draw_sbss_00202418 > 128.0f) {
                ending_draw_sbss_00202418 = 128.0f;
                ending_draw_sbss_00202420 = 3;
            }
            break;
        case 3:
            ending_draw_sbss_0020241C += 1.0f;
            if (ending_draw_sbss_0020241C > 450.0f) {
                ending_draw_sbss_00202420 = 4;
            }
            break;
        case 4:
            ending_draw_sbss_00202418 -= 4.0f;
            if (ending_draw_sbss_00202418 < 0.0f) {
                ending_draw_sbss_00202418 = 0.0f;
                ending_draw_sbss_00202420 = 5;
            }
            break;
        case 5:
            Strm_Stop();
            a->f14.f.b1 = 1;
            break;
        }
    }
}

/* .rodata */
const s32 ending_draw_rodata_00201A70[0x44] = { 0x5241545c, 0x5c544547, 0x5f415453, 0x412e4f47,
    0x5844, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, (s32)func_00100000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0 };
