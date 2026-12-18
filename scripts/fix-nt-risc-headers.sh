#!/bin/sh
# Add a RISC processor of Windows NT 3.1 to 4.0 (or of Windows CE on
# SuperH) to mingw-w64's headers.
# mingw-w64 has only the x86 and ARM processors. This script adds the
# processor to the conditions that select processor-specific code, and
# includes the processor part of winnt.h from include/retro.
# Each change is made once; running the script again changes nothing.
#
#   SYSROOT  the sysroot whose include directory to change
#   ARCH     mips (Windows NT on the MIPS R4000 and R4400), ppc
#            (Windows NT on the PowerPC 601 and later), alpha
#            (Windows NT on the Alpha AXP) or sh (Windows CE on the SH-3
#            and the SH-4)
#
# Part of clang-retro win32-sdk.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
set -e
: "${SYSROOT:?set SYSROOT}" "${ARCH:?set ARCH}"
inc=$SYSROOT/include
here=$(cd "$(dirname "$0")" && pwd)
# For each processor: the predefined macro, the expression that gives
# the TEB address, the breakpoint instruction and the jmp_buf length (in
# doubles).
case $ARCH in
mips)
  cpu=__mips__ jblen=16 brk="break 0"
  teb="*(struct _TEB *volatile *)MIPS_PCR_TEB_ADDRESS"
  ;;
ppc)
  # r13 has the TEB address. twi 31,0,0x16 is the breakpoint of NT.
  cpu=__powerpc__ jblen=32 brk="twi 31,0,0x16"
  teb="__retro_ppc_teb()"
  ;;
alpha)
  # The PAL call rdteb gives the TEB address. bpt (call_pal 0x80) is the
  # breakpoint.
  cpu=__alpha__ jblen=24 brk="call_pal 0x80"
  teb="__retro_alpha_teb()"
  ;;
sh)
  # Windows CE has no TEB that programs can read.
  cpu=__sh__ jblen=16 brk="trapa #1"
  teb="__retro_sh_teb()"
  ;;
*) echo "fix-nt-risc-headers.sh: unknown ARCH $ARCH" >&2; exit 1 ;;
esac
mark="/* clang-retro: $ARCH */"

# The processor part of winnt.h, and the part that is the same for all
# the RISC processors.
mkdir -p "$inc/retro"
cp "$here/../include/retro/winnt-$ARCH.h" "$here/../include/retro/winnt-risc.h" \
  "$inc/retro/"

f=$inc/winnt.h
if ! grep -qF "$mark" "$f"; then
  # PROBE_ALIGNMENT, DECLSPEC_IMPORT and the cache line size as on ARM.
  sed -i \
    -e "s@^#elif defined (__ia64__) || defined (__arm__) || defined(__aarch64__)\$@& || defined($cpu)@" \
    -e "s@^\(#if (defined (__i386__) || defined (__ia64__) || defined (__x86_64__) || defined (__arm__) || defined(__aarch64__)\)) \&\& !defined (__WIDL__)\$@\1 || defined($cpu)) \&\& !defined (__WIDL__)@" \
    -e "s@^#elif defined(__aarch64__) || defined(__arm__)\$@& || defined($cpu)@" \
    "$f"
  # The context, before the ARM part. The function table entry type and
  # NtCurrentTeb, before their ARM forms.
  awk -v cpu="$cpu" -v arch="$ARCH" -v mark="$mark" -v teb="$teb" '
    /^#ifdef _ARM_$/ && !ctx {
      print mark
      print "#if defined(" cpu ") && !defined(RC_INVOKED)"
      print "#include <retro/winnt-" arch ".h>"
      print "#endif"
      ctx = 1
    }
    /^#elif defined \(__arm__\)$/ { held = $0; next }
    held != "" {
      if ($0 ~ /typedef IMAGE_ARM_RUNTIME_FUNCTION_ENTRY IMAGE_RUNTIME_FUNCTION_ENTRY;/) {
        print "#elif defined (" cpu ")"
        print "    typedef IMAGE_ALPHA_RUNTIME_FUNCTION_ENTRY IMAGE_RUNTIME_FUNCTION_ENTRY;"
        print "    typedef PIMAGE_ALPHA_RUNTIME_FUNCTION_ENTRY PIMAGE_RUNTIME_FUNCTION_ENTRY;"
      } else if ($0 ~ /FORCEINLINE struct _TEB \*NtCurrentTeb/) {
        print "#elif defined (" cpu ")"
        print "    FORCEINLINE struct _TEB *NtCurrentTeb(VOID)"
        print "    {"
        print "        return " teb ";"
        print "    }"
        print "    FORCEINLINE PVOID GetCurrentFiber(VOID)"
        print "    {"
        print "        return (PVOID)(((PNT_TIB)NtCurrentTeb())->FiberData);"
        print "    }"
      }
      print held
      held = ""
    }
    { print }
  ' "$f" > "$f.tmp"
  mv "$f.tmp" "$f"
fi

# The C forms of the compiler intrinsics (popcount, interlocked functions,
# bit scans), as on ARM.
f=$inc/psdk_inc/intrin-impl.h
if ! grep -qF "$mark" "$f"; then
  sed -i "s@^#if defined(__x86_64__) || defined(_AMD64_) || defined(__i386__) || defined(_X86_) || defined(__arm__) || defined(_ARM_) || defined(__aarch64__) || defined(_ARM64_)\$@$mark\\
& || defined($cpu)@" "$f"
fi

# math.h, float.h and excpt.h: as on ARM (long double is double, and no
# x87 instructions).
for h in math.h float.h excpt.h; do
  f=$inc/$h
  if ! grep -qF "$mark" "$f"; then
    sed -i -e "1i $mark" \
      -e "/^#\(el\)\{0,1\}if [^!&]*defined *(__arm__)[^!&]*\$/ s/\$/ || defined($cpu)/" "$f"
  fi
done

# setjmp.h: the jmp_buf of the processor, and setjmp and longjmp of
# the mingw-w64 runtime (__mingw_setjmp and __mingw_longjmp), as on ARM.
f=$inc/setjmp.h
if ! grep -qF "$mark" "$f"; then
  awk -v cpu="$cpu" -v mark="$mark" -v jblen="$jblen" '
    { lines[++n] = $0 }
    END {
      for (i = 1; i <= n; i++) {
        l = lines[i]
        # The jmp_buf of the processor goes before the last #else, whose
        # _JBLEN is 1.
        if (l == "#else" && lines[i + 2] == "#define _JBLEN 1") {
          print mark
          print "#elif defined(" cpu ")"
          print ""
          print "#define _JBLEN " jblen
          print "#define _JBTYPE double"
          print ""
        }
        if (l == "#if defined(__arm__) || defined(__aarch64__)" ||
            l == "#  if defined(__arm__) || defined(__aarch64__)")
          l = l " || defined(" cpu ")"
        sub(/\(defined\(__arm__\) \|\| defined\(__aarch64__\)\)$/,
            "(defined(__arm__) || defined(__aarch64__) || defined(" cpu "))", l)
        print l
      }
    }
  ' "$f" > "$f.tmp"
  mv "$f.tmp" "$f"
fi

# _alloca_s: an 8-byte marker, as on the other 32-bit processors.
f=$inc/malloc.h
if [ -f "$f" ] && ! grep -qF "$mark" "$f"; then
  sed -i "s@^#if defined(_ARM_) || (defined(_X86_) \&\& !defined(__x86_64))\$@$mark\\
#if defined(_ARM_) || defined($cpu) || (defined(_X86_) \&\& !defined(__x86_64))@" "$f"
fi

# __debugbreak and __fastfail: the breakpoint instruction of the
# processor (STATUS_BREAKPOINT).
f=$inc/_mingw.h
if ! grep -qF "$mark" "$f"; then
  awk -v cpu="$cpu" -v mark="$mark" -v brk="$brk" '
    # __debugbreak and __fastfail: the break instruction.
    /__asm__ __volatile__\("udf #0xfe"\);/ ||
    /__asm__ __volatile__\("udf #0xfb"::"r"\(__r0\)\);/ {
      print
      print mark
      print "#elif defined(" cpu ")"
      print "  __asm__ __volatile__(\"" brk "\");"
      next
    }
    { print }
  ' "$f" > "$f.tmp"
  mv "$f.tmp" "$f"
fi
