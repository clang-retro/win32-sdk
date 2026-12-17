# Windows NT on PowerPC

The `win-ppc` sysroot makes programs for Windows NT 4.0 on PowerPC
processors (601, 603, 604 and 620 in 32-bit mode). The programs use the
msvcrt.dll of Windows NT 4.0.

```sh
clang --config=nt4-ppc.cfg -O2 hello.c -o hello.exe
```

## Status

- C programs and DLLs compile and link.
- The objects have a `.pdata` function table for the system unwinder.
- Debug information: DWARF (`-g`) and CodeView (`-gcodeview`, with a
  PDB file from `-Wl,--pdb=FILE`).
- There is no C++ library yet.
- Windows NT 3.51 is not supported: it has no msvcrt.dll.
- The programs are not tested on a PowerPC computer yet. To test a
  program, use a PowerPC computer or an emulator that runs Windows NT
  4.0 (for example a PReP or CHRP machine).

## The compiler

The `nt4-ppc.cfg` config file uses the `powerpcle-pc-windows4.0-gnu`
target:

- Little-endian PowerPC, 32-bit. Register `r2` holds the TOC of the
  module, and register `r13` holds the address of the TEB.
- The default processor is the 601. The 601 and the 603 have no
  square root instruction. Use `-mcpu=604` only for code that you do
  not run on these processors.
- A function has a descriptor (the function name) and code (the name
  with `..` before it). Function pointers, exports and the entry point
  point to descriptors.
- The C++ ABI is the Itanium ABI of mingw-w64, the same as the other
  sysroots of this SDK.

lld links the programs. It writes the import glue, the TOC and the
`HIGHLOW` base relocations that the Windows NT loader uses. The
compiler documentation (`powerpc-winnt.md` in the llvm repository)
gives the full ABI.

## The sysroot

`scripts/build-nt-risc-sysroot.sh` builds the sysroot with `ARCH=ppc`.
The script is the same for MIPS, PowerPC and the Alpha. Refer to
[Windows NT on MIPS](mips.md) for the parts of the sysroot and for the
msvcrt.dll functions. These items are different for PowerPC:

| Part | Contents |
| --- | --- |
| Headers | `scripts/fix-nt-risc-headers.sh` adds PowerPC (`__powerpc__`) to the mingw-w64 headers, and includes `include/retro/winnt-ppc.h` in `winnt.h`. |
| Import libraries | `llvm-dlltool -m ppc` makes the libraries. Each function import has three symbols: `__imp_f`, `..f` (the import glue) and `f` (a descriptor). |
| `libmingwex.a` | `risc/common/` (`sqrt` and `pow`) and `risc/ppc/` (setjmp, longjmp, `sqrtf` and `sqrtl`). |
| `libgcc.a` | The compiler-rt builtins for `powerpcle`. |

### setjmp and longjmp

`jmp_buf` has 32 doubles. `__mingw_setjmp` keeps `r1`, `r2`, LR, CR,
`r14` to `r31` and `f14` to `f31`. `__mingw_longjmp` restores them. The
functions do not use the `stmw` and `lmw` instructions, because these
instructions cause an alignment exception in little-endian mode.

### sqrt and pow

The i386 list of `msvcrt.def.in` has `sqrt` and `pow` only as data
(`__imp_sqrt` and `__imp_pow`), because mingw-w64 has its own `sqrt`
and `pow` for x86. `risc/common/math.c` gives `sqrt` and `pow`, which
call the functions of msvcrt.dll through `__imp_sqrt` and `__imp_pow`.
`sqrtf` and `sqrtl` call `sqrt`.

## The headers

`include/retro/winnt-ppc.h` has the PowerPC part of `winnt.h`:

- `CONTEXT`: the floating-point registers and `Fpscr`, the general
  registers, `Cr` and `Xer`, the control registers (`Msr`, `Iar`, `Lr`
  and `Ctr`), and the debug registers. The `CONTEXT_*` flags.
- `STACK_FRAME_HEADER`, the header of each stack frame.
- `NtCurrentTeb`, which reads register `r13`.
- `DbgRaiseAssertionFailure` and `__debugbreak`, which use the
  breakpoint instruction `twi 31,0,0x16`.

`include/retro/winnt-risc.h` has the part that is the same for MIPS,
PowerPC and the Alpha: `RUNTIME_FUNCTION` (5 words for each function), the
`Interlocked*` functions, `YieldProcessor` and `MemoryBarrier`.
