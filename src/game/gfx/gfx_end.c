#include "game/gfx.h"

void Gfx_EndScene(void) {
    Qword q;
    Qword *p;

    q.q = 0;
    GsPkt_EndLayerEx(0);
    p = (Qword *)GsPkt_Alloc(1);
    q.w[0] = 0x10000000;
    q.w[2] = 0x30000C0;
    q.w[3] = 0x2000144;
    p[0] = q;
    GsPkt_CloseChain();
    GsPkt_EndLayer();
}
