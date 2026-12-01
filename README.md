# sta-decomp

A matching decompilation of **Shadow Tower Abyss** (FromSoftware, 2003) for the
PlayStation 2. The target is the Japanese retail boot ELF, `SLPS_252.17`
(SLPS-25217). The goal is C source that the original toolchain compiles back
into the identical executable.

All 2,223 game functions match. The build reproduces every byte of the Japanese
retail ELF's loadable image. See the [progress table](#progress) for the totals.
How sure each function's name is, and why, is in
[`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md).

> No disc data is in this repository. You supply your own disc image; the
> build extracts the ELF from it and checks its SHA-1.

## Quickstart

```sh
mkdir -p baserom
ln -s "/path/to/Shadow Tower Abyss (Japan).iso" baserom/sta_jp.iso
./build.sh
```

`build.sh` runs whatever is missing:

1. `tools/setup.sh` creates `.venv`, fetches the compilers and wibo into
   `tools/cc/`, builds GNU ld 2.10 and dvp-as from source, and fetches
   objdiff-cli.
2. `tools/extract_elf.py` writes `baserom/jp/SLPS_252.17` and
   `baserom/jp/sta.rom` (the ELF's load segment) and checks both SHA-1s.
3. `tools/split.py` runs splat and writes `asm/`.
4. `tools/gen_ninja.py` and `ninja` assemble, compile and link with ld 2.10
   and check the ROM SHA-1.

A data object that cannot move into
the unit that uses it is in a data-only unit, `src/game/data/` (see "Data
owners" in `docs/ROADMAP.md`).

Host requirements: 64-bit Linux with 32-bit glibc (the ee-gcc tools are i386
binaries), a host gcc with `-m32` support, flex, bison, curl, git and Python 3.
Arch: `sudo pacman -S lib32-glibc lib32-gcc-libs flex bison`.
The build needs 32-bit glibc 2.42 or newer: with an older i386 glibc
the SCE ee-as 2.10 emits a wrong `lw` for a `lui` in the jump tables of
Mc_StepWrite and Mc_Update, and the ROM no longer matches (seen with Ubuntu
24.04's 2.39).

| file | SHA-1 |
| --- | --- |
| `SLPS_252.17` | `453dec1fb7f64de7cc6b08cc15719b1266231d59` |
| `sta.rom` (non-empty PT_LOAD bytes, i.e. `objcopy -O binary`) | `e2742b309441802b4a6809a346760a2dfcc6fd4d` |

## Progress

`ninja build/report.json` runs objdiff-cli over every unit (`objdiff.json`,
written by `tools/gen_ninja.py`, one unit per link-order entry in the
categories `game` and `sce`); C units get a target object assembled from
splat's per-function asm of the retail code, so the objdiff GUI also works on
this checkout. `ninja progress` prints the summary and writes
`build/progress.html`, a local per-function page (not committed).
`tools/progress.py --write` refreshes `docs/progress/` (a summary without
per-function data, shields badges and a static page) and the table below;
commit those with each batch of work. The disc is needed to build, so CI
cannot produce the report.

<!-- progress:start -->
| | code | functions | units complete |
| --- | ---: | ---: | ---: |
| overall | 100.00% | 3090 / 3090 | 15 / 688 |
| game | 100.00% | 2223 / 2223 | 0 / 499 |
| sce | 100.00% | 867 / 867 | 15 / 189 |
<!-- progress:end -->

## Function names

Game functions are named `Module_VerbNoun`, for example `Snd_PlaySe`, with
nothing appended. Each name has a certainty from 0 (a best guess) to 3 (clear
evidence in the function itself), kept in one place:
**[`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md)** lists every function's
address, name, certainty and evidence, defines the scale, and logs every
change of name or certainty with its evidence. Only this repository's code and
the retail disc count as evidence; matching another game's decompilation does
not.

To rename a function, replace the name as a whole identifier in `src/`,
`include/` and `config/`, rebuild from a fresh split (`rm -rf asm build &&
./build.sh`), then update its row and the change log in
`docs/FUNCTION_NAMES.md`.

## Data names

Game data keeps splat's `D_<ADDR>` until what it is is settled. A named
object is snake_case and, for now, keeps its address as a suffix:
`mc_state_004B63B8`. An object whose owner is known but not its purpose is
named after the owner unit and its section (`gs_packet_bss_002F1194`); it
gets a real name once its purpose is settled. There is no separate list of
names: to rename an object, replace the name as a whole identifier in `src/`,
`include/` and `config/` and rebuild from a fresh split (`rm -rf asm build &&
./build.sh`) so `asm/` has it too.

## Adding library units

Put the source under `src/sce/<lib>/` and run `tools/carve.py --check`: it
compiles every unit, places it in the retail ELF (`tools/lib_layout.py`) and
stops on anything that does not match as a whole. `tools/carve.py` then
rewrites the splat subsegments in `config/sta.jp.yaml`,
`config/link_order.jp.txt` and `config/symbol_addrs.carve.txt`; delete `asm/`
and run `./build.sh` to re-split and check the ROM.

## Toolchain

Unlike King's Field IV (ee-gcc 2.9), the game is built with **Metrowerks
CodeWarrior for PS2** and linked with `mwldps2`, which wrote the ELF as one
PROGBITS blob with no section table. Three of the game's modules were built
with ee-gcc instead, and the Sony libraries are Sony's own ee-gcc builds.
`tools/probe_compiler.py` checks these choices against the retail code.

| tool | role |
| --- | --- |
| mwccps2 3.0b52-030722 `-O4,p` (or 3.0b38/b50: they match the same) | compiles the game |
| ee-gcc 2.96-ee-001003-1 `-O2 -G 8 -fno-strict-aliasing` | compiled the game's three gcc modules (`src/game/ee/`) |
| ee-gcc 2.9-ee-991111-01 | compiled Sony's SDK 2.5 libraries |
| ee-gcc 2.96-ee-001003-1 | compiled libc, libm and libgcc |
| SCE ee-as 2.10-ee-001003-1 (from ee-gcc 2.96) | assembles splat's asm and the ee-gcc output |
| GNU ld 2.10 + R5900/DVP patches | links (the ROM image does not depend on mwldps2) |
| wibo | runs the Win32 CodeWarrior tools |

SDK library versions in the binary: libkernl, libcdvd, libmc, libpad, libipu,
libgraph, libdma and libsdr, all 2.5.0.0. More than 540 library functions
compiled from ICO's reconstructed sources (SDK 2.2.x) are **byte-identical**
to code in this ELF and are named in `config/symbol_addrs.txt`.

## Formatting

Every `.c` and `.h` under `src/` and `include/` is laid out by
`tools/format.py`; nothing is formatted by hand.

```sh
tools/format.py                  # format the whole tree
tools/format.py src/game/foo.c   # format one file (or a directory)
tools/format.py --check          # change nothing, exit 1 if a file is not formatted
```

It needs **clang-format 21.1.8 exactly** (another version lays some code out
differently): `tools/setup.sh` installs it into `.venv` from
`tools/requirements.txt`, or `.venv/bin/pip install clang-format==21.1.8`. The
script also takes `clang-format-21`/`clang-format` from `PATH`, or
`$CLANG_FORMAT`, when its version is exactly that; it stops otherwise.

The result depends only on the tokens, not on the input's layout: a pre-pass
joins the code (and each `#define` body) and decides the blank lines itself,
then clang-format (`.clang-format`) breaks the lines. What is kept from the
input: comments and whether each starts or ends its line, preprocessor lines
other than `#define` bodies, blank lines between two comments or preprocessor
lines, the text under `#if 0`, and anything between `/* clang-format off */`
and `/* clang-format on */`. Style: 4 spaces, 100
columns, `void f(void) {`, `*` on the name, `case` level with `switch`, braces
around every body (clang-format adds them), one blank line around functions
and struct definitions and after a block's declarations, no other blank lines
in code. The docstring in `tools/format.py` has the exact rules.

## Layout

```
config/    splat yaml, symbol_addrs.txt (+ .carve.txt, generated),
           link_order.jp.txt (generated), linker-script template,
           linker_syms.txt, sha1sums.txt
include/   macro.inc (splat asm macros for the period assembler)
src/       C sources as they are decompiled (src/sce/ for SDK libraries)
tools/     setup, extraction, split, build generation and check scripts
wip/       near-misses, kept out of the build
docs/      roadmap and notes
asm/  baserom/  build/  tools/cc/  .venv/    generated or local, gitignored
```

## Credits and licence

About 780 of the game's matched functions, the shared game types in
`include/` and `docs/MATCHING.md` come from KiskarFisk's
[shadow-tower-abyss](https://github.com/KiskarFisk/shadow-tower-abyss)
(made on the English-patched ELF, whose code is the same as retail), merged
with its history.

The binutils patches, the obstack shim (`tools/period_obstack.c`) and the
toolchain recipe come from the ico decompilation (MIT, © the ico
decompilation contributors; notice in [`tools/LICENSE.ico`](tools/LICENSE.ico)),
by way of kfiv-decomp. This project has no affiliation with FromSoftware or
Sony Interactive Entertainment.
