#include "common.h"

typedef Bits8 BF8;

void Mdl_ResetBones(s8 *, s8 *);

void MapObj_ResetBones(s8 *p) {
    s32 i;
    s8 *e;
    s8 *t;
    s8 *m;

    for (i = 0; i < *(u16 *)(p + 0x6E); i++) {
        e = *(s8 **)(p + 0x180) + (i << 7);
        t = *(s8 **)(p + 0x170) + (*(u16 *)(*(s8 **)(p + 0x138) + i * 0x30 + 0x18) << 6);
        if ((*(u8 *)(e + 0x50) & 3) && ((BF8 *)(t + 0x12))->b3) {
            m = *(s8 **)(e + 0x44);
        } else {
            m = *(s8 **)(e + 0x40);
        }
        Mdl_ResetBones(m, e);
    }
}
