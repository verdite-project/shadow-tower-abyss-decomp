#include "game/input_port.h"

/* mode == 1 with flags bit 2 clear, tested as one doubleword (only this spelling matches) */
typedef struct {
    u8 pad[0x178];
    u64 dw_178;
} PadPortWords;

s32 Pad_RequestPressure(s32 i, s32 j) {
    PadPort *e = &pad_state_004B6900.ports[i * 4 + j];

    if ((((PadPortWords *)e)->dw_178 & 0xFF040000000000) == 0x1000000000000) {
        return 0;
    }
    e->req_mode = 2;
    return 1;
}
