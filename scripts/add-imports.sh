#!/bin/sh
# Add the imports of defs/lib32/*.def to the import libraries of a 32-bit
# sysroot. These are exports of Windows 95 and NT that mingw-w64's import
# libraries do not have: the flat thunk functions of kernel32.dll, the
# functions that shell32.dll and comctl32.dll export by ordinal, and others
# (docs/completeness.md).
#
# For each .def file, the script makes an import library with
# llvm-dlltool, removes its import descriptor members and appends its
# import members to lib<name>.a, with the DLL name that lib<name>.a
# already uses. An import that lib<name>.a already has is not added again,
# so running the script again changes nothing. If lib<name>.a does not
# exist, the script makes it from the .def file, with the DLL name of the
# LIBRARY line.
#
#   SYSROOT  the sysroot whose lib directory to change
#   DEFS     directory of the .def files (default: defs/lib32; defs/ddk32
#            has the imports of the kernel-mode modules, for drivers)
#   BIN      directory with llvm-dlltool, llvm-ar, llvm-ranlib, llvm-nm
#            (default: from PATH)
#   WORK     build directory (default: ./build-add-imports)
#
# Part of clang-retro win32-sdk.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
set -e
: "${SYSROOT:?set SYSROOT}"
here=$(cd "$(dirname "$0")" && pwd)
defs=${DEFS:-$here/../defs/lib32}
tool() { if [ -n "${BIN:-}" ]; then echo "$BIN/$1"; else echo "$1"; fi; }
DLLTOOL=$(tool llvm-dlltool) AR=$(tool llvm-ar) RANLIB=$(tool llvm-ranlib)
NM=$(tool llvm-nm)
WORK=${WORK:-$PWD/build-add-imports}
mkdir -p "$WORK"

for def in "$defs"/*.def; do
  base=$(basename "$def" .def)
  lib=$SYSROOT/lib/lib$base.a
  if [ ! -f "$lib" ]; then
    "$DLLTOOL" -m i386 -k -d "$def" -l "$lib"
    echo "lib$base.a: made with $(grep -cv '^\(;\|LIBRARY\|EXPORTS\|$\)' "$def") imports"
    continue
  fi
  # The DLL name, as the members of the library spell it.
  dll=$("$AR" t "$lib" | head -n 1)
  # The C names that the library already imports.
  "$NM" "$lib" 2>/dev/null | sed -n -e 's/^.* [A-Z] __imp_\(?.*\)$/\1/p' \
    -e 's/^.* [A-Z] __imp__\{0,1\}\([^?@ ][^@ ]*\).*$/\1/p' |
    sort -u > "$WORK/$base.have"
  # Keep the EXPORTS lines whose C name the library does not have.
  awk -v dll="$dll" 'NR == FNR { have[$1] = 1; next }
    /^LIBRARY/ { print "LIBRARY \"" dll "\""; next }
    /^;/ || /^EXPORTS/ || NF == 0 { print; next }
    { n = $1; if (n !~ /^\?/) sub(/@[0-9]+$/, "", n); if (!(n in have)) print }' \
    "$WORK/$base.have" "$def" > "$WORK/$base.def"
  if ! grep -qv '^\(;\|LIBRARY\|EXPORTS\|$\)' "$WORK/$base.def"; then
    continue
  fi
  rm -f "$WORK/$base.a"
  "$DLLTOOL" -m i386 -k -d "$WORK/$base.def" -l "$WORK/$base.a"
  # The first three members are the import descriptor, the null import
  # descriptor and the null thunk, which lib<name>.a already has.
  for i in 1 2 3; do "$AR" dN 1 "$WORK/$base.a" "$dll"; done
  "$AR" qL "$lib" "$WORK/$base.a"
  "$RANLIB" "$lib"
  echo "lib$base.a: added $(grep -cv '^\(;\|LIBRARY\|EXPORTS\|$\)' "$WORK/$base.def") imports"
done
