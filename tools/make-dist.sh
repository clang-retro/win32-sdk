#!/bin/sh
# Make the redistributable Win32 SDK archive from an assembled clang-retro
# package (dos-sdk's packaging/assemble.sh):
#
#   tools/make-dist.sh PACKAGE OUTPUT.tar.xz
#
# The archive unpacks over a clang-retro package (or next to its bin/):
#   bin/<target>.cfg                the --config files of the Windows targets
#   sysroots/<name>/                the mingw-w64 sysroots and the
#                                   picolibc one, each with share/licenses/
#   share/clang-retro/                check-imports.py, check-loadcfg.py,
#                                   msvcrt-versions.txt,
#                                   kernel-versions.txt,
#                                   wdm9x-exports.txt,
#                                   scsiport9x-exports.txt, vxd-link.py,
#                                   mapsym.py, drvsign.py,
#                                   vxd-check.py, build-modern-sysroot.sh,
#                                   loadcfg-cookie.S
#                                   (and except3.S, its libntseh.a),
#                                   README
#   share/clang-retro/ddk/            the test driver and its client
#   share/clang-retro/ddk-include/    the DDK headers mingw-w64 lacks, for
#                                   fix-ddk-headers.sh
#   share/clang-retro/vxd/            the test VxD and its client
#   share/licenses/win32-sdk/       the licences (see NOTICE.md)
# Sysroots made by tools/import-ms-sdk.py from Microsoft's kits are left
# out, as they cannot be passed on.
set -e
pkg=${1:?usage: make-dist.sh PACKAGE OUTPUT.tar.xz} out=${2:?}
here=$(cd "$(dirname "$0")/.." && pwd)
names="win9x-msvcrt win9x-crtdll win2k-xp win-vista win-vista-x64"
stage=$(mktemp -d)
trap 'rm -rf "$stage"' EXIT
d=$stage/win32-sdk
mkdir -p "$d/bin" "$d/sysroots" "$d/share/clang-retro/docs" \
  "$d/share/licenses/win32-sdk"
for f in "$here"/cfg/*.cfg; do cp "$f" "$d/bin/"; done
for n in $names; do
  [ -d "$pkg/sysroots/$n" ] || { echo "no sysroot $n in $pkg" >&2; exit 1; }
  cp -R "$pkg/sysroots/$n" "$d/sysroots/"
done
# Packages made before it have no picolibc sysroot.
if [ -d "$pkg/sysroots/win32-picolibc" ]; then
  cp -R "$pkg/sysroots/win32-picolibc" "$d/sysroots/"
  cp "$pkg/sysroots/win32-picolibc/share/licenses/picolibc-COPYING" \
    "$d/share/licenses/win32-sdk/"
else
  rm -f "$d/bin/win32-picolibc.cfg" "$d/bin/nt31-picolibc.cfg"
fi
# Packages made before it have no 64-bit XP sysroot.
if [ -d "$pkg/sysroots/winxp-x64" ]; then
  cp -R "$pkg/sysroots/winxp-x64" "$d/sysroots/"
else
  rm -f "$d/bin/winxp-x64.cfg"
fi
# Packages made before them have no Windows on ARM sysroots.
if [ -d "$pkg/sysroots/win-arm64" ]; then
  cp -R "$pkg/sysroots/win-arm64" "$d/sysroots/"
else
  rm -f "$d/bin/win10-arm64.cfg"
fi
if [ -d "$pkg/sysroots/win-armv7" ]; then
  cp -R "$pkg/sysroots/win-armv7" "$d/sysroots/"
else
  rm -f "$d/bin/win8-arm.cfg" "$d/bin/win81-arm.cfg" "$d/bin/win10-arm.cfg"
fi
if [ -d "$pkg/sysroots/win-mips" ]; then
  cp -R "$pkg/sysroots/win-mips" "$d/sysroots/"
else
  rm -f "$d/bin/nt4-mips.cfg"
fi
if [ -d "$pkg/sysroots/win-ppc" ]; then
  cp -R "$pkg/sysroots/win-ppc" "$d/sysroots/"
else
  rm -f "$d/bin/nt4-ppc.cfg"
fi
# Nor, before they, the emulated TLS libraries.
if [ ! -d "$pkg/sysroots/win32-picolibc/lib/emutls" ]; then
  rm -f "$d/bin/win32-picolibc-emutls.cfg" "$d/bin/nt31-picolibc-emutls.cfg"
fi
cp "$here/tools/check-imports.py" "$here/tools/check-loadcfg.py" \
  "$here/tools/msvcrt-versions.txt" \
  "$here/tools/kernel-versions.txt" "$here/tools/wdm9x-exports.txt" \
  "$here/tools/scsiport9x-exports.txt" "$here/tools/mapsym.py" \
  "$here/scripts/build-modern-sysroot.sh" \
  "$here/scripts/fix-ddk-headers.sh" "$here/scripts/loadcfg-cookie.S" \
  "$here/kernel/except3.S" \
  "$here/tools/vxd-link.py" "$here/tools/drvsign.py" \
  "$here/tools/vxd-check.py" "$d/share/clang-retro/"
cp -R "$here/tests/ddk" "$d/share/clang-retro/ddk"
cp -R "$here/kernel/include" "$d/share/clang-retro/ddk-include"
cp -R "$here/vxd" "$d/share/clang-retro/vxd"
cp "$here/README.md" "$d/share/clang-retro/docs/win32-README.md"
cp "$here/LICENSE" "$d/share/licenses/win32-sdk/LICENSE"
cp "$here/NOTICE.md" "$d/share/licenses/win32-sdk/NOTICE.md"
cp "$here/kernel/include/LICENSE-docs-code.txt" \
  "$d/share/licenses/win32-sdk/microsoft-docs-code-LICENSE.txt"
# The licences that every sysroot carries (build-sysroot.sh), once more at
# the top, where they are easy to find.
s=$d/sysroots/win-vista/share/licenses
[ -d "$s" ] || { echo "$s is missing: sysroots too old" >&2; exit 1; }
cp -R "$s"/. "$d/share/licenses/win32-sdk/"
mkdir -p "$(dirname "$out")"
out=$(cd "$(dirname "$out")" && pwd)/$(basename "$out")
tar -C "$d" -cf - . | xz -T0 -9 >"$out"
echo "$out: $(du -h "$out" | cut -f1)"
