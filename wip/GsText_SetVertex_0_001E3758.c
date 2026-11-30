/* NEAR (ee-gcc): 13 of 14 words differ; ours is 10 words, retail 14.
 * Retail computes the element address three times and keeps a copy:
 *   off = i << 5; B = off + p; C0 = off + 16; A = p + off; D = B; C = p + C0;
 *   x -> 0(A), y -> 4(D), u -> 0(C), v -> 0x14(B), color -> 8(C)
 * gcc 2.96 -O2 (also -O1, -O2 -fno-gcse, and ee-gcc 2.9-991111) folds all of it into
 * one `addu` and stores at 0/4/0x10/0x14/0x18.
 * Tried in round 2: p[i].f / packet->vertices[i].f / Vtx with Pos+Uv sub-structs /
 * a `t = &p[i]` pointer / pointers to the two sub-structs / f32 (*)[2][4] and
 * Q[2] qword views (`((Q *)p)[i * 2 + 1].x` gives the off+16 form but is CSE'd) /
 * f32[8] index / byte-offset casts; every mix of these per store (243 + 216
 * combinations). All land at 12-14 differing words. Something stops gcc's cse
 * here (unknown: an inline asm barrier or a different build of this file?). */
#include "common.h"
#include "game/ee.h"

extern GsTextStyle *gGsTextStyle_00201E60;

void GsText_SetVertex_0_001E3758(GsTextPacket *packet, s32 index,
                                 f32 x, f32 y, f32 u, f32 v) {
    GsTextVertex *vertex = &packet->vertices[index];

    vertex->x = x;
    vertex->y = y;
    vertex->u = u;
    vertex->v = v;
    vertex->color = gGsTextStyle_00201E60->x4C;
}
