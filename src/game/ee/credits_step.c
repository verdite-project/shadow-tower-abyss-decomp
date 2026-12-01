#include "game/ee.h"
#include "game/ee_types.h"

typedef struct {
    u8 pad0[4];
    u32 x4;
} Obj;

extern CreditsState credits_load_bss_004BC2F0;
extern s64 save_system_step_bss_004BC360[];

s32 Credits_Step(void) {
    CreditsNode *n;

    if (((CreditsNode *)credits_load_bss_004BC2F0.x18) != 0 &&
            ((Obj *)credits_load_bss_004BC2F0.x8) != 0 &&
            ((Obj *)credits_load_bss_004BC2F0.x8)->x4 >= (u32)credits_load_bss_004BC2F0.x4) {
        save_system_step_bss_004BC360[0] = 0;
        n = ((CreditsNode **)save_system_step_bss_004BC360)[-0x58 / 4];
        goto check;
loop:
        n->update(n);
        if (n->skipDraw == 0) {
            n->draw(n);
        }
        n = n->next;
check:
        if (n != 0) {
            goto loop;
        }
        credits_load_bss_004BC2F0.x0 += credits_load_bss_004BC2F0.x4;
        return ((Obj *)credits_load_bss_004BC2F0.x8)->x4 < (u32)credits_load_bss_004BC2F0.x0;
    }
    return -1;
}
