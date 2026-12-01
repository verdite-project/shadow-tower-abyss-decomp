#!/usr/bin/env bash
# Compile one source to an object with the period toolchain.
#
#   tools/compile_c.sh src/<path>.c build/src/<path>.c.o
#   tools/compile_c.sh src/<path>.s build/src/<path>.s.o   (hand-written asm)
#
# The compiler follows where the code came from:
#   src/sce/libc|libm|libgcc   ee-gcc 2.96-ee-001003-1 -O2 -G 0 -fno-builtin,
#                              SCE ee-as 2.10 (find_lib_matches: 69 of ICO's
#                              91 libc functions match under 2.96, 12 under 2.9)
#   src/sce/*                  Sony SDK 2.5 archives: ee-gcc 2.9-ee-991111-01
#                              -O2 -G 0, SCE ee-as 2.10 (286 of 301 libkernl
#                              functions match under 2.9, 168 under 2.96)
#   src/game/ee/*              the game's three ee-gcc modules (0x1D3A90-0x1D7EC0,
#                              0x1DC328-0x1DC900, 0x1E1E08-0x1E5E80): ee-gcc 2.96 -O2 -G 8
#                              -fno-strict-aliasing, SCE ee-as 2.10; a unit's line in
#                              config/game_cflags.txt adds options
#   everything else (the game) Metrowerks CodeWarrior mwccps2 3.0 beta -O4,p,
#                              run under wibo
#
# tools/probe_compiler.py settles the game's compilers: its probes match
# under mwccps2 3.0b38, 3.0b50 and 3.0b52 at -O4,p only (b50 and b52 emit
# identical code on everything tried), and the gcc modules under ee-gcc 2.96
# with -fno-strict-aliasing only. b52 is the default. b38 emits a trapping
# addi for a switch range check with a nonzero lowest case (b50/b52: addiu)
# and reverses some 4-float struct copies; the units showing that addi are
# marked "mwcc=mwcps2-3.0b38-030307" in config/game_cflags.txt. MWCC
# overrides the CodeWarrior build (a directory under tools/cc/) for every
# unit, GAME_CFLAGS the flags.
#
# "-relax_pointers" (CodeWarrior's relaxed pointer type rules: the game hands
# its own vector and string types to the SDK's prototypes) and
# "-str readonly" (literals in .rodata, as retail has them) go to every
# CodeWarrior unit.
#
# mwccps2 carries state from one source file to the next of a run (the
# argument registers of the soft-double helper calls it generated:
# tools/mwcc_state.py has the details and reads them off the retail code),
# and the retail build compiled many files per run, in link order (0x15D5A0
# to 0x19D290 at least; the shop menu at 0x1DD700 was a run of its own). A
# unit whose code shows that state is marked "prime=<unit source>" in
# config/game_cflags.txt, naming the nearest unit before it in link order
# that leaves the state: that source is compiled first, in the same run, and
# its object dropped. A primer that has a "prime=" of its own is compiled
# after that one in turn, so it generates what it does in its own build. One
# run is one compiler: the unit's CodeWarrior build and flags apply to its
# primers too (the state they leave does not depend on either).
# MWCC_PRIME=<source> overrides the unit's "prime=" (empty: none).
set -eu
[ $# -eq 2 ] || { echo "usage: $0 <src.c|src.s> <out.o>" >&2; exit 2; }
SRC="$1"; OUT="$2"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CC9="${ROOT}/tools/cc/ee-gcc2.9-991111-01"
CC96="${ROOT}/tools/cc/ee-gcc2.96"
AS_SDK="${CC96}/bin/as"
MWCC_DIR="${ROOT}/tools/cc/${MWCC:-mwcps2-3.0b52-030722}"
WIBO="${ROOT}/tools/cc/wibo"

INCS="-I${ROOT}/include"
# a library unit: the SDK's public headers (<libgraph.h> and so on) and its
# own library's private ones
case "${SRC#"${ROOT}"/}" in src/sce/*)
    LIB="${SRC#"${ROOT}"/}"; LIB="${LIB#src/sce/}"; LIB="${LIB%%/*}"
    INCS="${INCS} -I${ROOT}/include/sdk -I${ROOT}/src/sce/${LIB}" ;;
esac

# Game code is matched from plain C: inline asm would only re-type the retail
# instructions, so it is refused, except VU0 code (and a few
# listed exceptions) in a macro defined in a header.
case "${SRC#"${ROOT}"/}" in
    src/game/*.c) python3 "${ROOT}/tools/check_inline_asm.py" "${SRC}" >&2 || exit 1 ;;
esac

mkdir -p "$(dirname "${OUT}")"
case "${SRC}" in
    src/sce/libc/*|src/sce/libm/*|src/sce/libgcc/*)
        GCC="${CC96}/bin/gcc -B ${CC96}/gcc-lib/ee/2.96-ee-001003-1/"; FLAGS="-G 0 -fno-builtin" ;;
    src/sce/*)
        GCC="${CC9}/ee-gcc -B ${CC9}/gcc-lib/ee/2.9-ee-991111-01/"; FLAGS="-G 0" ;;
    src/game/ee/*.c)
        GCC="${CC96}/bin/gcc -B ${CC96}/gcc-lib/ee/2.96-ee-001003-1/"; FLAGS="-G 8 -fno-strict-aliasing"
        # config/game_cflags.txt: further ee-gcc options of a unit whose object
        # was not built with the modules' usual ones (EE_CFLAGS overrides)
        UNIT_CFLAGS="$(awk -v s="${SRC#"${ROOT}"/}" '$1 == s { $1 = ""; print substr($0, 2) }' \
            "${ROOT}/config/game_cflags.txt")"
        FLAGS="${FLAGS} ${EE_CFLAGS-${UNIT_CFLAGS}}"
        INCS="${INCS} -I${ROOT}/src/game" ;;
    *.s)
        exec "${ROOT}/tools/period_env.sh" "${AS_SDK}" -EL -mcpu=5900 -mabi=eabi -G 8 -Iinclude -o "${OUT}" "${SRC}" ;;
    *)
        # mwccps2 writes the object itself; it reads its system include path
        # from MWCIncludes and warns when that is unset.
        INCS="${INCS} -I${ROOT}/src/game"
        # config/game_cflags.txt lists the units built with other flags
        UNIT_CFLAGS="$(awk -v s="${SRC#"${ROOT}"/}" '$1 == s { $1 = ""; print substr($0, 2) }' \
            "${ROOT}/config/game_cflags.txt")"
        # data-only units (tools/data_to_c.py): small objects stay in .data/.bss
        # (the .sdata and .sbss units: every object stays small data)
        case "${SRC#"${ROOT}"/}" in
            src/game/data/sdata*.c|src/game/data/sbss*.c) UNIT_CFLAGS="${UNIT_CFLAGS:--O4,p} -sdatathreshold 32767" ;;
            src/game/data/*) UNIT_CFLAGS="${UNIT_CFLAGS:--O4,p} -sdatathreshold 0" ;;
        esac
        # a "mwcc=<tools/cc dir>" token picks another CodeWarrior build for the unit
        case " ${UNIT_CFLAGS} " in *" mwcc="*)
            B="${UNIT_CFLAGS##*mwcc=}"; B="${B%% *}"
            [ -n "${MWCC:-}" ] || MWCC_DIR="${ROOT}/tools/cc/${B}"
            UNIT_CFLAGS="$(echo "${UNIT_CFLAGS}" | sed 's/ *mwcc=[^ ]*//')" ;;
        esac
        # "prime=<source>" tokens: the sources compiled before the unit in its
        # run, the earliest first (a primer's own primer comes before it)
        prime_of() {
            awk -v s="$1" '$1 == s { for (i = 2; i <= NF; i++) if ($i ~ /^prime=/) print substr($i, 7) }' \
                "${ROOT}/config/game_cflags.txt"
        }
        UNIT_CFLAGS="$(echo "${UNIT_CFLAGS}" | sed 's/ *prime=[^ ]*//; s/^ *//')"
        PRIMES=""
        P="${MWCC_PRIME-$(prime_of "${SRC#"${ROOT}"/}")}"
        while [ -n "${P}" ]; do
            case " ${PRIMES} " in *" ${P} "*)
                echo "compile_c.sh: ${SRC}: prime= of ${P} goes in a circle" >&2; exit 1 ;;
            esac
            PRIMES="${P} ${PRIMES}"
            P="$(prime_of "${P}")"
        done
        if [ -n "${PRIMES}" ]; then
            # several sources in one run: -o names a directory and each source
            # gets an object there under its own name; only the unit's is kept
            PDIR="${OUT}.prime.d"
            rm -rf "${PDIR}"; mkdir -p "${PDIR}"
            PSRCS=""; NAMES=" $(basename "${SRC%.c}") "
            for P in ${PRIMES}; do
                case "${P}" in /*) ;; *) P="${ROOT}/${P}" ;; esac
                [ -f "${P}" ] || { echo "compile_c.sh: ${SRC}: no primer ${P}" >&2; exit 1; }
                case "${NAMES}" in *" $(basename "${P%.c}") "*)
                    echo "compile_c.sh: ${SRC}: primer ${P} has the name of another source of the run" >&2; exit 1 ;;
                esac
                NAMES="${NAMES}$(basename "${P%.c}") "; PSRCS="${PSRCS} ${P}"
            done
            MWCIncludes="${ROOT}/include" "${WIBO}" "${MWCC_DIR}/mwccps2.exe" -c -nostdinc \
                ${GAME_CFLAGS:-${UNIT_CFLAGS:--O4,p}} -relax_pointers -relax_pointers -str readonly ${INCS} -o "${PDIR}/" ${PSRCS} "${SRC}"
            mv -f "${PDIR}/$(basename "${SRC%.c}").o" "${OUT}"
            rm -rf "${PDIR}"
        else
            MWCIncludes="${ROOT}/include" "${WIBO}" "${MWCC_DIR}/mwccps2.exe" -c -nostdinc \
                ${GAME_CFLAGS:-${UNIT_CFLAGS:--O4,p}} -relax_pointers -relax_pointers -str readonly ${INCS} -o "${OUT}" "${SRC}"
        fi
        # tools/mwfix.py retypes the .mwcats section, which ld 2.10 cannot read
        python3 "${ROOT}/tools/mwfix.py" "${OUT}"
        # INCLUDE_ASM markers (include/include_asm.h): split the unit's .text
        if grep -q '^[[:space:]]*INCLUDE_ASM(' "${SRC}"; then
            exec "${ROOT}/.venv/bin/python" "${ROOT}/tools/include_asm.py" "${OUT}"
        fi
        exit 0 ;;
esac

GNUM=0
case "${SRC}" in src/game/*) GNUM=8 ;; esac
case "${SRC}" in
    *.s) exec "${ROOT}/tools/period_env.sh" "${AS_SDK}" -EL -mcpu=5900 -mabi=eabi -G "${GNUM}" -o "${OUT}" "${SRC}" ;;
esac
S="${OUT%.o}.s"
# ee-gcc records the path it is given in __FILE__ strings, so compile from the
# source's directory with its bare name.
SRC_DIR="$(cd "$(dirname "${SRC}")" && pwd)"
( cd "${SRC_DIR}" && "${ROOT}/tools/period_env.sh" ${GCC} \
    -S -O2 -mips3 -EL -nostdinc ${FLAGS} ${INCS} -o "${ROOT}/${S}" "$(basename "${SRC}")" )
# The newlib libraries were assembled by an older gas, which never put a
# macro (`move`, `ld`, `sd`, ...) in a delay slot; tools/oldmove.py stops ours
# from doing so.
case "${SRC}" in
    src/sce/libc/*|src/sce/libm/*|src/sce/libgcc/*) python3 "${ROOT}/tools/oldmove.py" "${S}" "${S}" ;;
esac
"${ROOT}/tools/period_env.sh" "${AS_SDK}" -EL -mcpu=5900 -mabi=eabi -G "${GNUM}" -o "${OUT}" "${S}"
