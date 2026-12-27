# win32-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win32](https://clang-retro.github.io/assets/brand/badges/win32.svg)](https://clang-retro.github.io/win32-sdk/)

The 32-bit and 64-bit Windows SDK lets you make Windows programs with
clang from [clang-retro/llvm](https://github.com/clang-retro/llvm). The
programs operate on Win32s, Windows NT 3.1 to 4.0, Windows 95, 98 and
ME, Windows 2000 and XP, Windows Vista to 11, and Windows on ARM. The
SDK has the sysroots, a configuration file for each sysroot, support for
kernel-mode drivers, an import checker and tests.

Completeness: 100% ([how we measure it](docs/completeness.md))

## Get started

- [Install the compiler and the SDK](docs/install.md). One command
  installs them on Linux. A Docker image is also available.
- [Start a CMake project](docs/cmake.md).
- [Build the sysroots yourself](docs/sysroots.md).

## Documentation

- [Windows 95, 98, ME and NT 4.0](docs/win9x.md)
- [Windows on ARM](docs/arm.md)
- [Windows NT on MIPS](docs/mips.md), [PowerPC](docs/ppc.md) and [the Alpha](docs/alpha.md)
- [C++](docs/cxx.md)
- [Kernel-mode drivers](docs/drivers.md)
- [Checks and tests](docs/checks.md)
- [Repository layout](docs/layout.md)
- [Documentation site](https://clang-retro.github.io/win32-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) and
[docs/license.md](docs/license.md).
