#include "game/data.h"
#include "game/effect.h"
#include "game/gfx.h"

GsPacket gs_packet_002F1940;

void GsPkt_EndLayer(void) {
    s32 d;
    s32 q;

    if (gs_packet_002F1940.wp != 0) {
        GsPkt_CloseChain();
    }
    gs_packet_002F1940.depth--;
    gs_packet_002F1940.cur = gs_packet_002F1940.stack[gs_packet_002F1940.depth];
    d = gs_packet_002F1940.cur - gs_packet_002F1940.base;
    q = d / 32;
    if ((u32)q < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
    Fx_ResetSpriteCount();
}

void GsPkt_EndLayerEx(s32 a) {
    s32 d;
    s32 q;

    if (gs_packet_002F1940.wp != 0) {
        GsPkt_CloseChain();
    }
    d = a * 32;
    gs_packet_002F1940.cur = gs_packet_002F1940.base + d;
    gs_packet_002F1940.stack[gs_packet_002F1940.depth] = gs_packet_002F1940.cur;
    gs_packet_002F1940.depth++;
    d = gs_packet_002F1940.cur - gs_packet_002F1940.base;
    q = d / 32;
    if ((u32)q < 0x660) {
        gs_packet_sbss_00201F28 = 1;
    } else {
        gs_packet_sbss_00201F28 = 0;
    }
}

s32 GsPkt_GetLayerCount(void) {
    return (gs_packet_002F1940.cur - gs_packet_002F1940.base) / 32;
}
