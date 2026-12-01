#include "common.h"

typedef struct {
    u32 start;
    char p[0x1C];
    u32 end;
} R;

f32 Ease_Linear(R *r, u32 x) {
    return (f32)(x - r->start) / (f32)(r->end - r->start);
}
