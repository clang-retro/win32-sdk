# Windows NT on the Alpha

The `win-alpha` sysroot makes programs for Windows NT 3.1 to 4.0 on the
DEC Alpha AXP processors (21064 and later). The programs use the
msvcrt.dll of Windows NT 4.0.

```sh
clang --config=nt4-alpha.cfg -O2 hello.c -o hello.exe
clang++ --config=nt4-alpha.cfg -std=c++2c -O2 hello.cpp -o hello.exe
```

## Status

- C programs and DLLs compile and link.
- The objects have a `.pdata` function table for the system unwinder.
- C++ programs compile and link with libc++, libc++abi and libunwind
  (refer to [C++](#c)).
- The programs are not tested on an Alpha computer yet. To test the
  programs on the es40 emulator with your own Windows media, refer to
  [Testing on the es40 Alpha emulator](es40.md).
- The compiler support is new. It is in the llvm repository of
  clang-retro (`alpha.md`, `alpha-codegen.md`, `alpha-clang.md` and
  `alpha-lld.md`).

## The compiler

The `nt4-alpha.cfg` config file uses the `alpha-pc-windows4.0-gnu`
target:

- The registers are 64 bits. Pointers, `int` and `long` are 32 bits.
  A pointer in a register is sign-extended to 64 bits.
- This is 32-bit Windows: `_WIN32` and `_ALPHA_` are defined, but
  `_WIN64` is not defined.
- The default processor is the 21064 (`-mcpu=ev4`). It has no byte and
  word load and store instructions (BWX), and no square root
  instruction. Use `-mcpu=ev56` or later only for code that you do not
  run on the 21064 and the 21164.
- The C++ ABI is the Itanium ABI of mingw-w64, the same as the other
  sysroots of this SDK.

lld links the programs. It writes the Alpha import thunks, the `HIGHLOW`
and `HIGHADJ` base relocations, and the sorted `.pdata` table. The
section alignment is 8 KB, the page size of the Alpha.

## The sysroot

`scripts/build-nt-risc-sysroot.sh` builds the sysroot with
`ARCH=alpha`. The script is the same for MIPS, PowerPC and the Alpha.
Refer to [Windows NT on MIPS](mips.md) for the parts of the sysroot and
for the msvcrt.dll functions. These items are different for the Alpha:

| Part | Contents |
| --- | --- |
| Headers | `scripts/fix-nt-risc-headers.sh` adds the Alpha (`__alpha__`) to the mingw-w64 headers, and includes `include/retro/winnt-alpha.h` in `winnt.h`. |
| Import libraries | `llvm-dlltool -m alpha` makes the libraries. |
| `libmingwex.a` | `risc/common/` (`sqrt` and `pow`) and `risc/alpha/` (setjmp, longjmp, `sqrtf` and `sqrtl`). |
| `libgcc.a` | The compiler-rt builtins for `alpha`. |
| C++ libraries | `scripts/build-cxx.sh` adds `libc++.a`, `libc++abi.a` and `libunwind.a` for `-mcpu=ev4`. `libgcc_eh.a` and `libgcc_s.a` are copies of `libunwind.a`. |

### C++

The C++ library is the libc++ of the other sysroots, built for the
Alpha. The config file gives `-stdlib=libc++`. These items are
different:

- Exceptions use DWARF unwind tables (`.eh_frame`) and the
  `__gxx_personality_v0` personality function, as on MIPS. A landing
  pad gets the exception pointer in `a0` and the selector in `a1`.
  libunwind keeps all registers as 64-bit values.
- The headers are for Windows NT 4.0. Thus libc++ uses the code for
  Windows before 2000, as on MIPS.
- The libraries support C++26 (`-std=c++2c`) where libc++ does.
- The C++ programs are not tested on an Alpha yet, for the same reason
  as the C programs.

### setjmp and longjmp

`jmp_buf` has 24 doubles. `__mingw_setjmp` keeps `s0` to `s5`, `fp`,
`ra`, `gp` and `sp`, then `f2` to `f9`. `__mingw_longjmp` restores them.

### sqrt

The 21064 has no square root instruction. Thus `sqrtf` and `sqrtl` call
`sqrt` of msvcrt.dll, as on the PowerPC 601 (`risc/alpha/math.c`
includes `risc/ppc/math.c`).

## The headers

`include/retro/winnt-alpha.h` has the Alpha part of `winnt.h`:

- `CONTEXT`: the 64-bit floating-point registers, the 64-bit integer
  registers, `Fpcr`, `SoftFpcr`, `Fir`, `Psr` and `ContextFlags`. The
  `CONTEXT_*` flags (`CONTEXT_ALPHA` is 0x20000).
- `NtCurrentTeb`, which uses the PAL call `rdteb` (`call_pal 0xab`).
  This call puts the TEB address in `v0`.
- `DbgRaiseAssertionFailure` and `__debugbreak`, which use the
  breakpoint PAL call `bpt` (`call_pal 0x80`).

`include/retro/winnt-risc.h` has the part that is the same for all the
RISC processors. On the Alpha, `MemoryBarrier` is the `mb` instruction.
