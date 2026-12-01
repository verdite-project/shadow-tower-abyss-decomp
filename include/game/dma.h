/* DMA wait code: see "Inline asm policy" in docs/MATCHING.md. */
#ifndef GAME_DMA_H
#define GAME_DMA_H

/* Wait for the channels D_PCR selects (the CPCOND0 flag). The label is
 * function-scoped: use it in a static inline. */
#define DMA_WAIT_CPCOND0()            \
    asm __volatile__("sync\n"         \
                     "DmaWait:\n"     \
                     "nop\n"          \
                     "nop\n"          \
                     "nop\n"          \
                     "nop\n"          \
                     "nop\n"          \
                     "bc0f DmaWait\n" \
                     "nop\n")

#endif
