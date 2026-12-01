#!/bin/sh
# Correct declarations in mingw-w64's Windows API headers that disagree
# with the Windows SDK's, where code written against the SDK (WTL, for
# one) does not compile:
#   uxtheme.h   GetThemePartSize, GetThemeMargins and
#               DrawThemeParentBackground take a const RECT, and
#               GetThemeTextMetrics a TEXTMETRICW, as the SDK has them
#   commctrl.h  LM_GETIDEALSIZE, the SysLink message's name since Windows
#               Vista (LM_GETIDEALHEIGHT, its Windows XP name, stays)
# It also adds the declarations and headers of the Win32 SDKs that
# mingw-w64 does not have, from include/ (see the end of this script).
# Each change is made once; running the script again changes nothing.
#
#   SYSROOT  the sysroot whose include directory to correct
#
# Part of clang-retro win32-sdk.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
set -e
: "${SYSROOT:?set SYSROOT}"
inc=$SYSROOT/include

f=$inc/uxtheme.h
if [ -f "$f" ]; then
  sed -i \
    -e 's/^\(THEMEAPI GetThemePartSize(HTHEME hTheme,HDC hdc,int iPartId,int iStateId,\)RECT \*prc,/\1LPCRECT prc,/' \
    -e 's/^\(THEMEAPI GetThemeMargins(HTHEME hTheme,HDC hdc,int iPartId,int iStateId,int iPropId,\)RECT \*prc,/\1LPCRECT prc,/' \
    -e 's/^\(THEMEAPI DrawThemeParentBackground(HWND hwnd,HDC hdc,\)RECT \*prc);/\1const RECT *prc);/' \
    -e 's/^\(THEMEAPI GetThemeTextMetrics(HTHEME hTheme,HDC hdc,int iPartId,int iStateId,\)TEXTMETRIC \*ptm);/\1TEXTMETRICW *ptm);/' \
    "$f"
fi

f=$inc/commctrl.h
if [ -f "$f" ] && ! grep -q 'define LM_GETIDEALSIZE' "$f"; then
  sed -i 's/^#define LM_GETIDEALHEIGHT (WM_USER+0x301)$/&\
#define LM_GETIDEALSIZE LM_GETIDEALHEIGHT/' "$f"
fi

# Declarations that the Win32 SDKs for NT 3.51 and NT 4.0 have and
# mingw-w64's headers do not (include/retro/*-ext.h, docs/completeness.md).
# Each <name>.h includes retro/<name>-ext.h at its end. The headers in
# include/ that mingw-w64 does not have are copied as they are.
src=$(cd "$(dirname "$0")/.." && pwd)/include
if [ -d "$src" ]; then
  mkdir -p "$inc/retro"
  cp "$src"/retro/*.h "$inc/retro/"
  for f in "$src"/*.h; do
    [ -f "$f" ] || continue
    [ -f "$inc/$(basename "$f")" ] || cp "$f" "$inc/"
  done
  for ext in "$src"/retro/*-ext.h; do
    name=$(basename "$ext" -ext.h)
    f=$inc/$name.h
    if [ -f "$f" ] && ! grep -q "retro/$name-ext.h" "$f"; then
      printf '\n#include <retro/%s-ext.h>\n' "$name" >> "$f"
    fi
  done
fi
