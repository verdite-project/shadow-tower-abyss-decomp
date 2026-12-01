#include "game/ee.h"

extern GsTextStyle *gs_text_style_00201E60;

void GsText_SetVertex(GsTextPacket *packet, s32 index, f32 x, f32 y, f32 u, f32 v) {
    packet->vertices[index].pos[0] = x;
    packet->vertices[index].pos[1] = y;
    packet->vertices[index].uv[0] = u;
    packet->vertices[index].uv[1] = v;
    packet->vertices[index].color = gs_text_style_00201E60->x4C;
}
