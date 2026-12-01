#ifndef GAME_COLLISION_MESH_H
#define GAME_COLLISION_MESH_H

#include "common.h"

enum {
    MESH_COUNTS = 0,
    MESH_VERTICES = 1,
    MESH_BOUNDS = 2,
    MESH_STRIP_OFFSETS = 4,
    MESH_STRIP_BOUNDS = 12,
    MESH_HEADER_WORDS = 20
};

typedef struct {
    u16 vertexCount;
    u16 pad02;
    s32 vertexOffset;
    u8 pad08[0x18];
} CollMeshStrip;

typedef struct {
    Vec position;
    Vec normal;
    u8 pad20[0x10];
} CollMeshVertex;

typedef struct {
    Vec contact[2]; /* point and normal */
    void *model;
    u16 *groupCounts;
    CollMeshStrip *strip;
    CollMeshVertex *vertex;
    void *object;
    void *section;
    void *element;
    s32 part;
} CollMeshHit;

typedef s32 CollMeshOffsets[MESH_HEADER_WORDS];

s32 Coll_CapsuleVsMesh(
        CollMeshHit *, CollMeshOffsets, u8 *, CollisionVector, CollisionVector, Mtx *, u8, u8);
s32 Coll_SphereVsMesh(CollMeshHit *, CollMeshOffsets, u8 *, CollisionVector, Mtx *, u8, u8);
#endif
