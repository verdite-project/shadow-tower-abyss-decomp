#include "game/data.h"
#include "game/gfx.h"

extern s8 D_33C0[];

void ScreenFx_DrawModelOverlay(s8 *arg0) {
    Qword a;
    Qword b;
    s8 *e = *(s8 **)(arg0 + 0xC);
    s32 off;
    u128 *p;

    if (*(u16 *)(*(s8 **)arg0 + 0x1E) != 0) {
        if (*(s32 *)(e + 4) != 0) {
            goto setup;
        }
        return;
loop:
        do {
            off = *(s32 *)(arg0 + 0x28);
            p = (u128 *)GsPkt_Alloc(1);
            a.q = 0;
            a.w[0] = *(u32 *)e | 0x30000000;
            a.w[1] = (u32)(e + 0x10) + off;
            *p = a.q;
            GsPkt_Commit();
            Tex_FlushAll();
            ScreenFx_DrawSprite((Word2 *)(e), screen_fx_begin_sbss_00201F04,
                    screen_fx_begin_sbss_00201F08, (A3 *)(arg0));
            p = (u128 *)GsPkt_Alloc(1);
            *p = b.q;
            GsPkt_Commit();
            Tex_FlushAll();
            if (*(s32 *)(e + 8) == 0) {
                break;
            }
            e += *(s32 *)(e + 8);
        } while (*(s32 *)(e + 4) != 0);
        return;
setup:
        b.q = 0;
        b.w[0] = 0x10000000;
        b.w[3] = 0x10000000;
        b.w[2] = ((u32)D_33C0 >> 3) | 0x15000000;
        goto loop;
    }
end:;
}
