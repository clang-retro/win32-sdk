# Windows on ARM

Two sysroots make programs for Windows on ARM processors:

| Sysroot | Processor | Windows | Config files |
| --- | --- | --- | --- |
| `win-arm64` | ARM64 (AArch64) | Windows 10 and 11 on ARM | `win10-arm64` |
| `win-armv7` | 32-bit ARM (ARMv7, Thumb-2) | Windows RT 8.0 and 8.1, Windows 10 IoT Core and Mobile, and Windows 10 and 11 on ARM64 before Windows 11 24H2 | `win8-arm`, `win81-arm`, `win10-arm` |

```sh
clang --config=win10-arm64.cfg -O2 hello.c -o hello.exe
clang++ --config=win81-arm.cfg -O2 hello.cpp -o hello.exe
```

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
`WINNT=0x0A00`, or `ARCH=armv7` and `WINNT=0x0602`.

## The Windows version

The version in the triple sets the subsystem and OS versions in the PE
header. Windows does not load a program that asks for a newer version.

| Config file | Triple | Subsystem version |
| --- | --- | --- |
| `win8-arm` | `armv7-pc-windows6.2-gnu` | 6.02 |
| `win81-arm` | `armv7-pc-windows6.3-gnu` | 6.03 |
| `win10-arm` | `armv7-pc-windows10.0-gnu` | 10.00 |
| `win10-arm64` | `aarch64-pc-windows10.0-gnu` | 10.00 |

## Limits

* Windows RT runs only desktop programs that Microsoft signed. To run
  your program, the device must be unlocked first.
* Windows 11 24H2 and later cannot run 32-bit ARM programs. Use
  `win10-arm64` for these versions.
* The config files do not make ARM64EC or ARM64X programs.
* `check-imports.py` does not check ARM programs. Each ARM version of
  Windows has an `msvcrt.dll` from Windows 8 or later, which has all of
  the functions in the import library.
* There are no kernel-mode driver config files for ARM.

## Tests

dos-sdk's smoke test builds a C program and C++ programs (exceptions and
threads) with each ARM config file, and makes sure that each program is
an ARM64 or ARMNT PE file. When you set `WINE_ARM64` and `WINE_ARM` to a
command that runs Wine for ARM64 or 32-bit ARM Linux, the smoke test also
runs the programs. For example, use the `wine64` and `wine32` packages of
an ARM Linux distribution in a chroot, with `qemu-user` and `binfmt_misc`
on an x86 machine:

* For ARM64, set `QEMU_CPU=cortex-a76`. On a processor with pointer
  authentication (the `max` model), Wine 9 cannot unwind its own
  functions, and C++ exceptions fail.
* For 32-bit ARM, set `QEMU_CPU=max`. With older processor models, some
  Wine functions stop with an illegal instruction.
