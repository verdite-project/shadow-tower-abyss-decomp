#include "game/mdl.h"
#include "sdk/libvu0.h"
#include "sdk/string.h"
#include "sdk/eekernel.h"
#include "game/core.h"

void *Pool_Alloc(void *, s32);

extern Mtx mdl_create_instance_data_001F2340[];

MdlInst **Mdl_CreateInstance(s32 *pool, MdlRes **sourceHandle, s32 firstNode, s32 count) {
    s8 *entry;
    s32 nodeCount;
    MdlInst *instance;
    s32 size;
    MdlInst **instanceHandle;
    s32 i;
    s32 j;
    MdlFrame *blk;
    u8 *base;
    MdlRes *src;
    s32 entries;
    s32 v;
    u8 parentIndex;
    MdlMesh *e;

    src = *sourceHandle;
    nodeCount = 0;
    if (firstNode == -1) {
        firstNode = 0;
        if (count == -1) {
            nodeCount = src->meshCount;
        }
    }
    if (count != -1) {
        nodeCount = count;
    }
    FlushCache(0);
    size = (nodeCount * 0x140 + 0x200) * 2 + 0x40;
    instanceHandle = (MdlInst **)Pool_Alloc((void *)(*pool), size);
    entry = (s8 *)instanceHandle;
    if (instanceHandle == NULL) {
        return NULL;
    }
    Pool_ArrayAppend(pool + 0x34 / 4, entry);
    memset(*instanceHandle, 0, size);
    instance = *instanceHandle;
    instance->res = sourceHandle;
    instance->firstMeshs = firstNode;
    instance->boneCount = nodeCount;
    instance->x8i = 0;
    instance->xCi = 0;
    instance->x10i = 0;
    instance->x14 = 1.0f;
    instance->x18i = 0;
    instance->x1Ci = 0;
    instance->flags = 0;
    instance->x24.f.b0 = 1;
    instance->x24.f.b1 = 1;
    instance->x24.f.b2 = 1;
    instance->x24.f.b3 = 1;
    instance->x24.f.b4 = 1;
    instance->x24.f.b5 = 1;
    instance->x24hi = 0;
    src->refCount++;
    if (count == -1) {
        for (i = 0; i < 2; i++) {
            blk = (MdlFrame *)((s32)instance->data + (u32)i * (nodeCount * 0x140 + 0x200));
            base = *src->base;
            entries = (s32)src->meshes;
            sceVu0CopyMatrix(&blk->bones[0].base, mdl_create_instance_data_001F2340);
            sceVu0CopyMatrix(&blk->bones[0].m, mdl_create_instance_data_001F2340);
            blk->bones[0].index = 0xFF;
            blk->bones[0].x132 = 0xFF;
            blk->bones[0].scale = 1.0f;
            blk->x0 = src->x3Cb & 7;
            blk->x4 = 0;
            for (j = 0; j < nodeCount; j++) {
                e = (MdlMesh *)(entries + (firstNode + j) * 16);
                if (e->worldMtx == 0) {
                    sceVu0CopyMatrix(&blk->bones[j + 1].m, mdl_create_instance_data_001F2340);
                    sceVu0CopyMatrix(&blk->bones[j + 1].base, mdl_create_instance_data_001F2340);
                } else {
                    sceVu0CopyMatrix(&blk->bones[j + 1].m, (Mtx *)(base + e->worldMtx));
                    sceVu0CopyMatrix(&blk->bones[j + 1].base, (Mtx *)(base + e->localMtx));
                }
                parentIndex = (base + e->geom)[2];
                v = 0;
                if (parentIndex != 0xFF) {
                    v = parentIndex - firstNode + 1;
                    if (v <= 0) {
                        v = 0;
                    }
                }
                blk->bones[j + 1].index = j;
                blk->bones[j + 1].x132 = j;
                blk->bones[j + 1].parent = v;
                blk->bones[j + 1].scale = 1.0f;
            }
        }
    }
    return instanceHandle;
}
