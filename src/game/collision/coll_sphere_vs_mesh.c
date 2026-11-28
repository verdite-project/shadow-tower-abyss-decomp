#include "game/collision.h"
#include "game/collision_mesh.h"
#include "game/data.h"

typedef struct {
    Vec min;
    Vec max;
} MeshBounds;

void sceVu0CopyVector(Vec *, void *);
void sceVu0ScaleVector(Vec *, Vec *, f32);
void sceVu0AddVector(Vec *, Vec *, Vec *);
void sceVu0InversMatrix(Mtx *, Mtx *);
void sceVu0CopyMatrix(Mtx *, Mtx *);
void sceVu0Normalize(Vec *, Vec *);
void sceVu0ApplyMatrix(Vec *, Mtx *, Vec *);
s32 Coll_SphereVsTriangle_1_0014F210(Vec *, Vec *, Vec *, Vec *, s32, s32, f32 *);

static inline s32 sphereOverlapsBounds(Vec *p, MeshBounds *b, f32 radius) {
    if (p->x + radius < b->min.x || !(p->x - radius <= b->max.x)) return 0;
    if (p->y + radius < b->min.y || !(p->y - radius <= b->max.y)) return 0;
    if (p->z + radius < b->min.z || !(p->z - radius <= b->max.z)) return 0;
    return 1;
}

s32 Coll_SphereVsMesh_1_0014E680(CollMeshHit *out, CollMeshOffsets offsets, u8 *data, CollisionVector sphere,
                                 Mtx *transform, u8 mask, u8 checkBounds) {
    u16 *count;
    MeshBounds *stripBounds;
    CollMeshStrip *strip;
    s32 stripIndex;
    CollMeshVertex *vertex;
    s32 triangleIndex;
    u8 *vertices;
    u16 *counts;
    MeshBounds *groupBounds;
    u32 group;
    u8 *vertexData;
    s32 hit;
    s32 flags;
    f32 radius;
    f32 distance;
    Mtx inverse;
    Mtx rotation;
    Vec localCenter;
    Vec worldSphere;
    CollMeshHit triangleHit;
    Vec triangle[3];
    Vec normal;
    Vec push;
    Vec *corner;

    hit = 0;
    if (offsets[MESH_COUNTS] == 0) return 0;
    if (offsets[MESH_BOUNDS] == 0) return 0;
    counts = (u16 *)(data + offsets[MESH_COUNTS]);
    groupBounds = (MeshBounds *)(data + offsets[MESH_BOUNDS]);
    vertexData = data + offsets[MESH_VERTICES];
    radius = sphere->w;
    sceVu0CopyVector(&worldSphere, sphere);
    sceVu0CopyVector(&localCenter, sphere);
    localCenter.w = 1.0f;
    sceVu0InversMatrix(&inverse, transform);
    sceVu0ApplyMatrix(&localCenter, &inverse, &localCenter);
    sceVu0CopyMatrix(&rotation, transform);
    sceVu0CopyVector(&rotation.m[3], &gZeroVec_003139A0);

    count = counts;
    for (group = 0; group < 8; offsets++, groupBounds++, group++, count++) {
        if (!((1 << group) & mask)) continue;
        if (!offsets[MESH_STRIP_OFFSETS]) continue;
        if (!offsets[MESH_STRIP_BOUNDS]) continue;
        if (checkBounds && !sphereOverlapsBounds(&localCenter, &groupBounds[1], radius)) continue;
        strip = (CollMeshStrip *)(data + offsets[MESH_STRIP_OFFSETS]);
        stripBounds = (MeshBounds *)(data + offsets[MESH_STRIP_BOUNDS]);

        for (stripIndex = 0; stripIndex < *count; stripIndex++, strip++, stripBounds++) {
            flags = 0;
            if (D_00222A18[0] != -1 && stripIndex != D_00222A18[0]) continue;
            if (checkBounds && !sphereOverlapsBounds(&localCenter, stripBounds, radius)) continue;
            vertices = vertexData + strip->vertexOffset;
            vertex = (CollMeshVertex *)(vertices + 0x20);
            if (vertices[0xC] & 1) flags = 1;
            sceVu0CopyVector(&triangle[0], vertices);
            triangle[0].w = 1.0f;
            sceVu0CopyVector(&triangle[1], vertices + 0x10);
            triangle[1].w = 1.0f;
            sceVu0ApplyMatrix(&triangle[0], transform, &triangle[0]);
            sceVu0ApplyMatrix(&triangle[1], transform, &triangle[1]);

            for (triangleIndex = 0; triangleIndex < strip->vertexCount - 2; triangleIndex++, vertex++) {
                corner = &triangle[(triangleIndex + 2) % 3];
                sceVu0CopyVector(corner, &vertex->position);
                corner->w = 1.0f;
                sceVu0ApplyMatrix(corner, transform, corner);
                if (D_00222A16[0] != -1 && triangleIndex != D_00222A16[0]) continue;
                sceVu0ApplyMatrix(&normal, &rotation, &vertex->normal);
                sceVu0Normalize(&normal, &normal);
                normal.w = 0.0f;
                if (Coll_SphereVsTriangle_1_0014F210(triangleHit.contact, &worldSphere, triangle, &normal,
                                                    triangleIndex, flags, &distance)) {
                    sceVu0ScaleVector(&push, &triangleHit.contact[1], radius);
                    sceVu0AddVector(&worldSphere, &push, &triangleHit.contact[0]);
                    worldSphere.w = radius;
                    sceVu0CopyVector(&out->contact[0], &triangleHit.contact[0]);
                    sceVu0CopyVector(&out->contact[1], &triangleHit.contact[1]);
                    out->groupCounts = counts;
                    hit = 1;
                    out->strip = strip;
                    out->vertex = vertex;
                    out->element = NULL;
                    out->section = NULL;
                }
            }
        }
    }

    sceVu0CopyVector(sphere, &worldSphere);
    sphere->w = radius;
    return hit;
}
