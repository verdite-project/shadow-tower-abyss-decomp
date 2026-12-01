#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"

typedef struct {
    u64 TBP0 : 14, TBW : 6, PSM : 6, TW : 4, TH : 4, TCC : 1, TFX : 2;
    u64 CBP : 14, CPSM : 4, CSM : 1, CSA : 5, CLD : 3;
} GsTexture0;

typedef struct {
    u64 LCM : 1, pad01 : 1, MXL : 3, MMAG : 1, MMIN : 3, MTBA : 1, pad10 : 9;
    u64 L : 2, pad21 : 11, K : 12, pad44 : 20;
} GsTexture1;

/* A texture: its GS registers, where its image comes from, the ring it is on and its VRAM. */
typedef struct Texture {
    union {
        GsTexture0 tex0; /* 0x00 */
        u64 tex0_word; /* as written to the GS */
    };
    union {
        GsTexture1 tex1; /* 0x08 */
        u64 tex1_word;
    };
    union {
        struct MemPoolBlock *file; /* 0x10 kind 1: the file holding the image (Tex_Lookup) */
        u32 vram_base; /* kind 3: Tex_Resident */
    };
    u16 size; /* 0x14 */
    u8 pad_16[6];
    s16 next; /* 0x1C the ring it is on (free, in use) */
    s16 prev; /* 0x1E */
    u16 index; /* 0x20 its entry in the file's TTIX table */
    s16 block; /* 0x22 its VRAM block, -1 none */
    s32 offset; /* 0x24 the TTIX table's offset in the file */
    u8 kind : 3; /* 0x28 1 from a file, 3 resident */
    u8 flags : 5;
    u8 pad_29;
    u16 image_size; /* 0x2A in quadwords, mipmaps included (Tex_CalcVramSize) */
    u16 unk_2C; /* 0x2C */
    u16 palette_size; /* 0x2E */
} Texture;

/* A run of VRAM: on the address-ordered chain and on the free or the in-use ring. */
typedef struct {
    s16 next; /* 0x0 the chain */
    s16 prev; /* 0x2 */
    s16 ring_next; /* 0x4 the free or in-use ring */
    s16 ring_prev; /* 0x6 */
    u16 off; /* 0x8 in 256-byte blocks */
    u16 size; /* 0xA */
    Texture *owner; /* 0xC NULL when free */
} VramBlock;

/* The texture and VRAM manager: each ring is a head index and a count. */
typedef struct {
    s32 vram_base; /* 0x00 Vram_Init */
    s32 vram_size; /* 0x04 */
    s16 free_head; /* 0x08 unused textures */
    s16 free_count;
    s16 used_head; /* 0x0C textures in use */
    s16 used_count;
    s16 spare_head; /* 0x10 unused VRAM blocks */
    s16 spare_count;
    s16 chain_head; /* 0x14 the VRAM blocks in address order */
    s16 chain_count;
    s16 hole_head; /* 0x18 free VRAM blocks */
    s16 hole_count;
    s16 busy_head; /* 0x1C VRAM blocks holding a texture, the last one used first */
    s16 busy_count;
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} TexManager;

/* One frame of a texture animation as the model file stores it (TexAnim_Register copies them):
 * the texture, its scroll step and wave, the sprite's rectangle and its GS blend. */
typedef struct {
    u64 hash; /* 0x00 Tex_Find's name hash */
    s16 step_u; /* 0x08 the scroll per tick, times the layer's scroll_u */
    s16 step_v;
    s16 wave_u; /* 0x0C the wave's amplitude */
    s16 wave_v;
    s16 wave_speed; /* 0x10 */
    u8 pad_12[2];
    s32 color; /* 0x14 the sprite colour (Draw_Sprite) */
    f32 size_u; /* 0x18 fractions of the texture */
    f32 size_v;
    f32 u; /* 0x20 */
    f32 v;
    struct {
        u8 a : 2;
        u8 b : 2;
        u8 c : 2;
        u8 d : 2;
    } alpha; /* 0x28 the GS ALPHA register */
    u8 alpha_fix; /* 0x29 */
    u8 pabe : 1; /* 0x2A the GS PABE register */
    u8 pad_2B[5];
} TexAnimFrame;

/* A frame's running state, in GS fixed point (1/16 texel). */
typedef struct {
    f32 u; /* 0x00 wraps at the texture's size */
    f32 v;
    f32 scroll_u; /* 0x08 TexAnim_SetScroll */
    f32 scroll_v;
    f32 phase_u; /* 0x10 the wave */
    f32 phase_v;
    f32 size_u; /* 0x18 */
    f32 size_v;
    Texture *texture; /* 0x20 */
    u16 width; /* 0x24 */
    u16 height;
    u16 wave; /* 0x28 the frame has a wave */
    u8 pad_2A[2];
} TexAnimLayer;

/* A texture animation: up to eight frames drawn into one resident texture. */
typedef struct {
    s32 id; /* 0x000 -1 free */
    u32 count; /* 0x004 frames */
    u32 ref; /* 0x008 */
    s32 size; /* 0x00C the texture's size in 256-byte blocks */
    u16 width; /* 0x010 */
    u16 height;
    u8 pad_14[4];
    GsTexture0 tex0; /* 0x018 */
    GsTexture1 tex1; /* 0x020 */
    Texture *texture; /* 0x028 the texture drawn into */
    struct MemPoolBlock *file; /* 0x02C the model file holding the frames' textures */
    TexAnimFrame frames[8]; /* 0x030 */
    TexAnimLayer layers[8]; /* 0x1B0 */
} TexAnim;

typedef struct {
    s32 count; /* 0x000 */
    s32 pad_04;
    TexAnim anims[4]; /* 0x008 */
} TexAnimState;

extern Texture texture_hash_bss_004800C0[0x100];
extern VramBlock vram_blocks_0047F0C0[0x100];
extern TexManager texture_bss_004830C0;

Texture *Tex_Find(u64 hash, struct MemPoolBlock *file);
Texture *Tex_FindByHash(u64 hash);
void Tex_Bind(Texture *tex);
void Tex_BindFlush(Texture *tex);
s16 Tex_Release(Texture *tex);
Texture *TexAnim_GetFrame(s32 id);
void TexAnim_Release(s32 id, struct MemPoolBlock *file);
void TexAnim_Register(s32 id, u32 n, TexAnimFrame *src, struct MemPoolBlock *file);
Texture *Tex_Resident(u16 size, const GsTexture0 *tex0, const GsTexture1 *tex1);
#endif
