#include "game/texture.h"
#include "game/core.h"
#include "game/gfx_types.h"
#include "sdk/string.h"
#include "game/gfx.h"

extern u8 texture_hash_bss_0047F080[];

s32 Vram_AllocBlock(s16);

void Vram_Init(s32 a0, s32 a1) {
    s32 i;
    s16 j;
    s16 k;

    memset(&texture_bss_004830C0, 0, 0x38);
    texture_bss_004830C0.vram_base = (a0 + 0x1F) & ~0x1F;
    texture_bss_004830C0.vram_size = (a1 + 0x1F) & ~0x1F;
    memset(texture_hash_bss_0047F080, 0, 0x40);
    memset(texture_hash_bss_004800C0, 0, 0x3000);
    for (i = 0xFF; i >= 0; i--) {
        texture_hash_bss_004800C0[i].block = -1;
    }
    memset(vram_blocks_0047F0C0, 0, 0x1000);
    texture_bss_004830C0.used_count = 0;
    texture_bss_004830C0.used_head = -1;
    texture_bss_004830C0.free_count = 0x100;
    texture_bss_004830C0.chain_count = 0;
    texture_bss_004830C0.chain_head = -1;
    texture_bss_004830C0.hole_count = 0;
    texture_bss_004830C0.hole_head = -1;
    texture_bss_004830C0.busy_head = -1;
    texture_bss_004830C0.busy_count = 0;
    texture_bss_004830C0.free_head = 0;
    for (j = 0; j < 0x100; j++) {
        texture_hash_bss_004800C0[j].next = j + 1;
        texture_hash_bss_004800C0[j].prev = j - 1;
    }
    texture_hash_bss_004800C0[0xFF].next = 0;
    texture_hash_bss_004800C0[0].prev = 0xFF;
    texture_bss_004830C0.spare_count = 0x100;
    texture_bss_004830C0.spare_head = 0;
    for (k = 0; k < 0x100; k++) {
        vram_blocks_0047F0C0[k].next = k + 1;
        vram_blocks_0047F0C0[k].prev = k - 1;
    }
    vram_blocks_0047F0C0[0xFF].next = 0;
    vram_blocks_0047F0C0[0].prev = 0xFF;
    texture_bss_004830C0.spare_count--;
    if (vram_blocks_0047F0C0[0].next == 0) {
        texture_bss_004830C0.spare_head = -1;
    } else {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].next].prev = vram_blocks_0047F0C0[0].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].prev].next = vram_blocks_0047F0C0[0].next;
        if (texture_bss_004830C0.spare_head == 0) {
            texture_bss_004830C0.spare_head = vram_blocks_0047F0C0[0].next;
        }
    }
    texture_bss_004830C0.chain_count++;
    if (texture_bss_004830C0.chain_head == -1) {
        texture_bss_004830C0.chain_head = 0;
        vram_blocks_0047F0C0[0].next = 0;
        vram_blocks_0047F0C0[0].prev = 0;
    } else {
        vram_blocks_0047F0C0[0].next = texture_bss_004830C0.chain_head;
        vram_blocks_0047F0C0[0].prev = vram_blocks_0047F0C0[texture_bss_004830C0.chain_head].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].next].prev = 0;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].prev].next = 0;
        texture_bss_004830C0.chain_head = 0;
    }
    texture_bss_004830C0.hole_count++;
    if (texture_bss_004830C0.hole_head == -1) {
        texture_bss_004830C0.hole_head = 0;
        vram_blocks_0047F0C0[0].ring_next = 0;
        vram_blocks_0047F0C0[0].ring_prev = 0;
    } else {
        vram_blocks_0047F0C0[0].ring_next = texture_bss_004830C0.hole_head;
        vram_blocks_0047F0C0[0].ring_prev =
                vram_blocks_0047F0C0[texture_bss_004830C0.hole_head].ring_prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].ring_next].ring_prev = 0;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[0].ring_prev].ring_next = 0;
        texture_bss_004830C0.hole_head = 0;
    }
    texture_bss_004830C0.unk_28 = 0;
    texture_bss_004830C0.unk_20 = 0;
    vram_blocks_0047F0C0[0].off = texture_bss_004830C0.vram_base;
    vram_blocks_0047F0C0[0].size = texture_bss_004830C0.vram_size;
    for (k = texture_bss_004830C0.busy_head; k != -1; k = texture_bss_004830C0.busy_head) {
        vram_blocks_0047F0C0[k].owner->block = -1;
        Vram_AllocBlock(k);
    }
}

/* .bss */
VramBlock vram_blocks_0047F0C0[0x100];
