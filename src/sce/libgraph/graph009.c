#include <eetypes.h>
#include <libgraph.h>

void sceGsSetDefDBuff(
        sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear) {
    sceGsGParam *gp = sceGsGetGParam();
    int zbp;
    short fbp;

    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsSetDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
        sceGsSetDefClear(
                &db->clear0, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(
                &db->clear1, ztest, 0x800 - (w >> 1), 0x800 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    SCE_GIF_CLEAR_TAG(&db->giftag0);
    SCE_GIF_CLEAR_TAG(&db->giftag1);
    db->giftag0.NLOOP = clear ? 14 : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = clear ? 14 : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;
    zbp = sceGszbufaddr(psm, w, h);
    if ((gp->sceGsInterMode == 1 && gp->sceGsFFMode == 1) || gp->sceGsInterMode == 0) {
        fbp = zbp >> 1;
        ((sceGsDispfb *)&db->disp[1].dispfb)->FBP = fbp;
        ((sceGsFrame *)&db->draw0.frame1)->FBP = zbp >> 1;
    }
}
