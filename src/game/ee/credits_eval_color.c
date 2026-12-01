#include "common.h"

typedef struct {
    u8 p[0x10];
    u32 x10;
    u8 p2[0x18];
    u32 x2C;
    u8 p3[0x18];
    u32 x48;
    u8 p4[0x18];
    u32 x64;
} O;

Byte4 Credits_InterpColor(void *, void *);

void Credits_EvalColor(void *a0, void *a1, O *a2) {
    Byte4 t;
    u32 c;

    t = Credits_InterpColor(a0, a1);
    c = (t.b[3] << 24) | (t.b[0] << 16) | (t.b[1] << 8) | t.b[2];
    a2->x64 = c;
    a2->x48 = c;
    a2->x2C = c;
    a2->x10 = c;
}
