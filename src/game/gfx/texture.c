#include "m2c.h"
#include "common.h"
#include "include_asm.h"
#include "game/gfx.h"
#include "game/texture.h"
#include "game/core.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

typedef struct {
    u64 SBP : 14;
    u64 p0 : 2;
    u64 SBW : 6;
    u64 p1 : 2;
    u64 SPSM : 6;
    u64 p2 : 2;
    u64 DBP : 14;
    u64 p3 : 2;
    u64 DBW : 6;
    u64 p4 : 2;
    u64 DPSM : 6;
    u64 p5 : 2;
} Bbuf;

typedef struct {
    u8 pad0[8];
    s32 off[7];
    s32 x24;
    Bbuf bb;
    Bbuf pb;
    u8 pad38[8];
} M;

typedef struct {
    Texture *t;
    s32 x4;
    s32 x8;
} A;

typedef union {
    u128 q;
    struct {
        u32 a;
        u32 b;
        u64 c;
    } s;
} Tag;

typedef struct N {
    s32 x0;
    struct N *next;
} N;

typedef struct {
    N *head;
    s32 x4;
} B_Tex_UploadQueued;

typedef struct E {
    s32 a;
    struct E *next;
    u128 *pkt;
    s32 pad;
} E;

typedef struct {
    E *head;
    E *tail;
} B_Tex_FlushLayer;

typedef struct {
    u64 pad : 14;
    u64 lv : 6;
    u64 ty : 6;
    u64 rest : 38;
} A0;

typedef struct {
    u16 lo : 4;
    u16 ty : 6;
    u16 hi : 6;
} C;

typedef struct {
    u8 lv : 6;
    u8 hi : 2;
} B_Tex_SetTex0;

typedef struct {
    u32 a10;
    u32 a14;
    u32 a18;
    u16 a1C;
    u16 a1E;
    u16 a20;
    u16 a22;
    s32 a24;
} TexInfo;

typedef union {
    u8 raw[0x20];
    TexInfo t;
} U_TexInfo;

typedef struct {
    u8 pad[0x4C];
    s32 x4C;
} Q50;

extern s16 D_00222A1A[];
extern U_TexInfo texture_bss_00438A10;
extern u8 texture_bss_00438A30[0x40];
extern B_Tex_UploadQueued texture_bss_00438A70[];
extern E texture_bss_0043F080[];
extern s32 texture_bss_00438A14[];
extern s32 texture_bss_00438A18[];
extern s32 texture_sbss_0020200C;
extern u64 texture_sbss_00202010;
extern volatile u16 texture_bss_00438A1C[];

void Tex_CalcVramSize(GsTexture0 t0, GsTexture1 t1);
u16 Vram_AllocForTex(Texture *arg0, u16 arg1);
void Vram_FreeBlock(); /* old-style: Vram_AllocBlock passes an int as is */
void GsPkt_AddRegData(s32, Bbuf);
s16 Vram_AllocBlock(s32);

/* .bss */
E texture_bss_0043F080[0x40000 / sizeof(E)];
B_Tex_UploadQueued texture_bss_00438A70[0x6610 / sizeof(B_Tex_UploadQueued)];
u8 texture_bss_00438A30[0x40];
U_TexInfo texture_bss_00438A10;
u64 texture_sbss_00202010;
s32 texture_sbss_0020200C;

void Tex_Upload(A *a0) {
    s32 h;
    s32 d;
    Texture *t;
    s32 base;
    M *m;
    s32 dbp;
    u32 dbw;
    s32 *o;
    u32 off;
    s16 n;
    s16 f;
    u16 v;
    Bbuf bb1;
    Bbuf bb2;
    Bbuf bb3;
    Tag tag;
    Tag *p;

    t = a0->t;
    if (t == NULL) {
        return;
    }
    if (t->tex1.MXL != 0 && D_00222A1A[0] != -1) {
        t->tex1.LCM = 1;
        t->tex1.K = *(volatile s16 *)D_00222A1A << 4;
    } else {
        t->tex1.LCM = 0;
        t->tex1.K = 0;
    }
    if (t->kind == 1) {
        if (t->block != -1) {
            texture_bss_004830C0.unk_28++;
            texture_bss_004830C0.unk_2C++;
            GsPkt_BeginADDirect();
            GsPkt_AddRegData(0x14, *(Bbuf *)&t->tex1);
            GsPkt_AddRegData(6, *(Bbuf *)&t->tex0);
            GsPkt_EndADDirect();
            n = t->block;
            if (n != texture_bss_004830C0.busy_head) {
                texture_bss_004830C0.busy_count--;
                if (n == vram_blocks_0047F0C0[n].ring_next) {
                    texture_bss_004830C0.busy_head = -1;
                } else {
                    vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_next].ring_prev =
                            vram_blocks_0047F0C0[n].ring_prev;
                    vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_prev].ring_next =
                            vram_blocks_0047F0C0[n].ring_next;
                    if (texture_bss_004830C0.busy_head == n) {
                        texture_bss_004830C0.busy_head = vram_blocks_0047F0C0[n].ring_next;
                    }
                }
                texture_bss_004830C0.busy_count++;
                f = texture_bss_004830C0.busy_head;
                if (f == -1) {
                    texture_bss_004830C0.busy_head = n;
                    vram_blocks_0047F0C0[n].ring_next = n;
                    vram_blocks_0047F0C0[n].ring_prev = n;
                } else {
                    vram_blocks_0047F0C0[n].ring_next = f;
                    vram_blocks_0047F0C0[n].ring_prev = vram_blocks_0047F0C0[f].ring_prev;
                    vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_next].ring_prev = n;
                    vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_prev].ring_next = n;
                    texture_bss_004830C0.busy_head = n;
                }
            }
        } else {
            v = Vram_AllocForTex(t, (u32)(t->image_size + t->palette_size + 15) >> 4);
            t->block = v;
            off = vram_blocks_0047F0C0[v].off;
            base = (s32)t->file->addr + t->offset;
            m = (M *)(t->index * 0x50 + ((s32)t->file->addr + t->offset) + 0x10);
            d = t->file->dest - t->file->addr;
            h = (t->unk_2C + 15) >> 4;
            dbp = off + ((t->palette_size + 15) >> 4);
            bb1 = m->bb;
            GsPkt_BeginADDirect();
            bb1.DBP = dbp;
            dbw = bb1.DBW;
            GsPkt_AddRegData(0x50, bb1);
            GsPkt_EndADDirect();
            p = (Tag *)GsPkt_AllocDirect(1);
            tag.s.a = 0x50000000;
            tag.s.b = d + (base + m->off[0]);
            tag.s.c = 0;
            *p = tag;
            GsPkt_Nop();
            for (o = (s32 *)m; o[3] != 0; o++) {
                dbp += h;
                h >>= 2;
                if (h == 0) {
                    h = 1;
                }
                dbw >>= 1;
                if (dbw == 0) {
                    dbw = 1;
                }
                bb2 = m->bb;
                GsPkt_BeginADDirect();
                bb2.DBP = dbp;
                bb2.DBW = dbw;
                GsPkt_AddRegData(0x50, bb2);
                GsPkt_EndADDirect();
                p = (Tag *)GsPkt_AllocDirect(1);
                tag.s.a = 0x50000000;
                tag.s.b = d + (base + o[3]);
                tag.s.c = 0;
                *p = tag;
                GsPkt_Nop();
            }
            if (m->x24 != 0) {
                bb3 = m->pb;
                GsPkt_BeginADDirect();
                bb3.DBP = off;
                GsPkt_AddRegData(0x50, bb3);
                GsPkt_EndADDirect();
                p = (Tag *)GsPkt_AllocDirect(1);
                tag.s.a = 0x50000000;
                tag.s.b = d + (base + m->x24);
                tag.s.c = 0;
                *p = tag;
                GsPkt_Nop();
            }
            GsPkt_BeginADDirect();
            GsPkt_AddRegData(0x14, *(Bbuf *)&t->tex1);
            t->tex0.TBP0 = off + ((t->palette_size + 15) >> 4);
            t->tex0.CBP = off;
            if (m->x24 != 0) {
                t->tex0.CLD = 2;
                GsPkt_AddRegData(6, *(Bbuf *)&t->tex0);
                t->tex0.CLD = 4;
            } else {
                t->tex0.CLD = 0;
                GsPkt_AddRegData(6, *(Bbuf *)&t->tex0);
            }
            GsPkt_EndADDirect();
            texture_bss_004830C0.unk_28++;
            texture_bss_004830C0.unk_2C++;
            texture_bss_004830C0.unk_20++;
            texture_bss_004830C0.unk_24++;
        }
    }
    GsPkt_PushTag(a0->x8);
}

void Tex_UploadQueued(void) {
    u32 i;
    u32 j;
    N *p;

    GsPkt_CloseChain();
    for (i = 0; i < 0x33; i++) {
        if (texture_bss_00438A30[i] != 0) {
            for (j = i * 0x40; j < i * 0x40 + 0x40; j++) {
                p = texture_bss_00438A70[j].head;
                while (p != NULL) {
                    Tex_Upload(p);
                    p = p->next;
                }
            }
        }
    }
}

void Tex_FlushLayer(u32 a) {
    u32 v = GsPkt_GetLayerCount();
    u64 key = (u64)a + ((u64)v << 32);
    E *e;
    E **t;
    B_Tex_FlushLayer *b;
    Rec10F *p;
    Rec10F q;

    if (texture_sbss_00202010 != key) {
        texture_sbss_00202010 = key;
        b = &texture_bss_00438A70[v];
        t = &b->tail;
        e = &texture_bss_0043F080[texture_sbss_0020200C];
        texture_bss_00438A30[v >> 6] = 1;
        GsPkt_CloseChain();
        p = (Rec10F *)(u128 *)GsPkt_Alloc(1);
        q.q = 0;
        q.d[0] = 0x10000000;
        *p = q;
        e->a = a;
        e->pkt = (u128 *)p;
        if (*t) {
            (*t)->next = e;
        }
        *t = e;
        if (b->head == 0) {
            b->head = e;
        }
        texture_sbss_0020200C++;
    }
}

void Tex_SetTex0(s8 *arg0, s32 arg1, s8 *arg2) {
    M2C_FIELD(arg0, u64 *, 0) = M2C_FIELD(arg2, u64 *, 0x40);
    M2C_FIELD(arg0, u64 *, 8) = M2C_FIELD(arg2, u64 *, 0x48);
    Tex_CalcVramSize(M2C_FIELD(arg0, GsTexture0 *, 0), M2C_FIELD(arg0, GsTexture1 *, 8));
    if (M2C_FIELD(arg2, s32 *, 0x24) == 0) {
        texture_bss_00438A18[0] = 0;
    }
    M2C_FIELD(arg0, s16 *, 0x2A) = (s32)texture_bss_00438A10.t.a10;
    M2C_FIELD(arg0, s16 *, 0x2C) = texture_bss_00438A14[0];
    M2C_FIELD(arg0, s16 *, 0x2E) = texture_bss_00438A18[0];
    M2C_FIELD(arg2, s8 **, 0x38) = arg0;
    ((B_Tex_SetTex0 *)(arg2 + 0x2E))->lv = texture_bss_00438A1C[0] >> 6;
    if (((B_Tex_SetTex0 *)(arg2 + 0x2E))->lv <= 0) {
        ((B_Tex_SetTex0 *)(arg2 + 0x2E))->lv = 1;
    }
    if (((A0 *)arg0)->ty == 0x13 || ((A0 *)arg0)->ty == 0x14) {
        if (((B_Tex_SetTex0 *)(arg2 + 0x2E))->lv < 2) {
            ((B_Tex_SetTex0 *)(arg2 + 0x2E))->lv = 2;
        }
    }
    ((A0 *)arg0)->lv = texture_bss_00438A1C[0] >> 6;
    if (((A0 *)arg0)->lv == 0) {
        ((A0 *)arg0)->lv = 1;
    }
    if (((C *)(arg0 + 2))->ty == 0x13 || ((C *)(arg0 + 2))->ty == 0x14) {
        if (((A0 *)arg0)->lv < 2) {
            ((A0 *)arg0)->lv = 2;
        }
    }
}

void Tex_CalcVramSize(GsTexture0 t0, GsTexture1 t1) {
    u32 s;
    u32 n;

    texture_bss_00438A10.t.a1E = t0.TH;
    texture_bss_00438A10.t.a1E = 1 << texture_bss_00438A10.t.a1E;
    texture_bss_00438A10.t.a1C = 1 << t0.TW;
    switch (t0.PSM) {
    case 0:
    case 0x30:
        texture_bss_00438A10.t.a24 = 32;
        break;
    case 1:
    case 0x31:
        texture_bss_00438A10.t.a24 = 24;
        break;
    case 2:
    case 0xA:
    case 0x32:
    case 0x3A:
        texture_bss_00438A10.t.a24 = 16;
        break;
    case 0x13:
        texture_bss_00438A10.t.a24 = 8;
        break;
    case 0x1B:
    case 0x14:
        texture_bss_00438A10.t.a24 = 4;
        break;
    case 0x24:
    case 0x2C:
        break;
    }
    texture_bss_00438A10.t.a14 =
            (texture_bss_00438A10.t.a24 *
                            (texture_bss_00438A10.t.a1C * texture_bss_00438A10.t.a1E) / 8 +
                    15) /
            16;
    s = texture_bss_00438A10.t.a14;
    texture_bss_00438A10.t.a10 = s;
    if (t1.MXL != 0) {
        n = t1.MXL;
        while (n--) {
            s >>= 2;
            texture_bss_00438A10.t.a10 += s;
        }
    }
    if (texture_bss_00438A10.t.a24 == 4) {
        if (t0.CPSM == 0) {
            texture_bss_00438A10.t.a18 = 4;
        } else {
            texture_bss_00438A10.t.a18 = 2;
        }
        texture_bss_00438A10.t.a20 = 8;
        texture_bss_00438A10.t.a22 = 2;
    } else if (texture_bss_00438A10.t.a24 == 8) {
        if (t0.CPSM == 0) {
            texture_bss_00438A10.t.a18 = 0x40;
        } else {
            texture_bss_00438A10.t.a18 = 0x20;
        }
        texture_bss_00438A10.t.a20 = 16;
        texture_bss_00438A10.t.a22 = 16;
    } else {
        texture_bss_00438A10.t.a18 = 0;
        texture_bss_00438A10.t.a20 = 0;
        texture_bss_00438A10.t.a22 = 0;
    }
}

void Vram_Reset(void) {
    s32 b;

    texture_bss_004830C0.unk_28 = 0;
    texture_bss_004830C0.unk_20 = 0;
    b = texture_bss_004830C0.busy_head;
    if (b != -1) {
        do {
            vram_blocks_0047F0C0[b].owner->block = -1;
            Vram_AllocBlock(b);
        } while ((b = texture_bss_004830C0.busy_head) != -1);
    }
}

void Tex_UploadQueuedWrap(s32 arg0, s32 arg1) {
    texture_bss_004830C0.unk_30 = 0;
    texture_bss_004830C0.unk_34 = 0;
    Tex_UploadQueued();
}

void Tex_BeginFrame(void) {
    texture_bss_004830C0.unk_34 = 0;
    texture_bss_004830C0.unk_30 = 1;
    FlushCache(0);
    Dma_SprInit();
    Dma_SprClear(texture_bss_00438A70, 0x6610U);
    Dma_SprClear(texture_bss_0043F080, 0x40000U);
    texture_sbss_0020200C = 0;
    texture_sbss_00202010 = 0;
    memset(texture_bss_00438A30, 0, 0x33);
}

void Tex_FlushAll(void) {
    Tex_FlushLayer(0);
    GsPkt_CloseChain();
}

void Tex_Bind(Texture *o) {
    if (!o) {
        return;
    }
    if (o->kind == 3) {
        texture_bss_004830C0.unk_28++;
        texture_bss_004830C0.unk_2C++;
        GsPkt_BeginAD();
        GsPkt_SetReg(0x14, o->tex1_word);
        GsPkt_SetReg(6, o->tex0_word);
        GsPkt_EndAD();
        texture_sbss_00202010 = 0;
        texture_bss_004830C0.unk_34 = 1;
    } else {
        texture_bss_004830C0.unk_34 = 2;
        Tex_FlushLayer((u32)o);
    }
}

void Tex_BindFlush(Texture *tex) {
    Tex_Bind(tex);
    GsPkt_CloseChain();
}

u16 Vram_AllocForTex(Texture *arg0, u16 arg1) {
    u16 size;
    s32 b;
    s16 first;
    s16 t;
    s16 s;
    s32 n;
    s16 h;

    size = (arg1 + 0x1F) & ~0x1F;
    b = texture_bss_004830C0.hole_head;
    first = b;
    if (first != -1) {
        do {
            if (!(vram_blocks_0047F0C0[b].size < size)) {
                goto found;
            }
            b = vram_blocks_0047F0C0[b].ring_next;
        } while (b != first);
    }
    b = texture_bss_004830C0.busy_head;
    if (b != -1) {
        do {
            s = b;
            b = vram_blocks_0047F0C0[b].ring_prev;
            if ((((Texture *)vram_blocks_0047F0C0[b].owner)->kind) != 3) {
                t = Vram_AllocBlock((s16)b);
                b = vram_blocks_0047F0C0[s].ring_prev;
                if (size < vram_blocks_0047F0C0[t].size) {
                    b = t;
                    goto found;
                }
            }
            if (texture_bss_004830C0.busy_head == -1) {
                break;
            }
        } while (b != texture_bss_004830C0.busy_head ||
                 (((Texture *)vram_blocks_0047F0C0[b].owner)->kind) != 3);
    }
found:
    n = texture_bss_004830C0.spare_head;
    texture_bss_004830C0.spare_count--;
    if (n == vram_blocks_0047F0C0[n].next) {
        texture_bss_004830C0.spare_head = -1;
    } else {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].next].prev = vram_blocks_0047F0C0[n].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].prev].next = vram_blocks_0047F0C0[n].next;
        if (texture_bss_004830C0.spare_head == n) {
            texture_bss_004830C0.spare_head = vram_blocks_0047F0C0[n].next;
        }
    }
    texture_bss_004830C0.chain_count++;
    h = texture_bss_004830C0.chain_head;
    if (h == -1) {
        texture_bss_004830C0.chain_head = n;
        vram_blocks_0047F0C0[n].next = n;
        vram_blocks_0047F0C0[n].prev = n;
    } else {
        vram_blocks_0047F0C0[n].next = b;
        vram_blocks_0047F0C0[n].prev = vram_blocks_0047F0C0[b].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].next].prev = n;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].prev].next = n;
        if (h == b) {
            texture_bss_004830C0.chain_head = n;
        }
    }
    vram_blocks_0047F0C0[n].off = vram_blocks_0047F0C0[b].off;
    vram_blocks_0047F0C0[n].size = size;
    vram_blocks_0047F0C0[b].off += size;
    vram_blocks_0047F0C0[b].size -= size;
    texture_bss_004830C0.busy_count++;
    h = texture_bss_004830C0.busy_head;
    if (h == -1) {
        texture_bss_004830C0.busy_head = n;
        vram_blocks_0047F0C0[n].ring_next = n;
        vram_blocks_0047F0C0[n].ring_prev = n;
    } else {
        vram_blocks_0047F0C0[n].ring_next = h;
        vram_blocks_0047F0C0[n].ring_prev = vram_blocks_0047F0C0[h].ring_prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_next].ring_prev = n;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[n].ring_prev].ring_next = n;
        texture_bss_004830C0.busy_head = n;
    }
    vram_blocks_0047F0C0[n].owner = arg0;
    return n;
}

static inline Texture *Vram_BlockOwner(s16 b) {
    return vram_blocks_0047F0C0[b].owner;
}

static inline void Vram_BlockGrow(s16 dst, s16 src) {
    vram_blocks_0047F0C0[dst].size += vram_blocks_0047F0C0[src].size;
}

/* Releases block x: takes it off the used list, then merges it with a free
 * neighbour (prev, next or both) or puts it on the free list; returns the
 * block that now holds its space. */
s16 Vram_AllocBlock(s32 x) {
    s16 i;
    u32 self;
    Texture *owner;
    s32 next;
    Texture *nextOwner;
    s16 head;

    i = x;
    self = x;
    owner = Vram_BlockOwner(i);
    texture_bss_004830C0.busy_count--;
    if (i == vram_blocks_0047F0C0[i].ring_next) {
        texture_bss_004830C0.busy_head = -1;
    } else {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_next].ring_prev =
                vram_blocks_0047F0C0[i].ring_prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_prev].ring_next =
                vram_blocks_0047F0C0[i].ring_next;
        if (texture_bss_004830C0.busy_head == i) {
            texture_bss_004830C0.busy_head = vram_blocks_0047F0C0[i].ring_next;
        }
    }
    next = vram_blocks_0047F0C0[i].prev;
    nextOwner = Vram_BlockOwner(next);
    if ((nextOwner != NULL || next == 0) &&
            (Vram_BlockOwner(vram_blocks_0047F0C0[i].next) != NULL ||
                    i == vram_blocks_0047F0C0[i].next)) {
        texture_bss_004830C0.hole_count++;
        head = texture_bss_004830C0.hole_head;
        if (head == -1) {
            texture_bss_004830C0.hole_head = self;
            vram_blocks_0047F0C0[i].ring_next = self;
            vram_blocks_0047F0C0[i].ring_prev = self;
        } else {
            vram_blocks_0047F0C0[i].ring_next = head;
            vram_blocks_0047F0C0[i].ring_prev = vram_blocks_0047F0C0[head].ring_prev;
            vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_next].ring_prev = self;
            vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_prev].ring_next = self;
            texture_bss_004830C0.hole_head = self;
        }
        vram_blocks_0047F0C0[i].owner = NULL;
        i = self;
    } else if (nextOwner == NULL && next != 0 &&
               Vram_BlockOwner(vram_blocks_0047F0C0[i].next) == NULL &&
               i != vram_blocks_0047F0C0[i].next) {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].off -= vram_blocks_0047F0C0[i].size;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].size += vram_blocks_0047F0C0[i].size;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].off -= vram_blocks_0047F0C0[next].size;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].size += vram_blocks_0047F0C0[next].size;
        i = vram_blocks_0047F0C0[i].next;
        Vram_FreeBlock(next);
        Vram_FreeBlock(self);
    } else if (nextOwner == NULL && next != 0) {
        Vram_BlockGrow(next, i);
        /* the successor is read through a byte offset: retail recomputes this
         * address here instead of reusing the one `next` was read from */
        i = *(s16 *)((char *)&vram_blocks_0047F0C0->prev + i * 16);
        Vram_FreeBlock(self);
    } else if (Vram_BlockOwner(vram_blocks_0047F0C0[i].next) == NULL &&
               i != vram_blocks_0047F0C0[i].next) {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].off -= vram_blocks_0047F0C0[i].size;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].size += vram_blocks_0047F0C0[i].size;
        i = vram_blocks_0047F0C0[i].next;
        Vram_FreeBlock(self);
    }
    owner->block = -1;
    return i;
}

/* An old-style definition: its callers pass an int with no sign extension
 * (no prototype), and the s16 is made here. */
void Vram_FreeBlock(i) s16 i;
{
    if (vram_blocks_0047F0C0[i].owner == NULL) {
        texture_bss_004830C0.hole_count--;
        if (i == vram_blocks_0047F0C0[i].ring_next) {
            texture_bss_004830C0.hole_head = -1;
        } else {
            vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_next].ring_prev =
                    vram_blocks_0047F0C0[i].ring_prev;
            vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].ring_prev].ring_next =
                    vram_blocks_0047F0C0[i].ring_next;
            if (texture_bss_004830C0.hole_head == i) {
                texture_bss_004830C0.hole_head = vram_blocks_0047F0C0[i].ring_next;
            }
        }
    }
    texture_bss_004830C0.chain_count--;
    if (i == vram_blocks_0047F0C0[i].next) {
        texture_bss_004830C0.chain_head = -1;
    } else {
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].prev = vram_blocks_0047F0C0[i].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].prev].next = vram_blocks_0047F0C0[i].next;
        if (texture_bss_004830C0.chain_head == i) {
            texture_bss_004830C0.chain_head = vram_blocks_0047F0C0[i].next;
        }
    }
    texture_bss_004830C0.spare_count++;
    if (texture_bss_004830C0.spare_head == -1) {
        texture_bss_004830C0.spare_head = i;
        vram_blocks_0047F0C0[i].next = i;
        vram_blocks_0047F0C0[i].prev = i;
    } else {
        vram_blocks_0047F0C0[i].next = texture_bss_004830C0.spare_head;
        vram_blocks_0047F0C0[i].prev = vram_blocks_0047F0C0[texture_bss_004830C0.spare_head].prev;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].next].prev = i;
        vram_blocks_0047F0C0[vram_blocks_0047F0C0[i].prev].next = i;
        texture_bss_004830C0.spare_head = i;
    }
    vram_blocks_0047F0C0[i].owner = NULL;
}

s16 Tex_Release(Texture *p) {
    s16 idx = p - texture_hash_bss_004800C0;
    Q50 *q;

    if (p->kind == 1) {
        {
            u32 t = p->index * 0x50;

            q = (Q50 *)(t + (s32)(p->file->addr + p->offset));
        }
        q->x4C--;
        if (q->x4C > 0) {
            return q->x4C;
        }
    }
    texture_bss_004830C0.used_count--;
    if (idx == texture_hash_bss_004800C0[idx].next) {
        texture_bss_004830C0.used_head = -1;
    } else {
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[idx].next].prev =
                texture_hash_bss_004800C0[idx].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[idx].prev].next =
                texture_hash_bss_004800C0[idx].next;
        if (texture_bss_004830C0.used_head == idx) {
            texture_bss_004830C0.used_head = texture_hash_bss_004800C0[idx].next;
        }
    }
    texture_bss_004830C0.free_count++;
    if (texture_bss_004830C0.free_head == -1) {
        texture_bss_004830C0.free_head = idx;
        texture_hash_bss_004800C0[idx].next = idx;
        texture_hash_bss_004800C0[idx].prev = idx;
    } else {
        texture_hash_bss_004800C0[idx].next = texture_bss_004830C0.free_head;
        texture_hash_bss_004800C0[idx].prev =
                texture_hash_bss_004800C0[texture_bss_004830C0.free_head].prev;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[idx].next].prev = idx;
        texture_hash_bss_004800C0[texture_hash_bss_004800C0[idx].prev].next = idx;
    }
    p->kind = 0;
    if (p->block != -1) {
        Vram_AllocBlock(p->block);
    }
    return 0;
}
