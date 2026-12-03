# What the Win32 SDK is made of

Every file in the Windows sysroots that this repository builds can be
passed on freely. None of them is taken from Microsoft's SDKs: the headers, the C
runtime start-up code and the import libraries are mingw-w64's, built
from source.

| Part | Where it is | From | Licence |
| --- | --- | --- | --- |
| Build scripts, config files, checkers | `bin/*.cfg`, `share/clang-retro/` | clang-retro/win32-sdk | Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`) |
| Windows API headers | `include/` | mingw-w64 | Mostly public domain (`mingw-w64/DISCLAIMER.PD`); a few files carry notices of their own: ZPL 2.1 or LGPL 2.1 (some DirectX headers taken from Wine), and `dxcapi.h`, which Microsoft published under the University of Illinois licence (`mingw-w64/COPYING`) |
| C runtime start-up and import libraries | `lib/crt*.o`, `lib/lib*.a` | mingw-w64 | ZPL 2.1 and public domain (`mingw-w64/COPYING.MinGW-w64-runtime.txt`) |
| IDL and ACF files | `include/*.idl`, `include/*.acf` | mingw-w64 | Mostly public domain (`mingw-w64/DISCLAIMER.PD`); some carry the LGPL 2.1 notices of Wine, which they came from |
| API headers and declarations that mingw-w64 lacks | `include/` (for example `nt_vdd.h`, `printoem.h`, `winbase.inl`) and `include/retro/` | clang-retro/win32-sdk (`include/`) | Written from Microsoft's published documentation. Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`) |
| Driver headers that mingw-w64 lacks | `share/clang-retro/ddk-include/`, copied to `include/ddk/` | clang-retro/win32-sdk (`kernel/include`) | `1394.h`, `dxmini.h`, `hidport.h`, `hdaudio.h`, `ksi.h`, `ipfirewall.h`, `sddef.h`, `ntddsd.h`, `sffprtcl.h`, `mf.h`, `i2cgpio.h`, `dmusprop.h` and the last part of `d3dnthal.h` are written from Microsoft's published documentation, and the documentation's code samples are MIT (`microsoft-docs-code-LICENSE.txt`). These thirteen headers are Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`). `ddrawint.h`, `dvp.h` and the first part of `d3dnthal.h` come from ReactOS and are public domain |
| SCSI miniport headers for Windows 9x | `include/miniport9x/` in the `win9x-msvcrt` sysroot | clang-retro/win32-sdk (`miniport/include`) | `srb.h` is mingw-w64's, changed, and public domain; `miniport.h` and `scsi.h` are Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`) and use mingw-w64's public domain headers |
| VxD headers, service list and stubs | `include/vxd.h`, `include/vxd/`, `include/vxdsvc.h` and `lib/libvxd.a` in the `win9x-msvcrt` sysroot | clang-retro/win32-sdk (`vxd/`, `tools/vxd-services.txt`, `tools/vxd-prototypes.txt`) | All of these are Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`), and so are the service and prototype lists. Each name is one that Microsoft's DDK documentation, Ralf Brown's Interrupt List or mingw-w64 has. Numbers and layouts that these do not give are interface facts. No text of a DDK header is used ([docs/vxd-sources.md](docs/vxd-sources.md)) |
| OLE Automation type libraries | `lib/stdole2.tlb`, `lib/stdole32.tlb` | clang-retro/win32-sdk (`idl/stdole2.idl`) | Apache-2.0 WITH LLVM-exception; a program's type library only refers to them by GUID, and Windows supplies its own copy at run time |
| COM support library | `lib/libcomsupp.a`, `lib/libcomsuppw.a` | clang-retro/win32-sdk (`comsupp/comsupp.cpp`) | Apache-2.0 WITH LLVM-exception (`win32-sdk-LICENSE`) |
| Compiler builtins, libc++, libc++abi, libunwind | `lib/libgcc.a`, `lib/libc++*.a`, `lib/libunwind.a`, `include/c++/` | LLVM | Apache 2.0 with LLVM exception (`LLVM-LICENSE.TXT`) |
| libstdc++ (when built with `GCC_SRC`) | `lib/gcc/mingw32/*/`, `include/c++/<version>/` | GCC 15.2.0, compiled by clang with `scripts/libstdcxx/` | GPL 3 with the GCC Runtime Library Exception (`libstdc++/COPYING3`, `libstdc++/COPYING.RUNTIME`) |
| libunicows (95/98/ME sysroot) | `lib/libunicows.a` | libunicows 1.1.2 | MIT (`libunicows-LICENSE.txt`) |
| C library (`win32-picolibc` sysroot) | `lib/libc.a`, `lib/libm.a`, its C headers in `include/` | picolibc | BSD-style licences (`picolibc-COPYING`) |

Passing the SDK on means keeping these notices with it (they are in
`share/licenses/`). Programs built with it link the mingw-w64 start-up
code, and mingw-w64 asks that a program shipped in binary form comes with
`mingw-w64/COPYING.MinGW-w64-runtime.txt` (the same is true of any
mingw-w64 build). The LLVM parts that programs link (builtins, libc++)
need no notice, thanks to the LLVM exception.

Programs that link libstdc++ need no notice either: the GCC Runtime
Library Exception lets clang-compiled programs have any licence. Passing
the sysroot on with libstdc++ in it means also offering its source: the
GCC 15.2.0 release and `scripts/libstdcxx/` of this repository.

Programs built with the `win32-picolibc` sysroot link picolibc instead of
the mingw-w64 start-up code. Its licences are BSD-style: a program shipped
in binary form should come with `picolibc-COPYING` (in its documentation,
for example).

The DLLs that programs call (`kernel32.dll`, `msvcrt.dll`, `crtdll.dll`,
`unicows.dll`, ...) are part of Windows and are not in the SDK.

`tools/import-ms-sdk.py` builds extra sysroots from copies
of Microsoft's own SDKs that the user already has. Those sysroots are for
the user's own use; they are never put in the SDK archives.
