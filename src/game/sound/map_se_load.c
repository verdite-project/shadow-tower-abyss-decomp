#include "game/core.h"
#include "game/data.h"
#include "game/sound.h"
#include "sdk/string.h"
#include "sdk/stdio.h"
#include "sdk/eekernel.h"

typedef struct {
    u8 pad[0x14];
    s32 x14;
    u64 b0 : 1;
    u64 b1 : 1;
    u64 rest : 62;
} S22C4;

extern S22C4 *D_002022C4;
extern s32 load_buf_00270F40[];
extern s32 map_se_load_bss_004BC2D0[0x4];
extern s32 map_se_load_bss_004BC2D4[];
extern s32 map_se_load_bss_004BC2D8[];
extern s32 map_se_load_bss_004BC2DC[];
extern s32 map_se_load_bss_004BC2E0[0x4];
extern u32 map_se_load_bss_004BC2E4[];
extern u32 map_se_load_bss_004BC2E8[];

s32 Task_KillWrap(s32);
s32 Task_SetPriorityWrap(s8 *, s32, s32 *);
void File_Close(F_File_Close *);
F_Arc_FindByHash *Arc_FindByHash(s32);
void Dma_SprCopy(s32, s32 *, s32);
void MapSe_BindBank(void *, s32);
void Task_Register(void (*)());

const char map_se_stream_rodata_001FE8A0[0x10] = "se/m%3.03ds.mse\000";

void MapSe_LoadTask(void) {
    s8 buf[256];
    s32 rem;
    s32 q;
    s32 sz;
    s32 n;
    s32 h;
    s32 off;

    if (D_002022C4 == 0) {
        return;
    }
    if (D_002022C4->b1 && D_002022C4->x14 != 0) {
        return;
    }
    if (*map_se_load_bss_004BC2D0 != -1) {
        if (*map_se_load_bss_004BC2E0 != 0) {
            if ((u8)Task_KillWrap(*map_se_load_bss_004BC2E0)) {
                Task_AddWrap(*map_se_load_bss_004BC2E0);
            } else {
                Task_RunWrap(*map_se_load_bss_004BC2E0);
                *map_se_load_bss_004BC2E0 = 0;
            }
        }
        if (*map_se_load_bss_004BC2E0 == 0) {
            *map_se_load_bss_004BC2DC = 0;
            *map_se_load_bss_004BC2D4 = *map_se_load_bss_004BC2D0;
            *map_se_load_bss_004BC2D0 = -1;
            sprintf(buf, map_se_stream_rodata_001FE8A0, *map_se_load_bss_004BC2D4 / 10);
            h = (s32)Arc_FindByHash((s32)File_HashName((s8 *)(buf)));
            sz = File_GetSectorOrSize((void *)(h));
            File_Close((F_File_Close *)(h));
            *map_se_load_bss_004BC2E4 = sz;
            *map_se_load_bss_004BC2E8 = 0;
            *map_se_load_bss_004BC2E0 = Task_SetPriorityWrap(buf, 0x101, load_buf_00270F40);
            if (*map_se_load_bss_004BC2E0 == 0) {
                if (*map_se_load_bss_004BC2E0 != 0) {
                    Task_AddWrap(*map_se_load_bss_004BC2E0);
                    *map_se_load_bss_004BC2E0 = 0;
                }
                *map_se_load_bss_004BC2D8 = 0;
                *map_se_load_bss_004BC2E0 = 0;
                *map_se_load_bss_004BC2D4 = -1;
                *map_se_load_bss_004BC2D0 = -1;
                *map_se_load_bss_004BC2DC = 0;
                return;
            }
            Task_FlushWrap(*map_se_load_bss_004BC2E0, 0);
        }
    } else if (*map_se_load_bss_004BC2D4 != -1) {
        switch ((u8)Task_KillWrap(*map_se_load_bss_004BC2E0)) {
        case 0:
            break;
        case 5:
            n = *map_se_load_bss_004BC2E4 - *map_se_load_bss_004BC2E8;
            n = umin(n, 0x80000);
            q = n >> 4;
            off = q << 4;
            rem = n - off;
            FlushCache(0);
            Dma_SprCopy(*sound_bank_load_bss_00222B54 + *map_se_load_bss_004BC2E8,
                    load_buf_00270F40, q);
            if (rem > 0) {
                memcpy((void *)(*sound_bank_load_bss_00222B54 + off),
                        (s32 *)((u8 *)load_buf_00270F40 + off), rem);
            }
            *map_se_load_bss_004BC2E8 += n;
            Task_RemoveWrap(*map_se_load_bss_004BC2E0);
            break;
        case 1:
        case 2:
        case 4:
            break;
        case 3:
        case 6:
            if (*map_se_load_bss_004BC2DC == 0) {
                MapSe_BindBank(
                        (void *)(*sound_bank_load_bss_00222B54), *sound_bank_load_bss_00222B54);
                Snd_SetStreamId(*map_se_load_bss_004BC2D4);
                Snd_StartStream1(*map_se_load_bss_004BC2D4);
                *map_se_load_bss_004BC2DC = 1;
            }
            break;
        }
    }
}

void MapSe_Flush(void) {
    if ((*map_se_load_bss_004BC2E0) != 0) {
        Task_AddWrap((*map_se_load_bss_004BC2E0));
        (*map_se_load_bss_004BC2E0) = 0;
    }
    (*map_se_load_bss_004BC2D8) = 0;
    (*map_se_load_bss_004BC2E0) = 0;
    (*map_se_load_bss_004BC2D4) = -1;
    (*map_se_load_bss_004BC2D0) = -1;
    (*map_se_load_bss_004BC2DC) = 0;
}

s32 MapSe_GetState(void) {
    return map_se_load_bss_004BC2DC[0];
}

void MapSe_Request(s32 arg0, s32 arg1) {
    if ((*map_se_load_bss_004BC2D4) != arg0) {
        if ((*map_se_load_bss_004BC2D8) != 0) {
            if (arg1 != 0) {
                goto block_4;
            }
        } else {
block_4:
            (*map_se_load_bss_004BC2D0) = arg0;
            (*map_se_load_bss_004BC2D8) = arg1;
        }
    }
}

void MapSe_Init(void) {
    if ((*map_se_load_bss_004BC2E0) != 0) {
        Task_AddWrap((*map_se_load_bss_004BC2E0));
        (*map_se_load_bss_004BC2E0) = 0;
    }
    (*map_se_load_bss_004BC2D8) = 0;
    (*map_se_load_bss_004BC2E0) = 0;
    (*map_se_load_bss_004BC2D4) = -1;
    (*map_se_load_bss_004BC2D0) = -1;
    (*map_se_load_bss_004BC2DC) = 0;
    Task_Register(MapSe_LoadTask);
    memset(map_se_load_bss_004BC2D0, 0, 0x20);
    (*map_se_load_bss_004BC2D4) = -1;
    (*map_se_load_bss_004BC2D0) = -1;
}

/* .bss */
s32 map_se_load_bss_004BC2E0[0x4];
s32 map_se_load_bss_004BC2D0[0x4];
