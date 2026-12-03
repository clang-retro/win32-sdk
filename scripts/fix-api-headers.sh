#!/bin/sh
# Correct declarations in mingw-w64's Windows API headers that disagree
# with the Windows SDK's, where code written against the SDK (WTL, for
# one) does not compile:
#   uxtheme.h   GetThemePartSize, GetThemeMargins and
#               DrawThemeParentBackground take a const RECT, and
#               GetThemeTextMetrics a TEXTMETRICW, as the SDK has them
#   commctrl.h  LM_GETIDEALSIZE, the SysLink message's name since Windows
#               Vista (LM_GETIDEALHEIGHT, its Windows XP name, stays)
#   wia_xp.h    (wia.h for Windows XP) does not define the structures
#               WIA_DITHER_PATTERN_DATA, WIA_PROPID_TO_NAME,
#               WIA_FORMAT_INFO and WIA_DEV_CAP, so wiadef.h and WIA
#               minidrivers (wiamindr.h) do not compile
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

f=$inc/wia_xp.h
if [ -f "$f" ] && ! grep -q 'fix-api-headers.sh: WIA structures' "$f"; then
  awk '/^#include <wiadef.h>$/ && !done {
    print "/* fix-api-headers.sh: WIA structures of the Windows XP SDK */"
    print "typedef struct _WIA_DITHER_PATTERN_DATA {"
    print "  LONG lSize;"
    print "  BSTR bstrPatternName;"
    print "  LONG lPatternWidth;"
    print "  LONG lPatternLength;"
    print "  LONG cbPattern;"
    print "  BYTE *pbPattern;"
    print "} WIA_DITHER_PATTERN_DATA, *PWIA_DITHER_PATTERN_DATA;"
    print "typedef struct _WIA_PROPID_TO_NAME {"
    print "  PROPID propid;"
    print "  LPOLESTR pszName;"
    print "} WIA_PROPID_TO_NAME, *PWIA_PROPID_TO_NAME;"
    print "typedef struct _WIA_FORMAT_INFO {"
    print "  GUID guidFormatID;"
    print "  LONG lTymed;"
    print "} WIA_FORMAT_INFO, *PWIA_FORMAT_INFO;"
    print "typedef struct _WIA_DEV_CAP {"
    print "  GUID guid;"
    print "  ULONG ulFlags;"
    print "  BSTR bstrName;"
    print "  BSTR bstrDescription;"
    print "  BSTR bstrIcon;"
    print "  BSTR bstrCommandline;"
    print "} WIA_DEV_CAP, *PWIA_DEV_CAP, WIA_EVENT_HANDLER, *PWIA_EVENT_HANDLER;"
    done = 1 }
    { print }' "$f" > "$f.new"
  mv "$f.new" "$f"
fi

# Declarations that the Win32 SDKs for NT 3.51 and NT 4.0 have and
# mingw-w64's headers do not (include/retro/*-ext.h, docs/completeness.md).
# Each <name>.h includes retro/<name>-ext.h at its end. The headers in
# include/ (and the .inl files) that mingw-w64 does not have are copied
# as they are.
src=$(cd "$(dirname "$0")/.." && pwd)/include
if [ -d "$src" ]; then
  mkdir -p "$inc/retro"
  cp "$src"/retro/*.h "$inc/retro/"
  for f in "$src"/*.h "$src"/*.inl; do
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
  # The same for the DDK headers in include/ddk of the sysroot:
  # retro/ddk/<name>-ext.h goes at the end of ddk/<name>.h. The DDK
  # headers that mingw-w64 does not have are in kernel/include
  # (fix-ddk-headers.sh copies them).
  if [ -d "$inc/ddk" ]; then
    mkdir -p "$inc/retro/ddk"
    cp "$src"/retro/ddk/*.h "$inc/retro/ddk/"
    for ext in "$src"/retro/ddk/*-ext.h; do
      name=$(basename "$ext" -ext.h)
      f=$inc/ddk/$name.h
      if [ -f "$f" ] && ! grep -q "retro/ddk/$name-ext.h" "$f"; then
        printf '\n#include <retro/ddk/%s-ext.h>\n' "$name" >> "$f"
      fi
    done
  fi
fi
