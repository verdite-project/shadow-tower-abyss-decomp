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
                    index->x28i = payloadOffset(data, base);
                    index->x6Cs = data->count;
                    break;
                case CHUNK_ID('O', 'B', 'J', 'a'):
                    index->x2C = payloadOffset(data, base);
                    index->x6Es = data->count;
                    break;
                case CHUNK_ID('C', 'H', 'R', 'a'):
                    index->x30 = payloadOffset(data, base);
                    index->x70s = data->count;
                    break;
                case CHUNK_ID('I', 'T', 'E', 'a'):
                    index->x34 = payloadOffset(data, base);
                    index->x72s = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'D', 'a'):
                    index->x38 = payloadOffset(data, base);
                    index->x74s = data->count;
                    break;
                case CHUNK_ID('F', 'O', 'G', 'a'):
                    index->x54 = payloadOffset(data, base);
                    index->x7Cs = data->count;
                    break;
                case CHUNK_ID('E', 'F', 'F', 'a'):
                    index->x58 = payloadOffset(data, base);
                    index->x7Es = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'P', 'a'):
                    index->x3C = payloadOffset(data, base);
                    index->x76s = data->count;
                    break;
                case CHUNK_ID('S', 'E', '_', 'a'):
                    index->x40 = payloadOffset(data, base);
                    index->x7As = data->count;
                    break;
                case CHUNK_ID('S', 'F', 'X', 'b'):
                    index->x48 = payloadOffset(data, base);
                    index->x78s = data->count;
                    break;
                case CHUNK_ID('G', 'R', 'P', 'a'):
                    index->x4C = payloadOffset(data, base);
                    break;
                case CHUNK_ID('S', 'C', 'R', 'a'):
                    index->x64 = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->x64 = 0;
                    }
                    break;
                case CHUNK_ID('S', 'Y', 'S', 'a'): {
                    SystemChunk *system;

                    index->x50 = payloadOffset(data, base);
                    system = (SystemChunk *)(base + index->x50);
                    if (system->fieldBA == 0) {
                        system->fieldBA = 3000;
                    }
                    break;
                }
                case CHUNK_ID('R', 'O', 'U', 'T'):
                    index->x60 = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->x60 = 0;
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
                    index->x68 = payloadOffset(data, base);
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
                    index->x5C = payloadOffset(data, base);
                    index->x80s = data->count;
                    break;
                case CHUNK_ID('S', 'T', 'A', 'M'):
                    break;
                }
            }
        }
    }
    return objects;
}
