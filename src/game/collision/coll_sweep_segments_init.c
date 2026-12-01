#include "game/collision.h"
#include "game/data.h"
#include "sdk/libvu0.h"
#include "sdk/math.h"

void Coll_SweepSegmentsInit(
        CollSweepHit *out, CollSegment *a0, CollSegment *a1, CollSegment *b0, CollSegment *b1) {
    out->hit = 0;
    {
        s32 hit;
        f32 bestTime;
        CollSegmentPair a = { { a0, a1 } };
        CollSegmentPair b = { { b0, b1 } };
        CollClosestPoints end;
        CollClosestPoints start;
        Vec halfA;
        Vec halfB;
        Vec startDirection;
        Vec endDirection;
        f32 step;
        CollClosestPoints *endResult;

        hit = 0;
        Seg_ClosestPoints(&start, a.segments[0], b.segments[0]);
        if (start.hit) {
            sceVu0CopyVector(&out->point, &zero_vec_003139A0);
            sceVu0ScaleVector(&halfA, &start.a, 0.5f);
            sceVu0AddVector(&out->point, &halfA, &out->point);
            sceVu0ScaleVector(&halfB, &start.b, 0.5f);
            sceVu0AddVector(&out->point, &halfB, &out->point);
            sceVu0CopyVector(&out->separation, &start.separation);
            out->t1 = 0.0f;
            out->t2 = 0.0f;
            out->hit = 2;
            return;
        }
        endResult = &end;
        Seg_ClosestPoints(endResult, a.segments[1], b.segments[1]);
        if (endResult->hit) {
            hit = 1;
        }
        while (hit == 0) {
            sceVu0Normalize(&startDirection, &start.separation);
            sceVu0Normalize(&endDirection, &end.separation);
            if (sceVu0InnerProduct(&startDirection, &endDirection) < 0.5f) {
                break;
            }
            return;
        }
        {
            CollClosestPair endpoints = { &start, endResult };

            step = 2.0f / (sqrtf(sceVu0InnerProduct(&start.separation, &start.separation)) +
                                  sqrtf(sceVu0InnerProduct(&end.separation, &end.separation)));
            if (!(step <= 1.0f)) {
                step = 0.1f;
            }
            bestTime = 1.0f;
            coll_sweep_segments_init_sbss_00201F24 = 0;
            Coll_SweepRecursive(out, &a, &b, 0.0f, 1.0f, &endpoints, &hit, &bestTime, step);
            if (hit) {
                out->hit = 1;
            }
        }
    }
}

s32 coll_sweep_segments_init_sbss_00201F24;
