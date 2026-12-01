#include "game/ee.h"
#include "sdk/libgraph.h"
/* a view of CreditsState, not merged */
typedef struct {
    u8 pad[0x1C];
    s32 x1C;
    u8 pad20[8];
    void *x28[4];
    u64 x38[3];
    u64 x50[3];
} G;

extern G credits_load_bss_004BC2F0;

void Credits_Setup(void) {
    s32 i;
    s32 a;
    s32 b;

    a = GsText_GetVramOffset(0);
    b = GsText_PackColor(1, 0x100);
    GsText_Init(Credits_Alloc(a, 1), 1, 0x100);
    GsText_SetFlag(1);
    GsText_SetVram(Credits_Alloc(b, 1), b);
    GsText_SetFont((GsFont *)credits_load_bss_004BC2F0.x1C);
    sceGsSyncPath(0, 0);
    for (i = 0; i < 3; i++) {
        if (credits_load_bss_004BC2F0.x28[i]) {
            Gs_UploadTim(credits_load_bss_004BC2F0.x28[i], &credits_load_bss_004BC2F0.x38[i],
                    &credits_load_bss_004BC2F0.x50[i]);
        }
    }
}
