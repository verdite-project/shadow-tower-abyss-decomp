#include "actor.h"
#include "obj3d.h"
#include "game/data.h"
#include "game/sound.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c8;
    s32 c;
} H;

typedef struct Ch {
    s32 x0;
    s32 x4;
    u32 type : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
    Word4 h;
} Ch;

typedef struct {
    u8 pad0[0x10];
    u8 **x10;
} Src;

extern s32 sound_bank_load_bss_0022F060[];
extern s32 sound_bank_load_bss_0022F070[];
extern s32 sound_bank_load_bss_0022F050[];
extern SndCh sound_bank_load_bss_0022CBC0[];
extern s8 D_0022EC21[];
extern s8 D_0022EC22[];
extern u8 D_0022EBDA[];
extern u8 D_0022EC15[];
extern s8 D_00201ED7;
extern u8 D_0022EC17[];
extern u32 sound_sbss_002022B8;
extern s8 sound_sbss_00201ED4;

void Pool_Free(void *, void *);
void Arc_LoadFile(s32, s8 *, s8 ***, u32 *);

/* .bss, from the top down (CodeWarrior writes it in reverse) */
s32 D_0022EC50[0xfc];

void Snd_Update(void) {
    s32 i;
    SndCh *s;
    s32 *o;
    u16 v;
    s32 w;
    s32 j;

    Se_ReadStatus();
    Se_UpdateStatus();
    if (sound_bank_load_bss_0022EC20[0]) {
        if (D_0022EC22[0] == 1) {
            if (!Bgm_Poll()) {
                sound_bank_load_bss_0022EC20[0] = 0;
            } else {
                D_0022EC21[0] -= 4;
                if (D_0022EC21[0] < 0) {
                    D_0022EC21[0] = 0;
                }
                v = (D_0022EC21[0] * 0x81) & 0xFFFF;
                Bgm_SetVolume(v, v);
                if (D_0022EC21[0] <= 0) {
                    Bgm_Update();
                }
            }
        } else if (!Bgm_Poll()) {
            sound_bank_load_bss_0022EC20[0] = 0;
        }
    }
    Bgm_UpdateWrap();
    s = sound_bank_load_bss_0022CBC0;
    i = 0;
    o = D_0022EC50;
    for (; i < 0x3F; i++) {
        if (s->x0 == 1 && s->xF == 0 && Se_IsVoiceActive(s->x1) != 1) {
            s->x0 = 0;
        }
        if (s->x0) {
            if (s->xF && s->x3 && Se_IsVoiceActive(s->x1) == 0) {
                Se_SetVoiceParams(
                        s->x1, sound_bank_load_bss_0022EBC0[s->x2 + 8], s->x4, s->x6, s->xF);
                s->x3 = 0;
            }
            switch (s->xE) {
            case 0:
                break;
            case 1:
                s->x8 -= 4;
                if (s->x8 < 4) {
                    Se_StopVoice(s->x1);
                    s->x8 = 0;
                    s->x0 = 0;
                }
                break;
            case 2:
                s->x8 -= 4;
                if (s->x8 < 4) {
                    Se_StopVoice(s->x1);
                    s->x8 = 0;
                }
                break;
            case 3:
                SndCh_Update3D(s);
                s->x6E += 4;
                if (!(s->x6E < 0x7B)) {
                    s->x6E = 0x7F;
                    s->xE = s->x6D;
                }
                s->x8 = s->x8 * s->x6E / 127;
                break;
            case 4:
                SndCh_Update3D(s);
                break;
            }
            o[0] = s->x8 * D_0022EBDA[0] / 127;
            if (!sound_bank_load_bss_0022EC14[0]) {
                o[1] = -0x100;
            } else {
                o[1] = s->xC;
            }
            o[3] = s->x3C;
        }
        s++;
        o += 4;
    }
    Se_SendVoiceParams(0x3F, D_0022EC50);
    Snd_UpdateStreams();
    if (D_0022EC15[0] && !Se_GetFlag()) {
        D_0022EC15[0] = 0;
        w = D_0022EBDA[0];
        for (j = 0; j < 4; j++) {
            Se_SetPortParam(j, w);
        }
        D_0022EBDA[0] = 0x7F;
    }
    if (D_0022EC16[0] && !Se_GetFlag() && !sound_bank_load_bss_0022EC20[0] &&
            Se_SetPortVolume(sound_bank_load_bss_0022EC3C[0])) {
        D_0022EC16[0] = 0;
    }
    if (!D_0022EC15[0]) {
        SndEmit_Update();
    }
    Se_FlushQueue();
}

void Snd_SetOutputMode(s32 arg0) {
    (*sound_bank_load_bss_0022EC14) = (s8)(arg0 % 3);
}

void Snd_StopStream3(void) {
    Snd_StopStream(3);
}

#define DATA(h) ((u8 *)((s32)(h) + 0x10) + (((h)->c + 15) & ~15))

s32 Snd_BindMapSe(void) {
    ActorCtl *s = &player_sbss_002022E4->body->ctl;
    Obj3D *o;
    Src ****p;
    u8 *base;
    Ch *c;
    s32 cnt;
    s32 i;
    s32 j;
    Ch *d;
    H *h;

    o = s->status->p0 == 0 ? s->x3C0 : s->x3C4;
    if (o == NULL || (p = (Src ****)o->x84) == NULL || *p == NULL || **p == NULL || ***p == NULL ||
            (***p)->x10 == NULL || (base = *(***p)->x10) == NULL) {
        return -1;
    }
    switch (*(s32 *)base) {
    case 0x4D415453:
        c = (Ch *)(base + ((Ch *)base)->off);
        cnt = ((Ch *)base)->xE;
        for (i = 0; i < cnt; i++) {
            if (c->x0 == ("STSE"[0] | ("STSE"[1] << 8) | ("STSE"[2] << 16) | ("STSE"[3] << 24))) {
                d = (Ch *)((u8 *)c + c->off);
                for (j = 0; j < c->xE; j++) {
                    switch (d->x0) {
                    case 0x61444E53:
                        h = (H *)d;
                        if (*(s32 *)(DATA(h) + 4) != 0) {
                            D_0022F074[0] = (u8 *)d - base;
                        } else {
                            D_0022F074[0] = 0;
                        }
                        break;
                    }
                    d = (Ch *)((u8 *)d + d->x4);
                }
                break;
            }
            c = (Ch *)((u8 *)c + c->x4);
        }
        break;
    }
    D_00201ED7 = 0;
    Se_StopGroup(3);
    if (D_0022EC43[0].f.b1) {
        sound_bank_load_bss_0022F070[0] = 0;
        sound_bank_load_bss_0022EC44[0] = 1;
        D_0022EC43[0].f.b1 = 0;
    }
    sound_bank_load_bss_0022EC48[0] = 1;
    D_0022EC43[0].f.b0 = 1;
    D_0022EC43[0].f.b2 = 0;
    return 0;
}

void Snd_StartStream1(s32 a0) {
    D_00201ED5 = 0;
    Se_StopGroup(1);
    if (D_0022EC41[0].f.b1) {
        sound_bank_load_bss_0022F050[0] = 0;
        sound_bank_load_bss_0022EC44[0] = 1;
        D_0022EC41[0].f.b1 = 0;
    }
    sound_bank_load_bss_0022EC48[0] = 1;
    D_0022EC41[0].f.b0 = 1;
    D_0022EC41[0].f.b2 = 0;
    sound_bank_load_bss_0022EC18[0] = a0 / 10;
}

void Snd_StartStream2(void) {
    if (D_0022EC17[0] == 0 && sound_sbss_002022B8 == sound_bank_load_bss_0022EC10[0]) {
        D_00201ED6 = 0;
        Se_StopGroup(2);
        if (D_0022EC42[0].f.b1) {
            sound_bank_load_bss_0022F060[0] = 0;
            sound_bank_load_bss_0022EC44[0] = 1;
            D_0022EC42[0].f.b1 = 0;
        }
        sound_bank_load_bss_0022EC48[0] = 1;
        D_0022EC17[0] = 1;
        D_0022EC42[0].f.b0 = 1;
        D_0022EC42[0].f.b2 = 0;
    }
}

s32 Snd_LoadSystemBank(s32 a) {
    s32 sz;
    u8 *p;

    sound_sbss_00201ED4 = 1;
    SndCh_StopGroup(0);
    Arc_LoadFile(0xE728760E, (s8 *)(a), (s8 ***)(&sound_start_sbss_00201EBC), (u32 *)(&sz));
    p = *sound_start_sbss_00201EBC;
    switch (*(s32 *)p) {
    case 0x4D415453:
        if (SndBank_LoadStam(p) == -1) {
            Pool_Free((void *)(a), (void *)(sound_start_sbss_00201EBC));
            return -1;
        }
    }
    Pool_Free((void *)(a), (void *)(sound_start_sbss_00201EBC));
    return 0;
}

/* .rodata */
