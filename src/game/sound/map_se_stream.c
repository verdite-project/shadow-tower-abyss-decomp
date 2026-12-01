#include "game/core.h"
#include "sdk/string.h"
#include "game/sound.h"

typedef struct {
    s32 x0;
    s32 h;
    s32 x8;
    s32 xC;
    s32 *x10;
    s32 x14;
    s32 x18;
    char name[0x100];
} E;

typedef struct {
    s32 x0;
    s32 x4;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 4;
} S;

typedef struct {
    u8 p0[0x14];
    s32 x14;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 6;
} P;

typedef struct {
    u8 b0 : 3;
    u8 b3 : 3;
    u8 b6 : 2;
} G;

typedef struct {
    s32 x0;
    s32 h;
    char p8[0x114];
} E_ImageLoader_Init;

typedef struct Ch {
    s32 x0;
    s32 x4;
    u32 type : 8;
    u32 off : 24;
    u16 xC;
    u16 xE;
} Ch;

extern E map_se_stream_bss_004BB110[16];
extern S map_se_stream_bss_004BB050[];
extern P *map_se_stream_sbss_002023B0;
extern s32 map_se_stream_sdata_00201E54;
extern G D_00222A54[];
extern s32 load_buf_00270F40[];

void *Pool_Alloc(void *, s32);
s32 Task_KillWrap(s32);
s32 Task_SetPriorityWrap(char *, s32, s32 *);
void File_Close(F_File_Close *);
F_Arc_FindByHash *Arc_FindByHash(s32);
void Pool_Free(void *, void *);
void Task_Register(void (*f)(void));

void MapSe_StreamUpdate(void) {
    S *s;
    E *e;
    s32 i;
    s32 h;
    u32 n;

    if (map_se_stream_sbss_002023B0 != NULL &&
            (!map_se_stream_sbss_002023B0->b1 || map_se_stream_sbss_002023B0->x14 == 0)) {
        if (map_se_stream_sdata_00201E54 == -1) {
            for (i = 0; i < 16; i++) {
                if (map_se_stream_bss_004BB110[i].x0 == 0 &&
                        map_se_stream_bss_004BB110[i].x18 != 0) {
                    map_se_stream_sdata_00201E54 = i;
                    return;
                }
            }
            return;
        }
        e = &map_se_stream_bss_004BB110[map_se_stream_sdata_00201E54];
        s = &map_se_stream_bss_004BB050[map_se_stream_sdata_00201E54];
        if (e->x10 == NULL) {
            if (&e->x8 != NULL) {
                h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(e->name)));
                e->x8 = File_GetSectorOrSize((void *)(h));
                File_Close((F_File_Close *)(h));
            }
            e->h = Task_SetPriorityWrap(e->name, 0xFE, load_buf_00270F40);
            e->x10 = (s32 *)Pool_Alloc((void *)(map_se_stream_sbss_002023B0), e->x8);
            Task_FlushWrap(e->h, 0);
            e->xC = 0;
            s->b1 = 1;
            return;
        }
        switch ((u8)Task_KillWrap(e->h)) {
        case 0:
            break;
        case 5:
            n = e->x8 - e->xC;
            n = (n > 0x80000) ? 0x80000 : n;
            memcpy((void *)(*e->x10 + e->xC), load_buf_00270F40, n);
            e->xC += n;
            Task_RemoveWrap(e->h);
            break;
        case 3:
        case 6:
            if (e->x0 == 0) {
                s->x0 = (s32)map_se_stream_bss_004BB110[map_se_stream_sdata_00201E54].x10;
                s->b1 = 0;
                s->b0 = 1;
                i = map_se_stream_sdata_00201E54;
                if (map_se_stream_bss_004BB110[i].h) {
                    Task_RunWrap(map_se_stream_bss_004BB110[i].h);
                    map_se_stream_bss_004BB110[i].h = 0;
                }
                memset(&map_se_stream_bss_004BB110[i], 0, 0x11C);
                e->x0 = 1;
                e->x18 = 0;
                map_se_stream_sdata_00201E54 = -1;
            }
            break;
        case 1:
        case 2:
        case 4:
            D_00222A54[0].b3 = 4;
            break;
        }
    }
}

S *ImageLoader_Request(const char *name, s32 idx) {
    S *s;

    s = &map_se_stream_bss_004BB050[idx];
    if (s->x0) {
        if (s->x0 && s->b0) {
            Pool_Free((void *)((*(s32 *)&map_se_stream_sbss_002023B0)), (void *)(s->x0));
            s->x0 = 0;
            s->b0 = 0;
            s->b1 = 0;
            s->b2 = 0;
            s->b3 = 1;
        }
        if (s->x0) {
            Pool_Free((void *)((*(s32 *)&map_se_stream_sbss_002023B0)), (void *)(s->x0));
        }
        if (map_se_stream_bss_004BB110[idx].h) {
            Task_RunWrap(map_se_stream_bss_004BB110[idx].h);
            map_se_stream_bss_004BB110[idx].h = 0;
        }
        memset(&map_se_stream_bss_004BB110[idx], 0, 0x11C);
    }
    strcpy(map_se_stream_bss_004BB110[idx].name, name);
    s->b0 = 0;
    s->b1 = 1;
    s->b2 = 0;
    map_se_stream_bss_004BB110[idx].x18 = 1;
    return s;
}

void ImageLoader_SetFlag(s32 *arg0_in) {
    s32 arg0 = (s32)arg0_in;

    (*(s32 *)&map_se_stream_sbss_002023B0) = arg0;
}

void ImageLoader_Init(void) {
    s32 i;
    E_ImageLoader_Init *e;

    memset((E_ImageLoader_Init *)map_se_stream_bss_004BB110, 0, 0x11C0);
    memset(map_se_stream_bss_004BB050, 0, 0xC0);
    Task_Register(MapSe_StreamUpdate);
    e = ((E_ImageLoader_Init *)map_se_stream_bss_004BB110);
    for (i = 0; i < 16; i++, e++) {
        if (e->h) {
            Task_RunWrap(e->h);
            e->h = 0;
        }
        memset(e, 0, 0x11C);
    }
}

void MapSe_BindBank(Ch *a0, s32 a1) {
    u32 i;
    u32 j;
    Ch *c;
    Ch *d;

    switch (a0->x0) {
    case 0x4D415453:
        c = (Ch *)((u8 *)a0 + a0->off);
        for (i = 0; i < a0->xE; i++) {
            if (c->x0 ==
                    ("STSE"[0] | (("STSE")[1] << 8) | (("STSE")[2] << 16) | (("STSE")[3] << 24))) {
                d = (Ch *)((u8 *)c + c->off);
                for (j = 0; j < c->xE; j++) {
                    switch (d->x0) {
                    case 0x61444E53:
                        Snd_SetStreamParamF054((u8 *)d - (u8 *)a1, 0);
                        break;
                    case 0x62444E53:
                        Snd_SetStreamParamF064((u8 *)d - (u8 *)a1, 0);
                        break;
                    }
                    d = (Ch *)((u8 *)d + d->x4);
                }
            }
            c = (Ch *)((u8 *)c + c->x4);
        }
    }
}

/* .rodata */
const char map_se_stream_rodata_001FE8A0[0x10] = "se/m%3.03ds.mse\000";
/* .bss */
E map_se_stream_bss_004BB110[16];
S map_se_stream_bss_004BB050[0xc0 / sizeof(S)];
