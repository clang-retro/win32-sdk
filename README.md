# win32-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Win32](https://clang-retro.github.io/assets/brand/badges/win32.svg)](https://clang-retro.github.io/win32-sdk/)

Completeness: 100% ([how we measure it](docs/completeness.md))

The 32-bit and 64-bit Windows SDK builds mingw-w64 sysroots for clang
from [clang-retro/llvm](https://github.com/clang-retro/llvm). The
programs operate on Win32s, Windows NT 3.1 to 4.0, Windows 95, 98 and
ME, Windows 2000 and XP, Windows Vista to 11, and Windows on ARM (ARM64,
ARM64EC, ARM64X and 32-bit ARM). The SDK also has the
`--config` files for each sysroot, support for kernel-mode drivers, an
import checker and tests.
[clang-retro/dos-sdk](https://github.com/clang-retro/dos-sdk) makes the
toolchain packages with these sysroots.

## Quick start

Install the compiler and the 32-bit and 64-bit Windows sysroot with one command
(Linux x86_64):

```sh
curl -fsSL https://clang-retro.github.io/install.sh | sh -s -- win32
export PATH="$HOME/.local/opt/clang-retro/bin:$PATH"
clang --config=win95.cfg -Os hello.c -o hello.exe
```

Or use the Docker image (any host that runs Docker):

```sh
docker run --rm -v "$PWD:/src" ghcr.io/clang-retro/win32 clang --config=win95.cfg -Os hello.c -o hello.exe
```

Refer to [Installing](docs/install.md) for all of the options, and to
[Building](docs/sysroots.md) to build the sysroot yourself.

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=win95
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

- [Installing](docs/install.md)
- [The sysroots](docs/sysroots.md)
- [Windows 95, 98, ME and NT 4.0](docs/win9x.md)
- [Windows on ARM](docs/arm.md)
- [Windows NT on MIPS](docs/mips.md)
- [Windows NT on PowerPC](docs/ppc.md)
- [Windows NT on the Alpha](docs/alpha.md)
- [C++](docs/cxx.md)
- [Kernel-mode drivers](docs/drivers.md)
- [Checks and tests](docs/checks.md)
- [Completeness](docs/completeness.md)
- [Repository layout](docs/layout.md)
- [Documentation site](https://clang-retro.github.io/win32-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Refer to [LICENSE](LICENSE), [NOTICE.md](NOTICE.md) and
[docs/license.md](docs/license.md).
