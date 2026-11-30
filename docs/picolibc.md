# picolibc instead of the system C runtime

The `win32-picolibc` sysroot, built by `scripts/build-picolibc.sh`, has
[picolibc](https://github.com/clang-retro/picolibc) (its `libos/win32`
layer) as the C library in place of `msvcrt.dll` and `crtdll.dll`, and
libc++ built on it. Programs link it statically and import only
`kernel32.dll` and the system DLLs they call themselves, so one program
runs on Windows 95, 98 and ME, Windows NT 3.1 and every later version
with nothing to install:

```sh
clang --config=win32-picolibc.cfg -O2 hello.c -o hello.exe
clang++ --config=win32-picolibc.cfg -O2 hello.cpp -o hello.exe
```

`win32-picolibc.cfg` is for Windows 95 and NT 4.0 and later.
`nt31-picolibc.cfg` marks programs for Windows NT 3.1 (subsystem version
3.10), which NT 3.x needs; they run on the later versions too, though 9x
and NT 4.0 then draw their windows in the Windows 3.x style.

What it adds over the system C runtime:

* C99 and C11 `printf` and `scanf` (`%zu`, `%lld`, `%a`, `long double`,
  positional arguments), `long double` math, `<uchar.h>`, a per-thread
  `errno`, and POSIX functions (`getline`, `asprintf`,
  `strndup`, `<dirent.h>`, `clock_gettime`, `nanosleep`, ...).
* For C++: the locale, `wchar_t` and `long double` functions libc++
  expects, so `std::format`, `std::print`, `<charconv>`, iostreams and
  `<filesystem>` take the same paths as on other systems, with 64-bit file
  positions everywhere (crtdll.dll has 32-bit ones).
* `time_t` and `off_t` are 64 bits.
* Files open in text mode (CR LF) by default, as with the Microsoft C
  library; `O_BINARY`, `"b"`, `_fmode` and `setmode` work as there.
  `_wfopen` and `_wopen` use the Unicode functions on NT and the ANSI
  code page on 9x.

The headers are mingw-w64's Windows API headers (`windows.h` and the
rest) with picolibc's C library headers in place of mingw-w64's.
picolibc also has the Microsoft C runtime headers and functions that
Windows programs use most: `<tchar.h>`, `<conio.h>`, `<direct.h>`,
`<float.h>` (`_controlfp`), `_stricmp`, `_snprintf`, `_findfirst`,
`struct _stat` and the like. `<io.h>` and `<process.h>` have the
descriptor and thread functions (`_get_osfhandle`, `_open_osfhandle`,
`_beginthreadex`). The full list is in picolibc's `libos/win32/README.md`.

The config file passes `-fno-emulated-tls`: picolibc's `errno` and C++
`thread_local` variables are native TLS. DLLs that a program loads at
startup work on every version. A DLL that `LoadLibrary` loads gets
native TLS only on Vista and later. For earlier versions, build such a
DLL with `win32-picolibc-emutls.cfg` (or `nt31-picolibc-emutls.cfg`).
These use emulated TLS and the libraries in `lib/emutls`, so the DLL
has no TLS directory. The program that loads it can use either config.
On 9x, picolibc runs the TLS callbacks itself, so `thread_local`
destructors run when a thread that `_beginthreadex` or `std::thread`
started ends.

```sh
clang++ --config=win32-picolibc-emutls.cfg -shared plugin.cpp -o plugin.dll
```
