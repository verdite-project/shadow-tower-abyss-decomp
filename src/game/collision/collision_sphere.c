#include "sdk/math.h"
#include "game/math.h"
#include "game/collision_mesh.h"
#include "game/gfx.h"

s32 Coll_CylinderVsSegment(CollSegment *seg, Vec *point, f32 radius, f32 height) {
    Vec axis;
    Vec delta;
    Vec axis_xz;
    f32 t;
    f32 seg_len;
    f32 reach_sq;
    f32 axis_len_sq;
    f32 lo;
    f32 hi;
    f32 a;
    f32 b;

    seg_len = seg->d.w;
    t = seg->p.w + radius;
    reach_sq = t * t;
    if (seg_len <= 0.0f) {
        return Vec_DistSqXZ(point, &seg->p) <= reach_sq;
    }

    sceVu0ScaleVector(&axis, &seg->d, seg_len);
    if (!(fabsf(height) <= 1.0f)) {
        if (!(axis.y < 0.0f)) {
            lo = seg->p.y - seg->p.w;
            hi = seg->p.w + (seg->p.y + axis.y);
        } else {
            lo = (seg->p.y + axis.y) - seg->p.w;
            hi = seg->p.y + seg->p.w;
        }

        if (!(height < 0.0f)) {
            b = point->y;
            a = b - height;
        } else {
            a = point->y;
            b = a - height;
        }

        if ((a < lo && b < lo) || (!(a <= hi) && !(b <= hi))) {
            return 0;
        }
    }

    sceVu0SubVector(&delta, &seg->p, point);
    delta.w = 0;
    delta.y = 0;
    sceVu0CopyVector(&axis_xz, &seg->d);
    axis_xz.w = 0;
    axis_xz.y = 0;
    axis_len_sq = sceVu0InnerProduct(&axis_xz, &axis_xz);
    if (axis_len_sq <= 0.0f) {
        return 0;
    }

    t = sceVu0InnerProduct(&delta, &axis_xz);
    t = t * sceVu0InnerProduct(&delta, &axis_xz) / axis_len_sq;

    return sceVu0InnerProduct(&delta, &delta) - t <= reach_sq;
}

s32 Coll_SphereVsSphere(CollSegment *seg, Vec *sphere) {
    Vec delta;
    Vec axis;
    f32 reach_sq;
    f32 axis_len_sq;
    f32 t;

    t = seg->p.w + sphere->w;
    reach_sq = t * t;
    if (seg->d.w <= 0.0f) {
        return Vec_DistSq(sphere, &seg->p) <= reach_sq;
    }

    sceVu0SubVector(&delta, &seg->p, sphere);
    delta.w = 0;
    sceVu0CopyVector(&axis, &seg->d);
    axis.w = 0;
    axis_len_sq = sceVu0InnerProduct(&axis, &axis);
    if (axis_len_sq <= 0.0f) {
        return 0;
    }

    t = sceVu0InnerProduct(&delta, &axis) * sceVu0InnerProduct(&delta, &axis) / axis_len_sq;

    return sceVu0InnerProduct(&delta, &delta) - t <= reach_sq;
}

s32 Coll_SegmentVsSphere(Vec *a, Vec *b, Vec *sphere, f32 radius) {
    Vec closest;
    Vec dir;
    f32 len_sq;
    f32 t;
    s32 outside;

    sceVu0SubVector(&dir, b, a);
    len_sq = sceVu0InnerProduct(&dir, &dir);
    t = sphere->w + radius;
    radius = t * t;
    if (len_sq <= 0.0f) {
        return Vec_DistSq(sphere, a) <= radius;
    }

    sceVu0SubVector(&closest, sphere, a);
    t = sceVu0InnerProduct(&closest, &dir);
    if (!(t < 0.0f) && t <= len_sq) {
        sceVu0ScaleVector(&closest, &dir, t / len_sq);
        sceVu0AddVector(&closest, &closest, a);

        return Vec_DistSq(sphere, &closest) <= radius;
    }

    if (!(Vec_DistSq(sphere, a) <= radius)) {
        return 0;
    }

    outside = Vec_DistSq(sphere, b) > radius;

    return outside ^ 1;
}

s32 Coll_RayVsAabb(Vec *a, Vec *b, f32 radius, CollBounds *box) {
    if (a->x + radius < box->min.x && b->x + radius < box->min.x) {
        return 0;
    }

    if (a->y + radius < box->min.y && b->y + radius < box->min.y) {
        return 0;
    }

    if (a->z + radius < box->min.z && b->z + radius < box->min.z) {
        return 0;
    }

    if (!(a->x - radius <= box->max.x) && !(b->x - radius <= box->max.x)) {
        return 0;
    }

    if (!(a->y - radius <= box->max.y) && !(b->y - radius <= box->max.y)) {
        return 0;
    }

    if (!(a->z - radius <= box->max.z) && !(b->z - radius <= box->max.z)) {
        return 0;
    }

    return 1;
}

s32 Coll_SphereVsTriangle(
        Vec *out, Vec *sphere, Vec *tri, Vec *normal, s32 tri_index, s32 two_sided, f32 *dist) {
    Vec foot;
    Vec to_tri;
    Vec e0;
    Vec e1;
    Vec e2;
    Vec cross;
    Vec edge;
    Vec rel;
    f32 dot;
    f32 radius;
    f32 radius_sq;
    f32 len_sq;
    u8 i;
    Vec *corner;
    f32 t;
    f32 dist_sq;

    radius = sphere->w;
    sceVu0SubVector(&to_tri, tri, sphere);
    dot = sceVu0InnerProduct(&to_tri, normal);
    if (dot < -radius || !(dot <= 0.0f)) {
        return 0;
    }

    sceVu0ScaleVector(&to_tri, normal, dot);
    sceVu0AddVector(&foot, sphere, &to_tri);
    sceVu0SubVector(&e0, tri, &foot);
    sceVu0SubVector(&e1, tri + 1, &foot);
    sceVu0SubVector(&e2, tri + 2, &foot);
    sceVu0OuterProduct(&cross, &e0, &e1);
    sceVu0OuterProduct(&e1, &e1, &e2);
    if (sceVu0InnerProduct(&cross, &e1) > 0.0f) {
        sceVu0OuterProduct(&cross, &e2, &e0);
        if (sceVu0InnerProduct(&e1, &cross) > 0.0f) {
            sceVu0CopyVector(out, &foot);
            out->w = 1.0f;
            sceVu0CopyVector(out + 1, normal);
            *dist = -dot;

            return 1;
        }
    }

    radius_sq = sphere->w * sphere->w;
    for (i = 0; i < 3; i++) {
        corner = &tri[i % 3];
        sceVu0SubVector(&edge, &tri[(i + 1) % 3], corner);
        len_sq = sceVu0InnerProduct(&edge, &edge);
        if (len_sq > 0.0f) {
            sceVu0SubVector(&rel, sphere, corner);
            t = sceVu0InnerProduct(&rel, &edge);
            if (!(t < 0.0f) && t <= len_sq) {
                sceVu0ScaleVector(out, &edge, t / len_sq);
                sceVu0AddVector(out, out, corner);
                out->w = 1.0f;
                sceVu0SubVector(out + 1, sphere, out);
                dist_sq = sceVu0InnerProduct(out + 1, out + 1);
                *dist = dist_sq;
                if (dist_sq <= radius_sq) {
                    *dist = sqrtf(dist_sq);
                    sceVu0ScaleVector(out + 1, out + 1, 1.0f / *dist);

                    return 1;
                }
            }
        }
    }

    return 0;
}

s32 Coll_SweptVsTriangle(CollHit *out, Vec *start, Vec *end, Vec *tri, Vec *normal, s32 tri_index,
        s32 two_sided, f32 *dist) {
    Vec hit_point;
    Vec hit_above;
    Vec dir;
    Vec a1;
    Vec b1;
    Vec c1;
    Vec a2;
    Vec b2;
    Vec c2;
    Vec a3;
    Vec b3;
    Vec c3;
    Vec *v0;
    Vec *v1;
    Vec *v2;
    f32 plane_d;
    f32 dir_dot;
    f32 t;
    f32 side1;
    f32 side2;
    f32 side3;

    v0 = &tri[tri_index % 3];
    v1 = &tri[(tri_index + 1) % 3];
    v2 = &tri[(tri_index + 2) % 3];
    sceVu0SubVector(&dir, end, start);
    dir.w = 0.0f;
    if (two_sided == 0) {
        sceVu0Normalize(&hit_point, &dir);
        if (!(sceVu0InnerProduct(&hit_point, normal) < 0.0f)) {
            return 0;
        }
    }

    plane_d = -sceVu0InnerProduct(v0, normal);
    dir_dot = sceVu0InnerProduct(normal, &dir);
    if (dir_dot == 0.0f) {
        return 0;
    }

    t = -(plane_d + sceVu0InnerProduct(normal, start)) / dir_dot;
    if (!(t <= 1.0f) || t < 0.0f) {
        return 0;
    }

    sceVu0ScaleVector(&dir, &dir, t);
    sceVu0AddVector(&hit_point, start, &dir);
    sceVu0AddVector(&hit_above, &hit_point, normal);
    sceVu0SubVector(&a1, v0, &hit_point);
    a1.w = 0.0f;
    sceVu0SubVector(&b1, v1, v0);
    b1.w = 0.0f;
    sceVu0OuterProduct(&c1, &a1, &b1);
    c1.w = 0.0f;
    side1 = sceVu0InnerProduct(&c1, &hit_above) - sceVu0InnerProduct(&c1, &hit_point);
    sceVu0SubVector(&a2, v1, &hit_point);
    a2.w = 0.0f;
    sceVu0SubVector(&b2, v2, v1);
    b2.w = 0.0f;
    sceVu0OuterProduct(&c2, &a2, &b2);
    c2.w = 0.0f;
    side2 = sceVu0InnerProduct(&c2, &hit_above) - sceVu0InnerProduct(&c2, &hit_point);
    sceVu0SubVector(&a3, v2, &hit_point);
    a3.w = 0.0f;
    sceVu0SubVector(&b3, v0, v2);
    b3.w = 0.0f;
    sceVu0OuterProduct(&c3, &a3, &b3);
    c3.w = 0.0f;
    side3 = sceVu0InnerProduct(&c3, &hit_above) - sceVu0InnerProduct(&c3, &hit_point);
    if (!(side1 < 0.0f || side2 < 0.0f || side3 < 0.0f) ||
            (side1 < 0.0f && side2 < 0.0f && side3 < 0.0f)) {
        sceVu0CopyVector(&out->contact[0], &hit_point);
        out->contact[0].w = 1.0f;
        sceVu0CopyVector(&out->contact[1], normal);
        if (dist) {
            sceVu0SubVector(&hit_point, start, &out->contact[0]);
            hit_point.w = 0.0f;
            *dist = sqrtf(sceVu0InnerProduct(&hit_point, &hit_point));
        }

        return 1;
    }

    return 0;
}

s32 Coll_BoxOverlap(Vec *start, Vec *end, CollBounds *box, Mtx *mtx) {
    Mtx inv;
    Vec local_start;
    Vec local_end;

    sceVu0InversMatrix(&inv, mtx);
    sceVu0ApplyMatrix(&local_start, &inv, start);
    sceVu0ApplyMatrix(&local_end, &inv, end);
    if (local_start.x < box->min.x && local_end.x < box->min.x) {
        return 0;
    }

    if (local_start.y < box->min.y && local_end.y < box->min.y) {
        return 0;
    }

    if (local_start.z < box->min.z && local_end.z < box->min.z) {
        return 0;
    }

    if (!(local_start.x <= box->max.x) && !(local_end.x <= box->max.x)) {
        return 0;
    }

    if (!(local_start.y <= box->max.y) && !(local_end.y <= box->max.y)) {
        return 0;
    }

    if (!(local_start.z <= box->max.z) && !(local_end.z <= box->max.z)) {
        return 0;
    }

    return 1;
}

s32 Coll_RayVsModel(
        CollHit *out, MdlInst *inst, CollLine *ray, u8 mask, MapObjArea *area, s32 first) {
    u8 *header;
    MdlFrame *frame;
    MdlRes *model;
    MdlHitGroup *groups;
    u8 *file;
    u32 layer;
    s32 hit;
    u16 *strip_counts;
    u8 *verts;
    s32 part;
    u32 mesh;
    CollBounds *strip_box;
    CollStripVertices *strip_data;
    s32 i;
    s32 tri_index;
    CollMeshStrip *strip;
    s32 two_sided;
    CollMeshVertex *vertex;
    CollBounds *group_box;
    Vec *corner;
    CollHit tri_hit;
    f32 dist;
    Vec start;
    Vec end;
    Mtx mtx;
    Mtx rot;
    Vec tri[3];
    Vec normal;

    hit = 0;
    if (inst == 0) {
        return 0;
    }

    if (inst->res == 0) {
        return 0;
    }

    if ((model = *inst->res) == 0) {
        return 0;
    }

    /* Retail adds each count in its own register: the steps below keep that. */
    header = (u8 *)model->meshes;
    header = (u8 *)((u8 *)header + model->mesh_count * sizeof(MdlMesh));
    groups = (MdlHitGroup *)(header + model->motion_count * sizeof(MdlMotion));
    groups = (MdlHitGroup *)((u8 *)groups + model->track_count * sizeof(s32));
    file = model->file->addr;
    frame = MDL_FRAME(inst, gs_dbuff_index);
    if (model->hitg_count == 0) {
        return 0;
    }

    sceVu0CopyVector(&start, &ray->start);
    start.w = 1.0f;
    sceVu0CopyVector(&end, &ray->end);
    end.w = 1.0f;
    for (layer = 0; layer < 8; layer++) {
        if (!((1 << layer) & mask)) {
            continue;
        }

        for (part = first != 0; part < inst->bone_count; part++) {
            MdlHitGroup *group;

            if (area) {
                MapPartState *part_state = &area->part_states[part];

                if (!part_state->flags.f.collidable || part_state->flags.f.no_collision) {
                    continue;
                }
            }

            mesh = frame->bones[part + 1].coll_mesh;
            if (mesh == 0xFF) {
                continue;
            }

            if (mesh >= model->hitg_count) {
                continue;
            }

            sceVu0CopyMatrix(&mtx, &frame->bones[part + 1].m);
            sceVu0CopyMatrix(&rot, &frame->bones[part + 1].m);
            sceVu0CopyVector(&rot.m[3], &vec_zero);
            group = &groups[mesh];
            if (!group->hitg_offset) {
                continue;
            }

            if (!group->hbbx_offset) {
                continue;
            }

            if (!group->hitg_offsets[layer]) {
                continue;
            }

            if (!group->hbbx_offsets[layer]) {
                continue;
            }

            strip_counts = (u16 *)(file + group->hitg_offset);
            strip_box = (CollBounds *)(file + group->hbbx_offsets[layer]);
            verts = (u8 *)(file + group->verts_offset);
            strip = (CollMeshStrip *)(file + group->hitg_offsets[layer]);
            group_box = (CollBounds *)(file + group->hbbx_offset);
            if (area && !Coll_BoxOverlap(&start, &end, &(group_box + 1)[layer], &mtx)) {
                continue;
            }

            for (i = 0; i < strip_counts[layer]; i++, strip++, strip_box++) {
                two_sided = 0;
                if (area && !Coll_BoxOverlap(&start, &end, strip_box, &mtx)) {
                    continue;
                }

                if (game_settings.only_strip != -1 && i != game_settings.only_strip) {
                    continue;
                }

                strip_data = (CollStripVertices *)(verts + strip->vertex_offset);
                vertex = strip_data->vertices;
                if (strip_data->corners[0].two_sided) {
                    two_sided = 1;
                }

                sceVu0CopyVector(&tri[0], (Vec *)&strip_data->corners[0].x);
                tri[0].w = 1.0f;
                sceVu0CopyVector(&tri[1], (Vec *)&strip_data->corners[1].x);
                tri[1].w = 1.0f;
                sceVu0ApplyMatrix(&tri[0], &mtx, &tri[0]);
                sceVu0ApplyMatrix(&tri[1], &mtx, &tri[1]);
                for (tri_index = 0; tri_index < strip->vertex_count - 2; tri_index++, vertex++) {
                    corner = &tri[(tri_index + 2) % 3];
                    sceVu0CopyVector(corner, (Vec *)&vertex->x);
                    corner->w = 1.0f;
                    sceVu0ApplyMatrix(corner, &mtx, corner);
                    sceVu0ApplyMatrix(&normal, &rot, &vertex->normal);
                    sceVu0Normalize(&normal, &normal);
                    normal.w = 0.0f;
                    if (game_settings.only_triangle != -1 &&
                            tri_index != game_settings.only_triangle) {
                        continue;
                    }

                    if (Coll_SweptVsTriangle(&tri_hit, &start, &end, tri, &normal, tri_index,
                                two_sided, &dist)) {
                        sceVu0CopyVector(&end, &tri_hit.contact[0]);
                        end.w = 1.0f;
                        sceVu0CopyVector(&out->contact[0], &tri_hit.contact[0]);
                        sceVu0CopyVector(&out->contact[1], &tri_hit.contact[1]);
                        out->model = model;
                        hit = 1;
                        out->group_counts = strip_counts;
                        out->strip = strip;
                        out->vertex = vertex;
                        out->part = part;
                    }
                }
            }
        }
    }

    return hit;
}
