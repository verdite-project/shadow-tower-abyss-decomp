#include <libgraph.h>

int sceGsSwapDBuff(sceGsDBuff *db, int id) {
    int ret;

    sceGsPutDispEnv(&db->disp[id & 1]);
    if (id & 1) {
        ret = sceGsPutDrawEnv(&db->giftag1);
    } else {
        ret = sceGsPutDrawEnv(&db->giftag0);
    }
    return ret;
}
