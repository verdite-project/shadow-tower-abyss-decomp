#include "game/ee.h"
#include "sdk/string.h"

CreditsNode *Credits_AllocNode(CreditsEntry *a) {
    Word2 *p = Credits_Alloc(0x80, 1);

    if (!p) {
        return NULL;
    }
    memset(p, 0, 0x80);
    p->x4 = a;
    return p;
}
