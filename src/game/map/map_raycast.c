#include "game/map.h"
#include "game/vu0.h"

s32 Map_RaycastNearest(CollSegment *ray, u8 mask, s32 first_hit, CollHit *out) {
    s32 found[2];
    CollHit best[2];
    CollHit cur;
    s32 i;
    s32 j;
    s32 count;
    MapObjArea ***handle;
    s32 *found_p;
    CollHit *best_p;
    f32 min;
    CollHit *nearest;

    for (i = 0, handle = map_areas, found_p = found, best_p = best; i < 2;
            i++, handle++, found_p++, best_p++) {
        if (*handle == 0 || ((**handle)->flags.f.active) == 0) {
            *found_p = 0;
            continue;
        }

        min = 100000.0f;
        count = 0;
        for (j = 0; j < (**handle)->entry_count; j++) {
            if (MapColl_RayCast(**handle, &cur, ray, j, mask, first_hit) != 0 &&
                    cur.contact[0].w < min) {
                count++;
                min = cur.contact[0].w;
                *best_p = cur;
            }
        }

        *found_p = count > 0;
    }

    if (found[0] != 0 && found[1] != 0) {
        nearest = &best[0];
        if (best[1].contact[0].w < best[0].contact[0].w) {
            nearest = &best[1];
        }

        *out = *nearest;
    } else if (found[0] != 0) {
        *out = best[0];
    } else if (found[1] != 0) {
        *out = best[1];
    }

    return found[0] != 0 || found[1] != 0;
}

static inline void Map_DistInline(Vec *out, Vec *a, Vec *b) {
    VU0_DIST(out, a, b);
}

s32 Map_RaycastSegment(Vec *start_in, Vec *end, u8 mask, s32 first_hit, CollHit *out_in) {
    f32 dist[2];
    s32 found[2];
    CollHit hits[2];
    Vec seg[2];
    CollHit cur;
    Vec delta;
    CollHit *out;
    s32 i;
    Vec *start;
    s32 j;
    s32 count;
    MapObjArea ***handle;
    s32 *found_p;
    CollHit *hit_p;
    f32 *dist_p;
    f32 min;
    CollHit *nearest;
    MapObjArea *area;
    s32 found0;
    s32 unused;

    out = out_in;
    start = start_in;
    sceVu0CopyVector(&seg[0], start);
    sceVu0CopyVector(&seg[1], end);
    i = 0;
    handle = map_areas;
    found_p = found;
    hit_p = hits;
    dist_p = dist;
    do {
        if (*handle == 0 || !((area = **handle)->flags.f.active)) {
            *found_p = 0;
        } else {
            min = 100000.0f;
            count = 0;
            j = 0;
            if (0 < area->entry_count) {
                do {
                    if (MapColl_CapsuleCast(area, &cur, seg, j, mask, first_hit)) {
                        Map_DistInline(&delta, start, &cur.contact[0]);
                        if (delta.x < min) {
                            min = delta.x;
                            count++;
                            *hit_p = cur;
                        }
                    }

                    j++;
                } while (j < (area = **handle)->entry_count);
            }

            *found_p = count > 0;
            *dist_p = min;
        }

        i++;
        handle++;
        found_p++;
        hit_p++;
        dist_p++;
    } while (i < 2);

    found0 = found[0];
    if (found0 && found[1]) {
        nearest = hits;
        nearest = (dist[1] < dist[0]) ? &hits[1] : nearest;
        *out = *nearest;
    } else if (found0) {
        *out = hits[0];
    } else if (found[1]) {
        *out = hits[1];
    }

    return found0 != 0 || found[1] != 0;
}

s32 Map_RaycastCapsule(Vec *start, Vec *end, u8 mask, s32 first_hit, CollHit *out) {
    s32 found[2];
    CollHit hits[2];
    Vec seg[2];
    s32 i;
    CollHit *nearest;

    if (mask == 0) {
        return 0;
    }

    sceVu0CopyVector(&seg[0], start);
    sceVu0CopyVector(&seg[1], end);
    for (i = 0; i < 2; i++) {
        MapObjArea **handle = map_areas[i];

        if (handle == 0 || !(((*handle)->flags.b) & 1)) {
            found[i] = 0;
        } else {
            found[i] = MapColl_CapsuleCastAll(*handle, &hits[i], seg, mask, first_hit);
        }
    }

    if (found[0] && found[1]) {
        nearest = &hits[0];
        if (hits[1].contact[0].w < hits[0].contact[0].w) {
            nearest = &hits[1];
        }

        *out = *nearest;
    } else if (found[0]) {
        *out = hits[0];
    } else if (found[1]) {
        *out = hits[1];
    }

    return found[0] || found[1];
}
