#ifndef GAME_COLLISION_H
#define GAME_COLLISION_H

#include "common.h"
#include "game/libvu0.h"

/* An axis-aligned box: a collision mesh's, a strip group's or a strip's bounds. */
typedef struct {
    Vec min;
    Vec max;
} CollBounds;

/* One end of a capsule: its centre and radius. */
typedef struct {
    Vec pos;
    f32 pad_10[3];
    f32 radius;
} CollCapsuleEnd;

/* A segment or ray: its start (w: a radius around it) and unit direction (w: length). */
typedef struct {
    Vec p;
    Vec d;
} CollSegment;

typedef struct {
    CollSegment *segments[2];
} CollSegmentPair;

/* A line between two points (a capsule cast's end points). */
typedef struct {
    Vec start;
    Vec end;
} CollLine;

typedef struct {
    Vec a;
    Vec b;
    Vec separation;
    s32 hit;
    f32 t1;
    f32 t2;
} CollClosestPoints;

/* The pair occupies two pointer words in a quadword-aligned stack slot. */
typedef struct {
    CollClosestPoints *a;
    CollClosestPoints *b;
} CollClosestPair __attribute__((aligned(16)));

/* CollSweepHit.hit: how the two capsules met. */
typedef enum CollSweepResult {
    COLL_SWEEP_NONE = 0,
    COLL_SWEEP_HIT = 1, /* they hit between the start and end */
    COLL_SWEEP_OVERLAP = 2 /* they already overlap at the start */
} CollSweepResult;

typedef struct {
    Vec point; /* w: the distance */
    Vec separation;
    f32 t1;
    f32 t2;
    s32 hit; /* CollSweepResult */
    f32 pad_2C;
} CollSweepHit;

extern s32 coll_sweep_steps;

s32 Coll_BoxOverlap(Vec *start, Vec *end, CollBounds *box, Mtx *mtx);
s32 Coll_CapsuleVsRay(CollSegment *capsule, Vec *ray_start, Vec *ray_dir, Vec *out_point,
        Vec *out_sep, f32 *out_t);
void Coll_ClosestPointA(Vec *out, Vec *a, Vec *b);
void Coll_ClosestPointB(Vec *out, Vec *a, Vec *b);
s32 Coll_CylinderVsSegment(CollSegment *seg, Vec *point, f32 radius, f32 height);
s32 Coll_RayVsAabb(Vec *a, Vec *b, f32 radius, CollBounds *box);
s32 Coll_SegmentVsSphere(Vec *a, Vec *b, Vec *sphere, f32 radius);
s32 Coll_SphereVsPlane(CollSegment *seg, Vec *point, Vec *normal, Vec *out, f32 *t, f32 *depth);
s32 Coll_SphereVsSphere(CollSegment *seg, Vec *sphere);
s32 Coll_SphereVsTriangle(
        Vec *out, Vec *sphere, Vec *tri, Vec *normal, s32 tri_index, s32 two_sided, f32 *dist);
void Coll_SweepCapsules(CollSweepHit *hit, CollCapsuleEnd *a_start, CollCapsuleEnd *a_end,
        CollCapsuleEnd *b_start, CollCapsuleEnd *b_end, f32 min_dot);
s32 Coll_SweepRecursive(CollSweepHit *hit, CollSegmentPair *a, CollSegmentPair *b, f32 t0,
        f32 t_span, CollClosestPair *ends, s32 *state, f32 *best_t, f32 min_span);
void Coll_SweepSegmentsInit(CollSweepHit *out, CollSegment *a_start, CollSegment *a_end,
        CollSegment *b_start, CollSegment *b_end);
void Seg_ClosestPoints(CollClosestPoints *out, CollSegment *seg1, CollSegment *seg2);
void Seg_Init(CollSegment *seg, Vec *from, Vec *to, f32 radius);
#endif
