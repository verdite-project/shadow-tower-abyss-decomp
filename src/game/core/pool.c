#include "m2c.h"
#include "game/core.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"

MemPoolBlock *Pool_Alloc(MemPool *p, s32 sz);
void Dma_SprCopy(s32, s32, u32);

s32 Pool_Compact(MemPool *p) {
    u32 flag;
    MemPoolBlock *n;
    MemPoolBlock *next;
    MemPoolBlock *prev;
    s32 dst, src;
    u32 size;

    flag = p->plan_done;
    if (p->unk_18_3) {
        return 0;
    }
    if (p->dead_count == 0) {
        p->planned = 0;
        return 1;
    }
    prev = NULL;
    for (n = p->head; n != NULL; n = next) {
        next = n->next;
        if (n->state == 2) {
            if (prev == NULL) {
                p->head = next;
            } else {
                prev->next = next;
            }
            if (n == p->tail) {
                p->tail = prev;
            }
            n->next = p->dead;
            p->dead = n;
        } else {
            dst = n->addr;
            src = n->dest;
            if (src != dst) {
                size = n->size;
                if (size >= 0x1400 && dst - src > 0) {
                    FlushCache(0);
                    Dma_SprCopy(n->dest, n->addr, n->size >> 4);
                } else {
                    memcpy((void *)src, (void *)dst, size);
                }
                n->addr = n->dest;
            }
            prev = n;
        }
    }
    p->planned = 0;
    p->plan_done = 0;
    if (flag) {
        {
            MemPoolBlock *mn, *m;

            m = p->dead;
            if (m != p->free_block) {
                do {
                    mn = m->next;
                    p->free_block->addr -= m->size;
                    p->free_block->size += m->size;
                    m->addr = 0;
                    m->dest = 0;
                    m->size = 0;
                    m->state = 0;
                    m->next = p->free_block->next;
                    p->free_block->next = m;
                    p->free_count++;
                    p->dead_count--;
                    m = mn;
                } while (mn != p->free_block);
            }
        }
        p->dead = p->free_block;
    }
    p->unk_18_4 = 0;
    return flag;
}

void Pool_PlanCompact(MemPool *o, u32 limit) {
    s32 acc = 0;
    u32 sum = 0;
    MemPoolBlock *n;
    MemPoolBlock *next;

    if (o->unk_18_3 == 0) {
        o->unk_18_4 = 0;
        if (o->dead_count == 0) {
            o->planned = 1;
            return;
        }
        for (n = o->head; n != NULL; n = next) {
            next = n->next;
            if (n->state) {
                acc += n->size;
                n->state = 2;
                continue;
            }
            if (acc == 0) {
                continue;
            }
            n->dest = n->addr - acc;
            sum += n->size;
            if (!(sum < limit)) {
                break;
            }
        }
        if (n == NULL) {
            o->plan_done = 1;
        }
        o->planned = 1;
        o->unk_18_4 = 1;
    }
}

void Pool_Free(MemPool *a, MemPoolBlock *b) {
    a->free += b->size;
    b->state = 1;
    a->dead_count++;
}

static inline s32 avail(MemPool *h) {
    s32 v;

    if (h->flags & 1) {
        if (h->free_count == 1 && h->dead_count == 0) {
            return 0;
        }
        v = h->free - 0x3F;
    } else {
        if (h->free_count == 1) {
            return 0;
        }
        v = h->free_block->size - 0x3F;
    }
    if (v < 0) {
        v = 0;
    }
    return v;
}

s32 Pool_Realloc(MemPool *h, MemPoolBlock *b, u32 n) {
    MemPoolBlock *c;
    MemPoolBlock *prev;
    MemPoolBlock *p;
    u32 sz;
    s32 t;

    if (avail(h) <= n) {
        return 0;
    }
    if (n == b->size) {
        return 1;
    }
    c = Pool_Alloc(h, n);
    sz = b->size;
    if (c->size < sz) {
        sz = c->size;
    }
    if ((s32)sz >= 0x1400) {
        FlushCache(0);
        Dma_SprCopy(c->addr, b->addr, (s32)sz / 16);
    } else {
        memcpy((void *)c->addr, (void *)b->addr, sz);
    }
    t = b->addr;
    b->addr = c->addr;
    c->addr = t;
    t = b->dest;
    b->dest = c->dest;
    c->dest = t;
    t = b->word_14;
    b->word_14 = c->word_14;
    c->word_14 = t;
    t = b->size;
    b->size = c->size;
    c->size = t;
    prev = NULL;
    for (p = h->head; p != NULL; p = p->next) {
        if (p->next == c) {
            prev = p;
            break;
        }
    }
    if (b == h->head) {
        h->head = c;
    } else {
        for (p = h->head; p != NULL; p = p->next) {
            if (p->next == b) {
                p->next = c;
                break;
            }
        }
    }
    c->next = b->next;
    if (c->next == c) {
        c->next = b;
    }
    if (prev != b) {
        prev->next = b;
    }
    b->next = NULL;
    h->tail = b;
    h->free += c->size;
    c->state = 1;
    h->dead_count++;
    return 1;
}

u32 Pool_GetBlockUsable(MemPool *pool) {
    return avail(pool);
}

MemPoolBlock *Pool_Alloc(MemPool *p, s32 sz) {
    MemPoolBlock *b;

    sz = (sz + 0x3F) & ~0x3F;
    if (p->free < sz) {
        return NULL;
    }
    if (p->free_block->size < (u32)sz || p->free_count < 2) {
        if (p->flags & 1) {
            Pool_PlanCompact(p, -1);
            Pool_Compact(p);
        } else {
            return NULL;
        }
    }
    b = p->free_block->next;
    p->free -= sz;
    p->free_count--;
    b->addr = p->free_block->addr;
    p->free_block->next = b->next;
    p->free_block->size -= sz;
    p->free_block->addr += sz;
    if (p->head == NULL) {
        p->head = b;
    }
    if (p->tail != NULL) {
        p->tail->next = b;
    }
    p->tail = b;
    if ((u32)sz >= 0x1400) {
        FlushCache(0);
        Dma_SprInit();
        Dma_SprClear(b->addr, sz);
    } else {
        memset((void *)b->addr, 0, sz);
    }
    b->dest = b->addr;
    b->size = sz;
    b->state = 0;
    b->next = NULL;
    return b;
}

void Pool_Init(MemPool *a0, MemPoolBlock *a1, s32 a2, u32 a3) {
    s32 i;

    a0->blocks = a1;
    a0->size = a2;
    a0->free = a2 - a3 * sizeof(MemPoolBlock);
    a0->block_count = a3;
    a0->free_count = a3;
    a0->dead_count = 0;
    a0->head = 0;
    a0->tail = 0;
    a0->planned = 0;
    a0->plan_done = 0;
    a0->compactable = 0;
    a0->unk_18_3 = 0;
    a0->unk_18_4 = 0;
    a0->free_block = a1;
    for (i = 0; i < (s32)a3; i++) {
        a1->addr = 0;
        a1->dest = 0;
        a1->size = 0;
        a1->state = 0;
        a1->next = a1 + 1;
        a1 += 1;
    }
    a0->free_block->addr = (s32)(a0->blocks + a3);
    a0->free_block->dest = a0->free_block->addr;
    a0->free_block->size = a0->free;
    a1[-1].next = 0;
    a0->dead = a0->free_block;
}
