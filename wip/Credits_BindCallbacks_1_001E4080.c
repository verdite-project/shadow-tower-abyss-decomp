/* NEAR Credits_BindCallbacks_1_001E4080 (ee-gcc 2.96): 2 of 19 words differ, same registers.
 * This order is the best of ~60,000 tried (every order of the six stores, each sum as a
 * local, an offset local or written in place, one variable reused for two sums, node->entry
 * instead of the local, const entry, -fstrict-aliasing):
 *   ours:   sw a3,0xC(a0) [draw]; lw v1,0xC(v0) [colorOffset]; sw a1,0x18(a0) [text]
 *   retail: sw a1,0x18(a0) [text]; lw v1,0xC(v0);              sw a3,0xC(a0) [draw]
 * gcc keeps every node store on its side of the entry->colorOffset load (it cannot tell
 * node and entry apart), so retail's source has the text store before that load and the draw
 * store after it. Every such order loses the registers and the instruction order earlier on:
 * the best ones (r,u,t,c,s,d with locals for the two sums) give 11-12 words.
 * What the scheduler dumps say (compile with -da -fsched-verbose=6 and read .sched/.sched2):
 * retail's order needs the draw chain to have the priority of a store that the load depends
 * on (lui a3 is scheduled before addiu a2) and the text chain that of a leaf store (sw rect
 * before addu text), which is what this order gives; with the text store before the load
 * and draw after it the priorities flip (addiu a2 before lui a3, addu text before sw rect),
 * and local-alloc then gives the first-loaded sum a1 instead of v1 (equal lifetimes).
 * Not found: a source in which the text store precedes the load but stays low priority. */
#include "game/ee.h"

void Credits_BindCallbacks_1_001E4080(CreditsNode *node) {
    CreditsEntry *entry = node->entry;
    u8 *rectKeys = (u8 *)entry + entry->rectOffset;
    u16 *text = (u16 *)((u8 *)entry + entry->textOffset);

    node->rectKeys = rectKeys;
    node->update = CreditsCb_DrawSprites_0_001E4318;
    node->draw = CreditsCb_DrawText_0_001E4518;
    node->colorKeys = (u8 *)entry + entry->colorOffset;
    node->skipDraw = 1;
    node->text = text;
}
