#ifndef GAME_COLLISION_MESH_H
#define GAME_COLLISION_MESH_H

#include "common.h"
#include "game/map_object_records.h"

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

/* What a collision query hit: the contact, the mesh triangle, and the area, placed object and
   model part it belongs to (entry and state are NULL for the area's own mesh). */
typedef struct {
    Vec contact[2]; /* point and normal */
    MdlRes *model;
    u16 *group_counts; /* non-NULL once something was hit */
    CollMeshStrip *strip;
    CollMeshVertex
            *vertex; /* the triangle's vertex record; its position.w holds the surface bytes */
    MapObjArea *object;
    MapObjEntry *entry;
    MapObjState *state;
    s32 part; /* index into object->parts, -1 none */
} CollHit;

typedef s32 CollMeshOffsets[MESH_HEADER_WORDS];

s32 Coll_CapsuleVsMesh(
        CollHit *, CollMeshOffsets, u8 *, CollisionVector, CollisionVector, Mtx *, u8, u8);
s32 Coll_SphereVsMesh(CollHit *, CollMeshOffsets, u8 *, CollisionVector, Mtx *, u8, u8);
#endif
