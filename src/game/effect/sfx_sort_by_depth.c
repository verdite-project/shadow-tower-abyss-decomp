#include "game/data.h"
#include "game/core.h"
#include "sdk/libvu0.h"
#include "game/entity.h"

typedef struct {
    Vec position;
    u8 pad10[0x110];
} SfxInstance;

extern FxLink *sfx_system_sbss_00201FD4;
extern SfxInstance *sfx_system_sbss_00201FC0;

static inline void finishSwap(u16 left, u16 right) {
    sfx_system_sbss_00201FD4[left].next = sfx_system_sbss_00201FD4[right].next;
    sfx_system_sbss_00201FD4[left].prev = right;
    sfx_system_sbss_00201FD4[right].next = left;
}

static inline void swapAdjacent(u16 left, u16 right) {
    if (sfx_system_sbss_00201FD4[left].prev != 0xFFFF) {
        sfx_system_sbss_00201FD4[sfx_system_sbss_00201FD4[left].prev].next = right;
    }
    sfx_system_sbss_00201FD4[right].prev = sfx_system_sbss_00201FD4[left].prev;
    if (sfx_system_sbss_00201FD4[right].next != 0xFFFF) {
        sfx_system_sbss_00201FD4[sfx_system_sbss_00201FD4[right].next].prev = left;
    }
    finishSwap(left, right);
}

void Sfx_SortByDepth(u16 id) {
    u16 cursor;
    s32 swapped;
    u16 left;
    u16 right;
    s32 next;
    Mtx inverseRotation;
    Mtx transform;
    Vec leftPosition;
    Vec rightPosition;

    if (id == 0xFFFF) {
        return;
    }
    Actor_BuildRotMatrix(player_sbss_002022E4, &inverseRotation);
    sceVu0InversMatrix(&inverseRotation, &inverseRotation);
    sceVu0MulMatrix(&transform, &D_002229D0, &inverseRotation);
    cursor = sfx_all_sdata_00201CA4;
    do {
        swapped = 0;
        while ((next = sfx_system_sbss_00201FD4[cursor].next) != 0xFFFF) {
            right = next;
            left = (u16)cursor;
            sceVu0CopyVector(&leftPosition, &sfx_system_sbss_00201FC0[left].position);
            sceVu0CopyVector(&rightPosition, &sfx_system_sbss_00201FC0[right].position);
            sceVu0ApplyMatrix(&leftPosition, &transform, &leftPosition);
            sceVu0ApplyMatrix(&rightPosition, &transform, &rightPosition);
            if (rightPosition.z / rightPosition.w < leftPosition.z / leftPosition.w) {
                if (sfx_system_sbss_00201FD4[left].prev == 0xFFFF) {
                    sfx_all_sdata_00201CA4 = right;
                }
                swapAdjacent((u16)left, (u16)right);
                swapped = 1;
            } else {
                cursor = right;
            }
        }
    } while (swapped);
}
