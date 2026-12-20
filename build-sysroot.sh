#!/bin/sh
# Build one of the 32 and 64-bit Windows sysroots of the clang-retro toolchain
# package with the clang-retro tools in BIN.
#
#   build-sysroot.sh NAME OUTPUT
#
#   NAME            win9x-msvcrt    95/98/ME and NT 4.0 (msvcrt.dll), libunicows,
#                                   libc++, VxD support
#                   win9x-crtdll    NT 3.x, Win32s and bare 95 (crtdll.dll),
#                                   libc++
#                   win2k-xp        2000/XP with libc++, libc++abi, libunwind
#                   win32-picolibc  95/98/ME and NT 3.1 on with picolibc as the C
#                                   library (no C runtime DLL), libc++
#                   win-vista       Vista to 11, 32-bit, with libc++
#                   win-vista-x64   the same, 64-bit
#                   winxp-x64       XP x64 and Server 2003 x64, with libc++
#                   win-arm64       Windows 10 and 11 on ARM (ARM64), with
#                                   libc++
#                   win-armv7       Windows RT 8.0 and 8.1, and the 32-bit ARM
#                                   programs of Windows 10 (ARMv7, Thumb-2),
#                                   with libc++
#                   win-mips        NT 3.1 to 4.0 on MIPS (msvcrt.dll), with
#                                   libc++
#                   win-ppc         NT 3.51 and 4.0 on PowerPC (msvcrt.dll),
#                                   with libc++
#                   win-alpha       NT 3.1 to 4.0 on the Alpha AXP
#                                   (msvcrt.dll), C only
#   OUTPUT          the sysroot directory
#   BIN             directory with clang, llvm-ar and so on
#   LLVM_SRC        clang-retro/llvm checkout
#   MINGW_SRC       mingw-w64 checkout
#   LIBUNICOWS_SRC  unpacked libunicows-1.1.2-src.tar.gz (win9x-msvcrt)
#   PICOLIBC_SRC    clang-retro/picolibc checkout (win32-picolibc)
#   WORK            build directory (default: ./build-sysroot-NAME)
#   WIDL            a widl for the build machine (optional; otherwise one is
#                   built from MINGW_SRC with HOST_CC or cc)
#   GCC_SRC         unpacked GCC release (optional): adds GCC's C++ library,
#                   libstdc++, next to libc++ (scripts/build-libstdcxx.sh).
#                   Not for win32-picolibc, the NT RISC sysroots and the ARM
#                   sysroots.
set -e
name=${1:?usage: build-sysroot.sh NAME OUTPUT} out=${2:?}
: "${BIN:?set BIN}" "${LLVM_SRC:?set LLVM_SRC}" "${MINGW_SRC:?set MINGW_SRC}"
here=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$PWD/build-sysroot-$name}
mkdir -p "$out" "$WORK"
SYSROOT=$(cd "$out" && pwd) WORK=$(cd "$WORK" && pwd)
export BIN LLVM_SRC MINGW_SRC SYSROOT WORK
PATH=$BIN:$PATH
export PATH
case $name in
win9x-msvcrt)
  : "${LIBUNICOWS_SRC:?set LIBUNICOWS_SRC}"
  export LIBUNICOWS_SRC
  sh "$here/scripts/build-win9x.sh"
  WORK=$WORK/unicows sh "$here/scripts/build-unicows.sh"
  WORK=$WORK/vxd sh "$here/scripts/build-vxd.sh"
  WORK=$WORK/cxx CPU=i386 sh "$here/scripts/build-cxx.sh"
  ;;
win9x-crtdll)
  CRT=crtdll sh "$here/scripts/build-win9x.sh"
  WORK=$WORK/cxx CPU=i386 sh "$here/scripts/build-cxx.sh"
  ;;
win2k-xp)
  WINNT=0x0500 CPU=i586 sh "$here/scripts/build-win9x.sh"
  WORK=$WORK/cxx CPU=i586 sh "$here/scripts/build-cxx.sh"
  ;;
win32-picolibc)
  : "${PICOLIBC_SRC:?set PICOLIBC_SRC}"
  export PICOLIBC_SRC
  sh "$here/scripts/build-picolibc.sh"
  ;;
win-vista)
  ARCH=i686 sh "$here/scripts/build-modern-sysroot.sh"
  ;;
win-vista-x64)
  ARCH=x86_64 sh "$here/scripts/build-modern-sysroot.sh"
  ;;
winxp-x64)
  ARCH=x86_64 WINNT=0x0502 sh "$here/scripts/build-modern-sysroot.sh"
  ;;
win-arm64)
  ARCH=aarch64 WINNT=0x0A00 sh "$here/scripts/build-modern-sysroot.sh"
  ;;
win-armv7)
  ARCH=armv7 WINNT=0x0602 sh "$here/scripts/build-modern-sysroot.sh"
  ;;
win-mips)
  ARCH=mips sh "$here/scripts/build-nt-risc-sysroot.sh"
  ;;
win-ppc)
  ARCH=ppc sh "$here/scripts/build-nt-risc-sysroot.sh"
  ;;
win-alpha)
  ARCH=alpha sh "$here/scripts/build-nt-risc-sysroot.sh"
  ;;
*)
  echo "unknown sysroot $name" >&2; exit 1 ;;
esac
# GCC's C++ library, for -stdlib=libstdc++, when GCC_SRC is set. GCC does
# not support Windows on ARM, so the ARM sysroots have only libc++.
case $name in
win32-picolibc|win-arm64|win-armv7|win-mips|win-ppc|win-alpha) lsx= ;;
*) lsx=${GCC_SRC:-} ;;
esac
if [ -n "$lsx" ]; then
  case $name in
  win2k-xp) lsx_arch=i686 lsx_cpu=i586 ;;
  win-vista) lsx_arch=i686 lsx_cpu=i686 ;;
  win-vista-x64|winxp-x64) lsx_arch=x86_64 lsx_cpu= ;;
  *) lsx_arch=i686 lsx_cpu=i386 ;;
  esac
  WORK=$WORK/libstdcxx ARCH=$lsx_arch CPU=$lsx_cpu GCC_SRC=$GCC_SRC \
    sh "$here/scripts/build-libstdcxx.sh"
fi
# Declarations in the API headers corrected to match the Windows SDK's.
sh "$here/scripts/fix-api-headers.sh"
# The imports of the Win32 SDKs that mingw-w64's import libraries do not
# have (defs/lib32, 32-bit x86 sysroots only).
case $name in
win-vista-x64|winxp-x64|win-arm64|win-armv7|win-mips|win-ppc|win-alpha) ;;
*) WORK=$WORK/imports sh "$here/scripts/add-imports.sh" ;;
esac
# The imports of the kernel-mode modules of the XP DDK (ntoskrnl.exe,
# portcls.sys, storport.sys, ...) that mingw-w64 does not have, for the
# drivers of the 2000/XP and Vista config files (defs/ddk32).
case $name in
win2k-xp|win-vista)
  WORK=$WORK/ddk-imports DEFS="$here/defs/ddk32" \
    sh "$here/scripts/add-imports.sh" ;;
esac
# Visual C++'s COM support library, for comdef.h and #import. Not for
# win32-picolibc, whose C library lacks what comdef.h needs (sprintf_s,
# <new.h>), not for win-alpha, which has no C++ library yet, and not for
# win-mips, which is not tested with it yet.
case $name in
win2k-xp) cpu=i586 target=i686-w64-windows-gnu ;;
win-vista) cpu=i686 target=i686-w64-windows-gnu ;;
win-vista-x64|winxp-x64) cpu= target=x86_64-w64-windows-gnu ;;
win-arm64) cpu= target=aarch64-w64-windows-gnu ;;
win-armv7) cpu= target=armv7-w64-windows-gnu ;;
win-ppc) cpu= target=powerpcle-w64-windows-gnu ;;
*) cpu=i386 target=i686-w64-windows-gnu ;;
esac
case $name in
win32-picolibc|win-mips|win-alpha) comsupp= ;;
*) comsupp=1 ;;
esac
if [ -n "$comsupp" ]; then
  WORK=$WORK/comsupp CPU=$cpu TARGET=$target sh "$here/scripts/build-comsupp.sh"
fi
# IDL files and the stdole type libraries, for midl.
case $name in
win-vista-x64|winxp-x64|win-arm64) idl_env=win64 ;;
*) idl_env=win32 ;;
esac
WORK=$WORK/idl IDL_ENV=$idl_env sh "$here/scripts/build-idl.sh"
# The licences of what the sysroot holds, so that it can be passed on as it
# is: this SDK, mingw-w64 (headers, CRT, import libraries) and LLVM
# (compiler-rt builtins, libc++, libc++abi, libunwind).
lic=$SYSROOT/share/licenses
mkdir -p "$lic/mingw-w64"
cp "$here/LICENSE" "$lic/win32-sdk-LICENSE"
for f in COPYING COPYING.MinGW-w64 COPYING.MinGW-w64-runtime DISCLAIMER \
         DISCLAIMER.PD; do
  if [ -f "$MINGW_SRC/$f" ]; then cp "$MINGW_SRC/$f" "$lic/mingw-w64/"; fi
done
for f in COPYING.MinGW-w64/COPYING.MinGW-w64.txt \
         COPYING.MinGW-w64-runtime/COPYING.MinGW-w64-runtime.txt; do
  if [ -f "$MINGW_SRC/$f" ]; then cp "$MINGW_SRC/$f" "$lic/mingw-w64/"; fi
done
cp "$LLVM_SRC/llvm/LICENSE.TXT" "$lic/LLVM-LICENSE.TXT"
if [ -f "$SYSROOT/share/doc/libunicows/license.txt" ]; then
  cp "$SYSROOT/share/doc/libunicows/license.txt" "$lic/libunicows-LICENSE.txt"
fi
cp "$here/NOTICE.md" "$lic/README.md"
echo "sysroot $name built in $SYSROOT"
