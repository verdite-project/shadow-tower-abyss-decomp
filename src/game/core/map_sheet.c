#include "game/ui.h"
#include "game/data.h"
#include "game/core.h"

typedef struct {
    u8 pad0[0x14];
    f32 x14;
    f32 x18;
    u8 pad1C[0x10];
    f32 x2C;
    f32 x30;
    u8 pad34[0x8];
    union {
        u32 w;
        u8 b[4];
    } c;
} S_MapSheet_Draw;

extern u8 map_sheet_bss_004BE0E0[0x40];
extern s32 menu_data_001F27B0[];
extern s32 menu_data_001F27C0[];

void Ui_DrawSpriteRotated(f32, s32, void *, void *, void *, s32);

void MapSheet_Open(s32 arg0) {
    map_sheet_sdata_00201E78 = arg0;
    Menu_SetSubMode(0x11);
}

void MapSheet_Draw(void) {
    ColorWord s;

    s.w = 0;
    s.b[3] = (s32)map_sheet_sbss_00202404 / 2.0f;
    Ui_DrawSpriteRotated(0.0f, 0, menu_data_001F27B0, menu_data_001F27C0, &s, 0);
    Ui_BeginSprites();
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->x2C = 150.0f;
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->x30 = 50.0f;
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->x14 = 1.34f;
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->x18 = 1.3f;
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->c.w = 0x80FFFFFF;
    ((S_MapSheet_Draw *)map_sheet_bss_004BE0E0)->c.b[3] = (s32)map_sheet_sbss_00202404;
    Ui_DrawWindow((S_MapSheet_Draw *)map_sheet_bss_004BE0E0);
}

void MapSheet_Update(S_MapSheet_Update *a) {
    Ui_LoadMapSheet(map_sheet_sdata_00201E78);
    a->xC = -0x11;
    if (a->x0 == 0x19) {
        map_sheet_sbss_00202404 = 0.0f;
    }
    if (a->x0 == 0x1E) {
        a->xC = 0;
    }
    if (a->x0 == 0x1C) {
        map_sheet_sbss_00202404 -= 8.0f;
        if (map_sheet_sbss_00202404 < 0.0f) {
            map_sheet_sbss_00202404 = 0.0f;
        }
    }
    if (a->x0 == 0x16) {
        map_sheet_sbss_00202404 += 8.0f;
        if (map_sheet_sbss_00202404 > 128.0f) {
            map_sheet_sbss_00202404 = 128.0f;
        }
        if ((a->x4 & 0x4000) || (a->x4 & 0x2000)) {
            a->x8 = 0x12;
            a->x4 = 0;
            a->x0 = 0x1A;
        }
    }
}

/* .bss */
u8 map_sheet_bss_004BE0E0[0x40];
f32 map_sheet_sbss_00202404;
