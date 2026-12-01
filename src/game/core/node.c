#include "game/core.h"

StamChunk *Stam_FindChunk(StamChunk *n, s32 tag) {
    u32 j;
    StamChunk *c;
    StamChunk *r;
    u32 i;
    u16 cnt;

    c = (StamChunk *)((s8 *)n + n->child_offset);
    r = c;
    if (n->tag == tag) {
        return n;
    }
    if (n->tag == tag) {
        return n;
    }
    cnt = n->child_count;
    for (i = 0; i < cnt; i++) {
        if (r->tag == tag) {
            return r;
        }
        r = (StamChunk *)((s8 *)r + r->size);
    }
    for (j = 0; j < n->child_count; j++) {
        r = Stam_FindChunk(c, tag);
        if (r != NULL) {
            return r;
        }
        c = (StamChunk *)((s8 *)c + c->size);
    }
    return NULL;
}
