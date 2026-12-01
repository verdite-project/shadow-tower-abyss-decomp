# src/sce: Sony SDK and compiler runtime libraries

Sony's EE libraries (libkernl, libgraph, libdev, libdma, libipu, libvu0,
libmpeg, libcdvd, libmc, libpad, libsdr; SDK 2.5.0.0, built with ee-gcc
2.9-ee-991111-01) and the compiler install's newlib libc and libm and its
libgcc (ee-gcc 2.96), as linked into `SLPS_252.17`. Each `.c` and `.s` file
is one object file of its archive.

The sources come from the ICO decompilation
([nathanialf/ico](https://github.com/nathanialf/ico), MIT, (c) the ico
decompilation contributors; notice in [`tools/LICENSE.ico`](../../tools/LICENSE.ico)),
by way of kfiv-decomp, converted to this game's library versions and
completed from its bytes.

## Headers

- `include/sdk/` holds the public headers, under the SDK's and newlib's names
  (`eekernel.h`, `sifdev.h`, `sifrpc.h`, `sifcmd.h`, `deci2.h`, `eeregs.h`,
  `eetypes.h`, `libgraph.h`, `libvu0.h`, ..., `stdio.h`, `string.h`,
  `math.h`, ...). The libraries and the game include the same files; every
  exported function, type and object is declared there once.
- A library's private declarations are in its own directory
  (`libkernl_internal.h`, `libcdvd_internal.h`, `libdev_internal.h`,
  `libmpeg_internal.h`, `libc_internal.h`, `reent.h`, `math_private.h`,
  `libgcc2.h`, `dp-bit.h`, `fp-bit.h`).
- A library unit is compiled with `include/`, `include/sdk/` and its own
  library directory on the include path.

## Assembly

`crt0.s`, libc's `machine/r5900/*.s`, libkernl's `klib.s` and `tlbtrap.s`
are assembly files. Some C units carry assembly routines in top-level
`__asm__` blocks: the VU0 and syscall leaves, and four functions whose C has
not been made to compile to the same bytes yet: `_vfprintf_r`
(`libc/stdio/vfprintf.c`), `__ieee754_sqrtf` (`libm/math/ef_sqrt.c`),
`_sendRefTags` (`libmpeg/mpc.c`) and `sceGsSetDefDispEnv`
(`libgraph/graph003.c`).
