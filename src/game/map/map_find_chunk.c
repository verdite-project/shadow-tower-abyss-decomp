#include "common.h"

#pragma readonly_strings on

typedef struct {
    u32 id;
    s32 size;
    u32 flags : 8;
    u32 childOffset : 24;
    u16 headerSize;
    u16 childCount;
} MapChunk;

typedef struct {
    s32 reserved;
    s32 size;
    s32 count;
    s32 headerSize;
} MapChunkData;

typedef struct {
    u8 pad00[0x28];
    s32 parOffset, objOffset, chrOffset, iteOffset, ltdOffset, ltpOffset, seOffset;
    s32 unused44, sfxOffset, grpOffset, sysOffset, fogOffset, effOffset;
    s32 omdOffset, routeOffset, scrOffset, msgOffset;
    s16 parCount, objCount, chrCount, iteCount, ltdCount, ltpCount;
    s16 sfxCount, seCount, fogCount, effCount, omdCount;
} MapChunkIndex;

typedef struct {
    u8 pad00[0xBA];
    u16 fieldBA;
} SystemChunk;

#define CHUNK_ID(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define CHUNK_TAG(s) CHUNK_ID((s)[0], (s)[1], (s)[2], (s)[3])

static inline s32 payloadOffset(MapChunkData *data, s32 base) {
    return (s32)((u8 *)((u32)data + sizeof(*data)) + ((data->headerSize + 15) & ~15)) - base;
}

MapChunk *Map_FindChunk_0_001B6190(MapChunkIndex *index, MapChunk *root, s32 base) {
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
                    index->parOffset = payloadOffset(data, base);
                    index->parCount = data->count;
                    break;
                case CHUNK_ID('O', 'B', 'J', 'a'):
                    index->objOffset = payloadOffset(data, base);
                    index->objCount = data->count;
                    break;
                case CHUNK_ID('C', 'H', 'R', 'a'):
                    index->chrOffset = payloadOffset(data, base);
                    index->chrCount = data->count;
                    break;
                case CHUNK_ID('I', 'T', 'E', 'a'):
                    index->iteOffset = payloadOffset(data, base);
                    index->iteCount = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'D', 'a'):
                    index->ltdOffset = payloadOffset(data, base);
                    index->ltdCount = data->count;
                    break;
                case CHUNK_ID('F', 'O', 'G', 'a'):
                    index->fogOffset = payloadOffset(data, base);
                    index->fogCount = data->count;
                    break;
                case CHUNK_ID('E', 'F', 'F', 'a'):
                    index->effOffset = payloadOffset(data, base);
                    index->effCount = data->count;
                    break;
                case CHUNK_ID('L', 'T', 'P', 'a'):
                    index->ltpOffset = payloadOffset(data, base);
                    index->ltpCount = data->count;
                    break;
                case CHUNK_ID('S', 'E', '_', 'a'):
                    index->seOffset = payloadOffset(data, base);
                    index->seCount = data->count;
                    break;
                case CHUNK_ID('S', 'F', 'X', 'b'):
                    index->sfxOffset = payloadOffset(data, base);
                    index->sfxCount = data->count;
                    break;
                case CHUNK_ID('G', 'R', 'P', 'a'):
                    index->grpOffset = payloadOffset(data, base);
                    break;
                case CHUNK_ID('S', 'C', 'R', 'a'):
                    index->scrOffset = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->scrOffset = 0;
                    }
                    break;
                case CHUNK_ID('S', 'Y', 'S', 'a'): {
                    SystemChunk *system;

                    index->sysOffset = payloadOffset(data, base);
                    system = (SystemChunk *)(base + index->sysOffset);
                    if (system->fieldBA == 0) {
                        system->fieldBA = 3000;
                    }
                    break;
                }
                case CHUNK_ID('R', 'O', 'U', 'T'):
                    index->routeOffset = payloadOffset(data, base);
                    if (data->size == 0) {
                        index->routeOffset = 0;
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
                    index->msgOffset = payloadOffset(data, base);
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
                    index->omdOffset = payloadOffset(data, base);
                    index->omdCount = data->count;
                    break;
                case CHUNK_ID('S', 'T', 'A', 'M'):
                    break;
                }
            }
        }
    }
    return objects;
}