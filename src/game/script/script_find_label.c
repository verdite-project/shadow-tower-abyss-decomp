#include "common.h"

/* One most-recently-used label: its id and its offset in words. */
typedef struct {
    u16 key;
    u16 off;
} LabelCacheEntry;

typedef struct {
    u8 pad[8];
    u32 **code; /* the loaded script file */
    s32 base; /* offset of this script in it */
    u8 pad10[0x214 - 0x10];
    LabelCacheEntry cache[32];
} ScriptLabels;

enum {
    OP_LABEL = 0x190,
    LABEL_END = 0x7FFE,
    LABEL_CACHE_SIZE = 32
};

/* Step over one command word and its operands. */
static inline u32 *skipCommand(u32 *p, u32 op, s32 arg) {
    p++;
    switch (op) {
    case 0x190:
    case 0x191:
    case 0x194:
    case 0x195:
    case 0x197:
        break;
    case 0x192:
        p += (arg >> 8) * 5 + 1;
        break;
    case 0x196:
        p += arg;
        break;
    case 0x19D:
        p += arg + 1;
        break;
    default:
        p += arg * 2;
        break;
    }
    return p;
}

/* Put the label at the front of the cache and return its address. Both
 * exits of the search go through here: retail's registers at the second
 * one are those of an inlined helper, not of code written out twice. */
static inline s32 cacheFront(ScriptLabels *s, u16 key, s32 off) {
    s->cache[0].key = key;
    s->cache[0].off = (u32)off >> 2;
    return s->base + off;
}

/* The offset of label `key` in the script file, or -1. A script either
 * starts with a table (0xFFFF, count; then one id/offset word per label)
 * or is scanned for its OP_LABEL commands. */
s32 Script_FindLabel(ScriptLabels *s, u16 key) {
    u32 *p;
    u16 i;
    u32 w;
    u16 n;
    u32 off;
    s32 arg;
    u32 op;

    for (i = 0; i < LABEL_CACHE_SIZE; i++) {
        if (s->cache[i].key == key) {
            off = s->cache[i].off << 2;
            for (; i > 0; i--) {
                s->cache[i] = s->cache[i - 1];
            }
            return cacheFront(s, key, off);
        }
    }
    p = (u32 *)((u8 *)*s->code + s->base);
    w = *p;
    if ((w & 0xFFFF0000) == 0xFFFF0000) {
        n = w & 0xFFFF;
        p++;
        for (i = 0; i < n; i++) {
            if (key == (p[i] >> 16)) {
                p += n + *(u16 *)&p[i];
                break;
            }
        }
        if (i == n) {
            return -1;
        }
    } else {
        for (;;) {
            w = *p;
            arg = w & 0xFFFF;
            op = (w & 0xFFFF0000) >> 16;
            if (op == OP_LABEL) {
                if (arg == key) {
                    break;
                }
                if (arg == LABEL_END) {
                    return -1;
                }
            }
            p = skipCommand(p, op, arg);
        }
    }
    off = (u8 *)p - (u8 *)*s->code - s->base;
    for (i = LABEL_CACHE_SIZE - 1; i > 0; i--) {
        if (s->cache[i - 1].key) {
            s->cache[i] = s->cache[i - 1];
        }
    }
    return cacheFront(s, key, off);
}
