#include <stdio.h>
#include <eeregs.h>
#include <libdma.h>
#include <eekernel.h>

static char sceDmaVersion[16] = "PsIIlibdma  2500";

sceDmaChan *dch[10] = {
    (sceDmaChan *)D0_CHCR,
    (sceDmaChan *)D1_CHCR,
    (sceDmaChan *)D2_CHCR,
    (sceDmaChan *)D3_CHCR,
    (sceDmaChan *)D4_CHCR,
    (sceDmaChan *)D5_CHCR,
    (sceDmaChan *)D6_CHCR,
    (sceDmaChan *)D7_CHCR,
    (sceDmaChan *)D8_CHCR,
    (sceDmaChan *)D9_CHCR,
};

static sceDmaEnv sceDmaCurrentEnv;

static void _sceDmaWait(sceDmaChan *d) {
    int n = 0x1000000;

    while (d->chcr & 0x100) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

static void _sceDmaWaitAddr(sceDmaChan *d, unsigned int addr, int n) {
    n = n ? n : 0x1000000;
    while (*(volatile unsigned int *)&d->madr < addr) {
        if (--n < 0) {
            scePrintf("libdma: sync timeout\n");
            sceDmaPause(d);
        }
    }
}

static const int resetChan[10] = { 1, 1, 1, 1, 1, 0, 0, 0, 1, 1 };
/* channel number to the D_CTRL STS, STD and MFD codes */
static const unsigned char stsCode[16] = { 0, 0, 0, 3, 0, 1, 0, 0, 2 };
static const unsigned char stdCode[16] = { 0, 1, 2, 0, 0, 0, 3 };
static const unsigned char mfdCode[16] = { 0, 2, 3 };

static unsigned int _sceDmaAddr(unsigned int addr) {
    if ((addr >> 28) == 7) {
        addr &= 0x0FFFFFFF;
        addr |= 0x80000000;
    }
    return addr;
}

static void _sceDmaClear(void *p, int n) {
    char *c = p;

    while (n--) {
        *c++ = 0;
    }
}

sceDmaChan *sceDmaGetChan(unsigned int id) {
    if (id < 10) {
        return dch[id];
    }
    return 0;
}

int sceDmaReset(int mode) {
    sceDmaEnv env;
    int old;
    int i;

    old = *D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (resetChan[i] != 0) {
            sceDmaChan *d = dch[i];

            d->chcr = 0;
            d->tadr = 0;
            d->madr = 0;
            d->as1 = 0;
            d->as0 = 0;
            d->sadr = 0;
        }
    }
    *D_STAT = 0xFF1F;
    *D_STAT = *D_STAT & 0xFF1F0000;
    _sceDmaClear(&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (mode == 1) {
        *D_CTRL = *D_CTRL | 1;
    }
    return old;
}

int sceDmaPutEnv(sceDmaEnv *env) {
    int ctrl = *D_CTRL;
    int pcr = *D_PCR;
    int sqwc = *D_SQWC;
    int rbor = *D_RBOR;
    int rbsr = *D_RBSR;

    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (stsCode[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (stdCode[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (mfdCode[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->cde << 16) | env->cpc;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (int)env->rbadr;
    rbsr = env->rbsize;
    *D_CTRL = ctrl;
    *D_PCR = pcr;
    *D_SQWC = sqwc;
    *D_RBOR = rbor;
    *D_RBSR = rbsr;
    sceDmaCurrentEnv = *env;
    return 0;
}

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env) {
    *env = sceDmaCurrentEnv;
    return env;
}

int sceDmaPutStallAddr(unsigned int addr) {
    int old = *D_STADR;

    *D_STADR = addr;
    return old;
}

void sceDmaSend(sceDmaChan *d, unsigned int addr) {
    addr = _sceDmaAddr(addr);
    _sceDmaWait(d);
    if (d->tadr != 0xFFFFFFFF) {
        d->tadr = addr;
    }
    d->qwc = 0;
    d->chcr = (d->chcr & ~0xC) | 0x105;
}

void sceDmaSendN(sceDmaChan *d, unsigned int addr, int size) {
    addr = _sceDmaAddr(addr);
    _sceDmaWait(d);
    if (d->madr != 0xFFFFFFFF) {
        d->madr = addr;
    }
    d->qwc = size;
    d->chcr = (d->chcr & ~0xC) | 0x101;
}

void sceDmaSendI(sceDmaChan *d, unsigned int addr, int size) {
    addr = _sceDmaAddr(addr);
    _sceDmaWait(d);
    if (d->madr != 0xFFFFFFFF) {
        d->madr = addr;
    }
    d->qwc = size;
    d->chcr = (d->chcr & ~0xC) | 0x109;
}

void sceDmaRecv(sceDmaChan *d) {
    _sceDmaWait(d);
    d->qwc = 0;
    d->chcr = ((((d->chcr & ~0xC) | 4) & ~1) | 0x100);
}

void sceDmaRecvN(sceDmaChan *d, unsigned int addr, int size) {
    int c;

    addr = _sceDmaAddr(addr);
    _sceDmaWait(d);
    if (d->madr != 0xFFFFFFFF) {
        d->madr = addr;
    }
    d->qwc = size;
    c = d->chcr;
    c &= ~0xC;
    c &= ~1;
    c |= 0x100;
    d->chcr = c;
}

void sceDmaRecvI(sceDmaChan *d, unsigned int addr, int size) {
    addr = _sceDmaAddr(addr);
    _sceDmaWait(d);
    if (d->madr != 0xFFFFFFFF) {
        d->madr = addr;
    }
    d->qwc = size;
    d->chcr = (((d->chcr & ~0xC) | 8) & ~1) | 0x100;
}

int sceDmaSync(sceDmaChan *d, int mode, int timeout) {
    if (mode == 1) {
        return ((unsigned int)d->chcr >> 8) & 1;
    }
    _sceDmaWait(d);
    return 0;
}

int sceDmaWatch(sceDmaChan *d, unsigned int addr, int mode, int timeout) {
    if (mode == 1) {
        return d->madr < addr;
    }
    _sceDmaWaitAddr(d, addr, timeout);
    return 0;
}

int sceDmaPause(sceDmaChan *d) {
    int intr;
    int en;
    int chcr;

    intr = DIntr();
    en = *D_ENABLER;
    if (!(en & 0x10000)) {
        *D_ENABLEW = en | 0x10000;
    }
    *D_CTRL;
    chcr = d->chcr;
    d->chcr = chcr & 0xFFFFFEFF;
    *D_ENABLEW = en;
    if (intr) {
        EIntr();
    }
    return chcr;
}

int sceDmaRestart(sceDmaChan *d, int chcr) {
    int old = d->chcr;

    d->chcr = chcr;
    return ((unsigned int)old >> 8) & 1;
}
