#include "game/data.h"
#include "sdk/eekernel.h"
#include "game/gfx.h"
#include "game/core.h"

typedef struct {
    u8 b0 : 6;
    u8 b6 : 1;
    u8 b7 : 1;
} B;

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

    gs_packet_002F1940.buf = buf;
    gs_packet_002F1940.size = size;
    gs_packet_002F1940.start = 0;
    gs_packet_002F1940.next = 0;
    gs_packet_002F1940.unk_64 = ((size >> 5) - 0x1982) >> 1;
    gs_packet_002F1940.wp = 0;
    gs_packet_002F1940.tag = 0;
    gs_packet_002F1940.bufs[0] = (buf + 0x19820) | 0x20000000;
    gs_packet_002F1940.bufs[1] = (buf + 0x33040 + gs_packet_002F1940.unk_64 * 32) | 0x20000000;
    gs_packet_002F1940.depth = -1;
    gs_packet_002F1940.base = gs_packet_002F1940.bufs[1];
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
    chain((u32 *)gs_packet_002F1940.bufs[0]);
    chain((u32 *)gs_packet_002F1940.bufs[1]);
    FlushCache(0);
    Dma_SprCopy((void *)((gs_packet_002F1940.bufs[0] - 0x19820) & 0x0FFFFFFF),
            (void *)(gs_packet_002F1940.bufs[0] & 0x0FFFFFFF), 0x1982);
    Dma_SprCopy((void *)((gs_packet_002F1940.bufs[1] - 0x19820) & 0x0FFFFFFF),
            (void *)(gs_packet_002F1940.bufs[1] & 0x0FFFFFFF), 0x1982);
}

void Gfx_Nop(void) {}
