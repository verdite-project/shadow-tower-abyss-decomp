#include <sifrpc.h>
#include <sifcmd.h>
#include <libpad.h>
#include <stdio.h>
#include <eekernel.h>
#include <string.h>

#define PAD_DEBUG 0

struct S12 {
    char b[12];
};

typedef struct {
    void *dmaArea;
    int *cmdBuf;
    int *iopBuf;
    int dmaId; /* the sceSifSetDma id _send_to_iop polls */
    int opened;
    int pad14;
    int pad18;
} PadSlot;

/* one of the two buffers per port the IOP fills, newest by frame */
typedef struct {
    unsigned char data[32];
    unsigned char pad20[16];
    unsigned char act[4][4];
    unsigned char comb[4][4];
    unsigned short modeTbl[4];
    int frame;
    unsigned char pad5C[4];
    int size;
    unsigned char infoLevel; /* 2 or more once the act and comb tables are filled */
    unsigned char modeId; /* the pad's id, 0xF3 for none */
    unsigned char maskLevel; /* 2 or more once the button mask is filled */
    unsigned char ok;
    unsigned char nmode;
    unsigned char curMode;
    unsigned char nact;
    unsigned char ncomb;
    unsigned char pad6C[4];
    unsigned char state;
    unsigned char reqState;
    unsigned char infoValid; /* 1 when the pad's information is valid */
    unsigned char pad73[6];
    unsigned char buttonMask[4];
    unsigned char pad7D[3];
} PadDmaStr;

static char scePadVersion[16] = "PsIIlibpad  2500";
static int padInited = 0;
static int padDebug = 1;
static sceSifRpcClientData padClient[2];
static PadSlot padSlot[2][4];

static int padCmd[2][4][8] __attribute__((aligned(64)));
static int padRpcBuf[32] __attribute__((aligned(64)));

int _send_to_iop(int port, int slot) {
    sceSifDmaData dma[16];
    int *cmd = padSlot[port][slot].cmdBuf;

    if (padSlot[port][slot].dmaId != 0 && sceSifDmaStat(padSlot[port][slot].dmaId) >= 0) {
        if (padDebug != 0) {
            scePrintf("libpad: sceSifSetDma faild\n");
        }
        return 0;
    } else {
        int n = *cmd + 1;
        int *v = padSlot[port][slot].iopBuf + ((n & 1) << 3);
        int r;

        if (PAD_DEBUG) {
            scePrintf("libpad: tPadDma Structure Invalid\n");
        }
        *cmd = n;
        SyncDCache(cmd, (char *)cmd + 0x20);
        dma[0].dest = (unsigned int)v;
        dma[0].src = (unsigned int)cmd;
        dma[0].size = 0x20;
        dma[0].u.attr = 0;
        r = sceSifSetDma(dma, 1);
        if (r == 0) {
            if (padDebug != 0) {
                scePrintf("libpad: sceSifSetDma faild\n");
            }
            return 0;
        }
        padSlot[port][slot].dmaId = r;
        return 1;
    }
}

int scePadInit(int mode) {
    int ver;
    int major;
    int i;

    padInited = 1;
    while (1) {
        sceSifBindRpc(&padClient[0], 0x80000100, 0);
        if (padClient[0].serve != 0) {
            break;
        }
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (1) {
        sceSifBindRpc(&padClient[1], 0x80000101, 0);
        if (padClient[1].serve != 0) {
            break;
        }
        for (i = 0x10000; i != -1; i--) {
        }
    }
    ver = scePadGetModVersion();
    major = ver >> 8;
    if (major != 4) {
        if (padDebug != 0) {
            scePrintf("libpad: Module version mismatch ");
            scePrintf("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, major, ver & 0xFF);
        }
        return 0;
    }
    return scePadInit2(mode);
}

int scePadInit2(int mode) {
    int ret;
    int i;

    for (i = 0; i < 4; i++) {
        padSlot[0][i].opened = 0;
        padSlot[0][i].pad18 = 0;
        padSlot[0][i].pad14 = 0;
        padSlot[1][i].opened = 0;
        padSlot[1][i].pad18 = 0;
        padSlot[1][i].pad14 = 0;
    }
    padRpcBuf[0] = 0x10;
    padRpcBuf[4] = 0;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return padRpcBuf[3];
}

int scePadEnd(void) {
    int ret;
    int val;

    padRpcBuf[0] = 0xF;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    val = padRpcBuf[3];
    if (val == 1) {
        padInited = 0;
    }
    return val;
}

int scePadPortOpen(int port, int slot, void *addr) {
    int ret;
    int val;
    int i;
    PadDmaStr *p;
    int *q;

    if (((unsigned int)addr & 0x3F) != 0) {
        if (padDebug != 0) {
            scePrintf("libpad: buffer addr is not 64 byte align. %08x\n", addr);
        }
        return 0;
    }
    if (padSlot[port][slot].opened == 1) {
        if (padDebug != 0) {
            scePrintf("libpad: pad port is already open [%d][%d]\n", port, slot);
        }
        return 0;
    }
    p = addr;
    for (i = 0; i < 2; i++) {
        p->frame = 0;
        p->state = 5;
        p->reqState = 2;
        p->ok = 0;
        memset(p->data, 0xFF, sizeof(p->data));
        p->size = 0;
        p++;
    }
    padRpcBuf[0] = 1;
    padRpcBuf[1] = port;
    padRpcBuf[2] = slot;
    padRpcBuf[4] = (int)addr;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    /* q is this slot's command buffer, padCmd[2][4][8]; reply word 5 is
     * the IOP buffer address, read as a pointer. */
    q = padCmd[port][slot];
    val = (int)*(void **)&padRpcBuf[5];
    padSlot[port][slot].opened = 1;
    padSlot[port][slot].iopBuf = (int *)val;
    padSlot[port][slot].dmaArea = addr;
    padSlot[port][slot].cmdBuf = q;
    q[0] = 0;
    padSlot[port][slot].dmaId = 0;
    return padRpcBuf[3];
}

int scePadPortClose(int port, int slot) {
    int ret;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    padRpcBuf[0] = 0xE;
    padRpcBuf[1] = port;
    padRpcBuf[2] = slot;
    padRpcBuf[4] = 1;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    padSlot[port][slot].opened = 0;
    return padRpcBuf[3];
}

void *scePadGetDmaStr(int port, int slot) {
    PadDmaStr *p = padSlot[port][slot].dmaArea;
    int newer;

    SyncDCache(p, p + 2);
    newer = p[0].frame < p[1].frame;
    return p + newer;
}

int scePadGetFrameCount(int port, int slot) {
    int ret = 0;

    if (padSlot[port][slot].opened == 0) {
        return ret;
    }
    return ((PadDmaStr *)scePadGetDmaStr(port, slot))->frame;
}

int scePadRead(int port, int slot, void *data) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    p = scePadGetDmaStr(port, slot);
    memcpy(data, p, p->size);
    return p->size;
}

int scePadGetState(int port, int slot) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0x63;
    }
    p = scePadGetDmaStr(port, slot);
    if (p->state != 6) {
        return p->state;
    }
    if (p->reqState == 2) {
        return 5;
    }
    return p->state;
}

static char *padStateStr[8] = { "DISCONNECT", "", "FINDCTP1", "", "", "EXECCMD", "STABLE",
    "ERROR" };

void scePadStateIntToStr(unsigned int state, char *str) {
    if (state < 8) {
        strcpy(str, padStateStr[state]);
    } else {
        strcpy(str, "");
    }
}

int scePadSetReqState(int port, int slot, int state) {
    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    ((PadDmaStr *)scePadGetDmaStr(port, slot))->reqState = state;
    return 1;
}

int scePadGetReqState(int port, int slot) {
    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    return ((PadDmaStr *)scePadGetDmaStr(port, slot))->reqState;
}

static char *padReqStr[3] = { "COMPLETE", "FAILED", "BUSY" };

void scePadReqIntToStr(unsigned int state, char *str) {
    if (state < 4) {
        strcpy(str, padReqStr[state]);
    } else {
        strcpy(str, "");
    }
}

int scePadInfoAct(int port, int slot, int act, int term) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }
    if (p->infoLevel < 2) {
        return 0;
    }
    if (act >= p->nact) {
        return 0;
    }
    if (act == -1) {
        return p->nact;
    }
    switch (term) {
    case 1:
        return p->act[act][0];
    case 2:
        return p->act[act][1];
    case 3:
        return p->act[act][2];
    case 4:
        return p->act[act][3];
    }
    return 0;
}

int scePadInfoComb(int port, int slot, int comb, int term) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }
    if (p->infoLevel < 2) {
        return 0;
    }
    if (comb == -1) {
        return p->ncomb;
    }
    if (comb >= p->ncomb) {
        return 0;
    }
    switch (term) {
    case -1:
        return p->comb[comb][0];
    case 0:
        return p->comb[comb][1];
    case 1:
        return p->comb[comb][2];
    case 2:
        return p->comb[comb][3];
    }
    return 0;
}

int scePadInfoMode(int port, int slot, int term, int index) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    p = scePadGetDmaStr(port, slot);
    if (p->infoValid == 1 && p->reqState != 2) {
        switch (term) {
        case 1:
            if (p->modeId == 0xF3) {
                return 0;
            }
            return p->modeId >> 4;
        case 2:
            if (p->infoLevel == 1) {
                return 0;
            }
            return p->modeTbl[p->curMode];
        case 3:
            if (p->infoLevel == 1) {
                return 0;
            }
            return p->curMode;
        case 4:
            if (p->infoLevel == 1) {
                return 0;
            }
            if (index == -1) {
                return p->nmode;
            }
            if (index >= p->nmode) {
                return 0;
            }
            return p->modeTbl[index];
        }
    }
    return 0;
}

int scePadSetMainMode(int port, int slot, int mode, int option) {
    int *s0 = padRpcBuf;
    void *local = 0;
    int ret;
    int s;

    padRpcBuf[0] = 6;
    s0[1] = port;
    s0[2] = slot;
    s0[3] = mode;
    s0[4] = option;
    ret = sceSifCallRpc(&padClient[0], 1, 0, s0, 0x80, s0, 0x80, 0, local);
    if (ret < 0) {
        return 0;
    }
    s = s0[5];
    if (s == 1) {
        scePadSetReqState(port, slot, 2);
        s = s0[5];
    }
    return s;
}

int scePadSetActDirect(int port, int slot, unsigned char *act) {
    int *p;
    unsigned char *q;
    int i;

    if (((PadDmaStr *)scePadGetDmaStr(port, slot))->infoValid != 1) {
        return 0;
    }
    p = padSlot[port][slot].cmdBuf;
    q = (unsigned char *)p + 0xC;
    for (i = 0; i < 6; i++) {
        q[i] = act[i];
    }
    p[2] = 6;
    p[1] = 1;
    if (_send_to_iop(port, slot) != 1) {
        return 0;
    }
    return 1;
}

int scePadSetActAlign(int port, int slot, char *act) {
    int *buf = padRpcBuf;
    int i;
    int val;
    int ret;
    char *dst;

    padRpcBuf[0] = 8;
    buf[1] = port;
    buf[2] = slot;
    dst = (char *)buf + 0xC;
    for (i = 0; i < 6; i++) {
        dst[i] = act[i];
    }
    ret = sceSifCallRpc(&padClient[0], 1, 0, buf, 0x80, buf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    val = buf[5];
    if (val == 1) {
        scePadSetReqState(port, slot, 2);
        val = buf[5];
    }
    return val;
}

int scePadGetButtonMask(int port, int slot) {
    PadDmaStr *p;

    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    p = scePadGetDmaStr(port, slot);
    if (p->infoValid != 1) {
        return 0;
    }
    if (p->infoLevel < 2) {
        return 0;
    }
    if (p->maskLevel < 2) {
        return 0;
    }
    return (long long)p->buttonMask[0] + ((long long)p->buttonMask[1] << 8) +
           ((long long)p->buttonMask[2] << 16) + ((long long)p->buttonMask[3] << 24);
}

int scePadSetButtonInfo(int port, int slot, int mask) {
    int ret;

    padRpcBuf[3] = mask;
    padRpcBuf[0] = 0xA;
    padRpcBuf[1] = port;
    padRpcBuf[2] = slot;
    if (sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0) < 0) {
        return 0;
    }
    ret = padRpcBuf[4];
    if (ret == 1) {
        scePadSetReqState(port, slot, 2);
        ret = padRpcBuf[4];
    }
    return ret;
}

int scePadInfoPressMode(int port, int slot) {
    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    return scePadGetButtonMask(port, slot) == 0x3FFFF;
}

int scePadEnterPressMode(int port, int slot) {
    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, 0xFFF);
}

int scePadExitPressMode(int port, int slot) {
    if (padSlot[port][slot].opened == 0) {
        return 0;
    }
    return scePadSetButtonInfo(port, slot, 0);
}

int scePadSetVrefParam(int port, int slot, void *param) {
    int r;

    padRpcBuf[1] = port;
    padRpcBuf[0] = 0xB;
    padRpcBuf[2] = slot;
    *(struct S12 *)((char *)padRpcBuf + 0xC) = *(struct S12 *)param;
    r = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (r < 0) {
        return 0;
    }
    if (padRpcBuf[7] == 1) {
        scePadSetReqState(port, slot, 2);
    }
    return padRpcBuf[7];
}

int scePadGetPortMax(void) {
    int ret;

    padRpcBuf[0] = 0xC;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return padRpcBuf[3];
}

int scePadGetSlotMax(int port) {
    int ret;

    padRpcBuf[0] = 0xD;
    padRpcBuf[1] = port;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return padRpcBuf[3];
}

int scePadGetModVersion(void) {
    int ret;

    padRpcBuf[0] = 0x12;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return padRpcBuf[3];
}

int scePadSetWarningLevel(int level) {
    int ret;

    padRpcBuf[0] = 0x14;
    padRpcBuf[1] = level;
    ret = sceSifCallRpc(&padClient[0], 1, 0, padRpcBuf, 0x80, padRpcBuf, 0x80, 0, 0);
    if (ret < 0) {
        return 0;
    }
    return padRpcBuf[2];
}
