# Windows on ARM

Two sysroots make programs for Windows on ARM processors:

| Sysroot | Processor | Windows | Config files |
| --- | --- | --- | --- |
| `win-arm64` | ARM64 (AArch64), ARM64EC and ARM64X | Windows 10 and 11 on ARM | `win10-arm64`, `win11-arm64ec`, `win11-arm64x` |
| `win-armv7` | 32-bit ARM (ARMv7, Thumb-2) | Windows RT 8.0 and 8.1, Windows 10 IoT Core and Mobile, and Windows 10 and 11 on ARM64 before Windows 11 24H2 | `win8-arm`, `win81-arm`, `win10-arm` |

```sh
clang --config=win10-arm64.cfg -O2 hello.c -o hello.exe
clang --config=win11-arm64ec.cfg -O2 hello.c -o hello.exe
clang++ --config=win11-arm64x.cfg -O2 -shared lib.cpp -o lib.dll
clang++ --config=win81-arm.cfg -O2 hello.cpp -o hello.exe
```

## ARM64EC and ARM64X

Windows 11 on ARM runs x64 programs in an emulator. ARM64EC and ARM64X
let ARM64 code and x64 code operate in the same process:

| Config file | Code in the file | Use it for |
| --- | --- | --- |
| `win10-arm64` | ARM64 | Programs and DLLs for ARM64 processes. |
| `win11-arm64ec` | ARM64EC: ARM64 code that uses the x64 ABI | Programs that load x64 DLLs, such as plug-ins. DLLs that x64 programs load. Windows starts the program in an x64 process. |
| `win11-arm64x` | ARM64 code and ARM64EC code | DLLs that ARM64 processes and x64 processes both load. The loader uses the ARM64 code in an ARM64 process and the ARM64EC code in an x64 process. |

Windows 10 cannot run ARM64EC code. Use these two config files only for
Windows 11 on ARM.

The libraries in `win-arm64` are ARM64X libraries. Each object in them
has ARM64 code and ARM64EC code, and lld uses the code for the machine
of the program. Thus the three config files use the same sysroot.

To make ARM64X objects or libraries of your own, compile with the
`win11-arm64x` config file. Then you can link each object into an
ARM64, ARM64EC or ARM64X file.

## Contents

Each sysroot has the same parts as `win-vista`:

* The mingw-w64 headers, C runtime start-up code and import libraries.
* The import library for the system `msvcrt.dll`. Windows RT and all
  Windows on ARM versions have this DLL.
* The compiler-rt builtins (`libgcc.a`).
* Static libc++, libc++abi and libunwind. C++ exceptions use the SEH
  unwind data of Windows on ARM.
* The COM support library (`libcomsupp.a`), and the IDL files and type
  libraries for `midl`.

The ARM sysroots do not have libstdc++, because GCC does not support
Windows on ARM. They do not have the extra Win32 SDK imports of
`defs/lib32`, because these are for 32-bit x86 only.

## Build the sysroots

The clang in `BIN` must have the ARM and AArch64 back ends
(`LLVM_TARGETS_TO_BUILD` must include `ARM;AArch64`). dos-sdk's
`packaging/build-llvm.sh` includes them.

```sh
BIN=~/llvm/build/bin LLVM_SRC=~/llvm MINGW_SRC=~/mingw-w64 \
  sh build-sysroot.sh win-arm64 ~/sysroots/win-arm64
BIN=~/llvm/build/bin LLVM_SRC=~/llvm MINGW_SRC=~/mingw-w64 \
  sh build-sysroot.sh win-armv7 ~/sysroots/win-armv7
```

`scripts/build-modern-sysroot.sh` does the work, with `ARCH=aarch64` and
`WINNT=0x0A00`, or `ARCH=armv7` and `WINNT=0x0602`. For `aarch64`, the
script builds the mingw-w64 CRT with `--enable-arm64x`. It builds the
compiler-rt builtins, libunwind, libc++abi and libc++ two times, for
`aarch64-w64-windows-gnu` and for `arm64ec-w64-windows-gnu`. Then it
merges each pair of static libraries into one ARM64X library.

## The Windows version

The version in the triple sets the subsystem and OS versions in the PE
header. Windows does not load a program that asks for a newer version.

| Config file | Triple | Subsystem version |
| --- | --- | --- |
| `win8-arm` | `armv7-pc-windows6.2-gnu` | 6.02 |
| `win81-arm` | `armv7-pc-windows6.3-gnu` | 6.03 |
| `win10-arm` | `armv7-pc-windows10.0-gnu` | 10.00 |
| `win10-arm64` | `aarch64-pc-windows10.0-gnu` | 10.00 |
| `win11-arm64ec` | `arm64ec-pc-windows10.0-gnu` | 10.00 |
| `win11-arm64x` | `aarch64-pc-windows10.0-gnu` and `-marm64x` | 10.00 |

## Limits

* Windows RT runs only desktop programs that Microsoft signed. To run
  your program, the device must be unlocked first.
* Windows 11 24H2 and later cannot run 32-bit ARM programs. Use
  `win10-arm64` for these versions.
* Wine for ARM64 Linux runs ARM64EC code only when Wine itself is built
  for ARM64EC. An ARM64X program runs as ARM64 code in Wine for ARM64.
* `check-imports.py` does not check ARM programs. Each ARM version of
  Windows has an `msvcrt.dll` from Windows 8 or later, which has all of
  the functions in the import library.
* There are no kernel-mode driver config files for ARM.

## Tests

dos-sdk's smoke test builds a C program and C++ programs (exceptions and
threads) with each ARM config file, and makes sure that each program is
an ARM64, ARM64EC, ARM64X or ARMNT PE file. When you set `WINE_ARM64` and
`WINE_ARM` to a command that runs Wine for ARM64 or 32-bit ARM Linux, the
smoke test also runs the programs. `WINE_ARM64` runs the ARM64 and ARM64X
programs. Set `WINE_ARM64EC` to a Wine that is built for ARM64EC to run
the ARM64EC programs. For example, use the `wine64` and `wine32` packages of
an ARM Linux distribution in a chroot, with `qemu-user` and `binfmt_misc`
on an x86 machine:

* For ARM64, set `QEMU_CPU=cortex-a76`. On a processor with pointer
  authentication (the `max` model), Wine 9 cannot unwind its own
  functions, and C++ exceptions fail.
* For 32-bit ARM, set `QEMU_CPU=max`. With older processor models, some
  Wine functions stop with an illegal instruction.
