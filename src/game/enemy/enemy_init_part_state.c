#include "actor.h"

typedef struct {
    u8 padBits : 6;
    u8 active : 1;
    u8 lastBit : 1;
} PartFlags;

extern s32 sfx_all_sbss_00201F2C;

enum {
    PART_STRIDE = 0x140,
    BANK_HEADER_SIZE = 0x200,
    PART_FLAGS_OFFSET = 0x1F8
};

static inline s32 bankSize(MdlInst *model) {
    return model->bone_count * PART_STRIDE + BANK_HEADER_SIZE;
}

static inline PartFlags *partFlags(u8 *bank, s32 index) {
    return (PartFlags *)(bank + index * PART_STRIDE + PART_FLAGS_OFFSET);
}

void Enemy_InitPartState(Actor *actor, u8 index) {
    s32 currentIndex;
    u8 *currentData;
    s32 currentOffset;
    u8 *otherData;
    s32 otherIndex;
    u8 *otherBase;
    u8 count;

    currentIndex = actor->part_defs[index]->unk_2A + 1;
    currentData = (*actor->body->inst)->data;
    currentOffset = sfx_all_sbss_00201F2C * bankSize(*actor->body->inst);
    otherData = (*actor->body->inst)->data;
    otherIndex = actor->part_defs[index]->unk_2A + 1;
    otherBase = otherData + !sfx_all_sbss_00201F2C * bankSize(*actor->body->inst);
    if (partFlags(currentData + currentOffset, currentIndex)->active ||
            partFlags(otherBase, otherIndex)->active) {
        u8 i;

        partFlags(currentData + currentOffset, currentIndex)->active = 0;
        partFlags(otherBase, otherIndex)->active = 0;
        count = actor->unk_80;
        for (i = 0; i < count; i++) {
            if (actor->pad_520[i] == index) {
                for (; i < actor->unk_80 - 1; i++) {
                    actor->pad_520[i] = actor->pad_520[i + 1];
                }
                actor->unk_80--;
                return;
            }
        }
    }
}
