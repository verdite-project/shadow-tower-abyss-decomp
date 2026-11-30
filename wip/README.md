# Near-misses

Best attempts at functions that don't match yet. Each compiles; what still differs is noted below.
Check one with `tools/match.py diff wip/func_X.c`.
Most of these also build in the NONMATCHING build (the default, see the top README):
a copy of each one that was checked to do what the retail code does is in `src/game/`
under `#ifdef NONMATCHING`. The inline-assembly matches that are plain
vector math have FPU versions there; the VU0 register helpers, the interrupt handlers and
the DMA waits (Dma_SprClear/Dma_SprInit, so also Dma_SprCopy) stay asm in both builds. (These notes come from KiskarFisk's
shadow-tower-abyss; `tools/order_search.py` there can help with
register and scheduling differences.

| Function | What still differs |
|---|---|
| Enemy_UpdateTimers_0_0013D8A0 | 3 of 93 words: else branch schedules `negu` before the `andi`/`sw` of `*q`; retail needs c as one node across both branches, and a two-argument call that gives every retail register (6 words) breaks the order (see file) |
| Dma_SprCopy_1_001789E0 | tail copy: orig keeps dead pointer updates `a1/a0 += a2<<4` that MWCC removes (pragmas didn't help) |
| Vram_AllocBlock_1_00176FB0 | built 237 vs 241; retail copies the raw param to s1 in the first `bne` delay slot and keeps a0 free until then; temps and two un-CSE'd recomputations differ (see file) |
| Dma_SprClear_1_00178C00 | round Y/Z near-miss (agent's best attempt; see comments in file) |
| Sjis_DecodeChar_2_001E5B18 | 11 of 82 words (ee-gcc): retail keeps the param (a1) for the NUL test and final case and a cursor copy (a2) for the rest; gcc folds them |
| Player_UseItem_1_001CAEF0 | 32 words, same length, registers only: id*0x90 / &e->x26 in s3/s5 at entry, mx and the pl+k*4 temp swapped in the second refill loop |
| Credits_BindCallbacks_1_001E4080 | ee-gcc, 2 words: the text store and the draw store sit on the wrong sides of the colorOffset load (see the file) |
