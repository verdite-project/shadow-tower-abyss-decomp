#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "sdk/libgraph.h"
#include "game/gfx.h"

typedef struct {
    u8 d[0x60];
} LI;

void sceGsExecLoadImage(LI *, void *);
void sceGsSetDefLoadImage(LI *, s16, s16, s16, s16, s16, s16, s16);

void Vram_Clear(s32 y, s32 end) {
    LI li;
    u8 buf[0x10000];

    memset(buf, 0, 0x10000);
    for (; y < end; y += 0x100) {
        sceGsSetDefLoadImage(&li, y, 2, 0, 0, 0, 0x80, 0x80);
        FlushCache(0);
        sceGsExecLoadImage(&li, buf);
        sceGsSyncPath(0, 0);
    }
}
