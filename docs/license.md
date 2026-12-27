# License

Copyright (C) clang-retro contributors.

The clang-retro Win32 SDK is free software under the Apache License v2.0
with LLVM Exceptions (`Apache-2.0 WITH LLVM-exception`), the license of
the LLVM Project. The full text is in [LICENSE](../LICENSE). If you
compile a program with the SDK and parts of the SDK go into the program,
the LLVM exception lets you distribute the program without the notices
that sections 4(a), 4(b) and 4(d) of the license ask for.

Some files come from other projects and keep their own licenses: the
headers in `kernel/include` that come from ReactOS (public domain),
and `srb.h` in `miniport/include`, which comes from mingw-w64 (public
domain). [NOTICE.md](../NOTICE.md) tells which file has which licence.

The sysroots it builds also hold mingw-w64, LLVM, picolibc and
libunicows, each under its own license; [NOTICE.md](../NOTICE.md) lists
them.

The files in `scripts/libstdcxx/` go into GCC's libstdc++ when
`scripts/build-libstdcxx.sh` builds it. Thus they keep the license of
libstdc++, the GNU General Public License, version 3, with the GCC
Runtime Library Exception: `gcc-15.2.0.patch` changes GCC, and
`gthr-win32-compat.c` replaces GCC's thread functions. The exception
lets you distribute programs that link libstdc++ under any license.

Each contributor keeps the copyright in their own work and contributes
it under the same license; refer to [CONTRIBUTING.md](../CONTRIBUTING.md).
