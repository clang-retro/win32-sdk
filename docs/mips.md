# Windows NT on MIPS

The `win-mips` sysroot makes programs for Windows NT 3.1 to 4.0 on MIPS
processors (R4000, R4400, R4600, R5000 and R10000). The programs use
the msvcrt.dll of Windows NT 4.0.

```sh
clang --config=nt4-mips.cfg -O2 hello.c -o hello.exe
clang++ --config=nt4-mips.cfg -std=c++2c -O2 hello.cpp -o hello.exe
```

## Status

- C programs and DLLs compile and link.
- C++ programs compile and link with libc++, libc++abi and libunwind
  (refer to [C++](#c)). The C++26 test of the Windows CE MIPS sysroot
  of clang-retro/wince-sdk, which uses the same code generation and
  libraries, runs in an emulator.
- The objects have no `.pdata` function table yet. Thus structured
  exception handling (`__try`, `__except`) and stack walks in a
  debugger do not operate.
- The programs for Windows NT are not tested on a MIPS computer yet. To test a
  program, use a MIPS computer or an emulator (for example QEMU with
  the `magnum` machine) that runs Windows NT 4.0.

## The compiler

The `nt4-mips.cfg` config file uses the `mipsel-pc-windows4.0-gnu`
target:

- Little-endian MIPS, 32-bit (o32 calling convention).
- The default processor is `mips2`. Windows NT runs the R4000 in 32-bit
  mode, and all the processors that Windows NT supports run MIPS II
  code. Use `-march=mips3` only for code that you do not run on these
  processors in 32-bit mode.
- The default is `-mno-abicalls`. Windows NT does not use position
  independent code: the loader applies base relocations.
- The C++ ABI is the Itanium ABI of mingw-w64, the same as the other
  sysroots of this SDK.

lld links the programs. It writes the MIPS import thunks and the
base relocations that the Windows NT loader uses for MIPS
(`HIGHLOW`, `HIGHADJ` and `MIPS_JMPADDR`).

## The sysroot

`scripts/build-nt-risc-sysroot.sh` builds the sysroot with
`ARCH=mips`. mingw-w64 has no build for MIPS. Thus the script compiles
the C sources of mingw-w64-crt that are not for one processor, as the
ARM build of mingw-w64 does:

| Part | Contents |
| --- | --- |
| Headers | The headers of mingw-w64, with `_WIN32_WINNT` 0x0400. `scripts/fix-nt-risc-headers.sh` adds MIPS to `winnt.h` (from `include/retro/winnt-mips.h`), `setjmp.h`, `math.h`, `float.h`, `excpt.h` and `_mingw.h`. |
| Import libraries | One for each `.def` file of mingw-w64-crt's `lib-common`. The `.def.in` files go through the preprocessor with the macros of `risc/func-nt-risc.h`. The `@N` decorations are removed, because MIPS has no `__stdcall`. `llvm-dlltool -m r4000` makes the libraries. |
| `libmsvcrt.a` | The imports of msvcrt.dll, and the functions that mingw-w64 adds to them. |
| `libmingw32.a`, `libmingwex.a` | The mingw-w64 support functions, `risc/common/` (`sqrt` and `pow`) and `risc/mips/` (setjmp, longjmp, `sqrtf` and `sqrtl`). |
| Start-up objects | `crt1.o`, `crt2.o`, `dllcrt1.o`, `dllcrt2.o` and the others. |
| `libgcc.a` | The compiler-rt builtins for MIPS. |
| C++ libraries | `scripts/build-cxx.sh` adds `libc++.a`, `libc++abi.a` and `libunwind.a`, with the same target and `-march=mips2`. `libgcc_eh.a` and `libgcc_s.a` are copies of `libunwind.a`. |

### The msvcrt.dll functions

The msvcrt.dll of Windows NT 4.0 is the old msvcrt.dll, the same as
the i386 one of Windows NT 4.0. The 64-bit and ARM versions of Windows
have a newer msvcrt.dll, with more functions. Thus:

- The import library uses the i386 list of `msvcrt.def.in`
  (`F_I386` is on, `F_NON_I386` is off, and `__i386__` is defined).
  The functions that only x86 has (for example `_CIacos`) stay in the
  import library, but MIPS code does not refer to them.
- The functions that mingw-w64 adds come from the i386 list
  (`src_msvcrt32` in mingw-w64-crt's `Makefile.am`). These functions
  find a function in msvcrt.dll at run time, or do the work
  themselves when msvcrt.dll does not have it.
- The `long double` math functions come from the ARM list. On MIPS,
  `long double` is the same as `double`.

### C++

The C++ library is the libc++ of the x86 sysroots, built for MIPS. The
config file gives `-stdlib=libc++`. These items are different:

- Exceptions use DWARF unwind tables (`.eh_frame`) and the
  `__gxx_personality_v0` personality function, as on i686 MinGW.
  libunwind finds the `.eh_frame` section of the module from the PE
  header. The objects have no `.pdata` table yet.
- `thread_local` variables use emulated TLS (`__emutls_get_address`).
- The headers are for Windows NT 4.0 (`_WIN32_WINNT` 0x0400). Thus
  libc++ uses the code for Windows before 2000, as on the x86 sysroots
  for NT 4.0 (refer to [C++](cxx.md)).
- The libraries support C++26 (`-std=c++2c`) where libc++ does.

### Excluded sources

`risc/crt-exclude.txt` lists the files of mingw-w64-crt that the
script does not compile. These files have only x86 code (inline
assembly), or MIPS has a better replacement in `risc/mips/`.

## The headers

`include/retro/winnt-mips.h` has the MIPS part of `winnt.h`:

- `CONTEXT`, with the 32-bit and the 64-bit (extended) register
  layouts, and the `CONTEXT_*` flags.
- `NtCurrentTeb`, which reads the TEB pointer at `0x7ffff4a8`.
- `DbgRaiseAssertionFailure`.

`include/retro/winnt-risc.h` has the part that is the same for MIPS,
PowerPC and the Alpha: `RUNTIME_FUNCTION` (5 words for each function), the
`Interlocked*` functions, `YieldProcessor` and `MemoryBarrier`.

The layout of `CONTEXT` is the layout of the Windows NT 4.0 MIPS ABI.
