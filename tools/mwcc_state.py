#!/usr/bin/env python3
"""Where mwccps2's leaked helper state comes from, read off the retail code.

    tools/mwcc_state.py            the units with helper calls that can show
                                   inherited state, the unit each inherits it
                                   from, and a check of the "prime=" lines of
                                   config/game_cflags.txt
    tools/mwcc_state.py -v         also every runtime-helper call of the game code
    tools/mwcc_state.py --sweep    compile every CodeWarrior game unit in each
                                   state and list the ones whose code changes

mwccps2 keeps one list of "integer argument registers of a runtime helper
call" for the whole compiler run. Generating a call to a helper that takes
one integer-register argument (litodp, dptofp, dptoli, dptoul, ...) puts a0
in it; a helper that takes two (dpadd, dpsub, dpmul, dpdiv, the double
compares, __muldi3, ...) puts a0 and a1 in it. Nothing takes them out
again: not a later one-argument helper, not an ordinary call, not the end
of the function or of the source file. A helper that takes its argument in
an FPU register (fptodp, the float to double conversion of a "%f" argument;
__fixunssfdi, float to u64) adds nothing, but is generated with the stale
list as its arguments: the registers in it count as live from the previous
call (or the function's entry) up to the conversion, so no temporary may use
them there, and a parameter that sits in one stays live that long. A
one-argument helper generated in the {a0,a1} state likewise keeps a1 busy.
(Checked with one-line sources compiled in one run, mwccps2 3.0b38 and
3.0b52 alike: --sweep uses the same sources.)

So the state only grows during a run: clean -> {a0} -> {a0,a1}, and only a
helper call with fewer integer arguments than the state has (an "observer")
can show it. This script lists the helper calls of the CodeWarrior game
code in address (= link) order with the state one run in link order has at
each, and what the code just before each observer shows: a0/a1 written
there means the state did not hold them; temporaries in a2 and up with
a0/a1 untouched mean it did. (A straight-line reading back to the previous
call: an observer reached through branches shows nothing here, and --sweep
or a match says more.) For each observer it names the nearest earlier unit
that generates a call leaving the state: the unit to name in "prime="
(config/game_cflags.txt) when the observer's own unit does not set the
state first.

A helper call that the repository's source spells out (u64 fptodp(f32) and
the like, the m2c form) neither leaves nor shows state; such a unit is a
real primer only once its C uses double arithmetic.
"""
import os
import re
import struct
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import rabbitizer
from elftools.elf.elffile import ELFFile

ROOT = Path(__file__).resolve().parent.parent
ROM = ROOT / "baserom/jp/sta.rom"
BASE = 0x00100000
EE = [(0x001D3A90, 0x001D7EC0), (0x001DC328, 0x001DC900), (0x001E1E08, 0x001E5E80)]

# runtime helper -> number of integer-register arguments (what it adds to the state)
HELPERS = {
    "_dpfgt": 2,        # the double compare a > b (calls dpcmp)
    "dpadd": 2, "dpsub": 2, "dpmul": 2, "dpdiv": 2, "dpcmp": 2,
    "__muldi3": 2, "__divdi3": 2, "__moddi3": 2, "__udivdi3": 2, "__umoddi3": 2,
    "litodp": 1, "dptoli": 1, "dptofp": 1, "dptoul": 1,
    "__floatdidf": 1, "__fixunsdfdi": 1,
    "fptodp": 0, "__fixunssfdi": 0,
}
STATE = ["clean", "a0", "a0,a1"]
A0, A1 = 4, 5
HIGHER = set(range(6, 16)) | {24, 25}       # a2, a3, t0-t7, t8, t9
# one-line sources that leave each state (--sweep)
SETTERS = {1: "double mwcc_state_a0(int a) { return a; }\n",
           2: "int mwcc_state_a0a1(double a, double b) { return a > b; }\n"}


def symbols() -> dict[str, int]:
    out = {}
    for f in ("config/symbol_addrs.txt", "config/symbol_addrs.carve.txt"):
        for m in re.finditer(r"^(\w+) = 0x([0-9A-Fa-f]+);", (ROOT / f).read_text(), re.M):
            out[m.group(1)] = int(m.group(2), 16)
    return out


def link_order() -> list[str]:
    return [l.strip() for l in (ROOT / "config/link_order.jp.txt").read_text().splitlines() if l.strip()]


def game_units() -> list[str]:
    """The CodeWarrior game units with code, in link order."""
    return [s for s in link_order() if s.startswith("src/game/") and s.endswith(".c")
            and not s.startswith(("src/game/ee/", "src/game/data/"))]


def ranges() -> list[tuple[int, int, str]]:
    """(start, end, unit source) of the CodeWarrior game text. An asm chunk
    counts with the C unit before it in link order (the unit that includes
    it, or whose NONMATCHING C stands in for it)."""
    owner, unit = {}, None
    for s in link_order():
        if s.startswith("src/"):
            unit = s if s.startswith("src/game/") else None
        elif unit and s.startswith("asm/text_"):
            owner[Path(s).stem] = unit
    subs = re.findall(r"^\s*- \[0x([0-9A-Fa-f]+), (\w+), ([\w/]+)\]", (ROOT / "config/sta.jp.yaml").read_text(), re.M)
    out = []
    for k, (off, typ, name) in enumerate(subs[:-1]):
        a, b = BASE + int(off, 16), BASE + int(subs[k + 1][0], 16)
        unit = f"src/{name}.c" if typ == "c" and name.startswith("game/") else owner.get(name) if typ == "asm" else None
        if unit and not any(lo <= a < hi for lo, hi in EE):
            out.append((a, b, unit))
    return out


def cflags() -> dict[str, list[str]]:
    out = {}
    for line in (ROOT / "config/game_cflags.txt").read_text().splitlines():
        p = line.split()
        if p and not p[0].startswith("#"):
            out[p[0]] = p[1:]
    return out


def prime_of(unit: str) -> str | None:
    return next((f[6:] for f in cflags().get(unit, []) if f.startswith("prime=")), None)


def explicit_helpers(unit: str) -> set[str]:
    """Helpers the unit's C source declares itself, i.e. calls explicitly."""
    src = ROOT / unit
    if not src.exists():
        return set()
    text = src.read_text()
    return {n for n in HELPERS if re.search(r"^[\w \*]+\b%s\s*\([^;{]*\);" % re.escape(n), text, re.M)}


def scan(verbose: bool) -> int:
    rom = ROM.read_bytes()
    syms = symbols()
    helpers = {syms[n]: n for n in HELPERS if n in syms}
    funcs = sorted((a, n) for n, a in syms.items() if re.search(r"_[0-9A-F]{8}$", n))

    def func_at(addr: int) -> tuple[int, str]:
        best = (0, "?")
        for a, n in funcs:
            if a > addr:
                break
            best = (a, n)
        return best

    def ins(a: int):
        return rabbitizer.Instruction(struct.unpack_from("<I", rom, a - BASE)[0], vram=a,
                                      category=rabbitizer.InstrCategory.R5900)

    def evidence(site: int, fstart: int, nargs: int) -> tuple[str, int]:
        """What the code before the helper call at site shows: (text, the
        state it shows or -1)."""
        wrote, a = set(), site + 4            # the call's delay slot runs before it
        while a >= fstart:
            # stop at the previous call (whose delay slot runs before it)
            if a < site and a - 4 >= fstart and (ins(a - 4).isFunctionCall() or ins(a - 4).isJump()):
                break
            i = ins(a)
            if i.modifiesRd():
                wrote.add(i.rd.value)
            if i.modifiesRt():
                wrote.add(i.rt.value)
            a -= 4
        w0, w1 = A0 in wrote and nargs == 0, A1 in wrote    # a0 may be the helper's own argument
        if w0:
            return "writes a0%s: clean" % (" and a1" if w1 else ""), 0
        if w1:
            return "writes a1: not a0,a1", 1
        if wrote & HIGHER:
            return "temporaries above a1, a0/a1 untouched: set", 2
        return "nothing to see", -1

    events = []         # (addr, unit, (function start, name), helper)
    for a, b, unit in ranges():
        for k in range(a, b, 4):
            w = struct.unpack_from("<I", rom, k - BASE)[0]
            if w >> 26 == 3 and ((w & 0x3FFFFFF) << 2 | k & 0xF0000000) in helpers:
                events.append((k, unit, func_at(k), helpers[(w & 0x3FFFFFF) << 2 | k & 0xF0000000]))

    state, setter = 0, None     # setter: the latest call that leaves {a0,a1}
    observers = {}              # unit -> [(addr, function, helper, state of one run, shown, text, setter, explicit)]
    expl = {}
    if verbose:
        print("runtime helper calls in the CodeWarrior game code, in link order: %d" % len(events))
    for k, unit, (fa, fn), h in events:
        n = HELPERS[h]
        ex = h in expl.setdefault(unit, explicit_helpers(unit))
        row = ""
        if n < 2:
            text, shown = evidence(k, fa, n)
            row = "  one run: %-6s code: %s" % (STATE[state], text)
            observers.setdefault(unit, []).append((k, fn, h, state, shown, text, setter, ex))
        if n > state:
            state = n
            row += "  -> leaves %s" % STATE[state]
        if n == 2:
            setter = (unit, fn, h, k, ex)
        if verbose:
            print("  %08X %-38s %-40s %-12s%s%s" % (k, unit[4:], fn, h, " (unit declares it)" if ex else "", row))

    print("\nunits with observers (helper calls that can show the state), and for each call the nearest"
          "\ncall before it that leaves {a0,a1}; \"shows\" is the retail code, straight-line reading:")
    bad = 0
    for unit, rows in observers.items():
        prime = prime_of(unit)
        print("  %s%s" % (unit, "   [prime=%s]" % prime if prime else ""))
        want = None             # the unit its first implicit observer inherits from ("": none)
        for k, fn, h, st, shown, text, sset, ex in rows:
            src = "nothing leaves a state before it"
            if sset:
                su, sf, sh, sk, sex = sset
                src = "after %s of %s%s" % (sh, sf, " (same unit)" if su == unit else " in " + su)
                if sex:
                    src += " (declared and called in C: leaves nothing as written)"
            if want is None and not ex:
                want = sset[0] if sset and sset[0] != unit else ""
            odd = shown >= 0 and (shown == 2) != (st == 2)
            print("    %08X %-40s %-24s %-46s %s%s" % (k, fn, h + (" (unit declares it)" if ex else ""), "shows: " + text, src,
                                                   "   <-- not as one run in link order" if odd else ""))
        if prime and prime != want:
            print("    !! prime=%s, but the nearest unit before it that leaves the state is %s" % (prime, want or "none"))
            bad += 1
    for unit in cflags():
        if prime_of(unit) and unit not in observers:
            print("  !! %s has prime=%s and no helper call that could show a state" % (unit, prime_of(unit)))
            bad += 1
    return bad


def text_of(obj: Path) -> bytes:
    e = ELFFile(open(obj, "rb"))
    return b"".join(s.data() for s in e.iter_sections() if s.name.startswith(".text"))


def sweep() -> None:
    """Compile every unit clean, after an {a0} setter and after an {a0,a1}
    setter (and as config/game_cflags.txt has it), matching flavour, and
    list the units whose code is not the same in all three."""
    units = game_units()
    with tempfile.TemporaryDirectory() as tmp:
        t = Path(tmp)
        for lvl, text in SETTERS.items():
            (t / f"mwcc_state_setter{lvl}.c").write_text(text)

        def build(unit: str) -> list[bytes | None]:
            out = []
            for k, prime in enumerate(["", str(t / "mwcc_state_setter1.c"), str(t / "mwcc_state_setter2.c"), None]):
                o = t / f"{units.index(unit)}_{k}" / "out.o"
                o.parent.mkdir()
                env = {k2: v for k2, v in os.environ.items() if k2 not in ("CDEFS", "MWCC_PRIME")}
                if prime is not None:
                    env["MWCC_PRIME"] = prime
                r = subprocess.run([str(ROOT / "tools/compile_c.sh"), unit, str(o)], cwd=ROOT, env=env,
                                   capture_output=True, text=True)
                out.append(text_of(o) if r.returncode == 0 else None)
            return out

        with ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
            res = list(pool.map(build, units))
    n = 0
    print("units whose code depends on the state of the run (of %d CodeWarrior game units):" % len(units))
    for unit, (clean, s1, s2, conf) in zip(units, res):
        if None in (clean, s1, s2, conf):
            print("  %s: did not compile" % unit)
        elif not clean == s1 == s2:
            n += 1
            same = [STATE[k] for k, x in enumerate((clean, s1, s2)) if x == conf]
            groups = "clean = a0" if clean == s1 else "a0 = a0,a1" if s1 == s2 else "all three differ"
            print("  %-44s %-18s builds as: %-12s %s" % (unit, groups, "/".join(same) or "?",
                                                         "prime=" + prime_of(unit) if prime_of(unit) else "no prime="))
    print("%d unit(s)" % n)


if "--sweep" in sys.argv[1:]:
    sweep()
else:
    sys.exit(1 if scan("-v" in sys.argv[1:]) else 0)
