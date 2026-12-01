#include "game/core.h"
#include "game/sound.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"

typedef ThreadParam TP;
typedef char *va_list;

typedef struct {
    u8 pad[0x24];
    void *serve;
    u8 pad28[0x8];
} CD;

/* .bss */
CD sound_driver_call_bss_004B9EF0;
/* .bss, from the top down (CodeWarrior writes it in reverse) */
u8 D_004B7EF0[0x2000];
/* .bss */
int sound_driver_call_bss_004B7EB0[0x10];
u8 sound_driver_call_bss_004B7CB0[0x200];
s32 sound_driver_call_bss_004B7C90[0x8];
s32 sound_driver_call_bss_004B7C40[0x14];
u8 sound_driver_call_bss_004B7A40[0x200];
char sound_driver_call_bss_004B7840[0x200];
volatile s32 sound_driver_call_bss_004B7740[0x40];
s32 sound_driver_call_sbss_00202300[2];
s32 sound_driver_call_sbss_002022FC;

const char D_001FE6C0[0x30] = { 0x3c, 0x43, 0x61, 0x6c, 0x6c, 0x52, 0x70, 0x63, 0x53, 0x79, 0x6e,
    0x63, 0x57, 0x61, 0x69, 0x74, 0x3e, 0x20, 0x73, 0x63, 0x65, 0x53, 0x69, 0x66, 0x43, 0x68, 0x65,
    0x63, 0x6b, 0x53, 0x74, 0x61, 0x74, 0x52, 0x70, 0x63, 0x28, 0x29, 0x20, 0x3d, 0x3d, 0x20, 0x31,
    0xa, 0, 0, 0, 0 };

extern u8 sound_driver_call_bss_004B7A40[0x200];
extern u8 sound_driver_call_bss_004B7CB0[0x200];
extern s32 _gp;
extern int sound_driver_call_bss_004B7EB0[0x10];
extern s32 sound_driver_call_sdata_00201E38;
extern s32 sound_driver_call_sbss_00202300[2];
extern s32 sound_driver_call_sbss_002022FC;
extern s32 sound_driver_call_bss_004B7C40[0x14];
extern s32 sound_driver_call_bss_004B7C90[0x8];
extern char sound_driver_call_bss_004B7840[0x200];

s32 SndDrv_CallRpc(s32 a, s32 b, s32 c, s32 d, u32 e);
void SndDrv_RpcServerThread(void);
s32 sceSifCheckStatRpc(void *);
s32 sceSifAllocIopHeap(s32);
s32 StartThread(s32, void *);
void sceSifRemoveRpc(s32 *, s32 *);
void sceSifRemoveRpcQueue(s32 *);
s32 sceSifBindRpc(CD *, u32, s32);
void sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);
void sceSifInitRpc(u32 mode);
s32 GetThreadId(void);
void sceSifSetRpcQueue(void *q, s32 thread);
void sceSifRegisterRpc(void *serve, s32 cmd, void *(*func)(s32, void *, s32), void *buf,
        void *cfunc, void *cbuf, void *q);
void *sceSifRpcLoop(void *q);

/* func_001D7EC0_ */
void SndDrv_CallRpcSyncWait(void) {
    u8 *d;
    s32 r, t;
    s32 n;
    s32 i;

    d = (u8 *)(((u32)sound_driver_call_bss_004B7A40 & 0x0FFFFFFF) | 0x20000000);
    n = 10000000;
    goto check;
loop:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
check:
    t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
    r = 1;
    if (t == r) {
        goto loop;
    }
out:
    if (r < 0) {
        return;
    }
    if (sound_driver_call_bss_004B7CB0) {
        for (i = 0; i < 0x200; i++) {
            d[i] = sound_driver_call_bss_004B7CB0[i];
        }
    }
    SndDrv_CallRpc(0, 1, 0x200, 0, 0x80000);
}

void SndDrv_CallRpcSyncWaitB(void) {
    s32 r, t;
    s32 n;
    s32 i;

    n = 10000000;
    goto check;
loop:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
check:
    t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
    r = 1;
    if (t == r) {
        goto loop;
    }
out:
    if (r >= 0) {
        SndDrv_CallRpc(0, 1, 0, 0x200, 0x70000);
    }
    for (i = 0x1FF; i >= 0; i--) {
        sound_driver_call_bss_004B7CB0[i] = sound_driver_call_bss_004B7A40[i];
    }
}

void SndDrv_SetParam(s32 d, s32 e) {
    SndDrv_CallArgs(0, 1, 0x60000, (u16)d, (u16)e);
}

s32 SndDrv_AllocIopBuffer(s32 size) {
    s32 r, t;
    s32 n;
    s32 v;
    s32 p = 0;

    n = 10000000;
    goto check;
loop:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
check:
    t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
    r = 1;
    if (t == r) {
        goto loop;
    }
out:
    if (r < 0) {
        v = -1;
    } else {
        v = SndDrv_CallRpc(0, 1, 0, 4, 0x30000);
    }
    if (v >= size) {
        p = sceSifAllocIopHeap(size);
    } else {
        n = 10000000;
        goto check2;
loop2:
        if (n < 0) {
            printf(D_001FE6C0);
            r = -1;
            goto out2;
        }
        n--;
check2:
        t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
        r = 1;
        if (t == r) {
            goto loop2;
        }
out2:
        if (r >= 0) {
            SndDrv_CallRpc(0, 1, 0, 4, 0x30000);
        }
    }
    return p;
}

static inline s32 st(void) {
    TP tp;
    s32 id;

    tp.entry = SndDrv_RpcServerThread;
    tp.initPriority = 0x30;
    tp.stack = D_004B7EF0;
    tp.stackSize = 0x2000;
    tp.gpReg = &_gp;
    id = CreateThread(&tp);
    if (id >= 0) {
        sound_driver_call_sdata_00201E38 = id;
        StartThread(id, 0);
        return 1;
    }
    return 0;
}

s32 SndDrv_StartThread(void) {
    s32 r, t;
    s32 n;

    if (sound_driver_call_sbss_00202300[0] == 0) {
        if (st() != 0) {
            n = 10000000;
            goto check;
loop:
            if (n < 0) {
                printf(D_001FE6C0);
                r = -1;
                goto out;
            }
            n--;
check:
            t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
            r = 1;
            if (t == r) {
                goto loop;
            }
out:
            if (r >= 0) {
                SndDrv_CallRpc(0, 1, 0, 4, 0x20000);
            }
            sound_driver_call_sbss_00202300[0] = 1;
        }
        return 1;
    }
    return 0;
}

/* Store a word into the table at 0x4B7EB0. */

void SndDrv_SetCallback(int index, int value) {
    sound_driver_call_bss_004B7EB0[index] = value;
}

s32 *SndDrv_GetRecvBuffer(void) {
    return ((s32 *)sound_driver_call_bss_004B7A40);
}

s32 SndDrv_CallWithData(s32 a, s32 b, s32 c, s32 d, s32 e, void *src) {
    u8 *dst = (u8 *)(((u32)sound_driver_call_bss_004B7A40 & 0x0FFFFFFF) | 0x20000000);
    s32 n = 10000000;
    s32 r;
    s32 i;

    goto cond;
body:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
cond: {
    s32 t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);

    r = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (r < 0) {
        return -1;
    }
    if (src != NULL) {
        for (i = 0; i < c; i++) {
            dst[i] = ((u8 *)src)[i];
        }
    }
    return SndDrv_CallRpc(a, b, c, d, e);
}

s32 SndDrv_Call1(s32 a, s32 b, s32 c, s32 d) {
    s32 n = 10000000;
    s32 r;

    goto cond;
body:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
cond: {
    s32 t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);

    r = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (r < 0) {
        return -1;
    }
    *(s32 *)(((u32)sound_driver_call_bss_004B7A40 & 0x0FFFFFFF) | 0x20000000) = d;
    return SndDrv_CallRpc(a, b, 4, 4, c);
}

s32 SndDrv_Call(s32 a0, s32 a1, s32 a2) {
    s32 r, t;
    s32 n;

    n = 10000000;
    goto check;
loop:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
check:
    t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);
    r = 1;
    if (t == r) {
        goto loop;
    }
out:
    if (r < 0) {
        return -1;
    }
    return SndDrv_CallRpc(a0, a1, 0, 4, a2);
}

#define va_start(ap, parm)                     \
    ((ap) = (char *)__builtin_next_arg(parm) - \
            ((__builtin_args_info(2) >= 8) ? 0 : (8 - __builtin_args_info(2)) * 8))
#define va_arg(ap, T) (*(T *)(((ap) += 8) - 8))

s32 SndDrv_CallArgs(s32 a, s32 b, s32 c, ...) {
    s32 cnt;
    s32 *p;
    s32 r;
    va_list ap;

    p = (s32 *)(((u32)sound_driver_call_bss_004B7A40 & 0x0FFFFFFF) | 0x20000000);
    cnt = 10000000;
    goto chk;
top:
    if (cnt < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    cnt--;
chk:
    if (sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0) == 1) {
        goto top;
    }
    r = 1;
out:
    if (r < 0) {
        return -1;
    }
    va_start(ap, c);
    p[0] = va_arg(ap, s32);
    p[1] = va_arg(ap, s32);
    p[2] = va_arg(ap, s32);
    p[3] = va_arg(ap, s32);
    p[4] = va_arg(ap, s32);
    p[5] = va_arg(ap, s32);
    p[6] = va_arg(ap, s32);
    p[7] = va_arg(ap, s32);
    return SndDrv_CallRpc(a, b, 0x20, 4, c);
}

void SndDrv_SetPan(s32 a, u16 b, u16 c) {
    SndDrv_CallArgs(0, 1, 0x40000, a, b, c);
}

s32 SndDrv_IsInitialized(void) {
    return sound_driver_call_sbss_002022FC;
}

s32 SndDrv_Shutdown(void) {
    if ((sound_driver_call_sbss_002022FC != 0) && (sound_driver_call_sbss_00202300[0] != 0)) {
        TerminateThread(sound_driver_call_sdata_00201E38);
        DeleteThread(sound_driver_call_sdata_00201E38);
        sceSifRemoveRpc(sound_driver_call_bss_004B7C40, sound_driver_call_bss_004B7C90);
        sceSifRemoveRpcQueue(sound_driver_call_bss_004B7C90);
    }
    sound_driver_call_sbss_002022FC = 0;
    sound_driver_call_sbss_00202300[0] = 0;
    return 1;
}

s32 SndDrv_Bind(void) {
    s32 i;
    s32 r;

    if (sound_driver_call_sbss_002022FC == 1) {
        return 0;
    }
    sound_driver_call_sbss_00202300[0] = 0;
    do {
        sceSifBindRpc(&sound_driver_call_bss_004B9EF0, 0x101A, 0);
    } while (sound_driver_call_bss_004B9EF0.serve == 0);
    i = 10000000;
    goto cond;
body:
    if (i < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto done;
    }
    i--;
cond:
    if (sceSifCheckStatRpc(&sound_driver_call_bss_004B9EF0) == 1) {
        goto body;
    }
    r = 1;
done:
    if (r >= 0) {
        SndDrv_CallRpc(0, 1, 0, 4, 0x10000);
    }
    sound_driver_call_sbss_002022FC = 1;
    return 1;
}

s32 SndDrv_CallRpc(s32 a, s32 b, s32 c, s32 d, u32 e) {
    s32 m;
    s32 *buf;
    s32 n;
    s32 r;

    m = !(b != 0);
    buf = ((s32 *)sound_driver_call_bss_004B7A40);
    c = (c + 0xF) & ~0xF;
    if (c > 0x200) {
        c = 0x200;
    }
    d = (d + 0xF) & ~0xF;
    if (d > 0x200) {
        d = 0x200;
    }
    n = 10000000;
    goto cond;
body:
    if (n < 0) {
        printf(D_001FE6C0);
        r = -1;
        goto out;
    }
    n--;
cond: {
    s32 t = sceSifCheckStatRpc((s32 *)&sound_driver_call_bss_004B9EF0);

    r = 1;
    if (t == 1) {
        goto body;
    }
}
out:
    if (r < 0) {
        return -1;
    }
    sceSifCallRpc((s32 *)&sound_driver_call_bss_004B9EF0,
            ((a << 28) & 0xF0000000) | (e & 0x0FFFFFFF), m, buf, c, buf, d, 0, 0);
    return buf[0];
}

/* SIF RPC server entry. The top four bits of fno pick a handler from the
 * table SndDrv_SetCallback fills; its reply is copied into the
 * reply buffer, whose first word is cleared first. The buffer is volatile:
 * that is what keeps its address out of the copy loop's registers. */
typedef void *(*SndDrvRpcHandler)(u32 fno, void *data, s32 size, s32 *replySize);

extern volatile s32 sound_driver_call_bss_004B7740[0x40];

static inline void SndDrv_CopyBytes(void *dst, void *src, s32 size) {
    s32 i;

    for (i = 0; i < size; i++) {
        ((s8 *)dst)[i] = ((s8 *)src)[i];
    }
}

void *SndDrv_RpcServerFunc(s32 fno, void *data, s32 size) {
    u32 handler = ((u32)fno & 0xF0000000) >> 28;
    s32 replySize;
    void *reply;

    sound_driver_call_bss_004B7740[0] = 0;
    if (handler != 0 && sound_driver_call_bss_004B7EB0[handler] != 0) {
        replySize = 0;
        reply = ((SndDrvRpcHandler)sound_driver_call_bss_004B7EB0[handler])(
                (u32)fno & 0x0FFFFFFF, data, size, &replySize);
        SndDrv_CopyBytes((void *)sound_driver_call_bss_004B7740, reply, replySize);
    }
    return (void *)sound_driver_call_bss_004B7740;
}

void SndDrv_RpcServerThread(void) {
    sceSifInitRpc(0);
    sceSifSetRpcQueue(sound_driver_call_bss_004B7C90, GetThreadId());
    sceSifRegisterRpc(sound_driver_call_bss_004B7C40, 0x102A, SndDrv_RpcServerFunc,
            sound_driver_call_bss_004B7840, NULL, NULL, sound_driver_call_bss_004B7C90);
    sceSifRpcLoop(sound_driver_call_bss_004B7C90);
}

s32 sound_driver_call_sdata_00201E38 = -1;
