/* VU0 (COP2) macro-mode code. Game code's only inline asm: see "Inline asm
 * policy" in docs/MATCHING.md (tools/check_inline_asm.py checks it).
 * Pointers are to 16-byte aligned quadwords. */
#ifndef GAME_VU0_H
#define GAME_VU0_H

#include "common.h"

/* quadword copy through a GPR */
#define VU0_COPY_QWORD(d, s)            \
    asm __volatile__("lq $6, 0x0(%1)\n" \
                     "sq $6, 0x0(%0)\n" \
            :                           \
            : "r"(d), "r"(s)            \
            : "$6", "memory")

/* out->z = squared xz distance of a and b */
#define VU0_DIST_SQ_XZ(out, a, b)        \
    asm("lqc2 $vf16, 0x0(%1)\n"          \
        "lqc2 $vf17, 0x0(%2)\n"          \
        "vsub.xyz $vf16, $vf17, $vf16\n" \
        "vmul.xyz $vf17, $vf16, $vf16\n" \
        "vaddx.z $vf17, $vf17, $vf17x\n" \
        "sqc2 $vf17, 0x0(%0)\n"          \
            :                            \
            : "r"(out), "r"(a), "r"(b)   \
            : "memory")

/* out->x = xz distance */
#define VU0_DIST_XZ(out, a, b)           \
    asm("lqc2 $vf16, 0x0(%1)\n"          \
        "lqc2 $vf17, 0x0(%2)\n"          \
        "vsub.xyz $vf16, $vf17, $vf16\n" \
        "vmul.xyz $vf17, $vf16, $vf16\n" \
        "vaddx.z $vf17, $vf17, $vf17x\n" \
        "vsqrt Q, $vf17z\n"              \
        "vwaitq\n"                       \
        "vaddq.x $vf16, $vf0, Q\n"       \
        "sqc2 $vf16, 0x0(%0)\n"          \
            :                            \
            : "r"(out), "r"(a), "r"(b)   \
            : "memory")

/* out->z = squared distance */
#define VU0_DIST_SQ(out, a, b)           \
    asm("lqc2 $vf16, 0x0(%1)\n"          \
        "lqc2 $vf17, 0x0(%2)\n"          \
        "vsub.xyz $vf16, $vf17, $vf16\n" \
        "vmul.xyz $vf17, $vf16, $vf16\n" \
        "vaddx.z $vf17, $vf17, $vf17x\n" \
        "vaddy.z $vf17, $vf17, $vf17y\n" \
        "sqc2 $vf17, 0x0(%0)\n"          \
            :                            \
            : "r"(out), "r"(a), "r"(b)   \
            : "memory")

/* out->x = distance */
#define VU0_DIST(out, a, b)              \
    asm("lqc2 $vf16, 0x0(%1)\n"          \
        "lqc2 $vf17, 0x0(%2)\n"          \
        "vsub.xyz $vf16, $vf17, $vf16\n" \
        "vmul.xyz $vf17, $vf16, $vf16\n" \
        "vaddx.z $vf17, $vf17, $vf17x\n" \
        "vaddy.z $vf17, $vf17, $vf17y\n" \
        "vsqrt Q, $vf17z\n"              \
        "vwaitq\n"                       \
        "vaddq.x $vf16, $vf0, Q\n"       \
        "sqc2 $vf16, 0x0(%0)\n"          \
            :                            \
            : "r"(out), "r"(a), "r"(b)   \
            : "memory")

/* out->x = largest length of the three rows of m */
#define VU0_MAX_AXIS_SCALE(out, m)       \
    asm("lqc2 $vf15, 0x0(%1)\n"          \
        "lqc2 $vf16, 0x10(%1)\n"         \
        "lqc2 $vf17, 0x20(%1)\n"         \
        "vmul.xyz $vf14, $vf15, $vf15\n" \
        "vaddy.x $vf14, $vf14, $vf14y\n" \
        "vaddz.x $vf15, $vf14, $vf14z\n" \
        "vmul.xyz $vf14, $vf16, $vf16\n" \
        "vaddy.x $vf14, $vf14, $vf14y\n" \
        "vaddz.x $vf16, $vf14, $vf14z\n" \
        "vmul.xyz $vf14, $vf17, $vf17\n" \
        "vaddy.x $vf14, $vf14, $vf14y\n" \
        "vaddz.x $vf17, $vf14, $vf14z\n" \
        "vmax.x $vf14, $vf15, $vf16\n"   \
        "vmax.x $vf14, $vf14, $vf17\n"   \
        "vsqrt Q, $vf14x\n"              \
        "vwaitq\n"                       \
        "vaddq.x $vf14, $vf0, Q\n"       \
        "sqc2 $vf14, 0x0(%0)\n"          \
            :                            \
            : "r"(out), "r"(m)           \
            : "memory")

#define VU0_LOAD_MATRIX_VF1(m)               \
    asm __volatile__("lqc2 $vf1, 0x0(%0)\n"  \
                     "lqc2 $vf2, 0x10(%0)\n" \
                     "lqc2 $vf3, 0x20(%0)\n" \
                     "lqc2 $vf4, 0x30(%0)\n" \
            :                                \
            : "r"(m)                         \
            : "memory")

#define VU0_LOAD_LIGHT_VF5(m)                \
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"  \
                     "lqc2 $vf6, 0x10(%0)\n" \
                     "lqc2 $vf7, 0x20(%0)\n" \
            :                                \
            : "r"(m)                         \
            : "memory")

#define VU0_LOAD_MATRIX_VF8(m)                \
    asm __volatile__("lqc2 $vf8, 0x0(%0)\n"   \
                     "lqc2 $vf9, 0x10(%0)\n"  \
                     "lqc2 $vf10, 0x20(%0)\n" \
                     "lqc2 $vf11, 0x30(%0)\n" \
            :                                 \
            : "r"(m)                          \
            : "memory")

#define VU0_LOAD_VF12_VF13(a, b)             \
    asm __volatile__("lqc2 $vf12, 0x0(%0)\n" \
                     "lqc2 $vf13, 0x0(%1)\n" \
            :                                \
            : "r"(a), "r"(b)                 \
            : "memory")

#define VU0_PROJECT_TO_SCREEN(d, s)                      \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulq.xyzw $vf26, $vf16, Q\n"      \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(s)                             \
            : "memory")

#define VU0_PROJECT_TO_SCREEN_FOG(d, s)                  \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vdiv Q, $vf0w, $vf16w\n"           \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmula.w ACC, $vf12, $vf0\n"        \
                     "vmaddq.w $vf26, $vf13, Q\n"        \
                     "vmulq.xyz $vf26, $vf16, Q\n"       \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi4.xyzw $vf16, $vf26\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(s)                             \
            : "memory")

#define VU0_PROJECT_TO_SCREEN3(d0, d1, d2, s0, s1, s2)             \
    asm __volatile__("lqc2 $vf16, 0x0(%3)\n"                       \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"             \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"            \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"            \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"           \
                     "lqc2 $vf17, 0x0(%4)\n"                       \
                     "lqc2 $vf18, 0x0(%5)\n"                       \
                     "vnop\n"                                      \
                     "vdiv Q, $vf0w, $vf16w\n"                     \
                     "vnop\n"                                      \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"             \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"            \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"            \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"           \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"             \
                     "vmulq.xyzw $vf26, $vf16, Q\n"                \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"            \
                     "vdiv Q, $vf0w, $vf17w\n"                     \
                     "vnop\n"                                      \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"            \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"           \
                     "vftoi4.xyzw $vf16, $vf26\n"                  \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vmulq.xyzw $vf27, $vf17, Q\n"                \
                     "vdiv Q, $vf0w, $vf18w\n"                     \
                     "sqc2 $vf16, 0x0(%0)\n"                       \
                     "vnop\n"                                      \
                     "vftoi4.xyzw $vf17, $vf27\n"                  \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vmulq.xyzw $vf28, $vf18, Q\n"                \
                     "sqc2 $vf17, 0x0(%1)\n"                       \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vftoi4.xyzw $vf18, $vf28\n"                  \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "sqc2 $vf18, 0x0(%2)\n"                       \
            :                                                      \
            : "r"(d0), "r"(d1), "r"(d2), "r"(s0), "r"(s1), "r"(s2) \
            : "memory")

#define VU0_PROJECT_TO_SCREEN_FOG3(d0, d1, d2, s0, s1, s2)         \
    asm __volatile__("lqc2 $vf16, 0x0(%3)\n"                       \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"             \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"            \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"            \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n"           \
                     "lqc2 $vf17, 0x0(%4)\n"                       \
                     "lqc2 $vf18, 0x0(%5)\n"                       \
                     "vnop\n"                                      \
                     "vdiv Q, $vf0w, $vf16w\n"                     \
                     "vmulax.xyzw ACC, $vf1, $vf17x\n"             \
                     "vmadday.xyzw ACC, $vf2, $vf17y\n"            \
                     "vmaddaz.xyzw ACC, $vf3, $vf17z\n"            \
                     "vmaddw.xyzw $vf17, $vf4, $vf17w\n"           \
                     "vnop\n"                                      \
                     "vmula.w ACC, $vf12, $vf0\n"                  \
                     "vmaddq.w $vf26, $vf13, Q\n"                  \
                     "vmulq.xyz $vf26, $vf16, Q\n"                 \
                     "vdiv Q, $vf0w, $vf17w\n"                     \
                     "vmulax.xyzw ACC, $vf1, $vf18x\n"             \
                     "vmadday.xyzw ACC, $vf2, $vf18y\n"            \
                     "vmaddaz.xyzw ACC, $vf3, $vf18z\n"            \
                     "vmaddw.xyzw $vf18, $vf4, $vf18w\n"           \
                     "vftoi4.xyzw $vf16, $vf26\n"                  \
                     "vmula.w ACC, $vf12, $vf0\n"                  \
                     "vmaddq.w $vf27, $vf13, Q\n"                  \
                     "vmulq.xyz $vf27, $vf17, Q\n"                 \
                     "vdiv Q, $vf0w, $vf18w\n"                     \
                     "sqc2 $vf16, 0x0(%0)\n"                       \
                     "vnop\n"                                      \
                     "vftoi4.xyzw $vf17, $vf27\n"                  \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vmula.w ACC, $vf12, $vf0\n"                  \
                     "vmaddq.w $vf28, $vf13, Q\n"                  \
                     "vmulq.xyz $vf28, $vf18, Q\n"                 \
                     "sqc2 $vf17, 0x0(%1)\n"                       \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vftoi4.xyzw $vf18, $vf28\n"                  \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "vnop\n"                                      \
                     "sqc2 $vf18, 0x0(%2)\n"                       \
            :                                                      \
            : "r"(d0), "r"(d1), "r"(d2), "r"(s0), "r"(s1), "r"(s2) \
            : "memory")

#define VU0_LIGHT_COLOR(d, n, c)                         \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"             \
                     "lqc2 $vf19, 0x0(%2)\n"             \
                     "vmulax.xyzw ACC, $vf5, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"  \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"  \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmulax.xyzw ACC, $vf8, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n" \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n" \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"   \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vftoi0.xyzw $vf16, $vf16\n"        \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "vnop\n"                            \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(n), "r"(c)                     \
            : "memory")

#define VU0_LIGHT_COLOR3(d0, d1, d2, n0, n1, n2, c0, c1, c2)                                  \
    asm __volatile__("lqc2 $vf16, 0x0(%3)\n"                                                  \
                     "vmulax.xyzw ACC, $vf5, $vf16x\n"                                        \
                     "vmadday.xyzw ACC, $vf6, $vf16y\n"                                       \
                     "vmaddz.xyzw $vf16, $vf7, $vf16z\n"                                      \
                     "lqc2 $vf17, 0x0(%4)\n"                                                  \
                     "vmulax.xyzw ACC, $vf5, $vf17x\n"                                        \
                     "vmadday.xyzw ACC, $vf6, $vf17y\n"                                       \
                     "vmaddz.xyzw $vf17, $vf7, $vf17z\n"                                      \
                     "vmaxx.xyzw $vf16, $vf16, $vf0x\n"                                       \
                     "lqc2 $vf19, 0x0(%6)\n"                                                  \
                     "lqc2 $vf18, 0x0(%5)\n"                                                  \
                     "vmulax.xyzw ACC, $vf8, $vf16x\n"                                        \
                     "vmadday.xyzw ACC, $vf9, $vf16y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf10, $vf16z\n"                                      \
                     "vmaddw.xyzw $vf16, $vf11, $vf0w\n"                                      \
                     "vmulax.xyzw ACC, $vf5, $vf18x\n"                                        \
                     "vmadday.xyzw ACC, $vf6, $vf18y\n"                                       \
                     "vmaddz.xyzw $vf18, $vf7, $vf18z\n"                                      \
                     "vmaxx.xyzw $vf17, $vf17, $vf0x\n"                                       \
                     "vmul.xyzw $vf16, $vf16, $vf19\n"                                        \
                     "vmulax.xyzw ACC, $vf8, $vf17x\n"                                        \
                     "vmadday.xyzw ACC, $vf9, $vf17y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf10, $vf17z\n"                                      \
                     "vmaddw.xyzw $vf17, $vf11, $vf0w\n"                                      \
                     "vftoi0.xyzw $vf16, $vf16\n"                                             \
                     "vmaxx.xyzw $vf18, $vf18, $vf0x\n"                                       \
                     "lqc2 $vf20, 0x0(%7)\n"                                                  \
                     "vmul.xyzw $vf17, $vf17, $vf20\n"                                        \
                     "sqc2 $vf16, 0x0(%0)\n"                                                  \
                     "vmulax.xyzw ACC, $vf8, $vf18x\n"                                        \
                     "vmadday.xyzw ACC, $vf9, $vf18y\n"                                       \
                     "vmaddaz.xyzw ACC, $vf10, $vf18z\n"                                      \
                     "vmaddw.xyzw $vf18, $vf11, $vf0w\n"                                      \
                     "vftoi0.xyzw $vf17, $vf17\n"                                             \
                     "vnop\n"                                                                 \
                     "lqc2 $vf21, 0x0(%8)\n"                                                  \
                     "vmul.xyzw $vf18, $vf18, $vf21\n"                                        \
                     "sqc2 $vf17, 0x0(%1)\n"                                                  \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vftoi0.xyzw $vf18, $vf18\n"                                             \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "vnop\n"                                                                 \
                     "sqc2 $vf18, 0x0(%2)\n"                                                  \
            :                                                                                 \
            : "r"(d0), "r"(d1), "r"(d2), "r"(n0), "r"(n1), "r"(n2), "r"(c0), "r"(c1), "r"(c2) \
            : "memory")

#define VU0_MATRIX_MULTIPLY(d, a, b)                     \
    asm __volatile__("lqc2 $vf1, 0x0(%1)\n"              \
                     "lqc2 $vf2, 0x10(%1)\n"             \
                     "lqc2 $vf3, 0x20(%1)\n"             \
                     "lqc2 $vf4, 0x30(%1)\n"             \
                     "lqc2 $vf22, 0x0(%2)\n"             \
                     "lqc2 $vf23, 0x10(%2)\n"            \
                     "lqc2 $vf24, 0x20(%2)\n"            \
                     "lqc2 $vf25, 0x30(%2)\n"            \
                     "vmulax.xyzw ACC, $vf1, $vf22x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf22y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf22z\n"  \
                     "vmaddw.xyzw $vf22, $vf4, $vf22w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf23x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf23y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf23z\n"  \
                     "vmaddw.xyzw $vf23, $vf4, $vf23w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf24x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf24y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf24z\n"  \
                     "vmaddw.xyzw $vf24, $vf4, $vf24w\n" \
                     "vmulax.xyzw ACC, $vf1, $vf25x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf25y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf25z\n"  \
                     "vmaddw.xyzw $vf25, $vf4, $vf25w\n" \
                     "sqc2 $vf22, 0x0(%0)\n"             \
                     "sqc2 $vf23, 0x10(%0)\n"            \
                     "sqc2 $vf24, 0x20(%0)\n"            \
                     "sqc2 $vf25, 0x30(%0)\n"            \
            :                                            \
            : "r"(d), "r"(a), "r"(b)                     \
            : "memory")

#define VU0_VECTOR_WEIGHTED_SUM4(d, m, v)                \
    asm __volatile__("lqc2 $vf1, 0x0(%1)\n"              \
                     "lqc2 $vf2, 0x10(%1)\n"             \
                     "lqc2 $vf3, 0x20(%1)\n"             \
                     "lqc2 $vf4, 0x30(%1)\n"             \
                     "lqc2 $vf16, 0x0(%2)\n"             \
                     "vmulax.xyzw ACC, $vf1, $vf16x\n"   \
                     "vmadday.xyzw ACC, $vf2, $vf16y\n"  \
                     "vmaddaz.xyzw ACC, $vf3, $vf16z\n"  \
                     "vmaddw.xyzw $vf16, $vf4, $vf16w\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(m), "r"(v)                     \
            : "memory")

#define VU0_VECTOR_MUL(d, a, b)                        \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vmul.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(d), "r"(a), "r"(b)                   \
            : "memory")

#define VU0_VECTOR_FTO_I4(d, s)                   \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"      \
                     "vftoi4.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(d), "r"(s)                      \
            : "memory")

#define VU0_VECTOR_FTO_I0(d, s)                   \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"      \
                     "vftoi0.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(d), "r"(s)                      \
            : "memory")

#define VU0_VECTOR_ITO_F4(d, s)                   \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"      \
                     "vitof4.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(d), "r"(s)                      \
            : "memory")

#define VU0_VECTOR_ITO_F0(d, s)                   \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"      \
                     "vitof0.xyzw $vf16, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"      \
            :                                     \
            : "r"(d), "r"(s)                      \
            : "memory")

#define VU0_VECTOR_ADD3(d, a, b)                      \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"          \
                     "lqc2 $vf17, 0x0(%2)\n"          \
                     "vadd.xyz $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(d), "r"(a), "r"(b)                  \
            : "memory")

#define VU0_VECTOR_ADD4(d, a, b)                       \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vadd.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(d), "r"(a), "r"(b)                   \
            : "memory")

#define VU0_VECTOR_SUB3(d, a, b)                      \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"          \
                     "lqc2 $vf17, 0x0(%2)\n"          \
                     "vsub.xyz $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(d), "r"(a), "r"(b)                  \
            : "memory")

#define VU0_VECTOR_SUB4(d, a, b)                       \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"           \
                     "lqc2 $vf17, 0x0(%2)\n"           \
                     "vsub.xyzw $vf16, $vf16, $vf17\n" \
                     "sqc2 $vf16, 0x0(%0)\n"           \
            :                                          \
            : "r"(d), "r"(a), "r"(b)                   \
            : "memory")

#define VU0_VECTOR_SCALE3(d, s, f)                      \
    asm __volatile__("mfc1 $2, %2\n"                    \
                     "lqc2 $vf16, 0x0(%1)\n"            \
                     "qmtc2.ni $2, $vf31\n"             \
                     "vmulx.xyz $vf16, $vf16, $vf31x\n" \
                     "sqc2 $vf16, 0x0(%0)\n"            \
            :                                           \
            : "r"(d), "r"(s), "f"(f)                    \
            : "$2", "memory")

#define VU0_VECTOR_SCALE4(d, s, f)                       \
    asm __volatile__("mfc1 $2, %2\n"                     \
                     "lqc2 $vf16, 0x0(%1)\n"             \
                     "qmtc2.ni $2, $vf31\n"              \
                     "vmulx.xyzw $vf16, $vf16, $vf31x\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(s), "f"(f)                     \
            : "$2", "memory")

#define VU0_VECTOR_CROSS(d, a, b)                        \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"             \
                     "lqc2 $vf17, 0x0(%2)\n"             \
                     "vopmula.xyz ACC, $vf16, $vf17\n"   \
                     "vopmsub.xyz $vf16, $vf17, $vf16\n" \
                     "sqc2 $vf16, 0x0(%0)\n"             \
            :                                            \
            : "r"(d), "r"(a), "r"(b)                     \
            : "memory")

#define VU0_VECTOR_APPLY_MATRIX(d, a, b, c, e, v)            \
    asm __volatile__("lqc2 $vf16, 0x0(%5)\n"                 \
                     "lqc2 $vf1, 0x0(%1)\n"                  \
                     "lqc2 $vf2, 0x0(%2)\n"                  \
                     "lqc2 $vf3, 0x0(%3)\n"                  \
                     "lqc2 $vf4, 0x0(%4)\n"                  \
                     "vmulax.xyz ACC, $vf1, $vf16x\n"        \
                     "vmadday.xyz ACC, $vf2, $vf16y\n"       \
                     "vmaddaz.xyz ACC, $vf3, $vf16z\n"       \
                     "vmaddw.xyz $vf16, $vf4, $vf16w\n"      \
                     "sqc2 $vf16, 0x0(%0)\n"                 \
            :                                                \
            : "r"(d), "r"(a), "r"(b), "r"(c), "r"(e), "r"(v) \
            : "memory")

/* the same sum, d.xyz = a * v.x + b * v.y + c * v.z + e * v.w, for CodeWarrior code that has it
 * in line: not volatile and no "memory", which would turn loop optimisation off for the whole
 * function around it (Mdl_Animate) */
#define VU0_VECTOR_BLEND4(d, a, b, c, e, v) \
    asm("lqc2 $vf16, 0x0(%5)\n"             \
        "lqc2 $vf1, 0x0(%1)\n"              \
        "lqc2 $vf2, 0x0(%2)\n"              \
        "lqc2 $vf3, 0x0(%3)\n"              \
        "lqc2 $vf4, 0x0(%4)\n"              \
        "vmulax.xyz ACC, $vf1, $vf16x\n"    \
        "vmadday.xyz ACC, $vf2, $vf16y\n"   \
        "vmaddaz.xyz ACC, $vf3, $vf16z\n"   \
        "vmaddw.xyz $vf16, $vf4, $vf16w\n"  \
        "sqc2 $vf16, 0x0(%0)\n"             \
            :                               \
            : "r"(d), "r"(a), "r"(b), "r"(c), "r"(e), "r"(v))

/* the .word is vsqrt Q, $vf17z with an fsf of 1, which as cannot write */
#define VU0_VECTOR_NORMALIZE(d, s)                    \
    asm __volatile__("lqc2 $vf16, 0x0(%1)\n"          \
                     "vmul.xyz $vf17, $vf16, $vf16\n" \
                     "vaddx.z $vf17, $vf17, $vf17x\n" \
                     "vaddy.z $vf17, $vf17, $vf17y\n" \
                     ".word 0x4B3103BD\n"             \
                     "vwaitq\n"                       \
                     "vmulq.xyzw $vf17, $vf0, Q\n"    \
                     "vdiv Q, $vf0w, $vf17w\n"        \
                     "vwaitq\n"                       \
                     "vmulq.xyz $vf16, $vf16, Q\n"    \
                     "sqc2 $vf16, 0x0(%0)\n"          \
            :                                         \
            : "r"(d), "r"(s)                          \
            : "memory")

#endif
