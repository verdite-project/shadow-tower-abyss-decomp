// NEAR: 3 of 93 words differ. Else branch: retail `andi v0,c; sw; negu v0,m(v1)`, ours schedules
// `negu` first. The scheduler looks register-pressure driven: `negu` goes first whenever it is
// m's last use while `andi` is not c's last use (c is a call argument). Evidence: reassigning
// `n = c - 1` (m live into the call, a3) fixes the order but puts m in a3 (retail v1, a3 = old n);
// calling with only (a0) fixes the order in both branches but reallocates c/n (28 differ).
// Tried 2026-11-29 without progress: typeperm over n/c/m/mx and the callee's param types (6144
// combos), goto/early-return/inverted-if CFGs, a shared `dec()` inline, m computed before the if,
// `0 - m`, `m = -m`, `c -= m = c - 1`, volatile store, call args (a0,c) / (a0,c,q) / (a0,0,q,n).
// The real callee takes only `o`, so the extra args are an artefact (they pin c/q/n to a1-a3).
//
// Round 3 (2026-11-29, later), what the retail registers say:
//  - v0 is never used before `addiu v0,n,1`: in a void function v0 counts as live at the exit, so it
//    is only free where every path still reaches the jal (which redefines it). Nothing to fix there.
//  - Retail colours m and the unk518 pointer (v1) before c (a1), then q (a2), then n (a3): c behaves
//    as ONE node across the load and both branches (in branch 1 v1 is free and c still stays in a1).
//    With the real one-argument call our c is split into three webs (load, branch 1, branch 2);
//    each is a late temporary and takes v1, pushing m to a1 and n onto the a1 of k.
//  - `Enemy_StartIdleMotion(a0, c)` alone already gives every retail register (6 words differ, all
//    scheduling): the argument joins the two branch webs and pins them to a1. But then c is live
//    past the `andi`, and `negu` is hoisted over the `sw` in both branches. Retail order needs c
//    dead at the `andi` (or n and m both live past their `negu`), and its registers need c unsplit.
//    No source found that gives both.
//  - Tried on top of the above (best stays 3 with four args, 6 with two, 18-28 with one):
//    4,284 builds of n as local/promotion of k x six ways of loading c and q x m forms x every
//    declaration order; 12,480 builds of 1-4 call args x negation inside each branch or once after
//    the join (`d = -n` / `d = n`) x c loaded before/after q x every declaration order; inline
//    helpers for the subtract/clamp/store (c by value, by pointer, returned, AddHp-shaped) and
//    GetHp/AddHp-style inlines (n lands in a3, c/q swap, 30 words); a separate result variable per
//    branch; swapped store statements (sequential but sh first); the (u16) value or the negation
//    through mx/c; an s32 return of the callee result; unprototyped and variadic callee; an
//    uninitialised second argument (occupies a1 for the whole function).
#include "actor.h"
typedef struct { u8 v:4; } BF4;
typedef struct { u8 pad[0x16C]; s32 x16C; } Sub;
void Enemy_StartIdleMotion_1_0013C740(Actor *, s32, s32 *, s32);

void Enemy_UpdateTimers_0_0013D8A0(Actor *a0, f32 dt) {
    f32 t;
    u8 k;
    s32 n;
    s32 *q;
    s32 c;
    s32 m;
    s32 mx;

    if (((BF4 *)&a0->flags5B5)->v) {
        t = a0->unk5C4;
        t += dt / 1.5f;
        if (t >= 2.0f) {
            do {
                t -= 2.0f;
            } while (t >= 2.0f);
        }
        a0->unk5C4 = t;
        if (((BF4 *)&a0->flags5B5)->v & 1) {
            t = a0->unk5D0 + dt;
            k = 0;
            if (t >= 3.0f) {
                do {
                    t -= 3.0f;
                    k += 3;
                } while (t >= 3.0f);
            }
            a0->unk5D0 = t;
            n = k;
            if (n > 0) {
                q = &((Sub *)a0->unk518)->x16C;
                c = *(u16 *)q;
                if (c > 1) {
                    if (n + 1 < c) {
                        c -= n;
                        mx = *(u16 *)a0->unk4B0;
                        if (c < 0) c = 0;
                        if (mx < c) c = mx;
                        *q = (u16)c;
                        a0->unk6BA = -n;
                    } else {
                        m = c - 1;
                        c -= m;
                        mx = *(u16 *)a0->unk4B0;
                        if (c < 0) c = 0;
                        if (mx < c) c = mx;
                        *q = (u16)c;
                        a0->unk6BA = -m;
                    }
                    Enemy_StartIdleMotion_1_0013C740(a0, c, q, n);
                }
            }
        }
    }
}
