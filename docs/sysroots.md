# The package's sysroots

```sh
BIN=~/llvm/build/bin LLVM_SRC=~/llvm MINGW_SRC=~/mingw-w64 \
LIBUNICOWS_SRC=~/libunicows-1.1.2 PICOLIBC_SRC=~/picolibc \
sh build-sysroot.sh NAME OUTPUT
```

| NAME | For | Config files |
| --- | --- | --- |
| `win9x-msvcrt` | 95/98/ME and NT 4.0 (msvcrt.dll), with libunicows and libc++ | `nt4`, `win95`, `win98`, `winme` |
| `win9x-crtdll` | NT 3.x, Win32s and 95 without msvcrt.dll (crtdll.dll), with libc++ | `win32s`, `nt31`, `nt35`, `nt351`, `win95-crtdll` |
| `win2k-xp` | 2000 and XP, with libc++, libc++abi and libunwind | `win2000`, `winxp` |
| `win32-picolibc` | 95/98/ME, NT 3.1 and later, with picolibc as the C library (no C runtime DLL) and libc++ | `win32-picolibc`, `nt31-picolibc` |
| `win-vista` | Vista to 11, 32-bit, with libc++ | `vista`, `win7`, `win8`, `win81`, `win10` |
| `win-vista-x64` | the same, 64-bit | `vista-x64`, `win7-x64`, ... |
| `winxp-x64` | XP x64 and Server 2003 x64, with libc++, libc++abi and libunwind | `winxp-x64` |
| `win-arm64` | Windows 10 and 11 on ARM (ARM64), and Windows 11 on ARM (ARM64EC and ARM64X), with libc++ ([Windows on ARM](arm.md)) | `win10-arm64`, `win11-arm64ec`, `win11-arm64x` |
| `win-armv7` | Windows RT and Windows 10 32-bit ARM (ARMv7), with libc++ ([Windows on ARM](arm.md)) | `win8-arm`, `win81-arm`, `win10-arm` |
| `win-mips` | NT 3.1 to 4.0 on MIPS (msvcrt.dll), C only ([Windows NT on MIPS](mips.md)) | `nt4-mips` |
| `win-ppc` | NT 4.0 on PowerPC (msvcrt.dll), with libc++ ([Windows NT on PowerPC](ppc.md)) | `nt4-ppc` |
| `win-alpha` | NT 3.1 to 4.0 on the Alpha (msvcrt.dll), C only ([Windows NT on the Alpha](alpha.md)) | `nt4-alpha` |

dos-sdk's toolchain workflow checks out this repository at `main` (or the
`win32_sdk_ref` it is given), builds these sysroots with
`build-sysroot.sh` and puts them and `cfg/` in the package, whose smoke
test builds a program for each Windows version, checks it with
`check-imports.py` and runs it in Wine.

## libstdc++

With `GCC_SRC` set to an unpacked GCC 15.2.0 release, `build-sysroot.sh`
also adds GCC's C++ library, libstdc++, to every sysroot except
`win32-picolibc` (`scripts/build-libstdcxx.sh`). clang compiles it.
libc++ stays the default; add `-stdlib=libstdc++` to use libstdc++, with
threads from Windows 95 and NT 3.1:

```sh
clang++ --config=win98.cfg -stdlib=libstdc++ -O2 hello.cpp -o hello.exe
```

[docs/libstdcxx.md](libstdcxx.md) tells how it is built, what it
changes for old Windows, its limits, and how to connect code to Visual
C++ (the MSVC ABI).
