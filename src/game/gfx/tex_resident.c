#include "game/texture.h"
#include "game/gfx_types.h"
#include "game/data.h"

typedef struct {
    s32 x0;
    s32 x4;
    s16 freeHead, freeCount;
    s16 residentHead, residentCount;
} TextureLists;

extern TextureLists texture_bss_004830C0;
extern VramBlk vram_blocks_0047F0C0[0x100];
extern ResidentTexture texture_hash_bss_004800C0[];

u16 Vram_AllocForTex(ResidentTexture *, u16);

ResidentTexture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1) {
    s16 index;
    ResidentTexture *slot;
    u16 block;

    index = texture_bss_004830C0.freeHead;
    size = (size + 0x1F) & ~0x1F;
    texture_bss_004830C0.freeCount--;
    if (index == texture_hash_bss_004800C0[index].next) {
        texture_bss_004830C0.freeHead = -1;
    } else {
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].next].prev =
                texture_hash_bss_004800C0[index].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].prev].next =
                texture_hash_bss_004800C0[index].next;
        if (texture_bss_004830C0.freeHead == index) {
            texture_bss_004830C0.freeHead = texture_hash_bss_004800C0[index].next;
        }
    }
    texture_bss_004830C0.residentCount++;
    if (texture_bss_004830C0.residentHead == -1) {
        texture_bss_004830C0.residentHead = index;
        texture_hash_bss_004800C0[index].next = index;
        texture_hash_bss_004800C0[index].prev = index;
    } else {
        texture_hash_bss_004800C0[index].next = texture_bss_004830C0.residentHead;
        texture_hash_bss_004800C0[index].prev =
                texture_hash_bss_004800C0[texture_bss_004830C0.residentHead].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].next].prev = index;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[index].prev].next = index;
        texture_bss_004830C0.residentHead = index;
    }
    tex_resident_sbss_00202018 = 0;
    slot = &texture_hash_bss_004800C0[index];
    slot->kind = 3;
    texture_hash_bss_004800C0[index].imageSize = size << 4;
    texture_hash_bss_004800C0[index].paletteSize = 0;
    texture_hash_bss_004800C0[index].size = size << 4;
    block = Vram_AllocForTex(slot, (u32)(texture_hash_bss_004800C0[index].imageSize +
                                           texture_hash_bss_004800C0[index].paletteSize + 15) >>
                                           4);
    texture_hash_bss_004800C0[index].block = block;
    texture_hash_bss_004800C0[index].vramBase = vram_blocks_0047F0C0[block].x8;
    if (tex0) {
        slot->tex0 = *tex0;
    }
    if (tex1) {
        texture_hash_bss_004800C0[index].tex1 = *tex1;
    }
    texture_hash_bss_004800C0[index].tex0.TBP0 = texture_hash_bss_004800C0[index].vramBase;
    texture_hash_bss_004800C0[index].tex0.CBP = texture_hash_bss_004800C0[index].vramBase;
    tex_resident_sbss_00202018 = 0;
    return &texture_hash_bss_004800C0[index];
}

s32 tex_resident_sbss_00202018;
