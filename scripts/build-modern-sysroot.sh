#!/bin/sh
# Build a mingw-w64 sysroot for Windows Vista and later, for the 64-bit
# Windows XP and Server 2003, or for Windows on ARM: headers, CRT and import
# libraries, compiler-rt builtins, and static libc++, libc++abi and
# libunwind.
#
#   LLVM_SRC, MINGW_SRC, BIN, SYSROOT, WORK as for build-win9x.sh
#   ARCH    i686 (default), x86_64, aarch64 (ARM64: Windows 10 and 11 on
#           ARM) or armv7 (32-bit ARM, Thumb-2: Windows RT 8.0 and 8.1, and
#           the ARM32 programs of Windows 10 and Windows 11 before 24H2).
#           BIN must have clang with the ARM or AArch64 back end.
#           The aarch64 libraries are ARM64X libraries: each object has
#           ARM64 code and ARM64EC code, and lld uses the code for the
#           machine of the program. Thus the sysroot also makes ARM64EC
#           and ARM64X programs for Windows 11 on ARM.
#   CRT     msvcrt (default; every Vista and later has it) or ucrt
#   WINNT   default _WIN32_WINNT (default 0x0600, Vista). 0x0502 makes the
#           sysroot for x64 XP and Server 2003: libc++ and the builtins then
#           use the code for Windows without Vista's SRW locks, condition
#           variables and InitOnce functions (clang-retro/llvm).
#
# The C++ libraries use native TLS for Vista and later. Below 0x0600 they
# use emulated TLS, like the programs that clang makes for those versions
# (see ../README.md).
set -e
: "${LLVM_SRC:?}" "${MINGW_SRC:?}" "${BIN:?}" "${SYSROOT:?}"
ARCH=${ARCH:-i686} CRT=${CRT:-msvcrt} WINNT=${WINNT:-0x0600}
WORK=${WORK:-$PWD/build-modern-$ARCH}
mkdir -p "$WORK" "$SYSROOT"
WORK=$(cd "$WORK" && pwd) SYSROOT=$(cd "$SYSROOT" && pwd)
TARGET=$ARCH-w64-windows-gnu
hybrid=
case $ARCH in
  i686) libs="--enable-lib32 --disable-lib64 --disable-libarm32 --disable-libarm64" rtarch=i386 ;;
  x86_64) libs="--disable-lib32 --enable-lib64 --disable-libarm32 --disable-libarm64" rtarch=x86_64 ;;
  aarch64) libs="--disable-lib32 --disable-lib64 --disable-libarm32 --enable-libarm64 --enable-arm64x"
    rtarch=aarch64 hybrid=arm64ec-w64-windows-gnu ;;
  armv7) libs="--disable-lib32 --disable-lib64 --enable-libarm32 --disable-libarm64" rtarch=arm ;;
  *) echo "unknown ARCH $ARCH" >&2; exit 1 ;;
esac
CC="$BIN/clang --target=$TARGET --sysroot=$SYSROOT -fuse-ld=lld"
TOOLS="AR=$BIN/llvm-ar RANLIB=$BIN/llvm-ranlib DLLTOOL=$BIN/llvm-dlltool NM=$BIN/llvm-nm"

mkdir -p "$WORK/headers"
(cd "$WORK/headers" &&
  "$MINGW_SRC/mingw-w64-headers/configure" --host=$ARCH-w64-mingw32 \
    --prefix="$SYSROOT" --with-default-win32-winnt=$WINNT \
    --with-default-msvcrt=$CRT >/dev/null && make install >/dev/null)
# mingw-w64's DDK headers, for the *-ddk.cfg drivers (next to this script;
# a copy of the script on its own skips it).
fix=$(dirname "$0")/fix-ddk-headers.sh
if [ -f "$fix" ]; then sh "$fix" "$SYSROOT"; fi
mkdir -p "$WORK/crt"
(cd "$WORK/crt" &&
  env CC="$CC" CFLAGS="-O2" $TOOLS "$MINGW_SRC/mingw-w64-crt/configure" \
    --host=$ARCH-w64-mingw32 --prefix="$SYSROOT" $libs \
    --with-default-msvcrt=$CRT >/dev/null &&
  make -j"$(nproc)" >/dev/null && make install >/dev/null)

# Replace the load config of libmingwex.a with loadcfg-cookie.S (next to
# this script), which has a security cookie. Without the cookie, Windows
# 8.1 and later do not start programs made for 8.1 and later. An ARM64X
# library gets the ARM64 and the ARM64EC objects.
cookie=$(dirname "$0")/loadcfg-cookie.S
[ -f "$cookie" ] || { echo "$cookie is missing" >&2; exit 1; }
lib=$SYSROOT/lib/libmingwex.a
"$BIN/llvm-ar" d "$lib" $("$BIN/llvm-ar" t "$lib" | grep 'loadcfg\.o$')
mkdir -p "$WORK/loadcfg/ec"
$CC -I"$MINGW_SRC/mingw-w64-crt/crt" -c "$cookie" -o "$WORK/loadcfg/loadcfg-cookie.o"
objs=loadcfg-cookie.o
if [ -n "$hybrid" ]; then
  $CC --target=$hybrid -I"$MINGW_SRC/mingw-w64-crt/crt" -c "$cookie" \
    -o "$WORK/loadcfg/ec/loadcfg-cookie.o"
  objs="$objs ec/loadcfg-cookie.o"
fi
(cd "$WORK/loadcfg" && "$BIN/llvm-ar" q "$lib" $objs && "$BIN/llvm-ar" s "$lib")

# Merge the static libraries IN... into the library OUT. Each object goes
# in OUT once for each library, also when two objects have the same name.
# An ARM64X library thus has the ARM64 and the ARM64EC objects, and
# llvm-ar writes the ARM64EC symbols in their own symbol table.
merge_ar() { # OUT IN...
  out=$1; shift
  rm -rf "$WORK/merge" "$out.tmp"
  n=0
  for lib in "$@"; do
    n=$((n + 1))
    mkdir -p "$WORK/merge/$n"
    (cd "$WORK/merge/$n" && "$BIN/llvm-ar" x "$lib")
  done
  "$BIN/llvm-ar" qc --format=coff "$out.tmp" $(cd "$WORK/merge" && find . -type f | sort | sed "s|^\.|$WORK/merge|")
  "$BIN/llvm-ar" s "$out.tmp"
  mv "$out.tmp" "$out"
  rm -rf "$WORK/merge"
}

# Build the compiler-rt builtins for the target T in the directory DIR, and
# print the path of the library.
build_builtins() { # T DIR
  cmake -G Ninja -S "$LLVM_SRC/compiler-rt/lib/builtins" -B "$2" \
    -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_ASM_COMPILER="$BIN/clang" \
    -DCMAKE_CXX_COMPILER="$BIN/clang++" -DCMAKE_CXX_COMPILER_TARGET=$1 \
    -DCMAKE_C_COMPILER_TARGET=$1 -DCMAKE_ASM_COMPILER_TARGET=$1 \
    -DCMAKE_C_FLAGS="--sysroot=$SYSROOT" -DCMAKE_ASM_FLAGS="--sysroot=$SYSROOT" \
    -DCMAKE_CXX_FLAGS="--sysroot=$SYSROOT" \
    -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" -DCMAKE_NM="$BIN/llvm-nm" \
    -DCMAKE_TRY_COMPILE_TARGET_TYPE=STATIC_LIBRARY \
    -DCOMPILER_RT_DEFAULT_TARGET_ONLY=ON -DCOMPILER_RT_OS_DIR=windows >/dev/null
  ninja -C "$2" >/dev/null
  find "$2/lib" -name 'libclang_rt.builtins*.a' | head -n 1
}

builtins=$(build_builtins $TARGET "$WORK/builtins")
if [ -n "$hybrid" ]; then
  merge_ar "$WORK/builtins-arm64x.a" "$builtins" \
    "$(build_builtins $hybrid "$WORK/builtins-ec")"
  builtins=$WORK/builtins-arm64x.a
fi
cp "$builtins" "$SYSROOT/lib/libgcc.a"
cp "$builtins" "$SYSROOT/lib/libclang_rt.builtins-$rtarch.a"
"$BIN/llvm-ar" rc "$SYSROOT/lib/libgcc_eh.a"
: > "$WORK/empty.c"
x=${hybrid:+-marm64x}
$CC $x -c "$WORK/empty.c" -o "$SYSROOT/lib/crtbegin.o"
$CC $x -c "$WORK/empty.c" -o "$SYSROOT/lib/crtend.o"
# libntseh.a: _except_handler3, for the __try blocks of the 32-bit
# *-ddk.cfg drivers (except3.S, next to this script in a package and in
# ../kernel in win32-sdk; a copy of the script on its own skips it).
seh=$(dirname "$0")/except3.S
[ -f "$seh" ] || seh=$(dirname "$0")/../kernel/except3.S
if [ -f "$seh" ] && [ "$ARCH" = i686 ]; then
  $CC -c "$seh" -o "$WORK/except3.o"
  rm -f "$SYSROOT/lib/libntseh.a"
  "$BIN/llvm-ar" rc "$SYSROOT/lib/libntseh.a" "$WORK/except3.o"
fi

# Build libunwind, libc++abi and libc++ for the target T in the directory
# DIR, and install them in PREFIX.
build_cxx() { # T DIR PREFIX
  cmake -G Ninja -S "$LLVM_SRC/runtimes" -B "$2" \
    -DLLVM_ENABLE_RUNTIMES="libunwind;libcxxabi;libcxx" \
    -DCMAKE_SYSTEM_NAME=Windows -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX="$3" \
    -DCMAKE_C_COMPILER="$BIN/clang" -DCMAKE_CXX_COMPILER="$BIN/clang++" \
    -DCMAKE_ASM_COMPILER="$BIN/clang" \
    -DCMAKE_C_COMPILER_TARGET=$1 -DCMAKE_CXX_COMPILER_TARGET=$1 \
    -DCMAKE_ASM_COMPILER_TARGET=$1 \
    -DCMAKE_C_FLAGS="$FLAGS" -DCMAKE_CXX_FLAGS="$FLAGS -fsized-deallocation" \
    -DCMAKE_ASM_FLAGS="$FLAGS" \
    -DCMAKE_C_COMPILER_WORKS=TRUE -DCMAKE_CXX_COMPILER_WORKS=TRUE \
    -DCMAKE_AR="$BIN/llvm-ar" -DCMAKE_RANLIB="$BIN/llvm-ranlib" -DCMAKE_NM="$BIN/llvm-nm" \
    -DLIBUNWIND_USE_COMPILER_RT=ON -DLIBUNWIND_ENABLE_SHARED=OFF \
    -DLIBCXXABI_USE_COMPILER_RT=ON -DLIBCXXABI_USE_LLVM_UNWINDER=ON \
    -DLIBCXXABI_ENABLE_SHARED=OFF -DLIBCXXABI_LIBDIR_SUFFIX="" \
    -DLIBCXX_USE_COMPILER_RT=ON -DLIBCXX_ENABLE_SHARED=OFF \
    -DLIBCXX_CXX_ABI=libcxxabi -DLIBCXX_ENABLE_STATIC_ABI_LIBRARY=ON \
    -DLIBCXX_HAS_WIN32_THREAD_API=ON -DLIBCXX_LIBDIR_SUFFIX="" \
    -DLIBCXX_INCLUDE_TESTS=OFF -DLIBCXX_INCLUDE_BENCHMARKS=OFF \
    -DLIBCXX_INSTALL_MODULES=OFF -DLIBCXX_ENABLE_ABI_LINKER_SCRIPT=OFF \
    >"$2.cmake.log"
  ninja -C "$2" >"$2.build.log"
  ninja -C "$2" install >/dev/null
}

FLAGS="--sysroot=$SYSROOT"
if [ $((WINNT)) -lt $((0x0600)) ]; then FLAGS="$FLAGS -femulated-tls"; fi
build_cxx $TARGET "$WORK/cxx" "$SYSROOT"
# ARM64X: the ARM64EC libraries go in the same files as the ARM64 ones. The
# headers are the same for the two.
if [ -n "$hybrid" ]; then
  build_cxx $hybrid "$WORK/cxx-ec" "$WORK/cxx-ec-install"
  for f in "$WORK"/cxx-ec-install/lib/*.a; do
    merge_ar "$SYSROOT/lib/${f##*/}" "$SYSROOT/lib/${f##*/}" "$f"
  done
fi
cp "$SYSROOT/lib/libunwind.a" "$SYSROOT/lib/libgcc_eh.a"
cp "$SYSROOT/lib/libunwind.a" "$SYSROOT/lib/libgcc_s.a"
echo "Windows ($ARCH${hybrid:+, ARM64X}, $CRT, $WINNT) sysroot installed in $SYSROOT"
