#ifndef GAME_COLLISION_MESH_H
#define GAME_COLLISION_MESH_H

#include "common.h"
#include "game/collision.h"
#include "game/map_object_records.h"

enum {
    MESH_COUNTS = 0,
    MESH_VERTICES = 1,
    MESH_BOUNDS = 2,
    MESH_STRIP_OFFSETS = 4,
    MESH_STRIP_BOUNDS = 12,
    MESH_HEADER_WORDS = 20
};

/* The block a mesh's MESH_COUNTS offset (a model hit group's hitg_offset) points at: how many
   strips each of the eight groups has, and each group's bounding sphere (w: the radius). */
typedef struct {
    u16 strip_counts[8];
    u8 pad_10[0x10];
    Vec spheres[8];
} CollMeshGroups;

/* A triangle strip of a group: its vertex count, where its vertex data starts (from
   MESH_VERTICES), and its bounding sphere (w: the radius). */
typedef struct {
    u16 vertex_count;
    u16 pad_02;
    s32 vertex_offset;
    u8 pad_08[8];
    Vec sphere;
} CollMeshStrip;

/* CollMeshVertex.kind: what a collidable vertex is. */
typedef enum CollMeshVertexKind {
    COLL_VERTEX_WALL = 1, /* a wall (Player_UpdateClimb) */
    COLL_VERTEX_FLOOR = 2, /* a floor; CollMeshVertex.type is the floor type */
    COLL_VERTEX_3 = 3 /* no effect in Actor_ResolveGround; FxHitRule.kind_3 can hit it */
} CollMeshVertexKind;

/* A mesh vertex record; the byte after the position holds the surface flags. */
typedef struct {
    f32 x, y, z;
    u8 type : 4; /* surface type */
    u8 unk_0C_4 : 4;
    u8 kind : 3; /* CollMeshVertexKind */
    u8 unk_0D_3 : 5;
    s16 hit_frame; /* frame_counter - 1 when a collision test last hit this triangle */
    Vec normal;
    Vec plane_point;
} CollMeshVertex;

/* One of the two corners a strip starts with. */
typedef struct {
    f32 x, y, z;
    u8 two_sided : 1; /* the first corner's: test the strip's triangles from both sides */
    u8 unk_0C_1 : 7;
    u8 pad_0D[3];
} CollStripCorner;

/* A strip's vertex data (CollMeshStrip.vertex_offset from MESH_VERTICES): its first two
   corners, then one vertex record per triangle (vertex_count - 2) holding the third. */
typedef struct {
    CollStripCorner corners[2];
    CollMeshVertex vertices[1];
} CollStripVertices;

/* What a collision query hit: the contact, the mesh triangle, and the area, placed object and
   model part it belongs to (entry and state are NULL for the area's own mesh). */
typedef struct {
    Vec contact[2]; /* point and normal */
    MdlRes *model;
    u16 *group_counts; /* non-NULL once something was hit */
    CollMeshStrip *strip;
    CollMeshVertex *vertex; /* the triangle's vertex record */
    MapObjArea *object;
    MapObjEntry *entry;
    MapObjState *state;
    s32 part; /* index into object->parts, -1 none */
} CollHit;

typedef s32 CollMeshOffsets[MESH_HEADER_WORDS];

s32 Coll_CapsuleVsMesh(CollHit *out, CollMeshOffsets offsets, u8 *base, CollisionVector start,
        CollisionVector end, Mtx *m, u8 mask, u8 check_bounds);
void Coll_QueryMapCells(CollHit *hit, MdlInst *inst, CollSegment *ray, u8 mask, s32 mode,
        s32 *count, s32 max, CollHit *list, MapObjArea *area, s32 skip);
s32 Coll_RayVsMesh(CollHit *out, CollMeshOffsets mesh, u8 *base, CollSegment *ray, Mtx *m, u8 mask,
        u8 check_bounds);
s32 Coll_SphereVsMesh(CollHit *out, CollMeshOffsets offsets, u8 *data, CollisionVector sphere,
        Mtx *transform, u8 mask, u8 check_bounds);
s32 Coll_SweptVsTriangle(CollHit *out, Vec *start, Vec *end, Vec *tri, Vec *normal, s32 tri_index,
        s32 two_sided, f32 *dist);
s32 Coll_TestTriangle(CollHit *hit, CollSegment *ray, Vec *tri, CollMeshVertex *vertex, Mtx *m,
        s32 tri_index, s32 two_sided);
#endif
