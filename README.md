# shadow-tower-abyss-decomp

A decompilation of **Shadow Tower Abyss** (FromSoftware, 2003) for the PlayStation 2, as C
source. The target is the Japanese retail boot ELF, `SLPS_252.17` (SLPS-25217).

Every function is C (a few library routines are the hand-written assembly they were) and
compiles back to the retail code: the build reproduces every byte of the ELF's loadable image
and checks its SHA-1. That covers the game's 2,223 functions and the 867 of the Sony SDK and
the compiler runtime linked into it.

> No disc data is in this repository, and the build needs none: it compiles the sources and
> checks the image's SHA-1 against `config/sha1sums.txt`.

## Building

```sh
make
```

The first run sets up everything it needs (`tools/setup.sh`: a Python venv, the period
compilers, wibo to run the Win32 CodeWarrior compiler, GNU ld 2.10 built from source) and builds. The last line is
`build/sta.rom: OK (matches retail)` when the image's SHA-1 is retail's: the `sta.rom` line of
`config/sha1sums.txt`, the SHA-1 of the retail ELF's non-empty PT_LOAD bytes (`objcopy -O
binary`).

Host requirements: 64-bit Linux with 32-bit glibc 2.42 or newer (the ee-gcc tools are i386
binaries, and an older i386 glibc makes the assembler emit a wrong instruction), a host gcc with
`-m32`, flex, bison, curl, git and Python 3. Arch:
`sudo pacman -S lib32-glibc lib32-gcc-libs flex bison`. The checkout path must not contain
spaces.

[`docs/BUILD.md`](docs/BUILD.md) describes the build, the memory map and the link.

| | code | functions |
| --- | ---: | ---: |
| overall | 100.00% | 3090 / 3090 |
| game | 100.00% | 2223 / 2223 |
| sce | 100.00% | 867 / 867 |

## Layout

```
src/game/<subsystem>/   the game, one directory per subsystem: core (boot, main loop, files,
                        tasks), gfx, model, math, collision, entity, enemy, player, item,
                        map, map_object, script, effect, sound, input, save, ui; ee holds
                        the three modules built with ee-gcc
src/sce/<library>/      Sony's SDK libraries and newlib's libc, libm and libgcc
include/game/           one header per game subsystem: its types, data and prototypes
include/                types.h, common.h (shared game types) and the records several
                        subsystems share
include/sdk/            the SDK's and newlib's public headers, under their own names
config/                 symbol files, link order, linker script
                        template, per-unit compiler flags, SHA-1s
tools/                  setup, extraction, build generation, checks, formatter
docs/                   function names, compiler notes, build notes
build/  tools/cc/  .venv/     generated or local, not committed
```

## Conventions

- **Names.** Functions are `Module_VerbNoun` (`Snd_PlaySe`, `Title_UpdateCardCheck`); a static
  inline copy of code retail inlined is `<Function>Inline`. Types are PascalCase; globals,
  struct members, parameters and locals are snake_case, with no `g` prefix.
- **Names are claims backed by evidence.** How sure each function's name is (0, a best guess,
  to 3, clear evidence in the function itself) and why is recorded in one place,
  [`docs/FUNCTION_NAMES.md`](docs/FUNCTION_NAMES.md), which also logs every rename with its
  evidence. Only this repository's code and the retail disc count; matching another game's
  decompilation does not. A name the code does not support stays a placeholder: a struct
  member `unk_<offset>`.
- **One declaration each.** A function has one prototype, in the header of the subsystem that
  defines it; a global is defined in the unit that owns it and declared in that subsystem's
  header; a struct used by several units is defined once in a header. The exceptions are the
  few file-local declarations the match needs (below).
- **Formatting.** Every `.c` and `.h` under `src/` and `include/` is laid out by
  `tools/format.py` (clang-format 21.1.8 behind a pre-pass that decides line breaks and blank
  lines from the tokens alone); nothing is formatted by hand. Before committing, run
  `FORMAT_UNCRUSTIFY=1 .venv/bin/python tools/format.py`: the uncrustify pass is part of the
  checked-in style, so `--check` needs the same variable. The script needs clang-format 21.1.8
  exactly, which `tools/setup.sh` installs into `.venv`.
- **Renaming.** Replace the name as a whole identifier in `src/`, `include/` and `config/`
  (names are unique), rebuild with `make`, and for a function update its row and the
  change log in `docs/FUNCTION_NAMES.md`.

### Spelled that way for the match

A few things look odd on purpose: the plain spelling compiles to different code. The
categories, with one example each (the reasons are in
[`docs/MATCHING.md`](docs/MATCHING.md)):

- `.bss` declared from the highest address down: CodeWarrior emits it in reverse.
- Per-unit compiler options in `config/game_cflags.txt`: another CodeWarrior build for nine
  units, and units compiled in one run after the unit before them (`prime=`).
- Shared prototypes take `s32` where callers disagree, with an `(s16)` cast at the calls that
  converted; a caller that passed an `s16` untouched keeps a file-local prototype.
- Indexed bytes of a colour (`color.b[k]`) where retail copies it as a float word.
- Index spellings such as `(arr + 1)[i]`, which the compiler does not treat as `arr[i + 1]`.
- Locals that are never read (`pad`, `unused`) but hold a stack slot or a register; the
  declaration order of locals, which is the register order.
- `volatile` on a local or a cast where retail reloads a value, and a read through a pointer
  cast where the plain read compiles differently; `aligned(16)` where retail copies an object
  with quadword moves or keeps it in a 16-byte stack slot (`aligned(8)` for doubleword copies
  in the ee-gcc modules); a `section(".bss")` attribute on an object whose owner has no other
  object there, and `section(".sdata")` on one larger than the small-data threshold that retail
  keeps in `.sdata`.
- Each of these, and each file-local prototype or `extern`, carries a one-line comment saying
  why.
- Game code holds no inline asm except VU0 macros in headers (the policy is in
  `docs/MATCHING.md`, and the build checks it).

## Porting

The source builds only the PS2 image, but it is kept ready for a port to other platforms:

- Retail code that cannot run on another platform as written carries a comment starting
  `PORTING:` that says why and what a port has to do instead: inline asm, hardware
  registers, the EE's varargs walk, 32-bit DMA tag addresses, absolute VU1 symbols, file
  records that hold pointers. `grep -rn "PORTING:" src include` lists them all.
- `PLATFORM_PS2` (`include/types.h`) is 1 under CodeWarrior and ee-gcc and 0 elsewhere. Code
  tests it as a constant, not with `#if`, so both sides compile on every platform and the
  PS2 side still matches. `EE_PHYS` and `EE_UNCACHED` (`include/common.h`) apply the EE's
  physical-address mask and uncached segment on the PS2 and leave addresses alone elsewhere.

## Toolchain

| tool | role |
| --- | --- |
| mwccps2 3.0b52-030722 `-O4,p` (3.0b38 for some units) | compiles the game |
| ee-gcc 2.96-ee-001003-1 `-O2 -G 8 -fno-strict-aliasing` | the game's three ee-gcc modules (`src/game/ee/`) |
| ee-gcc 2.9-ee-991111-01 | Sony's SDK 2.5 libraries |
| ee-gcc 2.96-ee-001003-1 | libc, libm and libgcc |
| SCE ee-as 2.10-ee-001003-1 | assembles the ee-gcc output and the hand-written assembly |
| GNU ld 2.10 + R5900 patch | links (retail was linked with mwldps2; the image does not depend on it) |
| wibo | runs the Win32 CodeWarrior tools |

## Credits and licence

About 780 of the game's functions, the shared game types in `include/` and the start of the
compiler notes come from KiskarFisk's
[shadow-tower-abyss](https://github.com/KiskarFisk/shadow-tower-abyss) (made on the
English-patched ELF, whose code is the same as retail), merged with its history.

The SDK library sources, the binutils patches, the obstack shim (`tools/period_obstack.c`) and
the toolchain recipe come from the ico decompilation (MIT, (c) the ico decompilation
contributors; notice in [`tools/LICENSE.ico`](tools/LICENSE.ico)), by way of kfiv-decomp. This
project has no affiliation with FromSoftware or Sony Interactive Entertainment.
