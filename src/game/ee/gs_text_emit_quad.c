#include "game/ee.h"

typedef int TI __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x18];
    u8 b18, b19, b1A, b1B;
    u8 pad1C[0x64];
    s32 x80;
} A;

#define BIT (0x8000ULL << 33)

s32 GsText_EmitQuad(GsTextPacket *a_in) {
    A *a = (A *)a_in;
    s32 n;

    n = 0xC;
    if (!(gs_text_00201E5C->u.flags & BIT)) {
        n = 0xD;
    }
    *(TI *)gs_text_00201E5C->cursor.w = 0;
    gs_text_00201E5C->cursor.w[0] = n | 0x20000000;
    gs_text_00201E5C->cursor.w[1] = (s32)(gs_text_00201E5C->cursor.w + n * 4 + 4);
    gs_text_00201E5C->cursor.w += 4;
    if (!(gs_text_00201E5C->u.flags & BIT)) {
        *(TI *)gs_text_00201E5C->cursor.w = 0;
        gs_text_00201E5C->cursor.w[3] = 0x5100000C;
        gs_text_00201E5C->cursor.w += 4;
    }
    *(u64 *)gs_text_00201E5C->cursor.w =
            ((((u64)(((u8)(gs_text_00201E5C->u.flags >> 50)) & 1) << 9) | 0x54) << 47) |
            0xB000400000008001ULL;
    ((u64 *)gs_text_00201E5C->cursor.w)[1] = 0x0525252521EEULL;
    gs_text_00201E5C->cursor.w += 4;
    *(u64 *)gs_text_00201E5C->cursor.w = gs_text_00201E5C->tex[a->x80].tex0;
    ((u64 *)gs_text_00201E5C->cursor.w)[1] = 6;
    gs_text_00201E5C->cursor.w += 4;
    *(u64 *)gs_text_00201E5C->cursor.w = gs_text_00201E5C->tex[a->x80].tex1;
    ((u64 *)gs_text_00201E5C->cursor.w)[1] = 0x14;
    gs_text_00201E5C->cursor.w += 4;
    gs_text_00201E5C->cursor.w[0] = a->b1A;
    gs_text_00201E5C->cursor.w[1] = a->b19;
    gs_text_00201E5C->cursor.w[2] = a->b18;
    gs_text_00201E5C->cursor.w[3] = a->b1B;
    gs_text_00201E5C->cursor.w += 4;
    GsText_EmitTag(a);
    if (++*(u16 *)((u8 *)gs_text_00201E5C + 4) >= gs_text_00201E5C->capacity) {
        if (gs_text_00201E5C->u.flags & BIT) {
            GsText_Kick();
            GsText_WaitDma();
            gs_text_00201E5C->cursor.w = (s32 *)gs_text_00201E5C->packet_base;
            *(u16 *)((u8 *)gs_text_00201E5C + 4) = 0;
        }
        return -1;
    }
    return 0;
}
