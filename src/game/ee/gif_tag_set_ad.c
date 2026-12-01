#include "common.h"

u32 *GifTag_SetAd(u64 *p, u16 a, s32 b) {
    p[1] = 0;
    p[0] = ((b & 7) << 28) | a;
    return p + 2;
}
