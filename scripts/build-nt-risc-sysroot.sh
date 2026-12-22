#!/bin/sh
# Build a mingw-w64 sysroot for Windows NT 3.1 to 4.0 on a RISC processor:
# headers, CRT start-up code and import libraries, libmingw32, libmingwex,
# libmsvcrt (msvcrt.dll) and the compiler-rt builtins. mingw-w64 has no
# build for these processors, so this script compiles the C sources of
# mingw-w64-crt that are not for one processor, as the ARM build does.
#
#   LLVM_SRC, MINGW_SRC, BIN, SYSROOT, WORK as for build-win9x.sh
#   ARCH    mips (Windows NT 3.1 to 4.0 on the MIPS R4000 and R4400) or
#           ppc (Windows NT 3.51 and 4.0 on the PowerPC 601 and later) or
#           alpha (Windows NT 3.1 to 4.0 on the Alpha AXP 21064 and later).
#           BIN must have clang with the back end of the processor.
#
# The script then adds libc++, libc++abi and libunwind
# with build-cxx.sh (see docs/mips.md, docs/ppc.md and docs/alpha.md).
#
# The files of mingw-w64-crt that have only x86 or ARM code, and the
# files that need them, are not in the libraries (see docs/mips.md and
# docs/ppc.md and docs/alpha.md).
#
# Part of clang-retro win32-sdk.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
set -e
: "${LLVM_SRC:?}" "${MINGW_SRC:?}" "${BIN:?}" "${SYSROOT:?}" "${ARCH:?set ARCH}"
here=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$PWD/build-nt-risc-$ARCH}
mkdir -p "$WORK" "$SYSROOT/lib"
WORK=$(cd "$WORK" && pwd) SYSROOT=$(cd "$SYSROOT" && pwd)
case $ARCH in
mips)
  TARGET=mipsel-w64-windows-gnu MACHINE=r4000 rtarch=mips
  CPUFLAGS="-march=mips2" cxx=yes
  ;;
ppc)
  TARGET=powerpcle-w64-windows-gnu MACHINE=ppc rtarch=powerpcle
  CPUFLAGS="-mcpu=601" cxx=yes
  ;;
alpha)
  # The 21064 (EV4): no byte and word instructions (BWX).
  TARGET=alpha-w64-windows-gnu MACHINE=alpha rtarch=alpha
  CPUFLAGS="-mcpu=ev4" cxx=yes
  ;;
*) echo "build-nt-risc-sysroot.sh: unknown ARCH $ARCH" >&2; exit 1 ;;
esac
crt=$MINGW_SRC/mingw-w64-crt
CC="$BIN/clang --target=$TARGET $CPUFLAGS --sysroot=$SYSROOT"
# The flags of mingw-w64-crt's Makefile.am (COMMON_CFLAGS).
CRTFLAGS="-O2 -std=gnu99 -fno-builtin -D_CRTBLD -D_WIN32_WINNT=0x0f00
 -D__MSVCRT_VERSION__=0x600 -D__USE_MINGW_ANSI_STDIO=0 -I$crt/include
 -Wno-everything"

# Headers: mingw-w64's (the same for each processor), the corrections of
# fix-api-headers.sh, then the processor.
mkdir -p "$WORK/headers"
(cd "$WORK/headers" &&
  "$MINGW_SRC/mingw-w64-headers/configure" --host=i686-w64-mingw32 \
    --prefix="$SYSROOT" --with-default-win32-winnt=0x0400 \
    --with-default-msvcrt=msvcrt >/dev/null && make install >/dev/null)
SYSROOT=$SYSROOT sh "$here/fix-api-headers.sh"
SYSROOT=$SYSROOT ARCH=$ARCH sh "$here/fix-nt-risc-headers.sh"

# Print the source files of the Makefile.am variable NAME that have no
# processor-specific code: C files only, not in x86, arm or arm64
# directories, and not in the list of exceptions.
sources() { # NAME
  awk -v want="$1" -f "$here/mkvars.awk" "$crt/Makefile.am" |
    grep '\.c$' | grep -v -e '/x86/' -e '/arm/' -e '/arm64/' -e '^cfguard/' |
    grep -v -x -F -f "$here/../risc/crt-exclude.txt"
}

# Compile the sources of a Makefile.am variable into the library LIB.
build_lib() { # LIB EXTRA-FLAGS VARIABLE...
  lib=$1 flags=$2
  shift 2
  dir=$WORK/obj/${lib%.a}
  rm -rf "$dir"
  mkdir -p "$dir"
  for var in "$@"; do
    for f in $(sources "$var"); do
      o=$dir/$(echo "$f" | tr / _).o
      [ -f "$o" ] && continue
      (cd "$crt" && $CC $CRTFLAGS $flags -c "$f" -o "$o")
    done
  done
  rm -f "$SYSROOT/lib/$lib"
  "$BIN/llvm-ar" rcs "$SYSROOT/lib/$lib" "$dir"/*.o
}

# Import libraries: every .def of lib-common. The .def.in files go
# through the preprocessor first, with the function macros of
# risc/func-nt-risc.h in place of def-include/func.def.in.
mkdir -p "$WORK/defs"
for def in "$crt"/lib-common/*.def "$crt"/lib-common/*.def.in; do
  name=${def##*/}
  name=${name%.in}
  name=${name%.def}
  # The msvcrt.dll of Windows NT 4.0 is the old one: use the i386 view
  # of msvcrt.def.in (its aliases and the functions that are emulated).
  oldcrt=
  [ "$name" = msvcrt ] && oldcrt=-D__i386__
  case $def in
  *.in)
    $CC -E -P -x c -Wp,-w $oldcrt -include "$here/../risc/func-nt-risc.h" \
      -I"$crt/def-include" "$def" >"$WORK/defs/$name.def"
    ;;
  *) cp "$def" "$WORK/defs/$name.def" ;;
  esac
  # Parts that other .def files include have no LIBRARY line.
  grep -qi '^ *LIBRARY' "$WORK/defs/$name.def" || continue
  # The i386 list renames _XcptFilter, _beginthread and _beginthreadex
  # to __msvcrt_NAME, because mingw-w64 has replacements for them that
  # handle the SSE exceptions of x86 (misc/i386_*.c, x86 only). Import the
  # functions of msvcrt.dll with their own names.
  [ "$name" = msvcrt ] && sed -i -E \
    's/^__msvcrt_(XcptFilter|beginthread|beginthreadex) == (_[A-Za-z]+)( |\r?$)/\2\3/' \
    "$WORK/defs/$name.def"
  # No @N decorations: the RISC processors have no __stdcall.
  sed -i -E 's/^([^ ;]+)@[0-9]+( |\r?$)/\1\2/' "$WORK/defs/$name.def"
  "$BIN/llvm-dlltool" -m $MACHINE -d "$WORK/defs/$name.def" \
    -l "$SYSROOT/lib/lib$name.a"
done

# The C runtime: msvcrt.dll's import library with the functions that
# mingw-w64 adds to it, libmingw32, libmingwex and the start-up
# objects. The msvcrt.dll of Windows NT 4.0 has the functions of the
# old i386 msvcrt.dll, so the additions come from the i386 list
# (src_msvcrt32) and the long double math from the ARM list.
build_lib libmsvcrt-extra.a "-D__LIBMSVCRT__ -D__LIBMSVCRT_OS__" \
  src_msvcrt_common src_msvcrt_common_add_arm32 src_msvcrt32
# All import members have the same name (msvcrt.dll), so do not
# extract them: append the archive whole with the L modifier.
"$BIN/llvm-ar" qsL "$SYSROOT/lib/libmsvcrt.a" "$SYSROOT/lib/libmsvcrt-extra.a"
rm -f "$SYSROOT/lib/libmsvcrt-extra.a"
cp "$SYSROOT/lib/libmsvcrt.a" "$SYSROOT/lib/libmsvcrt-os.a"
build_lib libmingw32.a "" src_libmingw32
build_lib libmingwex.a "" src_libmingwex src_libmingwexarm32
# The functions of all the RISC processors (risc/common: sqrt), and the
# processor's own functions (setjmp, longjmp and the math functions that
# mingw-w64 has only in assembly).
for f in "$here/../risc/common"/*.c "$here/../risc/$ARCH"/*.c \
  "$here/../risc/$ARCH"/*.S; do
  [ -f "$f" ] || continue
  d=${f%/*}
  o=$WORK/obj/libmingwex/risc_${d##*/}_${f##*/}.o
  $CC -O2 -fno-math-errno -c "$f" -o "$o"
  "$BIN/llvm-ar" rs "$SYSROOT/lib/libmingwex.a" "$o"
done
"$BIN/llvm-ar" rcs "$SYSROOT/lib/libmoldname.a"
for o in crt1:crtexe crt2:crtexe crt1u:ucrtexe crt2u:ucrtexe \
  dllcrt1:crtdll dllcrt2:crtdll txtmode:txtmode binmode:binmode \
  CRT_glob:CRT_glob CRT_noglob:CRT_noglob; do
  (cd "$crt" && $CC $CRTFLAGS -c "crt/${o#*:}.c" -o "$SYSROOT/lib/${o%%:*}.o")
done

# compiler-rt builtins (libgcc.a), and empty crtbegin.o, crtend.o,
# libgcc_eh.a and libgcc_s.a (for -shared) for the clang driver. There
# is no unwinder yet.
cmake -G Ninja -S "$LLVM_SRC/compiler-rt/lib/builtins" -B "$WORK/builtins" \
  -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_ASM_COMPILER="$BIN/clang" \
  -DCMAKE_C_COMPILER_TARGET=$TARGET -DCMAKE_ASM_COMPILER_TARGET=$TARGET \
  -DCMAKE_C_FLAGS="$CPUFLAGS --sysroot=$SYSROOT" \
  -DCMAKE_ASM_FLAGS="$CPUFLAGS --sysroot=$SYSROOT" \
  -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" \
  -DCMAKE_NM="$BIN/llvm-nm" -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
  -DCOMPILER_RT_DEFAULT_TARGET_ONLY=ON -DCOMPILER_RT_OS_DIR=windows >/dev/null
ninja -C "$WORK/builtins" >/dev/null
builtins=$(find "$WORK/builtins/lib" -name 'libclang_rt.builtins*.a' | head -n 1)
cp "$builtins" "$SYSROOT/lib/libgcc.a"
cp "$builtins" "$SYSROOT/lib/libclang_rt.builtins-$rtarch.a"
"$BIN/llvm-ar" rc "$SYSROOT/lib/libgcc_eh.a"
"$BIN/llvm-ar" rc "$SYSROOT/lib/libgcc_s.a"
: > "$WORK/empty.c"
$CC -c "$WORK/empty.c" -o "$SYSROOT/lib/crtbegin.o"
$CC -c "$WORK/empty.c" -o "$SYSROOT/lib/crtend.o"
echo "Windows NT ($ARCH, msvcrt) sysroot installed in $SYSROOT"

# The C++ library, with the same target and CPU options as the C library.
if [ -n "$cxx" ]; then
  WORK=$WORK/cxx TARGET=$TARGET CPUFLAGS=$CPUFLAGS SYSROOT=$SYSROOT \
    sh "$here/build-cxx.sh"
fi
