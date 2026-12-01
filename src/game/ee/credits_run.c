#include "game/ee.h"
#include "game/ee_types.h"

typedef struct {
    u8 pad[8];
    u16 n;
} H;

extern CreditsState credits_load_bss_004BC2F0[];

s32 Credits_Run(void) {
    s32 n;
    s32 i;
    CreditsEntry *e;
    CreditsNode *r;
    CreditsNode *p;

    e = (CreditsEntry *)((u8 *)((H *)credits_load_bss_004BC2F0->x8) + 0x20);
    n = ((H *)credits_load_bss_004BC2F0->x8)->n;
    ((CreditsEntry *)credits_load_bss_004BC2F0->xC) = e;
    for (i = 0; --n != -1; i++) {
        r = Credits_AllocNode(&e[i]);
        if (r == NULL) {
            break;
        }
        switch (e[i].type) {
        case 2:
            Credits_ParseHeader(r);
            break;
        case 0:
        case 1:
            Credits_BindCallbacks(r);
            break;
        }
        if (((CreditsNode *)credits_load_bss_004BC2F0->x18) == NULL) {
            ((CreditsNode *)credits_load_bss_004BC2F0->x18) = r;
        } else {
            p = ((CreditsNode *)credits_load_bss_004BC2F0->x18);
            while (p->next != NULL) {
                p = p->next;
            }
            p->next = r;
        }
    }
    if (((CreditsNode *)credits_load_bss_004BC2F0->x18) == NULL) {
        return -1;
    }
    return 0;
}
