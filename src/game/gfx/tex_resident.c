#include "game/texture.h"
#include "game/core.h"
#include "game/gfx_types.h"
#include "game/data.h"

u16 Vram_AllocForTex(Texture *, u16);

Texture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1) {
    s16 index;
    Texture *slot;
    u16 block;

    index = texture_bss_004830C0.free_head;
    size = (size + 0x1F) & ~0x1F;
    texture_bss_004830C0.free_count--;
    if (index == texture_hash_bss_004800C0[index].next) {
        texture_bss_004830C0.free_head = -1;
    } else {
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].next].prev =
                texture_hash_bss_004800C0[index].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].prev].next =
                texture_hash_bss_004800C0[index].next;
        if (texture_bss_004830C0.free_head == index) {
            texture_bss_004830C0.free_head = texture_hash_bss_004800C0[index].next;
        }
    }
    texture_bss_004830C0.used_count++;
    if (texture_bss_004830C0.used_head == -1) {
        texture_bss_004830C0.used_head = index;
        texture_hash_bss_004800C0[index].next = index;
        texture_hash_bss_004800C0[index].prev = index;
    } else {
        texture_hash_bss_004800C0[index].next = texture_bss_004830C0.used_head;
        texture_hash_bss_004800C0[index].prev =
                texture_hash_bss_004800C0[texture_bss_004830C0.used_head].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].next].prev = index;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].prev].next = index;
        texture_bss_004830C0.used_head = index;
    }
    tex_resident_sbss_00202018 = 0;
    slot = &texture_hash_bss_004800C0[index];
    slot->kind = 3;
    texture_hash_bss_004800C0[index].image_size = size << 4;
    texture_hash_bss_004800C0[index].palette_size = 0;
    texture_hash_bss_004800C0[index].size = size << 4;
    block = Vram_AllocForTex(slot, (u32)(texture_hash_bss_004800C0[index].image_size +
                                           texture_hash_bss_004800C0[index].palette_size + 15) >>
                                           4);
    texture_hash_bss_004800C0[index].block = block;
    texture_hash_bss_004800C0[index].vram_base = vram_blocks_0047F0C0[block].off;
    if (tex0) {
        slot->tex0 = *tex0;
    }
    if (tex1) {
        texture_hash_bss_004800C0[index].tex1 = *tex1;
    }
    texture_hash_bss_004800C0[index].tex0.TBP0 = texture_hash_bss_004800C0[index].vram_base;
    texture_hash_bss_004800C0[index].tex0.CBP = texture_hash_bss_004800C0[index].vram_base;
    tex_resident_sbss_00202018 = 0;
    return &texture_hash_bss_004800C0[index];
}

s32 tex_resident_sbss_00202018;
