/* Records several units share, merged from their views (tools/type_views.py merge);
 * a member is named by its offset until it is understood. */
#ifndef GAME_EE_TYPES_H
#define GAME_EE_TYPES_H

#include "common.h"

/* credits_load_bss_004BC2F0. */
typedef struct {
    union { /* 0x000 */
        f32 x0;
        s32 x0i;
    };
    union { /* 0x004 */
        f32 x4;
        s32 x4i;
    };
    union { /* 0x008 */
        u8 *x8;
        s8 *x8p;
    };
    s8 *xC;
    s32 x10;
    s32 x14;
    s8 *x18;
    union { /* 0x01c */
        u8 *x1C[2][3];
        struct {
            s32 x1Ci[3];
            s8 *x28[4];
        };
        s32 x1Ci_;
    };
    union { /* 0x038 */
        s64 x38[3];
        u64 x38p[3];
    };
    union { /* 0x050 */
        s64 x50[3];
        u64 x50p[3];
    };
    u8 pad68[0x8];
    f32 x70;
    f32 x74;
    s32 x78;
    u8 pad7C[0x4];
} CreditsState;
#endif
