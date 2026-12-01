#include "common.h"
#include "game/data.h"

void *GsText_Alloc(s32 arg0, s32 arg1) {
    s32 var_4;

    var_4 = gs_text_alloc_sdata_00201E58;
    if ((arg1 << 0x18) != 0) {
        var_4 = AlignUp(var_4, 0x10U);
    }
    gs_text_alloc_sdata_00201E58 = var_4 + arg0;
    return (void *)var_4;
}
