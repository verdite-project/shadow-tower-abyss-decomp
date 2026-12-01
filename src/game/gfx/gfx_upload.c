#include "game/data.h"
#include "sdk/eekernel.h"
#include "game/gfx.h"

typedef struct {
    u8 b0 : 6;
    u8 b6 : 1;
    u8 b7 : 1;
} B;

extern u32 game_main_bss_002F1940[];
extern u32 game_main_bss_002F1944[];
extern u32 gs_packet_bss_002F1990[];
extern s32 gs_packet_bss_002F1994[];
extern u32 gs_packet_bss_002F1998[];
extern u32 gs_packet_bss_002F19A8[];
extern u32 gs_packet_bss_002F19AC[];
extern u32 model_emit_sbss_00201F4C;
extern s32 model_draw_sbss_00201F48;
extern s32 sfx_draw_billboard_sbss_00201F40;
extern s32 draw_sbss_00201F3C;
extern s8 D_4A0[];
extern s8 D_4B0[];
extern s8 D_1B90[];
extern s8 D_2710[];
extern s8 D_2770[];
extern s8 D_3C30[];
extern s8 D_3C70[];

B *sceDmaGetChan(s32);
void sceDmaSend(B *, s8 *);
void Dma_SprCopy(u32, u32, u32);

static inline void chain(u32 *p) {
    s32 i;

    for (i = 0; i < 0xCC0; i++, p += 8) {
        ((u128 *)p)[0] = 0;
        ((u128 *)p)[1] = 0;
        p[0] = 0x20000000;
        p[1] = (u32)(p + 8) & 0x0FFFFFFF;
        p[6] = (u32)p;
        p[7] = (u32)(p + 8) & 0x0FFFFFFF;
    }
    *(u128 *)p = 0x70000000;
}

void Gfx_UploadVu1Program(s32 buf_in, s32 size_in) {
    u32 buf = (u32)buf_in;
    u32 size = (u32)size_in;
    s32 i;
    u32 *p;
    B *b;

    game_main_bss_002F1940[0] = buf;
    game_main_bss_002F1944[0] = size;
    gs_packet_bss_002F19AC[0] = 0;
    gs_packet_bss_002F1990[0] = 0;
    gfx_upload_bss_002F19A4[0] = ((size >> 5) - 0x1982) >> 1;
    gs_packet_bss_002F1994[0] = 0;
    gs_packet_bss_002F1998[0] = 0;
    gs_packet_bss_002F199C[0] = (buf + 0x19820) | 0x20000000;
    gs_packet_bss_002F19A0[0] = (buf + 0x33040 + gfx_upload_bss_002F19A4[0] * 32) | 0x20000000;
    game_main_bss_002F1948[0] = -1;
    gs_packet_bss_002F19A8[0] = gs_packet_bss_002F19A0[0];
    b = sceDmaGetChan(1);
    b->b6 = 1;
    sceDmaSend(b, gfx_upload_data_001F4B80);
    while (*(volatile u32 *)0x10009000 & 0x100) {
    }
    mdl_emit_strip_d_sbss_00201F54 = (u32)(D_4A0 - 0x4A0) >> 3;
    model_emit_sbss_00201F50 = (u32)D_4A0 >> 3;
    model_emit_sbss_00201F4C = (u32)D_4B0 >> 3;
    model_draw_sbss_00201F48 = (u32)D_1B90 >> 3;
    gfx_upload_sbss_00201F44 = (u32)D_2710 >> 3;
    sfx_draw_billboard_sbss_00201F40 = (u32)D_2770 >> 3;
    draw_sbss_00201F3C = (u32)D_3C30 >> 3;
    gfx_upload_sbss_00201F38 = (u32)D_3C70 >> 3;
    chain((u32 *)gs_packet_bss_002F199C[0]);
    chain((u32 *)gs_packet_bss_002F19A0[0]);
    FlushCache(0);
    Dma_SprCopy((gs_packet_bss_002F199C[0] - 0x19820) & 0x0FFFFFFF,
            gs_packet_bss_002F199C[0] & 0x0FFFFFFF, 0x1982);
    Dma_SprCopy((gs_packet_bss_002F19A0[0] - 0x19820) & 0x0FFFFFFF,
            gs_packet_bss_002F19A0[0] & 0x0FFFFFFF, 0x1982);
}

void Gfx_Nop(void) {}
