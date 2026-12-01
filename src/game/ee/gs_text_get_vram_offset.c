#include "common.h"

s32 GsText_GetVramOffset(s32 arg0) {
    return ((arg0 & 0xFFFF) * 2) + 0x1C8;
}
