#include "game/gfx_types.h"
#include "sdk/string.h"
#include "game/gfx.h"

typedef struct {
    s32 x0;
    s32 x4;
    s16 x8, xA, xC, xE;
    s16 x10, x12, x14, x16, x18, x1A, x1C, x1E;
    s32 x20;
    s32 x24;
    s32 x28;
    u8 pad[0xC];
} G;

extern G texture_bss_004830C0;
extern VramBlk vram_blocks_0047F0C0[0x100];
extern TexHashNode texture_hash_bss_004800C0[];
extern u8 texture_hash_bss_0047F080[];

s32 Vram_AllocBlock(s16);

void Vram_Init(s32 a0, s32 a1) {
    s32 i;
    s16 j;
    s16 k;

    memset(&texture_bss_004830C0, 0, 0x38);
    texture_bss_004830C0.x0 = (a0 + 0x1F) & ~0x1F;
    texture_bss_004830C0.x4 = (a1 + 0x1F) & ~0x1F;
    memset(texture_hash_bss_0047F080, 0, 0x40);
    memset(texture_hash_bss_004800C0, 0, 0x3000);
    for (i = 0xFF; i >= 0; i--) {
        texture_hash_bss_004800C0[i].x22 = -1;
    }
    memset(vram_blocks_0047F0C0, 0, 0x1000);
    texture_bss_004830C0.xE = 0;
    texture_bss_004830C0.xC = -1;
    texture_bss_004830C0.xA = 0x100;
    texture_bss_004830C0.x16 = 0;
    texture_bss_004830C0.x14 = -1;
    texture_bss_004830C0.x1A = 0;
    texture_bss_004830C0.x18 = -1;
    texture_bss_004830C0.x1C = -1;
    texture_bss_004830C0.x1E = 0;
    texture_bss_004830C0.x8 = 0;
    for (j = 0; j < 0x100; j++) {
        texture_hash_bss_004800C0[j].x1C = j + 1;
        texture_hash_bss_004800C0[j].x1E = j - 1;
    }
    texture_hash_bss_004800C0[0xFF].x1C = 0;
    texture_hash_bss_004800C0[0].x1E = 0xFF;
    texture_bss_004830C0.x12 = 0x100;
    texture_bss_004830C0.x10 = 0;
    for (k = 0; k < 0x100; k++) {
        vram_blocks_0047F0C0[k].x0 = k + 1;
        vram_blocks_0047F0C0[k].x2 = k - 1;
    }
    vram_blocks_0047F0C0[0xFF].x0 = 0;
    vram_blocks_0047F0C0[0].x2 = 0xFF;
    texture_bss_004830C0.x12--;
    if (vram_blocks_0047F0C0[0].x0 == 0) {
        texture_bss_004830C0.x10 = -1;
    } else {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x0].x2 = vram_blocks_0047F0C0[0].x2;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x2].x0 = vram_blocks_0047F0C0[0].x0;
        if (texture_bss_004830C0.x10 == 0) {
            texture_bss_004830C0.x10 = vram_blocks_0047F0C0[0].x0;
        }
    }
    texture_bss_004830C0.x16++;
    if (texture_bss_004830C0.x14 == -1) {
        texture_bss_004830C0.x14 = 0;
        vram_blocks_0047F0C0[0].x0 = 0;
        vram_blocks_0047F0C0[0].x2 = 0;
    } else {
        vram_blocks_0047F0C0[0].x0 = texture_bss_004830C0.x14;
        vram_blocks_0047F0C0[0].x2 = vram_blocks_0047F0C0[texture_bss_004830C0.x14].x2;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x0].x2 = 0;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x2].x0 = 0;
        texture_bss_004830C0.x14 = 0;
    }
    texture_bss_004830C0.x1A++;
    if (texture_bss_004830C0.x18 == -1) {
        texture_bss_004830C0.x18 = 0;
        vram_blocks_0047F0C0[0].x4 = 0;
        vram_blocks_0047F0C0[0].x6 = 0;
    } else {
        vram_blocks_0047F0C0[0].x4 = texture_bss_004830C0.x18;
        vram_blocks_0047F0C0[0].x6 = vram_blocks_0047F0C0[texture_bss_004830C0.x18].x6;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x4].x6 = 0;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].x6].x4 = 0;
        texture_bss_004830C0.x18 = 0;
    }
    texture_bss_004830C0.x28 = 0;
    texture_bss_004830C0.x20 = 0;
    vram_blocks_0047F0C0[0].x8h = texture_bss_004830C0.x0;
    vram_blocks_0047F0C0[0].xAh = texture_bss_004830C0.x4;
    for (k = texture_bss_004830C0.x1C; k != -1; k = texture_bss_004830C0.x1C) {
        ((Rec24 *)vram_blocks_0047F0C0[k].xC)->x22 = -1;
        Vram_AllocBlock(k);
    }
}

/* .bss */
VramBlk vram_blocks_0047F0C0[0x100];
