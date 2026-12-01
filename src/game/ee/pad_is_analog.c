#include "game/ee_types.h"

typedef struct {
    char pad[0x178];
    u64 f;
} E0;

extern PadPort pad_state_004B6900[];

#define F(e) (((E0 *)(e))->f)

s32 Pad_IsAnalog(s32 i, s32 j) {
    PadPort *e = &pad_state_004B6900[i * 4 + j];

    if ((F(e) & 0xFF040000000000) == 0x1000000000000) {
        return 0;
    }
    e->x17F = 2;
    return 1;
}
