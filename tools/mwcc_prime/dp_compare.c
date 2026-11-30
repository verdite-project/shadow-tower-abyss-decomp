/* Not game code, and never linked: compiler state for the units marked
 * "prime=tools/mwcc_prime/dp_compare.c" in config/game_cflags.txt.
 *
 * mwccps2 remembers the argument registers of the last runtime helper call
 * it generated (dpadd, dpcmp, litodp, ...: the soft-double support) and does
 * not clear them: not between functions, and not between the source files
 * of one run. A later helper that takes its argument in an FPU register
 * (fptodp, the float to double conversion of a "%f" argument) is then
 * generated with those stale registers listed as its arguments, so they
 * count as live up to the call. Nothing is emitted for them, but the
 * register allocator keeps every temporary before the conversion out of
 * them.
 *
 * Retail shows that state at every float to double conversion from
 * 0x184280 to 0x19D290: a0 and a1 are avoided on the way to each fptodp,
 * as after a helper with two integer-register arguments. The last such
 * call before them in link order is the double compare of Quat_Slerp
 * (0x15DFA0), so the retail build compiled those files in one run. The
 * shop menu (0x1DDA20-0x1DEAF8), built on its own, shows clean state.
 *
 * tools/compile_c.sh compiles this file first, in the same mwccps2 run as
 * the unit, which leaves the same state: a double compare, a0 and a1. */
int mwcc_prime_dp_compare(double a, double b) { return a > b; }
