#include "game/map.h"

typedef struct {
    s32 reserved;
    s32 size;
    s32 count;
    s32 headerSize;
} MapChunkData;

typedef struct {
    u8 pad00[0xBA];
    u16 fieldBA;
} SystemChunk;

#define CHUNK_ID(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define CHUNK_TAG(s) CHUNK_ID((s)[0], (s)[1], (s)[2], (s)[3])

static inline s32 payloadOffset(MapChunkData *data, s32 base) {
    return (s32)((u8 *)((u32)data + sizeof(*data)) + ((data->headerSize + 15) & ~15)) - base;
}

MapChunk *Map_FindChunk(MapObjArea *index, s32 root_in, s32 base) {
    MapChunk *root = (MapChunk *)root_in;
    u32 i;
    u32 j;
    MapChunk *section;
    MapChunk *objects = NULL;

    if (root->id != CHUNK_ID('S', 'T', 'A', 'M')) {
        return NULL;
    }
    section = (MapChunk *)((u8 *)root + root->childOffset);
    for (i = 0; i < root->childCount; section = (MapChunk *)((u8 *)section + section->size), i++) {
        if (section->id == CHUNK_TAG("STMI")) {
            MapChunk *chunk;

            j = 0;
            chunk = (MapChunk *)((u8 *)section + section->childOffset);
            for (; j < section->childCount; j++, chunk = (MapChunk *)((u8 *)chunk + chunk->size)) {
                MapChunkData *data = (MapChunkData *)(chunk + 1);

                switch (chunk->id) {
                case CHUNK_ID('P', 'A', 'R', 'a'):
                    index->par_offset = payloadOffset(data, base);
                    index->part_count = data->count;
                    break;
                case CHUNK_ID('O', 'B', 'J', 'a'):
                    index->obj_offset = payloadOffset(data, base);
                    index->entry_count = data->count;
                    break;
                case CHUNK_ID('C', 'H', 'R', 'a'):
                    index->chr_offset = payloadOffset(data, base);
                    index->spawn_count = data->count;
                    break;
                case CHUNK_ID('I', 'T', 'E', 'a'):
                    index->ite_offset = payloadOffset(data, base);
                    index->ite_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'D', 'a'):
                    index->ltd_offset = payloadOffset(data, base);
                    index->ltd_count = data->count;
                    break;
                case CHUNK_ID('F', 'O', 'G', 'a'):
                    index->fog_offset = payloadOffset(data, base);
                    index->fog_count = data->count;
                    break;
                case CHUNK_ID('E', 'F', 'F', 'a'):
                    index->eff_offset = payloadOffset(data, base);
                    index->eff_count = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'P', 'a'):
                    index->ltp_offset = payloadOffset(data, base);
                    index->ltp_count = data->count;
                    break;
                case CHUNK_ID('S', 'E', '_', 'a'):
                    index->se_offset = payloadOffset(data, base);
                    index->se_count = data->count;
                    break;
                case CHUNK_ID('S', 'F', 'X', 'b'):
                    index->sfx_offset = payloadOffset(data, base);
                    index->sfx_count = data->count;
                    break;
                case CHUNK_ID('G', 'R', 'P', 'a'):
                    index->grp_offset = payloadOffset(data, base);
                    break;
                case CHUNK_ID('S', 'C', 'R', 'a'):
                    index->scr_offset = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->scr_offset = 0;
                    }
                    break;
                case CHUNK_ID('S', 'Y', 'S', 'a'): {
                    SystemChunk *system;

                    index->sys_offset = payloadOffset(data, base);
                    system = (SystemChunk *)(base + index->sys_offset);
                    if (system->fieldBA == 0) {
                        system->fieldBA = 3000;
                    }
                    break;
                }
                case CHUNK_ID('R', 'O', 'U', 'T'):
                    index->rout_offset = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->rout_offset = 0;
                    }
                    break;
                }
            }
        }
        if (section->id == CHUNK_TAG("STEM")) {
            MapChunk *chunk;

            j = 0;
            chunk = (MapChunk *)((u8 *)section + section->childOffset);
            for (; j < section->childCount; j++, chunk = (MapChunk *)((u8 *)chunk + chunk->size)) {
                MapChunkData *data = (MapChunkData *)(chunk + 1);

                switch (chunk->id) {
                case CHUNK_ID('M', 'S', 'G', 'a'):
                    index->msg_offset = payloadOffset(data, base);
                    break;
                }
            }
        }
        if (section->id == CHUNK_TAG("STOI")) {
            MapChunk *chunk;

            objects = section;
            j = 0;
            chunk = (MapChunk *)((u8 *)section + section->childOffset);
            for (; j < section->childCount; j++, chunk = (MapChunk *)((u8 *)chunk + chunk->size)) {
                MapChunkData *data = (MapChunkData *)(chunk + 1);

                switch (chunk->id) {
                case CHUNK_ID('O', 'M', 'D', 'a'):
                    index->node_offset = payloadOffset(data, base);
                    index->animation_count = data->count;
                    break;
                case CHUNK_ID('S', 'T', 'A', 'M'):
                    break;
                }
            }
        }
    }
    return objects;
}
