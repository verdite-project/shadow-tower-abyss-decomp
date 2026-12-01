#include "game/gfx.h"

extern s32 screen_fx_begin_sbss_00201EF0;
extern s32 screen_fx_draw_sbss_00201EF4;
extern s32 screen_fx_begin_sbss_00201EEC;
extern u32 screen_fx_begin_sbss_00201EF8;
extern u32 screen_fx_begin_sbss_00201EFC;
extern u32 screen_fx_draw_sbss_00201F00;
extern u16 screen_fx_begin_sbss_00201F04;
extern u16 screen_fx_begin_sbss_00201F08;
extern u8 screen_fx_begin_sbss_00201F0C[4];

u8 screen_fx_begin_sbss_00201F0C[4];
u16 screen_fx_begin_sbss_00201F08;
u16 screen_fx_begin_sbss_00201F04;
u32 screen_fx_draw_sbss_00201F00;
u32 screen_fx_begin_sbss_00201EFC;
u32 screen_fx_begin_sbss_00201EF8;
s32 screen_fx_draw_sbss_00201EF4;
s32 screen_fx_begin_sbss_00201EF0;
s32 screen_fx_begin_sbss_00201EEC;

void ScreenFx_Begin(s32 n, s32 w, s32 h) {
    if (!screen_fx_begin_sbss_00201F0C[0]) {
        u32 width = (u16)w;

        screen_fx_begin_sbss_00201EF0 = n << 5;
        screen_fx_draw_sbss_00201EF4 = n;
        screen_fx_begin_sbss_00201EEC = n << 13;
        (*(u32 *)&screen_fx_begin_sbss_00201F04) = width;
        (*(u32 *)&screen_fx_begin_sbss_00201F08) = (u16)h;
        screen_fx_begin_sbss_00201EF8 = screen_fx_begin_sbss_00201EEC + (width * (u16)h * 2);
        screen_fx_begin_sbss_00201EF8 = (screen_fx_begin_sbss_00201EF8 + 0x1FFF) & ~0x1FFF;
        screen_fx_begin_sbss_00201F0C[0] = 1;
        screen_fx_begin_sbss_00201EFC = screen_fx_begin_sbss_00201EF8 >> 8;
        screen_fx_draw_sbss_00201F00 = screen_fx_begin_sbss_00201EF8 >> 13;
        ScreenFx_DrawCopy(w, h);
    }
}
