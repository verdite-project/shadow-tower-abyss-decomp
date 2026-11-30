/* NEAR Vram_AllocBlock_1_00176FB0: 184 of 241 words differ positionally (meaningless with len diff) (built 237 vs 241); difflib: 11 opcode-level
 * diffs, 121 instrs differ incl. registers (prev: 159 words, len-1, 15 opcode diffs).
 * Fixed: s16 return type (no sext at return), s32 n (no sext of n at Vram_FreeBlock_0_00177380(n)),
 * s32 param copied to a u32 local a0 after i = x (gives retail s2=i, s1=a0).
 * Still differs: a0 copy is scheduled at entry (retail: bne delay slot), base address C4 kept in a3 and
 * i*16 in a2 in retail; this cascades into register names in every branch; 4 missing
 * instrs: retail recomputes n*16 in branch 2 and &D[i].next in branch 3 (reg pressure), plus pad nops.
 * Tried: perm of all 6 local decls (no effect), Owner **po pointer, inline body wrapper,
 * a0 copy positions/types (s32/u32/u16/void*), fnext compare order.
 * Round 3 notes (no better build found, kept the code above):
 *  - Retail: s2 = (s16)x at entry, s1 = raw x copied in the delay slot of the first `bne` (a0 stays the
 *    param through the whole first block, then becomes a temp in the else branch), s0 = owner.
 *    `i = (s16)s1` is redone at the end of the first big branch, so s2 is a real multi-assigned variable.
 *  - With both locals s16 (`s16 a = x; s16 b = x;`, a for indexing/return, b for the stores and Free())
 *    the build is 241 words and the copy lands in the delay slot, but as `daddu s1,s2` (b is CSE'd with a)
 *    and n*16 / &blk[i].next are still shared where retail recomputes them (80 mnemonic mismatches).
 *  - With an s16 parameter used directly for indexing (`s16 x`, result in x, one s16 copy) the first-block
 *    temps come out as in retail (fnext base a3, i*16 a2, &fnext a1) but the raw home is copied at entry
 *    and takes s2. A parameter home is always coloured last (highest s-reg); retail's s1 for the raw value
 *    means it is a later-created variable, not the parameter itself.
 *  - Statement position of `b = x` does not matter (it is forward-substituted); 1,300 role/type/order
 *    combinations of (index var, raw copy, return var) were built, none has `daddu s1,a0` in the slot. */
#include "m2c.h"
typedef struct { u8 pad[0x22]; s16 x22; } Owner;
typedef struct {
    s16 prev, next, fnext, fprev;
    u16 off, size;
    Owner *owner;
} Blk;
extern Blk gVramBlocks_0047F0C0[];
extern s16 gTextureBss_004830D8[];
extern s16 D_004830DA[];
extern s16 gTextureBss_004830DC[];
extern s16 D_004830DE[];
void Vram_FreeBlock_0_00177380(s32);

s16 Vram_AllocBlock_1_00176FB0(s32 x) {
    s16 i;
    u32 a0;
    Owner *o;
    s32 n;
    Owner *on;
    s32 p;
    s16 h;

    i = x;
    a0 = x;
    o = gVramBlocks_0047F0C0[i].owner;
    D_004830DE[0]--;
    if (i == gVramBlocks_0047F0C0[i].fnext) {
        gTextureBss_004830DC[0] = -1;
    } else {
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fnext].fprev = gVramBlocks_0047F0C0[i].fprev;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fprev].fnext = gVramBlocks_0047F0C0[i].fnext;
        if (gTextureBss_004830DC[0] == i) gTextureBss_004830DC[0] = gVramBlocks_0047F0C0[i].fnext;
    }
    n = gVramBlocks_0047F0C0[i].next;
    on = gVramBlocks_0047F0C0[n].owner;
    if ((on != NULL || n == 0) && (gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner != NULL || i == gVramBlocks_0047F0C0[i].prev)) {
        D_004830DA[0]++;
        h = gTextureBss_004830D8[0];
        if (h == -1) {
            gTextureBss_004830D8[0] = a0;
            gVramBlocks_0047F0C0[i].fnext = a0;
            gVramBlocks_0047F0C0[i].fprev = a0;
        } else {
            gVramBlocks_0047F0C0[i].fnext = h;
            gVramBlocks_0047F0C0[i].fprev = gVramBlocks_0047F0C0[h].fprev;
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fnext].fprev = a0;
            gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].fprev].fnext = a0;
            gTextureBss_004830D8[0] = a0;
        }
        gVramBlocks_0047F0C0[i].owner = NULL;
        i = a0;
    } else if (on == NULL && n != 0 && gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner == NULL && i != gVramBlocks_0047F0C0[i].prev) {
        p = gVramBlocks_0047F0C0[i].prev;
        gVramBlocks_0047F0C0[p].off -= gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].off -= gVramBlocks_0047F0C0[n].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[n].size;
        i = gVramBlocks_0047F0C0[i].prev;
        Vram_FreeBlock_0_00177380(n);
        Vram_FreeBlock_0_00177380(a0);
    } else if (on == NULL && n != 0) {
        gVramBlocks_0047F0C0[n].size += gVramBlocks_0047F0C0[i].size;
        i = gVramBlocks_0047F0C0[i].next;
        Vram_FreeBlock_0_00177380(a0);
    } else if (gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].owner == NULL && i != gVramBlocks_0047F0C0[i].prev) {
        p = gVramBlocks_0047F0C0[i].prev;
        gVramBlocks_0047F0C0[p].off -= gVramBlocks_0047F0C0[i].size;
        gVramBlocks_0047F0C0[gVramBlocks_0047F0C0[i].prev].size += gVramBlocks_0047F0C0[i].size;
        i = gVramBlocks_0047F0C0[i].prev;
        Vram_FreeBlock_0_00177380(a0);
    }
    o->x22 = -1;
    return i;
}
