#include "game/ee.h"

#define BIT 0x1000000000000ULL
#define BIT2 0x4000000000000ULL

void GsText_FlushPacket(void) {
    s32 n = 5;

    if (gs_text_00201E5C->packet_base != 0) {
        if (!(gs_text_00201E5C->u.flags & BIT)) {
            n = 6;
        }
        gs_text_00201E5C->cursor.q->q = 0;
        gs_text_00201E5C->cursor.q->w[0] = n | 0x20000000;
        gs_text_00201E5C->cursor.q->w[1] = (u32)(gs_text_00201E5C->cursor.q + n + 1);
        gs_text_00201E5C->cursor.q++;
        if (!(gs_text_00201E5C->u.flags & BIT)) {
            gs_text_00201E5C->cursor.q->q = 0;
            gs_text_00201E5C->cursor.q->w[3] = 0x51000005;
            gs_text_00201E5C->cursor.q++;
        }
        gs_text_00201E5C->cursor.q->d[0] = 0x1000000000008004ULL;
        gs_text_00201E5C->cursor.q->d[1] = 0xE;
        gs_text_00201E5C->cursor.q++;
        gs_text_00201E5C->cursor.q->d[0] = 0;
        gs_text_00201E5C->cursor.q->d[1] = 0x3F;
        gs_text_00201E5C->cursor.q++;
        gs_text_00201E5C->cursor.q->d[0] = 0;
        gs_text_00201E5C->cursor.q->d[1] = (gs_text_00201E5C->u.flags & BIT2) ? 9 : 8;
        gs_text_00201E5C->cursor.q++;
        gs_text_00201E5C->cursor.q->d[0] = 0x31001;
        gs_text_00201E5C->cursor.q->d[1] = (gs_text_00201E5C->u.flags & BIT2) ? 0x48 : 0x47;
        gs_text_00201E5C->cursor.q++;
        gs_text_00201E5C->cursor.q->d[0] = 0x48;
        gs_text_00201E5C->cursor.q->d[1] = (gs_text_00201E5C->u.flags & BIT2) ? 0x43 : 0x42;
        gs_text_00201E5C->cursor.q++;
    }
}
