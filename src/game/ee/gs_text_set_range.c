#include "game/ee.h"

void GsText_SetRange(s32 arg0, s32 arg1) {
    gs_text_00201E5C->queue_base = arg0;
    gs_text_00201E5C->queue_bytes = arg1;
}
