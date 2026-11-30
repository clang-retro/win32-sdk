# Redistributing the SDK

The sysroots hold no Microsoft files and can be passed on freely: see
`NOTICE.md` for what each part is and its licence. `build-sysroot.sh`
puts the licences in each sysroot's `share/licenses/`. Programs built
with them should come with mingw-w64's runtime notice
(`share/licenses/mingw-w64/COPYING.MinGW-w64-runtime.txt`), as with any
mingw-w64 build.

```sh
sh tools/make-dist.sh ~/clang-retro-linux-x86_64 win32-sdk.tar.xz
```

makes the SDK on its own from an unpacked clang-retro package: the five
sysroots, their config files, the checkers and the licences, laid out to
unpack over a clang-retro package. dos-sdk's toolchain workflow makes it
with every package. Sysroots imported from Microsoft's own kits
(`tools/import-ms-sdk.py`, below) are never put in it.

## Notice

<!-- include NOTICE.md -->
