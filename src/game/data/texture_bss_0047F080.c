#include "common.h"
#include "game/texture.h"

/* bss_004800C0: the game's .bss from 0x004800C0, defined from the top down
   (CodeWarrior writes uninitialised objects in reverse order). */
/* used by: dma, fx_spawn, model_emit, model_load, sfx_all, sfx_system,
   tex_resident, text_00176FB0.s, text_001789E0.s, texture, texture_anim,
   texture_hash, vram_init */

TexManager texture_bss_004830C0;
Texture texture_hash_bss_004800C0[0x100];
