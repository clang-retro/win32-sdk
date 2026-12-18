# Repository layout

The repository has these files and directories:

```
build-sysroot.sh                 builds one of the package's sysroots (below)
scripts/build-win9x.sh           mingw-w64 sysroot for 9x, NT 3.x/4.0, 2000/XP
scripts/build-unicows.sh         adds libunicows to it
scripts/build-cxx.sh             adds libc++, libc++abi and libunwind (9x to XP, NT on PowerPC)
scripts/build-libstdcxx.sh       adds libstdc++, GCC's C++ library (optional)
scripts/libstdcxx/               its GCC patch and thread functions
scripts/build-modern-sysroot.sh  sysroot for Vista and later, with libc++
scripts/build-nt-risc-sysroot.sh sysroot for NT on MIPS and PowerPC
scripts/fix-nt-risc-headers.sh   adds MIPS or PowerPC to the mingw-w64 headers of
                                 that sysroot (also SuperH, for the Windows CE
                                 sysroots of wince-sdk)
scripts/mkvars.awk               reads the source lists of mingw-w64-crt's Makefile.am
risc/                            its files: the .def macros (func-nt-risc.h), the
                                 excluded CRT sources, sqrt and pow for all the
                                 processors (risc/common/), and setjmp and math
                                 code for each processor (risc/<ARCH>/)
scripts/fix-ddk-headers.sh       fixes mingw-w64's DDK headers in a sysroot
scripts/fix-api-headers.sh       corrects API header declarations to match the SDK,
                                 and adds the headers and declarations of include/
scripts/add-imports.sh           adds the imports of defs/lib32/ (or DEFS) to the
                                 import libraries of a 32-bit sysroot
defs/lib32/                      the user-mode imports of the 1995-96 kits and of
                                 the XP DDK that mingw-w64 does not have (.def files)
defs/ddk32/                      the kernel-mode imports of the XP DDK that
                                 mingw-w64 does not have (.def files, for drivers)
include/                         the headers of the 1995-96 kits and of the XP
                                 DDK that mingw-w64 does not have
include/retro/                   the declarations that mingw-w64's headers do not
                                 have (<name>-ext.h, for <name>.h)
include/retro/ddk/               the same for the DDK headers (for ddk/<name>.h)
include/retro/winnt-mips.h       the MIPS part of winnt.h (CONTEXT, TEB, ...)
include/retro/winnt-ppc.h        the PowerPC part of winnt.h (CONTEXT, TEB, ...)
include/retro/winnt-alpha.h      the Alpha part of winnt.h (CONTEXT, TEB, ...)
include/retro/winnt-sh.h         the SuperH part of winnt.h for Windows CE (CONTEXT)
include/retro/winnt-risc.h       the part of winnt.h for MIPS, PowerPC, Alpha and SuperH
kernel/include/                  the DDK headers that mingw-w64 does not have
scripts/build-idl.sh             adds the .idl files and stdole2.tlb (below)
idl/stdole2.idl                  the OLE Automation type library's source
tools/midl.c                     midl, a MIDL-compatible front end for widl
cfg/                             --config files for the toolchain package
                                 (*-ddk.cfg for kernel-mode drivers)
tools/check-imports.py           checks a program's or driver's imports for a
                                 Windows version
tools/es40-test.py               runs the C tests in Windows NT on the es40
                                 Alpha emulator (local only)
tools/fatimg.py                  makes a FAT16 disk image (for es40-test.py)
tools/kernel-versions.txt        which NT kernel has each function, for it
tools/gen-kernel-versions.py     makes kernel-versions.txt from the DDKs
tools/completeness.py            measures the sysroots against a Microsoft kit
tools/kit-defs.py                writes the imports of a kit that a sysroot does
                                 not have
tools/import-ms-sdk.py           sysroots from your own copies of Microsoft's kits
tools/ms_oldlib.py               its fixes for the libraries of 1993-96 kits
tools/ms-intrin-shim.h           its fix for the Server 2003 DDK's winnt.h
tools/msvcrt-versions.txt        which msvcrt.dll has each function
tools/gen-msvcrt-versions.py     makes msvcrt-versions.txt
tests/                           the tests, run in Wine
tests/ddk/                       the test driver and its tests
```
