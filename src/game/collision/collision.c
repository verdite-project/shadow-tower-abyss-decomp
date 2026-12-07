#include "game/collision.h"
#include "sdk/math.h"
#include "game/math.h"

/* Which end of a segment a closest-point/ray test clamped its parameter to. */
typedef enum CollClampFlags {
    COLL_CLAMP_SEG1_START = 0x1, /* t1 below 0 */
    COLL_CLAMP_SEG1_END = 0x2, /* t1 past segment 1's length */
    COLL_CLAMP_SEG2_START = 0x4, /* t2 below 0 */
    COLL_CLAMP_SEG2_END = 0x8 /* t2 past segment 2's length */
} CollClampFlags;

/* Coll_SweepRecursive's halves to search. */
typedef enum CollSweepHalf {
    COLL_SWEEP_FIRST_HALF = 0x1,
    COLL_SWEEP_SECOND_HALF = 0x2
} CollSweepHalf;

typedef struct {
    CollCapsuleEnd *a;
    CollCapsuleEnd *b;
} CollCapsule;

void Coll_ClosestPointA(Vec *out, Vec *a, Vec *b) {
    Vec half;
    Vec end_a;
    Vec end_b;
    f32 len;

    sceVu0SubVector(&half, b, a);
    sceVu0ScaleVector(&half, &half, 0.5f);
    sceVu0AddVector(out, a, &half);
    sceVu0ScaleVector(&end_a, &a[1], a[1].w);
    sceVu0AddVector(&end_a, &end_a, a);
    sceVu0ScaleVector(&end_b, &b[1], b[1].w);
    sceVu0AddVector(&end_b, &end_b, b);
    sceVu0SubVector(&half, &end_b, &end_a);
    sceVu0ScaleVector(&half, &half, 0.5f);
    sceVu0AddVector(&out[1], &end_a, &half);
    len = Vec_DistB(&out[1], out);
    sceVu0SubVector(&out[1], &out[1], out);
    sceVu0Normalize(&out[1], &out[1]);
    out[1].w = len;
    out[0].w = 1.2f * b[0].w;
}

void Coll_ClosestPointB(Vec *out, Vec *a, Vec *b) {
    Vec half;
    Vec end_a;
    Vec end_b;
    f32 len;

    sceVu0SubVector(&half, b, a);
    sceVu0ScaleVector(&half, &half, 0.5f);
    sceVu0AddVector(out, a, &half);
    sceVu0ScaleVector(&end_a, &a[1], a[1].w);
    sceVu0AddVector(&end_a, &end_a, a);
    sceVu0ScaleVector(&end_b, &b[1], b[1].w);
    sceVu0AddVector(&end_b, &end_b, b);
    sceVu0SubVector(&half, &end_b, &end_a);
    sceVu0ScaleVector(&half, &half, 0.5f);
    sceVu0AddVector(&out[1], &end_a, &half);
    len = Vec_DistB(&out[1], out);
    sceVu0SubVector(&out[1], &out[1], out);
    sceVu0Normalize(&out[1], &out[1]);
    out[1].w = len;
    out->w = 1.2f * b->w;
}

void Seg_Init(CollSegment *seg, Vec *from, Vec *to, f32 radius) {
    f32 len;

    sceVu0CopyVector(&seg->p, from);
    sceVu0SubVector(&seg->d, to, from);
    len = sqrtf(sceVu0InnerProduct(&seg->d, &seg->d));
    sceVu0ScaleVector(&seg->d, &seg->d, 1.0f / len);
    seg->p.w = radius;
    seg->d.w = len;
}

static s32 Coll_SweepSegments(CollSweepHit *hit, CollSegmentPair *a, CollSegmentPair *b,
        f32 t_start, f32 t_span, f32 min_dot) {
    Vec a_dir[2];
    Vec b_dir[2];
    CollSegment mid[2];
    f32 dot_a;
    f32 dot_b;
    s32 result;
    f32 half;

    sceVu0CopyVector(&a_dir[0], &a->segments[0]->d);
    a_dir[0].w = 0.0f;
    sceVu0CopyVector(&a_dir[1], &a->segments[1]->d);
    a_dir[1].w = 0.0f;
    sceVu0CopyVector(&b_dir[0], &b->segments[0]->d);
    b_dir[0].w = 0.0f;
    sceVu0CopyVector(&b_dir[1], &b->segments[1]->d);
    b_dir[1].w = 0.0f;
    dot_a = sceVu0InnerProduct(&a_dir[0], &a_dir[1]);
    dot_b = sceVu0InnerProduct(&b_dir[0], &b_dir[1]);
    if ((dot_a < min_dot || dot_b < min_dot) && !(t_span <= 0.1f)) {
        CollSegmentPair a_first = { 0 };

        a_first.segments[0] = a->segments[0];
        a_first.segments[1] = &mid[0];
        {
            CollSegmentPair b_first = { 0 };

            b_first.segments[0] = b->segments[0];
            b_first.segments[1] = &mid[1];
            {
                CollSegmentPair a_second = { 0 };

                a_second.segments[0] = &mid[0];
                a_second.segments[1] = a->segments[1];
                {
                    CollSegmentPair b_second = { 0 };

                    b_second.segments[0] = &mid[1];
                    b_second.segments[1] = b->segments[1];
                    sceVu0AddVector(&mid[0].p, &a->segments[0]->p, &a->segments[1]->p);
                    sceVu0AddVector(&mid[0].d, &a->segments[0]->d, &a->segments[1]->d);
                    mid[0].d.w = 0.0f;
                    sceVu0ScaleVector(&mid[0].p, &mid[0].p, 0.5f);
                    sceVu0Normalize(&mid[0].d, &mid[0].d);
                    mid[0].p.w = a->segments[0]->p.w;
                    mid[0].d.w = 0.5f * (a->segments[0]->d.w + a->segments[1]->d.w);
                    sceVu0AddVector(&mid[1].p, &b->segments[0]->p, &b->segments[1]->p);
                    sceVu0AddVector(&mid[1].d, &b->segments[0]->d, &b->segments[1]->d);
                    mid[1].d.w = 0.0f;
                    sceVu0ScaleVector(&mid[1].p, &mid[1].p, 0.5f);
                    sceVu0Normalize(&mid[1].d, &mid[1].d);
                    mid[1].p.w = b->segments[0]->p.w;
                    mid[1].d.w = 0.5f * (b->segments[0]->d.w + b->segments[1]->d.w);
                    half = 0.5f * t_span;
                    if ((result = Coll_SweepSegments(
                                 hit, &a_first, &b_first, t_start, half, min_dot)) != 0) {
                        return result;
                    }

                    if (hit->hit == COLL_SWEEP_OVERLAP) {
                        return 2;
                    }

                    if ((result = Coll_SweepSegments(
                                 hit, &a_second, &b_second, t_start + half, half, min_dot)) != 0) {
                        return result;
                    }
                }
            }
        }
    } else {
        Coll_SweepSegmentsInit(hit, a->segments[0], a->segments[1], b->segments[0], b->segments[1]);
        if (hit->hit == COLL_SWEEP_OVERLAP) {
            hit->point.w = t_start;

            return 2;
        }

        if (hit->hit == COLL_SWEEP_HIT) {
            hit->point.w = t_start + hit->point.w * t_span;

            return 1;
        }
    }

    return 0;
}

s32 Coll_SweepRecursive(CollSweepHit *hit, CollSegmentPair *a, CollSegmentPair *b, f32 t0,
        f32 t_span, CollClosestPair *ends, s32 *state, f32 *best_t, f32 min_span) {
    CollSegment mid_a;
    CollSegment mid_b;
    CollClosestPoints closest;
    s32 ret;
    u32 flags;
    f32 t;
    f32 d0;
    f32 d1;
    f32 t_mid;
    f32 half;

    ret = 0;
    flags = 0;
    sceVu0InterVector(&mid_a.p, &a->segments[0]->p, &a->segments[1]->p, 0.5f);
    sceVu0InterVector(&mid_b.p, &b->segments[0]->p, &b->segments[1]->p, 0.5f);
    sceVu0InterVector(&mid_a.d, &a->segments[0]->d, &a->segments[1]->d, 0.5f);
    sceVu0InterVector(&mid_b.d, &b->segments[0]->d, &b->segments[1]->d, 0.5f);
    sceVu0Normalize(&mid_a.d, &mid_a.d);
    sceVu0Normalize(&mid_b.d, &mid_b.d);
    mid_a.d.w = a->segments[0]->d.w;
    mid_b.d.w = b->segments[0]->d.w;
    coll_sweep_steps++;
    Seg_ClosestPoints(&closest, &mid_a, &mid_b);
    if (closest.hit) {
        *state = 2;
        t = t0 + 0.5f * t_span;
        if (t < *best_t) {
            *best_t = t;
            sceVu0InterVector(&hit->point, &closest.a, &closest.b, closest.b.w);
            hit->point.w = *best_t;
            hit->t1 = closest.a.w;
            hit->t2 = closest.b.w;
            sceVu0SubVector(&hit->separation, &closest.b, &closest.a);
        }
    }

    half = 0.5f * t_span;
    if (half < min_span) {
        if (*state == 1) {
            sceVu0InterVector(&hit->point, &closest.a, &closest.b, closest.b.w);
            hit->point.w = *best_t;
            hit->t1 = closest.a.w;
            hit->t2 = closest.b.w;
            sceVu0SubVector(&hit->separation, &closest.b, &closest.a);
        }

        return 1;
    }

    if (closest.hit) {
        flags = COLL_SWEEP_FIRST_HALF;
    } else {
        d0 = sceVu0InnerProduct(&ends->a->separation, &closest.separation);
        d1 = sceVu0InnerProduct(&ends->b->separation, &closest.separation);
        if (d0 > 0.0f && d1 > 0.0f) {
            flags = COLL_SWEEP_FIRST_HALF | COLL_SWEEP_SECOND_HALF;
        } else {
            if (d1 < d0) {
                flags |= COLL_SWEEP_SECOND_HALF;
            }

            if (!(d1 <= d0)) {
                flags |= COLL_SWEEP_FIRST_HALF;
            }
        }
    }

    if (flags & COLL_SWEEP_FIRST_HALF) {
        CollSegmentPair sub_a = { 0 };

        sub_a.segments[0] = a->segments[0];
        sub_a.segments[1] = &mid_a;
        {
            CollSegmentPair sub_b = { 0 };

            sub_b.segments[0] = b->segments[0];
            sub_b.segments[1] = &mid_b;
            {
                CollClosestPair sub_ends = { 0 };

                sub_ends.a = ends->a;
                sub_ends.b = &closest;
                ret = Coll_SweepRecursive(
                        hit, &sub_a, &sub_b, t0, half, &sub_ends, state, best_t, min_span);
            }
        }
    }

    t_mid = t0 + half;
    if (!(*best_t <= t_mid) && (flags & COLL_SWEEP_SECOND_HALF)) {
        CollSegmentPair sub_a = { 0 };

        sub_a.segments[0] = &mid_a;
        sub_a.segments[1] = a->segments[1];
        {
            CollSegmentPair sub_b = { 0 };

            sub_b.segments[0] = &mid_b;
            sub_b.segments[1] = b->segments[1];
            {
                CollClosestPair sub_ends = { 0 };

                sub_ends.a = &closest;
                sub_ends.b = ends->b;
                ret = Coll_SweepRecursive(
                        hit, &sub_a, &sub_b, t_mid, half, &sub_ends, state, best_t, min_span);
            }
        }
    }

    if (ret == 1) {
        ret = 2;
    }

    return ret;
}

s32 Coll_SphereVsPlane(CollSegment *seg, Vec *point, Vec *normal, Vec *out, f32 *t, f32 *depth) {
    Vec start;
    Vec end;
    Vec to_start;
    Vec to_end;
    f32 dist0;
    f32 dist1;
    f32 pen;
    f32 nearest;
    f32 dir_dot;

    *depth = 0.0f;
    sceVu0CopyVector(&start, &seg->p);
    sceVu0SubVector(&to_start, point, &start);
    sceVu0CopyVector(&end, &seg->p);
    end.x += seg->d.x * seg->d.w;
    end.y += seg->d.y * seg->d.w;
    end.z += seg->d.z * seg->d.w;
    sceVu0SubVector(&to_end, point, &end);
    dist0 = normal->x * to_start.x + normal->y * to_start.y + normal->z * to_start.z;
    dist1 = normal->x * to_end.x + normal->y * to_end.y + normal->z * to_end.z;
    if (dist0 < -seg->p.w && dist1 < -seg->p.w) {
        return 0;
    }

    if (!(dist0 <= seg->p.w) && !(dist1 <= seg->p.w)) {
        return 0;
    }

    pen = seg->p.w + dist1;
    dir_dot = normal->x * seg->d.x + normal->y * seg->d.y + normal->z * seg->d.z;
    pen = pen < 0.0f ? 0.0f : pen;
    if (fabsf(dir_dot) < 0.2f) {
        *t = 0.0f;
        sceVu0ScaleVector(out, normal, -seg->p.w);
        sceVu0AddVector(out, out, &start);
        *depth = pen;

        return 4;
    }

    if (dist0 * dist1 < 0.0f) {
        if (fabsf(dist0 - dist1) < 1e-05f) {
            *t = 0.0f;
        } else {
            *t = (fabsf(dist0) - seg->p.w) / (dist1 - dist0);
        }

        if (*t < 0.0f) {
            *t = 0.0f;
        }

        if (!(*t <= 1.0f)) {
            *t = 1.0f;
        }

        sceVu0ScaleVector(&end, &seg->d, *t * seg->d.w);
        sceVu0AddVector(&end, &end, &seg->p);
        sceVu0ScaleVector(out, normal, -seg->p.w);
        sceVu0AddVector(out, out, &end);
        *depth = 0.0f;

        return 1;
    }

    nearest = dist1;
    if (fabsf(dist0) < fabsf(dist1)) {
        nearest = dist0;
    }

    if (fabsf(nearest) < seg->p.w) {
        if (nearest == dist0) {
            dist1 = dist0 - dist1;
            if (fabsf(dist1) < 1e-05f) {
                *t = 0.0f;
            } else {
                *t = (seg->p.w - fabsf(dist0)) / dist1;
            }

            if (*t < 0.0f) {
                *t = 0.0f;
            }

            if (!(*t <= 1.0f)) {
                *t = 1.0f;
            }

            sceVu0ScaleVector(&end, &seg->d, *t * seg->d.w);
            sceVu0AddVector(&end, &end, &seg->p);
            if (dist0 < 0.0f) {
                sceVu0ScaleVector(out, normal, -seg->p.w);
                sceVu0AddVector(out, out, &end);
            } else {
                sceVu0ScaleVector(out, normal, seg->p.w);
                sceVu0AddVector(out, out, &end);
            }

            *depth = pen;

            return 2;
        } else {
            if (fabsf(dist0 - dist1) < 1e-05f) {
                *t = 0.0f;
            } else {
                *t = (fabsf(dist0) - seg->p.w) / (dist1 - dist0);
            }

            if (*t < 0.0f) {
                *t = 0.0f;
            }

            if (!(*t <= 1.0f)) {
                *t = 1.0f;
            }

            sceVu0ScaleVector(&end, &seg->d, *t * seg->d.w);
            sceVu0AddVector(&end, &end, &seg->p);
            if (dist0 < 0.0f) {
                sceVu0ScaleVector(out, normal, -seg->p.w);
                sceVu0AddVector(out, out, &end);
            } else {
                sceVu0ScaleVector(out, normal, seg->p.w);
                sceVu0AddVector(out, out, &end);
            }

            *depth = pen;

            return 3;
        }
    }

    return 0;
}

static inline f32 clampf(f32 v, f32 lo, f32 hi) {
    if (v < lo) {
        return lo;
    }

    if (!(v <= hi)) {
        return hi;
    }

    return v;
}

s32 Coll_CapsuleVsRay(CollSegment *capsule, Vec *ray_start, Vec *ray_dir, Vec *out_point,
        Vec *out_sep, f32 *out_t) {
    Vec n;
    Vec side;
    Vec delta;
    Vec rel;
    Vec pc;
    Vec pr;
    Vec sep;
    Vec along_c;
    Vec along_r;
    Vec rel_c;
    Vec along_c2;
    Vec rel_r;
    Vec along_r2;
    Vec qc;
    Vec qr;
    Vec gap;
    Vec along_c3;
    Vec along_r3;
    Vec rel_r2;
    Vec rel_c2;
    Vec along_c4;
    Vec along_r4;
    Vec along_c5;
    Vec along_c6;
    Vec along_r5;
    f32 a;
    f32 b;
    f32 s;
    f32 u;
    f32 dd, x;
    u8 flags;

    sceVu0ScaleVector(&n, ray_dir, sceVu0InnerProduct(ray_dir, &capsule->d));
    sceVu0SubVector(&n, ray_dir, &n);
    sceVu0Normalize(&n, &n);
    sceVu0OuterProduct(&side, &n, &capsule->d);
    sceVu0SubVector(&delta, ray_start, &capsule->p);
    x = sceVu0InnerProduct(&side, &delta);
    x = x < 0.0f ? -x : x;
    if (!(x <= capsule->p.w)) {
        return 0;
    }

    a = sceVu0InnerProduct(&n, ray_dir);
    b = sceVu0InnerProduct(&capsule->d, ray_dir);
    s = sceVu0InnerProduct(&n, &delta);
    dd = sceVu0InnerProduct(&capsule->d, &delta);
    if (s < -capsule->p.w && s + a < -capsule->p.w) {
        return 0;
    }

    if (!(s <= capsule->p.w) && !(s + a <= capsule->p.w)) {
        return 0;
    }

    if (dd < -capsule->p.w && dd + b < -capsule->p.w) {
        return 0;
    }

    if (!(dd <= capsule->d.w + capsule->p.w) && !(dd + b <= capsule->d.w + capsule->p.w)) {
        return 0;
    }

    sceVu0SubVector(&rel, ray_start, &capsule->p);
    a = sceVu0InnerProduct(&capsule->d, ray_dir);
    b = sceVu0InnerProduct(&rel, &capsule->d);
    s = sceVu0InnerProduct(&rel, ray_dir);
    dd = sceVu0InnerProduct(ray_dir, ray_dir);
    flags = 0;
    x = (dd * b - a * s) / (dd - a * a);
    u = (a * b - s) / (dd - a * a);
    s = x;
    x = s;
    b = u;
    if (s < 0.0f) {
        x = 0.0f;
        flags |= COLL_CLAMP_SEG1_START;
    } else if (!(s <= capsule->d.w)) {
        x = capsule->d.w;
        flags |= COLL_CLAMP_SEG1_END;
    }

    if (u < 0.0f) {
        b = 0.0f;
        flags |= COLL_CLAMP_SEG2_START;
    } else if (!(u <= 1.0f)) {
        b = 1.0f;
        flags |= COLL_CLAMP_SEG2_END;
    }

    sceVu0ScaleVector(&along_c, &capsule->d, x);
    sceVu0AddVector(&pc, &along_c, &capsule->p);
    sceVu0ScaleVector(&along_r, ray_dir, b);
    sceVu0AddVector(&pr, &along_r, ray_start);
    sceVu0SubVector(&sep, &pr, &pc);
    if (flags) {
        if (flags & (COLL_CLAMP_SEG2_START | COLL_CLAMP_SEG2_END)) {
            sceVu0SubVector(&rel_c, &pr, &capsule->p);
            dd = sceVu0InnerProduct(&rel_c, &capsule->d);
            if (dd < 0.0f) {
                x = 0.0f;
            } else if (!(dd <= capsule->d.w)) {
                x = capsule->d.w;
            } else {
                x = dd;
            }

            sceVu0ScaleVector(&along_c2, &capsule->d, x);
            sceVu0AddVector(&pc, &along_c2, &capsule->p);
        }

        if (flags & (COLL_CLAMP_SEG1_START | COLL_CLAMP_SEG1_END)) {
            sceVu0SubVector(&rel_r, &pc, ray_start);
            x = sceVu0InnerProduct(&rel_r, ray_dir) / sceVu0InnerProduct(ray_dir, ray_dir);
            x = clampf(x, 0.0f, 1.0f);
            sceVu0ScaleVector(&along_r2, ray_dir, x);
            sceVu0AddVector(&pr, &along_r2, ray_start);
        }

        sceVu0SubVector(&sep, &pr, &pc);
    }

    a = capsule->p.w;
    a *= a;
    if (!(sceVu0InnerProduct(&sep, &sep) <= a)) {
        return 0;
    }

    sceVu0ScaleVector(&along_c3, &capsule->d, s);
    sceVu0AddVector(&qc, &along_c3, &capsule->p);
    sceVu0ScaleVector(&along_r3, ray_dir, u);
    sceVu0AddVector(&qr, &along_r3, ray_start);
    sceVu0SubVector(&gap, &qr, &qc);
    s = s - sqrtf(a - sceVu0InnerProduct(&gap, &gap));
    if (s < 0.0f) {
        s = 0.0f;
    } else if (!(s <= capsule->d.w)) {
        s = capsule->d.w;
    }

    sceVu0ScaleVector(&along_c4, &capsule->d, s);
    sceVu0AddVector(&qc, &along_c4, &capsule->p);
    sceVu0SubVector(&rel_r2, &qc, ray_start);
    x = sceVu0InnerProduct(&rel_r2, ray_dir) / sceVu0InnerProduct(ray_dir, ray_dir);
    if (x < 0.0f || !(x <= 1.0f)) {
        if (x < 0.0f) {
            x = 0.0f;
        } else if (!(x <= 1.0f)) {
            x = 1.0f;
        }

        sceVu0ScaleVector(&along_r4, ray_dir, x);
        sceVu0AddVector(&qr, &along_r4, ray_start);
        sceVu0SubVector(&rel_c2, &qr, &capsule->p);
        s = sceVu0InnerProduct(&rel_c2, &capsule->d);
        sceVu0ScaleVector(&along_c5, &capsule->d, s);
        sceVu0AddVector(&qc, &along_c5, &capsule->p);
        sceVu0SubVector(&gap, &qr, &qc);
        s = s - sqrtf(a - sceVu0InnerProduct(&gap, &gap));
        if (s < 0.0f) {
            s = 0.0f;
        } else if (!(s <= capsule->d.w)) {
            s = capsule->d.w;
        }

        sceVu0ScaleVector(&along_c6, &capsule->d, s);
        sceVu0AddVector(&qc, &along_c6, &capsule->p);
    } else {
        sceVu0ScaleVector(&along_r5, ray_dir, x);
        sceVu0AddVector(&qr, &along_r5, ray_start);
    }

    sceVu0CopyVector(out_point, &qr);
    out_point->w = 0.0f;
    sceVu0SubVector(out_sep, &qc, &qr);
    out_sep->w = 0.0f;
    *out_t = s / capsule->d.w;

    return 1;
}

void Coll_SweepCapsules(CollSweepHit *hit, CollCapsuleEnd *a_start, CollCapsuleEnd *a_end,
        CollCapsuleEnd *b_start, CollCapsuleEnd *b_end, f32 min_dot) {
    CollClosestPoints closest;
    CollSegment seg_a;
    CollSegment seg_b;
    f32 len;

    hit->hit = COLL_SWEEP_NONE;
    sceVu0CopyVector(&seg_a.p, &a_start->pos);
    sceVu0SubVector(&seg_a.d, &a_end->pos, &a_start->pos);
    len = sqrtf(sceVu0InnerProduct(&seg_a.d, &seg_a.d));
    sceVu0ScaleVector(&seg_a.d, &seg_a.d, 1.0f / len);
    seg_a.d.w = len;
    if (!(a_start->radius <= a_end->radius)) {
        seg_a.p.w = a_start->radius;
    } else {
        seg_a.p.w = a_end->radius;
    }

    sceVu0CopyVector(&seg_b.p, &b_start->pos);
    sceVu0SubVector(&seg_b.d, &b_end->pos, &b_start->pos);
    len = sqrtf(sceVu0InnerProduct(&seg_b.d, &seg_b.d));
    sceVu0ScaleVector(&seg_b.d, &seg_b.d, 1.0f / len);
    seg_b.d.w = len;
    if (!(b_start->radius <= b_end->radius)) {
        seg_b.p.w = b_start->radius;
    } else {
        seg_b.p.w = b_end->radius;
    }

    Seg_ClosestPoints(&closest, &seg_a, &seg_b);
    if (closest.hit) {
        CollCapsule cap_a = { 0 };

        cap_a.a = a_start;
        cap_a.b = a_end;
        {
            CollCapsule cap_b = { 0 };

            cap_b.a = b_start;
            cap_b.b = b_end;
            Coll_SweepSegments(hit, (void *)&cap_a, (void *)&cap_b, 0.0f, 1.0f, min_dot);
        }
    }
}

void Seg_ClosestPoints(CollClosestPoints *out, CollSegment *seg1, CollSegment *seg2) {
    Vec delta;
    Vec pt1;
    Vec pt2;
    Vec sep;
    Vec along1;
    Vec along2;
    Vec rel1;
    Vec along1b;
    Vec rel2;
    Vec along2b;
    f32 dir_dot, proj1, proj2, det, proj;
    f32 t1, t2;
    u8 flags;

    sceVu0SubVector(&delta, &seg2->p, &seg1->p);
    dir_dot = sceVu0InnerProduct(&seg1->d, &seg2->d);
    proj1 = sceVu0InnerProduct(&delta, &seg1->d);
    proj2 = sceVu0InnerProduct(&delta, &seg2->d);
    det = 1.0f - dir_dot * dir_dot;
    flags = 0;
    t1 = (proj1 - dir_dot * proj2) / det;
    t2 = (dir_dot * proj1 - proj2) / det;
    out->t1 = t1 / seg1->d.w;
    out->t2 = t2 / seg2->d.w;
    out->hit = 0;
    if (t1 < 0.0f) {
        flags |= COLL_CLAMP_SEG1_START;
        t1 = 0.0f;
    } else if (!(t1 <= seg1->d.w)) {
        flags |= COLL_CLAMP_SEG1_END;
        t1 = seg1->d.w;
    }

    if (t2 < 0.0f) {
        flags |= COLL_CLAMP_SEG2_START;
        t2 = 0.0f;
    } else if (!(t2 <= seg2->d.w)) {
        flags |= COLL_CLAMP_SEG2_END;
        t2 = seg2->d.w;
    }

    sceVu0ScaleVector(&along1, &seg1->d, t1);
    sceVu0AddVector(&pt1, &along1, &seg1->p);
    sceVu0ScaleVector(&along2, &seg2->d, t2);
    sceVu0AddVector(&pt2, &along2, &seg2->p);
    sceVu0SubVector(&sep, &pt2, &pt1);
    if (flags) {
        u32 f = flags;

        if (f & (COLL_CLAMP_SEG2_START | COLL_CLAMP_SEG2_END)) {
            sceVu0SubVector(&rel1, &pt2, &seg1->p);
            proj = sceVu0InnerProduct(&rel1, &seg1->d);
            if (proj < 0.0f) {
                t1 = 0.0f;
            } else if (proj > seg1->d.w) {
                t1 = seg1->d.w;
            } else {
                t1 = proj;
            }

            sceVu0ScaleVector(&along1b, &seg1->d, t1);
            sceVu0AddVector(&pt1, &along1b, &seg1->p);
        }

        if (f & (COLL_CLAMP_SEG1_START | COLL_CLAMP_SEG1_END)) {
            sceVu0SubVector(&rel2, &pt1, &seg2->p);
            proj = sceVu0InnerProduct(&rel2, &seg2->d);
            if (proj < 0.0f) {
                t2 = 0.0f;
            } else if (proj > seg2->d.w) {
                t2 = seg2->d.w;
            } else {
                t2 = proj;
            }

            sceVu0ScaleVector(&along2b, &seg2->d, t2);
            sceVu0AddVector(&pt2, &along2b, &seg2->p);
        }

        sceVu0SubVector(&sep, &pt2, &pt1);
    }

    sceVu0CopyVector(&out->separation, &sep);
    sceVu0CopyVector(&out->a, &pt1);
    sceVu0CopyVector(&out->b, &pt2);
    out->separation.w = 0.0f;
    out->a.w = t1 / seg1->d.w;
    out->b.w = t2 / seg2->d.w;
    proj = seg1->p.w + seg2->p.w;
    if (sceVu0InnerProduct(&sep, &sep) <= proj * proj) {
        out->hit = 1;
    }
}

void Coll_SweepSegmentsInit(CollSweepHit *out, CollSegment *a_start, CollSegment *a_end,
        CollSegment *b_start, CollSegment *b_end) {
    out->hit = COLL_SWEEP_NONE;
    {
        s32 hit;
        f32 best_time;
        CollSegmentPair a = { { a_start, a_end } };
        CollSegmentPair b = { { b_start, b_end } };
        CollClosestPoints end;
        CollClosestPoints start;
        Vec half_a;
        Vec half_b;
        Vec start_dir;
        Vec end_dir;
        f32 step;
        CollClosestPoints *end_result;

        hit = 0;
        Seg_ClosestPoints(&start, a.segments[0], b.segments[0]);
        if (start.hit) {
            sceVu0CopyVector(&out->point, &vec_zero);
            sceVu0ScaleVector(&half_a, &start.a, 0.5f);
            sceVu0AddVector(&out->point, &half_a, &out->point);
            sceVu0ScaleVector(&half_b, &start.b, 0.5f);
            sceVu0AddVector(&out->point, &half_b, &out->point);
            sceVu0CopyVector(&out->separation, &start.separation);
            out->t1 = 0.0f;
            out->t2 = 0.0f;
            out->hit = COLL_SWEEP_OVERLAP;

            return;
        }

        end_result = &end;
        Seg_ClosestPoints(end_result, a.segments[1], b.segments[1]);
        if (end_result->hit) {
            hit = 1;
        }

        while (hit == 0) {
            sceVu0Normalize(&start_dir, &start.separation);
            sceVu0Normalize(&end_dir, &end.separation);
            if (sceVu0InnerProduct(&start_dir, &end_dir) < 0.5f) {
                break;
            }

            return;
        }

        {
            CollClosestPair endpoints = { &start, end_result };

            step = 2.0f / (sqrtf(sceVu0InnerProduct(&start.separation, &start.separation)) +
                                  sqrtf(sceVu0InnerProduct(&end.separation, &end.separation)));
            if (!(step <= 1.0f)) {
                step = 0.1f;
            }

            best_time = 1.0f;
            coll_sweep_steps = 0;
            Coll_SweepRecursive(out, &a, &b, 0.0f, 1.0f, &endpoints, &hit, &best_time, step);
            if (hit) {
                out->hit = COLL_SWEEP_HIT;
            }
        }
    }
}

s32 coll_sweep_steps;
