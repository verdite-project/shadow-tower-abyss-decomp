#include "common.h"

typedef struct {
    s64 a, b;
} Q;

typedef struct {
    char pad[0x30];
    Q q[1];
} S;

extern S *gs_text_00201E5C;

void GsText_SetQword(s32 i, s64 a, s64 b) {
    gs_text_00201E5C->q[i].a = a;
    gs_text_00201E5C->q[i].b = b;
}
