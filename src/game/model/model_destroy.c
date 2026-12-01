#include "common.h"
#include "game/gfx.h"
#include "game/core.h"
#include "game/model.h"

void Mdl_DestroyInstance(s32 arg0, s32 **arg1) {
    Mdl_Free((s32 *)arg0, (MdlRes **)**arg1);
    Pool_FreeChunk(arg0 + 0x34, arg1);
}

s32 Mdl_InitPool(void *o_in, void *x_in) {
    u8 *o = (u8 *)o_in;
    s32 x = (s32)x_in;

    if (x == 0) {
        return 0;
    }
    if (o == NULL) {
        return 0;
    }
    *(s32 *)o = x;
    Pool_MarkDead(x, o + 4);
    Pool_MarkDead(x, o + 0x34);
    TexAnim_InitTables();
    return 1;
}
