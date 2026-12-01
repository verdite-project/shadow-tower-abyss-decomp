#include "common.h"

/* The number of words of the first block that go into the key. It is an
 * unsigned count (a sizeof): that is what makes CodeWarrior unroll this loop
 * by eight with a remainder loop, where the signed `i < 4` below is unrolled
 * completely. */
#define KEY_WORDS (0xA0 / sizeof(u32))

/* Rotate the hash left by a byte and fold a word in. */
static inline u32 mix(u32 hash, u32 word) {
    hash = (hash >> 24) | (hash << 8);
    hash ^= word;
    return hash;
}

u32 Fx_HashKey(u32 hash, u8 *block_in, s32 tail_in) {
    u32 *block = (u32 *)block_in;
    u32 *tail = (u32 *)tail_in;
    s32 i;

    for (i = 0; i < KEY_WORDS; i++) {
        hash = mix(hash, *block);
        block += 1; /* with block++ the unrolled loop bumps it every two words */
    }
    for (i = 0; i < 4; i++) {
        hash = mix(hash, tail[i]);
    }
    return hash;
}
