#include "game/map.h"
#include "game/effect.h"
#include "game/gfx.h"
#include "game/input.h"
#include "game/player.h"
#include "game/enemy.h"
#include "sdk/string.h"
#include "sdk/math.h"
#include "game/map_object.h"
#include "game/entity.h"

/* As this unit calls them: the callers disagree on u8/s16 versus s32, so no header has them. */
s32 Enemy_GetCollider(Actor *, u8, Vec **, Vec **);
s32 Enemy_GetAttachMatrix(Actor *, ActorCtl *, Mtx *);
u8 Ent_GetTypeByte(u16 *);
s32 Enemy_IsAiDisabled(void);
u8 EnemyScr_CanHit(Actor *, u8);
void EnemyScr_HitLanded(Actor *, u8);
void EnemyScr_OnHit(Actor *, u8, u8);

s16 land_sfx_by_floor[] = { 0x1db, 0x1db, 0x1db, 0x1da, 0x1dc, 0x1de, 0x1dd, -1, 0x1db, 0x1db, -1,
    -1, -1, -1, 0x1dd, -1 };

s16 step_sfx_by_floor[] = { 0x1e0, 0x1e0, 0x1e0, 0x1e1, 0x1e6, 0x1e2, 0x1e3, 0x1e5, 0x1e0, 0x1e0,
    -1, -1, -1, -1, 0x1e4, -1 };

s16 splatter_sfx_a_by_attack[] = { 0x1f4, 0x1f5, 0x1f6, 0x1f4, 0x1f5, 0x1f6, 0, 0 };
s16 splatter_sfx_b_by_attack[] = { 0x1f9, 0x1fa, 0x1fb, 0x1f9, 0x1fa, 0x1fb, 0, 0 };
Vec combat_update_projectile_ones = { 1.0f, 1.0f, 1.0f };
Qword world_up = { .v = { 0.0f, 1.0f, 0.0f, 0.0f } };

static inline void Actor_RotateAboutAxis(
        Vec *out, Vec *axis, Vec *vec, f32 cos_a, f32 sin_a, f32 one_minus_cos) {
    out->x = vec->x * (cos_a + one_minus_cos * (axis->x * axis->x)) +
             vec->y * (one_minus_cos * (axis->y * axis->x) - axis->z * sin_a) +
             vec->z * (one_minus_cos * (axis->z * axis->x) + axis->y * sin_a);
    out->y = vec->x * (one_minus_cos * (axis->y * axis->x) + axis->z * sin_a) +
             vec->y * (cos_a + one_minus_cos * (axis->y * axis->y)) +
             vec->z * (one_minus_cos * (axis->z * axis->y) - axis->x * sin_a);
    out->z = vec->x * (one_minus_cos * (axis->z * axis->x) - axis->y * sin_a) +
             vec->y * (one_minus_cos * (axis->z * axis->y) + axis->x * sin_a) +
             vec->z * (cos_a + one_minus_cos * (axis->z * axis->z));
}

void Actor_BuildLookMatrix(Actor *actor, Mtx *mtx) {
    Vec fwd;
    Qword up;
    Vec look[4];
    Vec reflect;
    Vec axis;
    f32 dot;
    f32 blend;

    up = world_up;
    sceVu0SubVector(&look[2], &mtx->m[3], &Player_GetBody()->pos);
    sceVu0Normalize(&look[2], &look[2]);
    sceVu0Normalize(&fwd, &mtx->m[2]);
    dot = sceVu0InnerProduct(&fwd, &look[2]);
    if (dot < 0.0f) {
        sceVu0ScaleVector(&reflect, &fwd, -2.0f * dot);
        sceVu0AddVector(&look[2], &look[2], &reflect);
        sceVu0Normalize(&look[2], &look[2]);
        dot = sceVu0InnerProduct(&fwd, &look[2]);
    }

    if (dot < 0.5f) {
        sceVu0OuterProduct(&axis, &fwd, &look[2]);
        sceVu0Normalize(&axis, &axis);
        Actor_RotateAboutAxis(&look[2], &axis, &fwd, 0.5f, 0.8660254f, 0.5f);
        sceVu0Normalize(&look[2], &look[2]);
    }

    sceVu0OuterProduct(&look[0], &up.v, &look[2]);
    sceVu0Normalize(&look[0], &look[0]);
    sceVu0OuterProduct(&look[1], &look[2], &look[0]);
    sceVu0CopyVector(&look[3], &mtx->m[3]);
    look[0].w = 0.0f;
    look[1].w = 0.0f;
    look[2].w = 0.0f;
    sceVu0ScaleVector(&look[0], &look[0], sqrtf(sceVu0InnerProduct(&mtx->m[0], &mtx->m[0])));
    sceVu0ScaleVector(&look[1], &look[1], sqrtf(sceVu0InnerProduct(&mtx->m[1], &mtx->m[1])));
    sceVu0ScaleVector(&look[2], &look[2], sqrtf(sceVu0InnerProduct(&mtx->m[2], &mtx->m[2])));
    blend = Enemy_GetLookBlend(actor);
    sceVu0CopyVector(&look[3], &mtx->m[3]);
    Mtx_LerpScaled(mtx->m, mtx->m, look, 1.0f - blend);
}

void Actor_UpdateBones(Actor *actor) {
    MdlBoneFlags root_flags;
    MdlBoneFlags parent_flags;
    MdlBoneFlags flags;
    MdlBone *bones;
    u8 done;
    u8 i;
    MdlBone *b;
    ActorCtl *ctl;
    u8 delay;
    MdlInst *inst;

    done = 0;
    inst = actor->body->ctl.inst;
    ctl = &actor->body->ctl;
    bones = (MDL_FRAME(inst, gs_dbuff_index))->bones;
    delay = inst->hide_frames;
    if (delay) {
        inst->hide_frames--;
    }

    sceVu0CopyMatrix((Mtx *)bones, &mtx_identity);
    sceVu0AddVector(&bones->m.m[3], &bones->m.m[3], &inst->root_offset);
    sceVu0CopyVector(Enemy_GetHeadPosPtr(actor), &bones->m.m[3]);
    sceVu0CopyVector(Enemy_GetBodyPosPtr(actor), &bones->m.m[3]);
    root_flags.w = bones->flags.w;
    root_flags.tree_hidden = 0;
    root_flags.unk_0_2 = 0;
    if (root_flags.hide_tree) {
        root_flags.tree_hidden = 1;
    }

    if (root_flags.unk_0_1) {
        root_flags.unk_0_2 = 1;
    }

    bones->flags.w = root_flags.w;
    for (i = 1; i < inst->bone_count + 1; i++) {
        b = &bones[i];
        flags.w = b->flags.w;
        parent_flags.w = bones[b->parent].flags.w;
        flags.tree_hidden = 0;
        flags.unk_0_2 = 0;
        if (flags.hide_tree) {
            flags.tree_hidden = 1;
        }

        if (flags.unk_0_1) {
            flags.unk_0_2 = 1;
        }

        if (!flags.detached) {
            u8 part_idx;
            ActorPartDef *part_def;

            sceVu0MulMatrix((Mtx *)b, (Mtx *)&bones[b->parent], &b->base);
            if (parent_flags.tree_hidden) {
                flags.tree_hidden = 1;
            }

            if (parent_flags.unk_0_2) {
                flags.unk_0_2 = 1;
            }

            b->flags.w = flags.w;
            part_idx = b->index;
            part_def = Enemy_GetPartValue(actor, actor->bone_parts[part_idx]);
            if (part_def->bone == part_idx) {
                if (part_def->kind == ACTOR_PART_BODY) {
                    if (done == 0) {
                        sceVu0CopyVector(Enemy_GetHeadPosPtr(actor), &b->m.m[3]);
                    }

                    sceVu0CopyVector(Enemy_GetBodyPosPtr(actor), &b->m.m[3]);
                }

                if (part_def->kind == ACTOR_PART_HEAD) {
                    if (ctl->def->move.unk_1D.b3) {
                        Actor_BuildLookMatrix(actor, &b->m);
                    }

                    sceVu0CopyVector(Enemy_GetHeadPosPtr(actor), &b->m.m[3]);
                    done = 1;
                }
            }
        } else {
            u8 part_idx;
            ActorPartDef *part_def;

            sceVu0MulMatrix((Mtx *)b, &b->detached_parent, &b->base);
            b->flags.w = flags.w;
            part_idx = b->index;
            part_def = Enemy_GetPartValue(actor, actor->bone_parts[part_idx]);
            if (part_def->bone == part_idx && part_def->kind == ACTOR_PART_HEAD) {
                sceVu0CopyVector(Enemy_GetHeadPosPtr(actor), &bones[b->parent].m.m[3]);
                done = 1;
            }
        }
    }
}

void Actor_UpdateFog(Actor *actor, MapObjArea *area, MapPart *part, MapObjEntry *entry) {
    MapFog *fog;
    s32 fog_id;
    f32 blend;

    if (actor == NULL) {
        return;
    }

    if (area == NULL) {
        fog = Map_GetDefaultFog();
    } else {
        fog_id = -1;
        if (Actor_IsPlayer(actor)) {
            if (part != NULL) {
                fog_id = part->fog_id;
            } else if (entry != NULL) {
                fog_id = entry->fog_id;
            }
        } else if (part != NULL && part->flags.f.has_fog) {
            fog_id = part->fog_id;
        } else if (entry != NULL && entry->flags.has_fog) {
            fog_id = entry->fog_id;
        }

        fog = Map_FindFog(area, fog_id);
        if (fog == NULL) {
            fog = Map_GetDefaultFog();
        }
    }

    if (fog != NULL) {
        if ((actor->enemy.spawn_frames) < 3) {
            actor->fog_color.x = fog->color.x;
            actor->fog_color.y = fog->color.y;
            actor->fog_color.z = fog->color.z;
            actor->fog_color.w = fog->color.w;
            actor->fog_range.x = fog->range.x;
            actor->fog_range.y = fog->range.y;
            actor->fog_range.z = fog->range.z;
            actor->fog_range.w = fog->range.w;
            actor->fog_intensity = fog->intensity;
        } else {
            blend = game_settings.fog_blend;
            actor->fog_color.x = actor->fog_color.x + blend * (fog->color.x - actor->fog_color.x);
            actor->fog_color.y = actor->fog_color.y + blend * (fog->color.y - actor->fog_color.y);
            actor->fog_color.z = actor->fog_color.z + blend * (fog->color.z - actor->fog_color.z);
            actor->fog_color.w = actor->fog_color.w + blend * (fog->color.w - actor->fog_color.w);
            actor->fog_range.x = actor->fog_range.x + blend * (fog->range.x - actor->fog_range.x);
            actor->fog_range.y = actor->fog_range.y + blend * (fog->range.y - actor->fog_range.y);
            actor->fog_range.z = actor->fog_range.z + blend * (fog->range.z - actor->fog_range.z);
            actor->fog_range.w = actor->fog_range.w + blend * (fog->range.w - actor->fog_range.w);
            actor->fog_intensity =
                    actor->fog_intensity + blend * (fog->intensity - actor->fog_intensity);
        }
    }
}

void Actor_OffsetColliders(Actor *actor, Vec *offset) {
    Vec *ends[4];
    Vec *starts[4];
    u8 i;
    u8 count;
    MdlInst *inst;
    MdlBone *bone;

    count = Enemy_GetColliderCount(actor);
    offset->w = 0.0f;
    for (i = 0; i < count; i++) {
        ends[0] = 0;
        starts[0] = 0;
        if ((u8)Enemy_GetCollider(actor, i, ends, starts)) {
            sceVu0AddVector(ends[0], ends[0], offset);
        }
    }

    inst = actor->body->ctl.inst;
    bone = (MDL_FRAME(inst, gs_dbuff_index))->bones;
    sceVu0AddVector(&bone[1].base.m[3], &bone[1].base.m[3], offset);
    i = 1;
    if (i < inst->bone_count + 1) {
        bone++;
        do {
            if (!bone->flags.detached) {
                sceVu0AddVector(&bone->m.m[3], &bone->m.m[3], offset);
            }

            bone++;
            i++;
        } while (i < inst->bone_count + 1);
    }
}

s32 Actor_CollideCapsules(Actor *a, Actor *b, CollisionVector out) {
    Vec *a_end[4];
    Vec *b_end[4];
    Vec *a_start[4];
    Vec *b_start[4];
    f32 value;
    f32 penetration;
    Vec segment;
    Vec separation;
    Vec sample_pos;
    Vec contact;
    Vec offset;
    Vec lower;
    Vec upper;
    u8 count_b;
    u8 count_a;
    f32 length;
    u8 j;
    f32 radius_sq;
    u32 sample_count;
    f32 radius;
    u8 i;
    u32 sample;

    count_a = Enemy_GetColliderCount(a);
    count_b = Enemy_GetColliderCount(b);
    for (i = 0; i < count_a; i++) {
        Enemy_GetCollider(a, i, a_end, a_start);
        sceVu0SubVector(&segment, a_end[0], a_start[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        if (!(length <= 0.9f * a_end[0]->w)) {
            sample_count = (u32)(length / (0.9f * a_end[0]->w)) + 1;
            if (sample_count > 6) {
                sample_count = 6;
            }

            for (j = 0; j < count_b; j++) {
                Enemy_GetCollider(b, j, b_end, b_start);
                value = a_end[0]->w + b_end[0]->w;
                radius = value;
                for (sample = 0; sample < sample_count; sample = (u8)(sample + 1)) {
                    radius_sq = radius * radius;
                    value = u2f(sample) / u2f(sample_count);
                    sceVu0ScaleVector(&sample_pos, &segment, value);
                    sceVu0AddVector(&sample_pos, &sample_pos, a_start[0]);
                    sceVu0SubVector(&separation, b_end[0], &sample_pos);
                    separation.y = 0.0f;
                    if (sceVu0InnerProduct(&separation, &separation) - radius_sq <= 0.0f) {
                        Player_GetHeadPos(&lower);
                        Player_GetFootPos(&upper);
                        if (sample_pos.y < lower.y) {
                            if (sample_pos.y < lower.y - radius) {
                                continue;
                            }

                            sceVu0CopyVector(&contact, &lower);
                        } else if (!(sample_pos.y <= upper.y)) {
                            if (!(sample_pos.y <= upper.y + radius)) {
                                continue;
                            }

                            sceVu0CopyVector(&contact, &upper);
                        } else {
                            sceVu0CopyVector(&contact, &lower);
                            contact.y = sample_pos.y;
                        }

                        sceVu0SubVector(&separation, &contact, &sample_pos);
                        penetration = sqrtf(sceVu0InnerProduct(&separation, &separation));
                        penetration = radius - penetration;
                        if (!(penetration <= 0.0f)) {
                            sceVu0ScaleVector(&offset, &segment, value);
                            sceVu0SubVector(out, a_end[0], &contact);
                            sceVu0Normalize(out, out);
                            sceVu0ScaleVector(out, out, 1.0f + penetration);
                            sceVu0AddVector(out, out, &offset);
                            out->w = 0.0f;

                            return 1;
                        }
                    }
                }
            }
        } else {
            Vec short_separation;
            Vec short_contact;
            Vec short_lower;
            Vec short_upper;

            for (j = 0; j < count_b; j++) {
                Enemy_GetCollider(b, j, b_end, b_start);
                radius = a_end[0]->w + b_end[0]->w;
                sceVu0SubVector(&short_separation, b_end[0], a_end[0]);
                short_separation.y = 0.0f;
                if (sceVu0InnerProduct(&short_separation, &short_separation) - radius * radius <=
                        0.0f) {
                    Player_GetHeadPos(&short_lower);
                    Player_GetFootPos(&short_upper);
                    if (a_end[0]->y < short_lower.y) {
                        if (a_end[0]->y < short_lower.y - radius) {
                            continue;
                        }

                        sceVu0CopyVector(&short_contact, &short_lower);
                    } else if (!(a_end[0]->y <= short_upper.y)) {
                        if (!(a_end[0]->y <= short_upper.y + radius)) {
                            continue;
                        }

                        sceVu0CopyVector(&short_contact, &short_upper);
                    } else {
                        sceVu0CopyVector(&short_contact, &short_lower);
                        short_contact.y = a_end[0]->y;
                    }

                    sceVu0SubVector(&short_separation, &short_contact, a_end[0]);
                    radius = radius -
                             sqrtf(sceVu0InnerProduct(&short_separation, &short_separation));
                    if (!(radius <= 0.0f)) {
                        sceVu0SubVector(out, a_end[0], &short_contact);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, 1.0f + radius);
                        out->w = 0.0f;

                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

s32 Actor_CollideCapsulesB(Actor *a, Actor *b, CollisionVector out) {
    Vec *a_end[4];
    Vec *b_end[4];
    Vec *a_start[4];
    Vec *b_start[4];
    Vec segment;
    Vec separation;
    Vec sample_offset;
    Vec top;
    Vec bottom;
    Vec contact;
    Vec offset;
    Vec short_separation;
    Vec short_top;
    Vec short_bottom;
    Vec short_contact;
    u8 i;
    u8 j;
    u32 sample_count;
    u32 sample;
    u8 count_b;
    u8 count_a;
    f32 radius_sq;
    f32 penetration;
    f32 sample_fraction;
    f32 radius;
    f32 length;
    f32 value;

    count_a = Enemy_GetColliderCount(a);
    count_b = Enemy_GetColliderCount(b);
    for (i = 0; i < count_a; i++) {
        Enemy_GetCollider(a, i, a_end, a_start);
        sceVu0SubVector(&segment, a_end[0], a_start[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        if (!(length <= 0.9f * a_end[0]->w)) {
            sample_count = (u32)(length / (0.9f * a_end[0]->w)) + 1;
            if (sample_count > 6) {
                sample_count = 6;
            }

            for (j = 0; j < count_b; j++) {
                Enemy_GetCollider(b, j, b_end, b_start);
                value = a_end[0]->w + b_end[0]->w;
                radius = value;
                for (sample = 0; sample < sample_count; sample = (u8)(sample + 1)) {
                    radius_sq = radius * radius;
                    Player_GetPrevHeadPos(&top);
                    Player_GetPrevFootPos(&bottom);
                    value = u2f(sample) / u2f(sample_count);
                    sample_fraction = value;
                    sceVu0ScaleVector(&sample_offset, &segment, sample_fraction);
                    sceVu0AddVector(&top, &sample_offset, &top);
                    sceVu0AddVector(&bottom, &sample_offset, &bottom);
                    sceVu0AddVector(&sample_offset, &sample_offset, a_start[0]);
                    sceVu0SubVector(&separation, b_end[0], &sample_offset);
                    separation.y = 0.0f;
                    if (sceVu0InnerProduct(&separation, &separation) - radius_sq <= 0.0f) {
                        if (b_end[0]->y < top.y) {
                            if (b_end[0]->y < top.y - radius) {
                                continue;
                            }

                            sceVu0CopyVector(&contact, &top);
                        } else if (!(b_end[0]->y <= bottom.y)) {
                            if (!(b_end[0]->y <= bottom.y + radius)) {
                                continue;
                            }

                            sceVu0CopyVector(&contact, &bottom);
                        } else {
                            sceVu0CopyVector(&contact, &top);
                            contact.y = b_end[0]->y;
                        }

                        sceVu0SubVector(&separation, b_end[0], &contact);
                        penetration = sqrtf(sceVu0InnerProduct(&separation, &separation));
                        penetration = radius - penetration;
                        if (!(penetration <= 0.0f)) {
                            sceVu0ScaleVector(&offset, &segment, sample_fraction);
                            sceVu0SubVector(out, &contact, b_end[0]);
                            sceVu0Normalize(out, out);
                            sceVu0ScaleVector(out, out, 1.0f + penetration);
                            sceVu0AddVector(out, out, &offset);
                            out->w = 0.0f;

                            return 1;
                        }
                    }
                }
            }
        } else {
            for (j = 0; j < count_b; j++) {
                Enemy_GetCollider(b, j, b_end, b_start);
                radius = a_end[0]->w + b_end[0]->w;
                Player_GetHeadPos(&short_top);
                Player_GetFootPos(&short_bottom);
                sceVu0SubVector(&short_separation, b_end[0], a_end[0]);
                short_separation.y = 0.0f;
                if (sceVu0InnerProduct(&short_separation, &short_separation) - radius * radius <=
                        0.0f) {
                    if (b_end[0]->y < short_top.y) {
                        if (b_end[0]->y < short_top.y - radius) {
                            continue;
                        }

                        sceVu0CopyVector(&short_contact, &short_top);
                    } else if (!(b_end[0]->y <= short_bottom.y)) {
                        if (!(b_end[0]->y <= short_bottom.y + radius)) {
                            continue;
                        }

                        sceVu0CopyVector(&short_contact, &short_bottom);
                    } else {
                        sceVu0CopyVector(&short_contact, &short_top);
                        short_contact.y = b_end[0]->y;
                    }

                    sceVu0SubVector(&short_separation, b_end[0], &short_contact);
                    radius = radius -
                             sqrtf(sceVu0InnerProduct(&short_separation, &short_separation));
                    if (!(radius <= 0.0f)) {
                        sceVu0SubVector(out, &short_contact, b_end[0]);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, 1.0f + radius);
                        out->w = 0.0f;

                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

s32 Actor_PushApart(Actor *a, Actor *b, Vec *out) {
    Vec *a_end[4];
    Vec *b_end[4];
    Vec *a_start[4];
    Vec *b_start[4];
    Vec segment;
    Vec separation;
    Vec sample_pos;
    Vec offset;
    Vec short_sep;
    u8 count_a;
    u8 count_b;
    u8 i;
    u8 k;
    u32 steps;
    u32 j;
    f32 length;
    f32 step;
    f32 radius;
    f32 gap;
    f32 fraction;
    Vec *pos_a;
    Vec *pos_b;

    count_a = Enemy_GetColliderCount(a);
    count_b = Enemy_GetColliderCount(b);
    for (i = 0; i < count_a; i++) {
        Enemy_GetCollider(a, i, a_end, a_start);
        sceVu0SubVector(&segment, a_end[0], a_start[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        step = 0.9f * a_end[0]->w;
        if (!(length <= step)) {
            steps = (u32)(length / step) + 1;
            if (steps > 6) {
                Actor_IsPlayer(a);
                steps = 6;
            }

            for (k = 0; k < count_b; k++) {
                Enemy_GetCollider(b, k, b_end, b_start);
                radius = a_end[0]->w + b_end[0]->w;
                for (j = 0; j < steps; j = (u8)(j + 1)) {
                    fraction = u2f(j) / u2f(steps);
                    sceVu0ScaleVector(&sample_pos, &segment, fraction);
                    sceVu0AddVector(&sample_pos, &sample_pos, a_start[0]);
                    sceVu0SubVector(&separation, b_end[0], &sample_pos);
                    gap = sqrtf(sceVu0InnerProduct(&separation, &separation)) - radius;
                    if (!(gap <= 0.0f) == 0) {
                        pos_a = Enemy_GetPositionPtr(a);
                        pos_b = Enemy_GetPositionPtr(b);
                        sceVu0ScaleVector(&offset, &segment, fraction - 1.0f);
                        sceVu0AddVector(out, pos_a, &offset);
                        sceVu0SubVector(out, pos_b, out);
                        sceVu0Normalize(out, out);
                        sceVu0ScaleVector(out, out, gap * a_end[0]->w / radius);
                        sceVu0AddVector(out, out, &offset);
                        out->w = 0.0f;

                        return 1;
                    }
                }
            }
        } else {
            for (k = 0; k < count_b; k++) {
                Enemy_GetCollider(b, k, b_end, b_start);
                radius = a_end[0]->w + b_end[0]->w;
                sceVu0SubVector(&short_sep, b_end[0], a_end[0]);
                step = sqrtf(sceVu0InnerProduct(&short_sep, &short_sep)) - radius;
                if (!(step <= 0.0f) == 0) {
                    pos_a = Enemy_GetPositionPtr(a);
                    pos_b = Enemy_GetPositionPtr(b);
                    sceVu0SubVector(out, pos_b, pos_a);
                    sceVu0Normalize(out, out);
                    out->x *= step * a_end[0]->w / radius;
                    out->y *= step * a_end[0]->w / radius;
                    out->z *= step * a_end[0]->w / radius;
                    out->w = 0.0f;

                    return 1;
                }
            }
        }
    }

    return 0;
}

u8 Actor_CollideSegment(Actor *actor, u8 collider, s32 mask, s32 flags, Vec *out, u8 first_step) {
    Vec *ends[4];
    Vec *starts[4];
    Vec segment;
    CollSegment seg;
    CollHit coll_hit;
    Vec offset;
    u8 ok;
    u32 j;
    u32 steps;
    f32 length;
    f32 step;
    f32 fraction;

    ok = 0;
    ends[0] = 0;
    starts[0] = 0;
    if ((u8)Enemy_GetCollider(actor, collider, ends, starts)) {
        sceVu0SubVector(&segment, ends[0], starts[0]);
        length = sqrtf(sceVu0InnerProduct(&segment, &segment));
        step = 0.9f * ends[0]->w;
        if (!(length <= step)) {
            steps = (u32)(length / step) + 1;
            if (steps > 8) {
                steps = 8;
            }

            for (j = first_step; j <= steps; j++) {
                fraction = (f32)j / (f32)steps;
                sceVu0ScaleVector(&seg.p, &segment, fraction);
                sceVu0AddVector(&seg.p, &seg.p, starts[0]);
                seg.p.w = ends[0]->w;
                memset(&coll_hit, 0, sizeof(coll_hit));
                if (map_areas[0]) {
                    Enemy_RaycastMapA(*map_areas[0], &coll_hit, &seg, mask, flags);
                }

                if (map_areas[1]) {
                    Enemy_RaycastMapA(*map_areas[1], &coll_hit, &seg, mask, flags);
                }

                if (coll_hit.group_counts) {
                    sceVu0ScaleVector(&offset, &segment, fraction - 1.0f);
                    sceVu0ScaleVector(out, &coll_hit.contact[1], seg.p.w);
                    sceVu0AddVector(out, out, &coll_hit.contact[0]);
                    sceVu0SubVector(out, out, &seg.p);
                    sceVu0AddVector(out, out, &offset);
                    ok = 1;
                    break;
                }
            }
        } else {
            sceVu0CopyVector(&seg.p, ends[0]);
            memset(&coll_hit, 0, sizeof(coll_hit));
            if (map_areas[0]) {
                Enemy_RaycastMapA(*map_areas[0], &coll_hit, &seg, mask, flags);
            }

            if (map_areas[1]) {
                Enemy_RaycastMapA(*map_areas[1], &coll_hit, &seg, mask, flags);
            }

            if (coll_hit.group_counts) {
                sceVu0ScaleVector(out, &coll_hit.contact[1], seg.p.w);
                sceVu0AddVector(out, out, &coll_hit.contact[0]);
                sceVu0SubVector(out, out, &seg.p);
                ok = 1;
            }
        }
    }

    return ok;
}

static inline u8 Combat_CanHit(Actor *attacker, Actor *target) {
    if (Actor_IsPlayer(attacker)) {
        if (Actor_IsPlayer(target)) {
            return 0;
        }

        return 1;
    }

    return EnemyScr_CanHit(attacker, Ent_GetTypeByte((u16 *)target));
}

s32 Combat_TraceWeaponHit(
        Actor *attacker, ActorPart *weapon, Actor *target, CollSweepHit *out_hit) {
    CollSweepHit sweep;
    CollSegment seg;
    Vec target_pos;
    s32 best;
    s32 count;
    s32 i;
    ActorPartDef *part_def;
    ActorPart *part;
    u8 ok;
    u8 is_player;

    best = -1;
    count = target->part_count;
    sweep.hit = 0;
    out_hit->hit = 0;
    out_hit->point.w = 2.0f;
    if (Enemy_IsAiDisabled()) {
        return best;
    }

    if (attacker == target) {
        return best;
    }

    if (Enemy_IsDead(target)) {
        return best;
    }

    if (Enemy_IsFrameUnhittable(target)) {
        return best;
    }

    if (Enemy_IsAiDisabled()) {
        ok = 0;
    } else {
        ok = Combat_CanHit(attacker, target);
    }

    if (ok == 0) {
        return -1;
    }

    Coll_ClosestPointA(&seg.p, &weapon->prev_attack_seg[0], &weapon->attack_seg[0]);
    Enemy_CopyPosition(target, &target_pos);
    if (!Coll_CylinderVsSegment(&seg, &target_pos, target->def->radius, target->def->height)) {
        return -1;
    }

    for (i = 0; i < count; i++) {
        part_def = Enemy_GetPartValue(target, i);
        if (!part_def->hittable) {
            continue;
        }

        if (part_def->kind == ACTOR_PART_BODY) {
            continue;
        }

        is_player = Actor_IsPlayer(target);
        if (is_player != (part_def->kind == ACTOR_PART_PLAYER)) {
            continue;
        }

        part = Enemy_GetPart(target, i);
        if (part->part_flags.f.broken) {
            continue;
        }

        Coll_SweepCapsules(&sweep, (CollCapsuleEnd *)&weapon->prev_attack_seg[0],
                (CollCapsuleEnd *)&weapon->attack_seg[0], (CollCapsuleEnd *)&part->prev_hit_pos,
                (CollCapsuleEnd *)part, 0.95f);
        if (sweep.hit && i != 0xFF && sweep.point.w < out_hit->point.w) {
            best = i;
            *out_hit = sweep;
            out_hit->point.w = sweep.point.w;
        }
    }

    return best;
}

void Combat_ProcessHit(Actor *attacker, Attack *attack, Actor *target, s32 part) {
    u8 landed;
    u8 hp_percent;
    s32 damage;

    if (Enemy_IsAiDisabled()) {
        return;
    }

    if (target == 0) {
        return;
    }

    if (Actor_IsPlayer(target)) {
        landed = 1;
        if (Player_IsBusy()) {
            return;
        }

        if (attack->magic) {
            Player_TakeMagicHit(attack);
        } else {
            landed = (u8)Player_TakePhysicalHit(attack, attacker);
        }

        if (attacker == 0) {
            return;
        }

        if (Actor_IsPlayer(attacker)) {
            return;
        }

        Enemy_SetAttackActive(attacker, 0);
        if (landed) {
            EnemyScr_HitLanded(attacker, Ent_GetTypeByte((u16 *)target));
        } else {
            Enemy_TryStartMoveMotion(attacker);
        }
    } else {
        landed = (u8)Combat_ApplyDamage(
                target, part, attack, Ent_GetTypeByte((u16 *)attacker), &damage);
        hp_percent = Enemy_GetHpPercent(target);
        EnemyScr_OnHit(target, Ent_GetTypeByte((u16 *)attacker), hp_percent);
        if (attacker == 0) {
            return;
        }

        if (!landed) {
            return;
        }

        if (Actor_IsPlayer(attacker)) {
            if (attack->magic) {
                Player_Nop((s8 *)target, damage, part, (u8)landed - 1);
            } else {
                Player_OnHitEnemy(target, damage, part, (u8)landed - 1);
            }
        } else {
            Enemy_SetAttackActive(attacker, 0);
            EnemyScr_HitLanded(attacker, Ent_GetTypeByte((u16 *)target));
        }
    }
}

void Combat_CheckAttackHits(Actor *attacker, ActorPart *weapon, Attack *attack) {
    s32 it;
    CollSweepHit sweep;
    f32 best_dist;
    Actor *best_target;
    s32 best_part;
    Actor *target;
    s32 part;

    if (Enemy_IsAiDisabled() == 0) {
        if (Actor_IsPlayer(attacker) != 0) {
            Player_TraceAttack(weapon, attack);
        }

        best_dist = 2.0f;
        it = 0;
        best_target = NULL;
        best_part = 0;
        target = ActorList_Next(&it);
        while (target != NULL) {
            part = -1;
            if (Actor_IsPlayer(attacker) != 0 && attack->magic == 0) {
                if (Player_IsHitTarget((u16 *)target) <= 0) {
                    part = Combat_TraceWeaponHit(attacker, weapon, target, &sweep);
                }
            } else {
                part = Combat_TraceWeaponHit(attacker, weapon, target, &sweep);
            }

            if (part != -1) {
                if (!(best_dist <= sweep.point.w)) {
                    best_target = target;
                    best_part = part;
                    best_dist = sweep.point.w;
                }
            }

            target = ActorList_Next(&it);
        }

        Combat_ProcessHit(attacker, attack, best_target, (u8)best_part);
    }
}

void Combat_UpdateAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting) {
    Actor *actor;
    ActorPart *part;
    Vec *seg;
    f32 *values;
    MdlFrame *frame;
    Attack attack;
    DrawCapsule capsule;

    actor = ActorList_GetCurrent();
    part = Enemy_GetPart(actor, actor->collider_parts[bone + 0x18]);
    frame = MDL_FRAME(inst, gs_dbuff_index);
    seg = &part->attack_seg[0];
    values = &params[ev->param].f + ev->offset;
    sceVu0CopyVector(&part->prev_attack_seg[0], seg);
    sceVu0CopyVector(&part->prev_attack_seg[1], &part->attack_seg[1]);
    if (Actor_IsPlayer(actor) != 0) {
        if (Player_GetWeaponSegment((CollSegment *)seg) == 0) {
            Actor_SegmentToRay((Vec *)(values + 1), (Vec *)(values + 4), seg, seg + 1, values[0]);
            seg[1].w = Player_ScaleByPitch(seg[1].w);
        }

        Actor_TransformRay(seg, seg + 1, &frame->bones[(u8)bone + 1].m, seg, seg + 1);
    } else {
        Actor_SegmentToRay((Vec *)(values + 1), (Vec *)(values + 4), seg, seg + 1, values[0]);
        Actor_TransformRay(seg, seg + 1, &frame->bones[(u8)bone + 1].m, seg, seg + 1);
    }

    if (starting != 0) {
        Enemy_SetAttackActive(actor, 1);
    } else if ((u8)Enemy_GetAttackActive(actor) == 1) {
        if (Actor_IsPlayer(actor) != 0) {
            Player_InitAttack(&attack);
            Combat_CheckAttackHits(actor, part, &attack);
        } else {
            Combat_CheckAttackHits(actor, part, &actor->def->attacks[ev->id]);
        }
    }

    if (game_settings.debug_lines) {
        sceVu0CopyVector(&capsule.pos, seg);
        sceVu0CopyVector(&capsule.dir, seg + 1);
        sceVu0CopyMatrix(&capsule.m, &mtx_identity);
        Draw_DebugCapsule(&capsule);
    }
}

void Combat_UpdateProjectile(f32 t, MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev,
        MdlMotionParam *params, s32 starting) {
    Actor *actor;
    MdlMotionParam *param;
    s32 sfx_id;
    FxInstance *sfx;
    s16 variant;
    s8 table_idx;
    f32 dist;

    if (starting == 0) {
        return;
    }

    actor = ActorList_GetCurrent();
    param = &params[ev->param];
    sfx_id = param[0].i;
    sfx = 0;
    if (!(u8)Game_IsSplatterEnabled() && sfx_id >= FX_SPLATTER_A && sfx_id <= FX_SPLATTER_LAST) {
        return;
    }

    if (sfx_id == FX_CAMERA_SHAKE) {
        starting = param[1].i;
        {
            Vec pos;
            f32 mtx[12];
            Vec offset = { 0 };
            Vec rot = { 0 };
            Vec scale;
            Vec to_player;
            Vec *unused;
            Vec *unused2;

            scale = combat_update_projectile_ones;
            offset.x = ((f32 *)param)[2];
            offset.y = ((f32 *)param)[3];
            offset.z = ((f32 *)param)[4];
            Mtx_Compose((Mtx *)((Vec *)mtx), &offset, &rot, &scale);
            param = (MdlMotionParam *)((s32 *)&pos);
            sceVu0AddVector((Vec *)param, (Vec *)param, Enemy_GetPositionPtr(actor));
            switch (starting) {
            case 1:
                Camera_StartShake(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartSmall(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartLarge(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 2:
                Camera_StartShake(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartSmall(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartLarge(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 3:
                Camera_StartShake(3.0f, 3.0f, 1.0f, 40.0f);
                Vibe_StartSmall(50.0f, 10.0f, 0.0f, 0.5f, 40.0f);
                Vibe_StartLarge(50.0f, 10.0f, 0.0f, 0.5f, 40.0f);
                break;
            case 4:
                Camera_StartShake(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartSmall(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartLarge(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            case 100:
                sceVu0SubVector(&to_player, (Player_GetPosition()), (Vec *)param);
                dist = sqrtf(sceVu0InnerProduct(&to_player, &to_player));
                if (dist < 800.0f) {
                    Camera_StartShake(10.0f, 30.0f, 1.0f, 10.0f);
                    Vibe_StartSmall(1.0f, 10.0f, 0.0f, 1.0f, 16.0f);
                    Vibe_StartLarge(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                } else if (dist < 1600.0f) {
                    dist -= 800.0f;
                    dist /= 800.0f;
                    t = 1.0f - dist;
                    Camera_StartShake(10.0f, 30.0f, t, 10.0f);
                    Vibe_StartSmall(1.0f, 10.0f, 0.0f, t, 16.0f);
                    Vibe_StartLarge(1.0f, 50.0f, 0.0f, t, 16.0f);
                }

                break;
            default:
                Camera_StartShake(10.0f, 30.0f, 0.9f, 10.0f);
                Vibe_StartSmall(1.0f, 5.0f, 0.0f, 1.0f, 16.0f);
                Vibe_StartLarge(1.0f, 50.0f, 0.0f, 1.0f, 16.0f);
                break;
            }
        }

        return;
    }

    if ((Enemy_GetStatus(actor) & ENEMY_STATUS_SEAL) && sfx_id >= 100 && sfx_id <= 0x102) {
        return;
    }

    if (sfx_id == FX_FOOTSTEP || sfx_id == FX_SPLATTER_A || sfx_id == FX_SPLATTER_B) {
        variant = -1;
        if (sfx_id == FX_FOOTSTEP) {
            table_idx = Enemy_GetFloorType(actor);
            if (table_idx >= 0 && step_sfx_by_floor[table_idx] >= 0) {
                variant = step_sfx_by_floor[table_idx];
            }
        } else if (sfx_id == FX_SPLATTER_B) {
            sfx_id = Enemy_GetSplatterKind(actor);
            if (sfx_id >= 0) {
                table_idx = Enemy_GetLastAttackKind(actor);
                if (table_idx >= 0 && splatter_sfx_a_by_attack[table_idx] >= 0) {
                    variant = splatter_sfx_a_by_attack[table_idx] + sfx_id * 10;
                }
            }
        } else if (sfx_id == FX_SPLATTER_A) {
            sfx_id = Enemy_GetSplatterKind(actor);
            if (sfx_id >= 0) {
                table_idx = Enemy_GetLastAttackKind(actor);
                if (table_idx >= 0 && splatter_sfx_b_by_attack[table_idx] >= 0) {
                    variant = splatter_sfx_b_by_attack[table_idx] + sfx_id * 10;
                }
            }
        }

        if (variant >= 0) {
            MdlMotionParam params_copy[12];
            MdlMotionEvent ev_copy;

            memcpy(params_copy, &params[ev->param], 0x30);
            memcpy(&ev_copy, ev, 0x10);
            params_copy[0].i = variant;
            ev_copy.param = 0;
            sfx = (FxInstance *)Attack_SpawnSfx(inst, (MdlRes **)actor->sfx_list, motion, t, bone,
                    &ev_copy, (MdlMotionParam *)(sptr)params_copy, starting);
        }
    } else {
        sfx = (FxInstance *)(Attack_SpawnSfx(
                inst, (MdlRes **)actor->sfx_list, motion, t, bone, ev, params, starting));
    }

    if (sfx) {
        Sfx_SetOwner(sfx, actor);
    }
}

void Combat_DispatchAttack(MdlInst *inst, s32 motion, u8 bone, MdlMotionEvent *ev, f32 t,
        MdlMotionParam *params, s32 starting) {
    Actor *actor;

    switch (ev->kind) {
    case MDL_EVENT_SOUND:
        if (starting != 0) {
            Attack_PlaySe(inst, bone, ev, params, starting);
        }

        break;
    case MDL_EVENT_EFFECT:
        Combat_UpdateProjectile(t, inst, motion, bone, ev, params, starting);
        break;
    case MDL_EVENT_ATTACK:
        Combat_UpdateAttack(inst, motion, bone, ev, params, starting);
        break;
    case MDL_EVENT_FLAGS:
        actor = ActorList_GetCurrent();
        params += ev->param;
        if (params->i == 0) {
            Enemy_SetFrameUnhittable(actor, 1);
        }

        if (params->i == 1) {
            Enemy_SetFrameInvulnerable(actor, 1);
        }

        break;
    }
}

void Actor_UpdateAttachedColliders(Actor *actor) {
    Vec offset;
    u8 attach_mtx[3 * sizeof(Vec)];
    Vec local;
    Vec world;
    ActorCtl *ctl;
    ActorBody *body;

    body = actor->body;
    ctl = &body->ctl;
    if (body->ctl.ground_hit.group_counts != 0 &&
            Enemy_GetAttachMatrix(actor, ctl, (Mtx *)attach_mtx) != 0 &&
            Enemy_IsOnGround(actor) != 0) {
        sceVu0SubVector(&local, &ctl->pos, &ctl->base->floor_matrix.m[3]);
        local.w = 1.0f;
        sceVu0ApplyMatrix(&world, (Mtx *)attach_mtx, &local);
        sceVu0AddVector(&ctl->pos, &ctl->base->floor_matrix.m[3], &world);
        Enemy_GetForwardVector(actor, &local);
        local.w = 0.0f;
        sceVu0ApplyMatrix(&world, (Mtx *)attach_mtx, &local);
        {
            f32 yaw = Vec_YawAngle(&world);

            Enemy_GetRotationPtr(actor)->y = yaw;
        }
        Actor_OffsetColliders(actor, &offset);
    }

    if (Enemy_IsOnGround(actor) != 0) {
        ctl->velocity.y = 0;
    }
}

void Actor_ProcessHitEvents(Actor *actor) {
    ActorCtl *ctl;
    ActorBody *body;
    CollMeshVertex *vertex;
    MapObjArea *area;
    MapPart *part;
    MapObjEntry *entry;
    CollHit *ground_hit;
    MapObjState *floor_state;

    area = 0;
    part = 0;
    entry = 0;
    body = actor->body;
    ctl = &body->ctl;
    floor_state = 0;
    vertex = body->ctl.ground_hit.vertex;
    ground_hit = &ctl->ground_hit;
    Enemy_SetFloorType(actor, -1);
    if (map_areas[0]) {
        area = *map_areas[0];
        part = MapObj_FindCollider(area, ground_hit);
        if (!part) {
            entry = MapObj_GetSection(area, ground_hit, &floor_state);
            if (!entry) {
                area = 0;
            }
        }
    }

    if (!area && map_areas[1]) {
        area = *map_areas[1];
        part = MapObj_FindCollider(area, ground_hit);
        if (!part) {
            entry = MapObj_GetSection(area, ground_hit, &floor_state);
            if (!entry) {
                area = 0;
            }
        }
    }

    if (area) {
        ctl->base->area = area;
        ctl->base->floor_part = part;
        ctl->base->floor_entry = entry;
        ctl->base->floor_state = floor_state;
        if (entry) {
            ctl->base->prev_floor_stamp = ctl->base->floor_stamp;
            ctl->base->floor_stamp = floor_state->create_stamp;
        } else {
            ctl->base->prev_floor_stamp = ctl->base->floor_stamp;
            ctl->base->floor_stamp = 0;
        }
    }

    Actor_UpdateFog(actor, area, part, entry);
    if (Actor_IsPlayer(actor)) {
        if (map_areas[0]) {
            MapObjArea *o = *map_areas[0];

            o->group = -1;
            o->floor_part = 0;
            o->floor_entry = 0;
        }

        if (map_areas[1]) {
            MapObjArea *o = *map_areas[1];

            o->group = -1;
            o->floor_part = 0;
            o->floor_entry = 0;
        }

        if (area) {
            if (part) {
                area->group = part->group;
            }

            if (entry) {
                area->group = entry->group;
            }

            area->floor_part = part;
            area->floor_entry = entry;
        }
    }

    if (vertex) {
        switch (vertex->kind) {
        case COLL_VERTEX_FLOOR:
            Enemy_SetFloorType(actor, vertex->type);
            break;
        case COLL_VERTEX_3:
            break;
        }
    }
}

void Actor_ResolveActorCollisionB(Actor *actor, f32 unused1) {
    CollisionVector vec;
    s32 it;
    ActorCtl *ctl;
    Actor *other;
    f32 *y;

    ctl = &actor->body->ctl;
    it = 0;
    sceVu0CopyVector(vec, &ctl->velocity);
    y = &vec[0].y;
    *y = 0.0f;
    if (sqrtf(sceVu0InnerProduct(vec, vec)) < 0.1f) {
        return;
    }

    it = 0;
    other = ActorList_Next(&it);
    if (other != NULL) {
        do {
            if (other != actor && !(Enemy_GetNoActorCollision(other) & 0xFF)) {
                if (Actor_CollideCapsulesB(actor, other, vec)) {
                    if (*y > 0.0f) {
                        *y = 0.0f;
                    }

                    sceVu0AddVector((&ctl->pos), (&ctl->pos), vec);
                    Actor_OffsetColliders(actor, vec);
                }
            }

            other = ActorList_Next(&it);
        } while (other != NULL);
    }
}

void Actor_ResolveActorCollision(Actor *actor, f32 unused1) {
    CollisionVector vec;
    s32 it;
    ActorCtl *ctl;
    Actor *other;

    ctl = &actor->body->ctl;
    it = 0;
    if ((Enemy_GetNoActorCollision(actor) & 0xFF) != 1 && (Enemy_IsImmovable(actor) & 0xFF) != 1) {
        it = 0;
        other = ActorList_Next(&it);
        if (other != NULL) {
            do {
                if (other != actor && !(Enemy_GetNoActorCollision(other) & 0xFF)) {
                    if (Actor_IsPlayer(other)) {
                        if (Actor_CollideCapsules(actor, other, vec)) {
                            Enemy_SetHitActor(actor, 1);
                            if (vec[0].y > 0.0f) {
                                vec[0].y = 0.0f;
                            }

                            sceVu0AddVector((&ctl->pos), (&ctl->pos), vec);
                            Actor_OffsetColliders(actor, vec);
                        }
                    } else if (Actor_PushApart(actor, other, vec)) {
                        if (vec[0].y > 0.0f) {
                            vec[0].y = 0.0f;
                        }

                        sceVu0AddVector((&ctl->pos), (&ctl->pos), vec);
                        Actor_OffsetColliders(actor, vec);
                    }
                }

                other = ActorList_Next(&it);
            } while (other != NULL);
        }
    }
}

void Actor_ResolveWallCollision(Actor *actor, f32 unused1) {
    u8 found;
    ActorCtl *ctl = &actor->body->ctl;
    s32 flags = 1;
    s32 mask = 2;
    s8 i;
    f32 *w_ptr;
    s32 count;
    s32 ok;
    Vec push = { 0 };

    sceVu0CopyVector(&actor->enemy.wall_push, &push);
    if (actor->def->move.wall_collision && !Enemy_GetNoWallCollision(actor)) {
        if (!Enemy_GetNoObjectCollision(actor)) {
            flags |= 2;
        }

        if (!(u8)Enemy_GetAirState(actor)) {
            mask |= 0x10;
        }

        {
            Vec floor_push = { 0 };
            CollSegment seg;
            CollHit coll_hit;

            found = 0;
            count = Enemy_GetColliderCount(actor);
            if (count > 0) {
                w_ptr = &push.w;
                for (i = count - 1; i >= 0; i--) {
                    ok = (u8)Actor_CollideSegment(actor, i, mask, flags, &push, 1);
                    *w_ptr = 0.0f;
                    if (ok) {
                        *w_ptr = 0.0f;
                        sceVu0AddVector(&ctl->pos, &ctl->pos, &push);
                        Actor_OffsetColliders(actor, &push);
                        Enemy_SetHitWall(actor, 1);
                        sceVu0CopyVector(&actor->enemy.wall_push, &push);
                    }
                }
            } else {
                sceVu0CopyVector(&seg.p, &ctl->pos);
                seg.p.y -= 100.0f;
                w_ptr = &seg.p.w;
                *w_ptr = 100.0f;
                memset(&coll_hit, 0, sizeof(coll_hit));
                if (map_areas[0]) {
                    Enemy_RaycastMapA(*map_areas[0], &coll_hit, &seg, mask, flags);
                }

                if (map_areas[1]) {
                    Enemy_RaycastMapA(*map_areas[1], &coll_hit, &seg, mask, flags);
                }

                if (coll_hit.group_counts) {
                    sceVu0ScaleVector(&floor_push, &coll_hit.contact[1], *w_ptr);
                    sceVu0AddVector(&floor_push, &floor_push, &coll_hit.contact[0]);
                    sceVu0SubVector(&floor_push, &floor_push, &seg.p);
                    found = 1;
                }
            }

            if (found) {
                floor_push.y = 0.0f;
                floor_push.w = 0.0f;
                sceVu0AddVector(&ctl->pos, &ctl->pos, &floor_push);
                Actor_OffsetColliders(actor, &floor_push);
                Enemy_SetHitWall(actor, 1);
            }
        }
    }
}

void Actor_ResolveGround(Actor *actor, f32 unused1) {
    ActorCtl *ctl;
    s32 flags;
    sptr sfx;
    MapObjArea **area_ref;
    s32 floor_type;
    Vec tmp;
    CollLine seg;
    CollHit hit;
    Vec drop;
    Mtx mtx;

    flags = 1;
    ctl = &actor->body->ctl;
    if (!actor->def->move.ground_collision) {
        return;
    }

    if (!Enemy_GetNoObjectCollision(actor)) {
        flags |= 2;
    }

    sceVu0CopyVector(&ctl->ground_ray.start, &ctl->pos);
    ctl->ground_ray.start.w = 1.0f;
    sceVu0CopyVector(&ctl->ground_ray.end, &ctl->pos);
    ctl->ground_ray.end.w = 1.0f;
    ctl->ground_ray.start.y = ctl->base->prev_pos.y;
    if (!(ctl->ground_ray.start.y <= ctl->ground_ray.end.y)) {
        sceVu0CopyVector(&tmp, &ctl->ground_ray.start);
        sceVu0CopyVector(&ctl->ground_ray.start, &ctl->ground_ray.end);
        sceVu0CopyVector(&ctl->ground_ray.end, &tmp);
    }

    {
        MdlFrame *frame = ctl->frame;
        f32 bone_dy = frame->bones[ctl->body->body_bone + 1].m.m[3].y -
                      frame->bones[ctl->body->base_bone + 1].m.m[3].y;

        if (bone_dy < -80.0f) {
            ctl->ground_ray.start.y += bone_dy;
        } else {
            ctl->ground_ray.start.y += -80.0f;
        }
    }
    ctl->ground_ray.end.y += 1000.0f;
    memset(&ctl->ground_hit, 0, sizeof(ctl->ground_hit));
    if (map_areas[0] != NULL) {
        Enemy_RaycastMapC(*map_areas[0], &ctl->ground_hit, &ctl->ground_ray, 4, flags);
    }

    area_ref = map_areas[1];
    if (area_ref != NULL) {
        if (ctl->ground_hit.group_counts == 0) {
            Enemy_RaycastMapC(*area_ref, &ctl->ground_hit, &ctl->ground_ray, 4, flags);
        } else if (!(ctl->ground_hit.contact[0].y < ctl->ground_ray.end.y - 1000.0f)) {
            seg = ctl->ground_ray;
            hit = ctl->ground_hit;
            hit.group_counts = 0;
            Enemy_RaycastMapC(*area_ref, &hit, &seg, 4, flags);
            if (hit.group_counts != 0 && hit.contact[0].y < ctl->ground_hit.contact[0].y) {
                ctl->ground_ray = seg;
                ctl->ground_hit = hit;
            }
        }
    }

    if (ctl->ground_hit.group_counts != 0) {
        if (ctl->ground_hit.contact[0].y < ctl->ground_ray.end.y - 1000.0f) {
            sceVu0SubVector(&drop, &ctl->ground_hit.contact[0], &ctl->pos);
            drop.x = 0.0f;
            drop.z = 0.0f;
            drop.w = 0.0f;
            sceVu0AddVector(&ctl->pos, &ctl->pos, &drop);
            Enemy_SetOnGround(actor, 1);
            if (!(Enemy_GetHeightAboveFloor(actor) <= 100.0f)) {
                floor_type = Enemy_GetFloorType(actor);
                if (floor_type >= 0) {
                    sfx = land_sfx_by_floor[floor_type];
                    if (sfx >= 0 && Sfx_IsLoaded(sfx)) {
                        sfx = (sptr)Sfx_Spawn(sfx, 0, 0, 0);
                        if (sfx != 0) {
                            sceVu0CopyMatrix(&mtx, &mtx_identity);
                            sceVu0CopyVector(&mtx.m[3], &ctl->pos);
                            Sfx_SetTransform((FxInstance *)((s8 *)(sfx)), (Mtx *)((s8 *)(&mtx)));
                            Sfx_SetOwner((void *)sfx, actor);
                        }
                    }
                }
            }

            Actor_OffsetColliders(actor, &drop);
        } else {
            Enemy_SetOnGround(actor, 0);
        }
    } else {
        Enemy_SetOnGround(actor, 0);
    }
}

u8 script_enemy_vars[128];
