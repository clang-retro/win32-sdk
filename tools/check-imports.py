#!/usr/bin/env python3
"""Check that Windows programs import only what Windows 9x provides.

    check-imports.py [--dlls DIR] [--allow-unicode] [--nt VERSION]
                     FILE.exe|FILE.dll ...
    check-imports.py --wdm 98|98se|me FILE.sys ...
    check-imports.py --miniport FILE.mpd ...

Programs for Windows 9x should be native ANSI builds. Windows 95, 98 and ME
export most Unicode ("W") functions only as stubs that fail with
ERROR_CALL_NOT_IMPLEMENTED, so every W import outside the short list of ones
that work is an error (a warning with --allow-unicode). A Unicode build that
links libunicows imports no W functions; it loads them from unicows.dll at
run time. The wide msvcrt.dll functions that call kernel32's W stubs, such as
_wfopen, fail on 9x even then and are errors too. Without --dlls, the
check also knows a list of NT-only and newer kernel32 functions.

With --dlls, DIR holds one directory per Windows version (for example 95,
98se, me), each with system DLLs copied from that version (kernel32.dll,
user32.dll, gdi32.dll, advapi32.dll, msvcrt.dll, ...). Every import must then
be exported by the DLL of each version that has it. Imports from DLLs that a
version directory does not hold are listed as unchecked.

With --nt VERSION (3.10, 3.50, 3.51, 4.0, 5.0 for Windows 2000, 5.1 for
XP, 5.2 for Server 2003 and XP x64), the program is checked for that
version of Windows NT instead: Unicode functions are fine, but the
subsystem version must not be newer, and the kernel32 functions added in
later versions are errors. msvcrt.dll imports must be in the msvcrt.dll
that version ships (msvcrt-versions.txt); the _l functions, for example,
are from Vista. Before 4.0, msvcrt.dll does not exist yet (link crtdll.dll),
and the section that holds the import address table must be writable: the
NT 3.x loader predates the IAT directory, which later loaders use to make
the table writable while they fill it in.

64-bit programs (PE32+) are checked only with --nt 5.2 or later: Windows
9x and the 32-bit Windows NT versions do not run them.

Kernel-mode drivers (.sys files, native subsystem) are checked with --nt
too, and display and printer drivers (native DLLs that import
win32k.sys): each import from ntoskrnl.exe, hal.dll, ndis.sys,
scsiport.sys, videoprt.sys, tdi.sys, win32k.sys (from NT 4.0) and the
class drivers (stream.sys, ks.sys, portcls.sys, usbd.sys, hidclass.sys,
hidparse.sys, battc.sys and 1394bus.sys, from 2000) must be in that
version, as listed in
kernel-versions.txt (from the import libraries of the NT 3.1, NT 4.0,
2000, XP and Server 2003 DDKs; a function from NT 3.5 or 3.51 counts as
4.0's). Other modules are not checked.

With --miniport, a SCSI miniport (.mpd, win95-miniport.cfg's) is checked
for Windows 95, 98 and ME, where SCSIPORT.PDR loads it: a native-subsystem
image of version 4.x or older that imports only the SCSIPORT.SYS
functions in scsiport9x-exports.txt (from the 95 and 98 DDKs).

With --wdm 98, 98se or me, a WDM driver (a .sys built for Windows 2000 and
later too) is checked for Windows 98, 98 Second Edition or ME, where
NTKERN.VXD loads it: it must be a native-subsystem image of version 4.x or
older and import only the ntoskrnl.exe functions that version's wdm.lib
names, and the functions of its PORTCLS.SYS and KS.SYS (port class and
kernel streaming, a WDM audio driver's), USBD.SYS (a USB driver's) and
HIDCLASS.SYS and HIDPARSE.SYS (a HID driver's), STREAM.SYS and
USBCAMD.SYS (a stream class minidriver's, a camera's), BATTC.SYS (a
battery's) and NDIS.SYS (a network miniport's) (wdm9x-exports.txt, from
the 98 and ME DDKs and the drivers of 98 SE and ME). For 98 SE, those
drivers' own lists count, as 98 SE's dropped some of 98's functions.
NDIS.SYS's list is 98 SE's NDIS.VXD's and USBCAMD.SYS's 98's: for the
other versions their imports are listed as not checked.

The exit status is 1 when something is missing, 0 otherwise.
"""
import argparse
import os
import struct
import sys

# W functions that Windows 95, 98 and ME implement natively (Microsoft
# Layer for Unicode documentation, "Unicode support in Windows 95").
WORKING_W = {
    "EnumResourceLanguagesW", "EnumResourceNamesW", "EnumResourceTypesW",
    "ExtTextOutW", "FindResourceExW", "FindResourceW", "GetCharWidthW",
    "GetCommandLineW", "GetTextExtentExPointW", "GetTextExtentPoint32W",
    "GetTextExtentPointW", "lstrlenW", "MessageBoxExW", "MessageBoxW",
    "MultiByteToWideChar", "TextOutW", "WideCharToMultiByte",
}

# kernel32 functions that no 9x version has: NT-only ones and later
# additions. A program that imports one of them does not load on 9x.
NOT_ON_9X = {
    "AcquireSRWLockExclusive", "AcquireSRWLockShared",
    "CreateSymbolicLinkA", "CreateSymbolicLinkW", "FlsAlloc", "FlsFree",
    "FlsGetValue", "FlsSetValue", "GetFileInformationByHandleEx",
    "GetFinalPathNameByHandleA", "GetFinalPathNameByHandleW",
    "GetNativeSystemInfo", "GetProcessId", "GetSystemTimePreciseAsFileTime",
    "GetThreadId", "GetTickCount64", "InitOnceBeginInitialize",
    "InitOnceComplete", "InitOnceExecuteOnce", "InitializeConditionVariable",
    "InitializeSRWLock", "ReleaseSRWLockExclusive", "ReleaseSRWLockShared",
    "SetFileInformationByHandle", "SignalObjectAndWait",
    "SleepConditionVariableCS", "SleepConditionVariableSRW", "SwitchToThread",
    "TryAcquireSRWLockExclusive", "TryAcquireSRWLockShared",
    "TryEnterCriticalSection", "WaitOnAddress", "WakeAllConditionVariable",
    "WakeByAddressAll", "WakeByAddressSingle", "WakeConditionVariable",
}

# kernel32 functions added after Windows NT 3.1, with the NT version that
# added them. The list is from the Win32 documentation and is not complete;
# --dlls with the DLLs of a real NT 3.x checks every import.
NT_ADDED = {
    "GetSystemTimeAsFileTime": (3, 50),
    "ConvertThreadToFiber": (3, 51), "CreateFiber": (3, 51),
    "DeleteFiber": (3, 51), "SwitchToFiber": (3, 51),
    "CancelIo": (4, 0), "CancelWaitableTimer": (4, 0),
    "CopyFileExA": (4, 0), "CopyFileExW": (4, 0),
    "CreateWaitableTimerA": (4, 0), "CreateWaitableTimerW": (4, 0),
    "FindFirstFileExA": (4, 0), "FindFirstFileExW": (4, 0),
    "GetDiskFreeSpaceExA": (4, 0), "GetDiskFreeSpaceExW": (4, 0),
    "GetFileAttributesExA": (4, 0), "GetFileAttributesExW": (4, 0),
    "InitializeCriticalSectionAndSpinCount": (4, 0),
    "InterlockedCompareExchange": (4, 0), "InterlockedExchangeAdd": (4, 0),
    "IsDebuggerPresent": (4, 0), "IsProcessorFeaturePresent": (4, 0),
    "OpenWaitableTimerA": (4, 0), "OpenWaitableTimerW": (4, 0),
    "ReadDirectoryChangesW": (4, 0), "SetCriticalSectionSpinCount": (4, 0),
    "SetWaitableTimer": (4, 0), "VirtualAllocEx": (4, 0),
    "VirtualFreeEx": (4, 0),
    "CreateToolhelp32Snapshot": (5, 0), "GetConsoleWindow": (5, 0),
    "GetFileSizeEx": (5, 0), "GetLongPathNameA": (5, 0),
    "GetLongPathNameW": (5, 0), "GlobalMemoryStatusEx": (5, 0),
    "Module32First": (5, 0), "Module32Next": (5, 0),
    "Process32First": (5, 0), "Process32Next": (5, 0),
    "SetFilePointerEx": (5, 0), "Thread32First": (5, 0),
    "Thread32Next": (5, 0),
    "AddVectoredExceptionHandler": (5, 1), "DecodePointer": (5, 1),
    "EncodePointer": (5, 1), "GetModuleHandleExA": (5, 1),
    "GetModuleHandleExW": (5, 1), "HeapSetInformation": (5, 1),
    "InitializeSListHead": (5, 1), "InterlockedFlushSList": (5, 1),
    "InterlockedPopEntrySList": (5, 1), "InterlockedPushEntrySList": (5, 1),
    "IsWow64Process": (5, 1), "RemoveVectoredExceptionHandler": (5, 1),
}
NT_ADDED.update({name: (6, 0) for name in NOT_ON_9X if name not in NT_ADDED})
NT_ADDED.update({"GetTickCount64": (6, 0), "SignalObjectAndWait": (4, 0),
                 "SwitchToThread": (4, 0), "TryEnterCriticalSection": (4, 0),
                 "GetSystemTimePreciseAsFileTime": (6, 2)})
# Later additions that programs and runtimes for Windows 2000 and XP run
# into, from the Win32 documentation. Service packs are not told apart:
# GetProcessId, SetDllDirectory and GetSystemTimes are from XP SP1, and
# GetLogicalProcessorInformation from XP SP3.
for names, version in [
        ("AssignProcessToJobObject BindIoCompletionCallback CreateHardLinkA "
         "CreateHardLinkW CreateJobObjectA CreateJobObjectW CreateTimerQueue "
         "CreateTimerQueueTimer DeleteTimerQueueEx DeleteTimerQueueTimer "
         "FindFirstVolumeA FindFirstVolumeW GetComputerNameExA "
         "GetComputerNameExW GetSystemWindowsDirectoryA "
         "GetSystemWindowsDirectoryW GetVolumePathNameA GetVolumePathNameW "
         "OpenThread ProcessIdToSessionId QueueUserWorkItem "
         "RegisterWaitForSingleObject ReplaceFileA ReplaceFileW "
         "UnregisterWait UnregisterWaitEx VerifyVersionInfoA "
         "VerifyVersionInfoW VerSetConditionMask", (5, 0)),
        ("ActivateActCtx AttachConsole CheckRemoteDebuggerPresent "
         "CreateActCtxA CreateActCtxW CreateMemoryResourceNotification "
         "DeactivateActCtx DebugActiveProcessStop GetDllDirectoryA "
         "GetDllDirectoryW GetLogicalProcessorInformation "
         "GetNativeSystemInfo GetProcessHandleCount GetProcessId "
         "GetSystemTimes GetVolumePathNamesForVolumeNameW HeapQueryInformation "
         "QueryDepthSList ReleaseActCtx RtlCaptureStackBackTrace "
         "SetDllDirectoryA SetDllDirectoryW SetFileValidData "
         "TzSpecificLocalTimeToSystemTime WTSGetActiveConsoleSessionId",
         (5, 1)),
        ("FlsAlloc FlsFree FlsGetValue FlsSetValue GetLargePageMinimum "
         "GetProcessIdOfThread GetThreadId NeedCurrentDirectoryForExePathA "
         "NeedCurrentDirectoryForExePathW SetThreadStackGuarantee "
         "Wow64DisableWow64FsRedirection Wow64RevertWow64FsRedirection",
         (5, 2)),
        ("CancelIoEx CompareStringEx CreateEventExA CreateEventExW "
         "CreateMutexExA CreateMutexExW CreateSemaphoreExA CreateSemaphoreExW "
         "CreateThreadpoolWork FindFirstStreamW FlushProcessWriteBuffers "
         "GetCurrentProcessorNumber GetDynamicTimeZoneInformation "
         "GetErrorMode GetLocaleInfoEx GetQueuedCompletionStatusEx "
         "GetUserDefaultLocaleName InitializeCriticalSectionEx "
         "LCIDToLocaleName LocaleNameToLCID QueryFullProcessImageNameA "
         "QueryFullProcessImageNameW QueryThreadCycleTime", (6, 0)),
        ("GetActiveProcessorCount K32EnumProcessModules K32GetModuleFileNameExA "
         "K32GetModuleFileNameExW QueryUnbiasedInterruptTime "
         "SetThreadErrorMode", (6, 1)),
        ("AddDllDirectory CreateFile2 SetDefaultDllDirectories", (6, 2))]:
    NT_ADDED.update({name: version for name in names.split()})


NATIVE = 1  # IMAGE_SUBSYSTEM_NATIVE: drivers (.sys)
KERNEL_LABELS = {(3, 10): "Windows NT 3.1", (4, 0): "Windows NT 4.0",
                 (5, 0): "Windows 2000", (5, 1): "Windows XP",
                 (5, 2): "Windows Server 2003"}


def load_kernel_versions():
    """{(module, name): (major, minor)}: the first Windows NT version whose
    kernel or helper module exports each function (kernel-versions.txt,
    which gen-kernel-versions.py makes from the DDKs' import libraries)."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                        "kernel-versions.txt")
    out = {}
    if not os.path.exists(path):
        print("  warning: no %s: the kernel imports are not checked" % path)
        return out
    with open(path) as f:
        for line in f:
            module, name, version = line.split()
            major, minor = version.split(".")
            out[(module, name)] = (int(major), int(minor))
    return out


def check_kernel_import(dll, name, nt, kernel):
    """Check one import of a driver; return whether it is bad."""
    ldll = dll.lower()
    if not any(m == ldll for m, _ in kernel):
        return False  # a module kernel-versions.txt does not cover
    if name.startswith("#"):
        print("  warning: %s %s: drivers import by name" % (dll, name))
        return False
    added = kernel.get((ldll, name))
    if added is None:
        if nt <= max(KERNEL_LABELS):
            print("  error: %s!%s is not in the %s of Windows NT 3.1 to "
                  "Server 2003" % (dll, name, dll))
            return True
        return False
    if added > nt:
        print("  error: %s!%s is in %s and later, not Windows NT %d.%02d"
              % (dll, name, KERNEL_LABELS[added], nt[0], nt[1]))
        return True
    return False


def load_msvcrt_versions():
    """Map each msvcrt.dll export to (version, label) of the first Windows
    whose system msvcrt.dll has it (msvcrt-versions.txt, which
    gen-msvcrt-versions.py makes from mingw-w64's list)."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                        "msvcrt-versions.txt")
    out = {}
    with open(path) as f:
        for line in f:
            name, version, label = line.split()
            major, minor = version.split(".")
            out[name] = ((int(major), int(minor)), label.replace("_", " "))
    return out

# Wide msvcrt.dll functions that call a kernel32 W stub (CreateFileW,
# FindFirstFileW, CreateProcessW, ...) with no ANSI fallback, found by walking
# the call graph of the msvcrt.dll of Windows 98 SE and ME. They fail on 9x
# even with unicows, which redirects only the program's own imports. The other
# wide functions (__wgetmainargs, _wgetenv, wcscoll, towupper, ...) fall back
# to the A functions.
MSVCRT_NO_FALLBACK = {
    "_waccess", "_wchdir", "_wchmod", "_wcreat", "_wfindfirst",
    "_wfindfirst64", "_wfindfirsti64", "_wfindnext", "_wfindnext64",
    "_wfindnexti64", "_wfopen", "_wfreopen", "_wfsopen", "_wfullpath",
    "_wgetcwd", "_wgetdcwd", "_wmkdir", "_wmktemp", "_wopen", "_wpopen",
    "_wremove", "_wrename", "_wrmdir", "_wsearchenv", "_wsopen", "_wstat",
    "_wstat64", "_wstati64", "_wsystem", "_wtempnam", "_wtmpnam", "_wunlink",
    "_wutime", "_wutime64",
} | {"_w%s%s" % (f, s) for f in ("exec", "spawn")
     for s in ("l", "le", "lp", "lpe", "v", "ve", "vp", "vpe")}

SYSTEM_DLLS = {"kernel32.dll", "user32.dll", "gdi32.dll", "advapi32.dll",
               "shell32.dll", "comctl32.dll", "comdlg32.dll", "ole32.dll",
               "oleaut32.dll", "winmm.dll", "wsock32.dll", "ws2_32.dll",
               "version.dll", "mpr.dll", "ntdll.dll"}


class PE:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.data = f.read()
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError("not an MZ file")
        pe = struct.unpack_from("<I", d, 0x3C)[0]
        if d[pe:pe + 4] != b"PE\0\0":
            raise ValueError("not a PE file")
        nsect, = struct.unpack_from("<H", d, pe + 6)
        optsize, = struct.unpack_from("<H", d, pe + 20)
        opt = pe + 24
        magic, = struct.unpack_from("<H", d, opt)
        if magic not in (0x10B, 0x20B):
            raise ValueError("not a PE32 or PE32+ file")
        # PE32+ (64-bit) has 8-byte image base and stack and heap sizes,
        # so its data directories start 16 bytes later.
        self.is64 = magic == 0x20B
        dirs = opt + (112 if self.is64 else 96)
        self.subsystem_version = struct.unpack_from("<HH", d, opt + 48)
        self.subsystem, = struct.unpack_from("<H", d, opt + 68)
        ndirs, = struct.unpack_from("<I", d, dirs - 4)
        self.dirs = [struct.unpack_from("<II", d, dirs + 8 * i)
                     for i in range(min(ndirs, 16))]
        self.sections = []
        s = opt + optsize
        self.writable = []
        for i in range(nsect):
            vsize, va, rawsize, rawptr = struct.unpack_from(
                "<IIII", d, s + 40 * i + 8)
            flags, = struct.unpack_from("<I", d, s + 40 * i + 36)
            self.sections.append((va, max(vsize, rawsize), rawptr))
            self.writable.append(bool(flags & 0x80000000))

    def off(self, rva):
        for va, size, raw in self.sections:
            if va <= rva < va + size:
                return rva - va + raw
        raise ValueError("RVA 0x%x is outside every section" % rva)

    def is_writable(self, rva):
        for (va, size, _), w in zip(self.sections, self.writable):
            if va <= rva < va + size:
                return w
        return False

    def import_tables(self):
        """Yield the RVA of each DLL's import address table."""
        if len(self.dirs) < 2 or not self.dirs[1][0]:
            return
        o = self.off(self.dirs[1][0])
        while True:
            _, _, _, name, iat = struct.unpack_from("<IIIII", self.data, o)
            if not name:
                break
            yield iat
            o += 20

    def cstr(self, rva):
        o = self.off(rva)
        return self.data[o:self.data.index(b"\0", o)].decode("latin-1")

    def imports(self):
        """Yield (dll, name) pairs; name is "#ordinal" for ordinal imports."""
        if len(self.dirs) < 2 or not self.dirs[1][0]:
            return
        o = self.off(self.dirs[1][0])
        while True:
            ilt, _, _, name, iat = struct.unpack_from("<IIIII", self.data, o)
            if not name:
                break
            dll = self.cstr(name)
            t = self.off(ilt or iat)
            # PE32+ lookup entries are 8 bytes, with the ordinal flag in
            # bit 63.
            fmt, size, flag = ("<Q", 8, 1 << 63) if self.is64 else \
                ("<I", 4, 0x80000000)
            while True:
                e, = struct.unpack_from(fmt, self.data, t)
                if not e:
                    break
                if e & flag:
                    yield dll, "#%d" % (e & 0xFFFF)
                else:
                    yield dll, self.cstr((e & 0x7FFFFFFF) + 2)
                t += size
            o += 20

    def exports(self):
        """Return the set of exported names and "#ordinal" strings."""
        out = set()
        if not self.dirs or not self.dirs[0][0]:
            return out
        o = self.off(self.dirs[0][0])
        base, nfuncs, nnames, _, names = struct.unpack_from(
            "<IIIII", self.data, o + 16)
        for i in range(nfuncs):
            out.add("#%d" % (base + i))
        if nnames:
            n = self.off(names)
            for i in range(nnames):
                out.add(self.cstr(struct.unpack_from("<I", self.data,
                                                     n + 4 * i)[0]))
        return out


def is_unicode_stub(ldll, name, versions):
    """Whether NAME is a W function that Windows 9x does not implement."""
    if ldll not in SYSTEM_DLLS or not name.endswith("W") or name in WORKING_W:
        return False
    if versions is None:
        return True
    # With real DLLs, a W function is one whose A twin exists too.
    twin = name[:-1] + "A"
    return any(twin in dlls.get(ldll, ()) for dlls in versions.values())


def load_versions(root):
    versions = {}
    for v in sorted(os.listdir(root)):
        vdir = os.path.join(root, v)
        if not os.path.isdir(vdir):
            continue
        dlls = {}
        for f in os.listdir(vdir):
            if f.lower().endswith((".dll", ".drv", ".exe")):
                dlls[f.lower()] = PE(os.path.join(vdir, f)).exports()
        versions[v] = dlls
    return versions


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--dlls", help="directory with one subdirectory of "
                    "system DLLs per Windows version")
    ap.add_argument("--allow-unicode", action="store_true",
                    help="report Unicode stubs as warnings, for programs "
                    "that check for them at run time")
    ap.add_argument("--nt", metavar="VERSION",
                    help="check for this Windows NT version (3.10 to 5.2) "
                    "instead of Windows 9x")
    ap.add_argument("--wdm", choices=sorted(WDM_VERSIONS),
                    help="check a WDM driver for Windows 98, 98 SE or ME")
    ap.add_argument("--miniport", action="store_true",
                    help="check a SCSI miniport (.mpd) for Windows 9x")
    ap.add_argument("files", nargs="+")
    args = ap.parse_args()
    nt = None
    if args.nt:
        major, _, minor = args.nt.partition(".")
        nt = (int(major), int(minor or 0))
    versions = load_versions(args.dlls) if args.dlls else None
    bad = False
    for path in args.files:
        pe = PE(path)
        major, minor = pe.subsystem_version
        print("%s: subsystem version %d.%02d" % (path, major, minor))
        if args.wdm:
            bad = check_wdm(pe, args.wdm) or bad
            continue
        if args.miniport:
            bad = check_miniport(pe) or bad
            continue
        if nt is not None:
            if pe.is64 and nt < (5, 2):
                print("  error: a 64-bit program needs Windows NT 5.2 (XP "
                      "x64 or Server 2003 x64) or later")
                bad = True
            bad = check_nt(pe, nt, versions) or bad
            continue
        if pe.is64:
            print("  error: a 64-bit program does not run on Windows 9x: "
                  "check it for a Windows NT version with --nt")
            bad = True
            continue
        if pe.subsystem == NATIVE:
            print("  error: a kernel-mode driver: check it for a Windows NT "
                  "version with --nt")
            bad = True
            continue
        if major > 4:
            print("  error: Windows 9x loads only subsystem version 4.x "
                  "or older")
            bad = True
        unchecked = set()
        absent = {}
        for dll, name in pe.imports():
            ldll = dll.lower()
            if ldll == "kernel32.dll" and name in NOT_ON_9X:
                print("  error: %s!%s does not exist on Windows 9x"
                      % (dll, name))
                bad = True
                continue
            if is_unicode_stub(ldll, name, versions):
                level = "warning" if args.allow_unicode else "error"
                print("  %s: %s!%s is a Unicode function, which Windows 9x "
                      "only has as a stub; use the A function, or link "
                      "-lunicows and ship unicows.dll"
                      % (level, dll, name))
                bad = bad or not args.allow_unicode
            if ldll == "msvcrt.dll" and name in MSVCRT_NO_FALLBACK:
                level = "warning" if args.allow_unicode else "error"
                print("  %s: %s!%s calls a Unicode stub on Windows 9x and "
                      "fails there, even with unicows; use the narrow "
                      "function" % (level, dll, name))
                bad = bad or not args.allow_unicode
            if versions is None:
                continue
            missing = [v for v, dlls in versions.items()
                       if ldll in dlls and name not in dlls[ldll]]
            if not any(ldll in dlls for dlls in versions.values()):
                unchecked.add(dll)
            else:
                for v, dlls in versions.items():
                    if ldll not in dlls:
                        absent.setdefault(dll, set()).add(v)
            if missing:
                print("  error: %s!%s is missing on %s"
                      % (dll, name, ", ".join(missing)))
                bad = True
        for dll in sorted(absent):
            print("  note: %s is not in %s: install or ship it there"
                  % (dll, ", ".join(sorted(absent[dll]))))
        for dll in sorted(unchecked):
            print("  note: no copy of %s to check against" % dll)
    return 1 if bad else 0


# What each --wdm version has: 98 SE (4.10.2222) has 98's kernel functions
# and more of PORTCLS.SYS's and KS.SYS's.
WDM_VERSIONS = {"98": {"4.10"}, "98se": {"4.10", "4.10.2222"},
                "me": {"4.90"}}
WDM_NAMES = {"4.10": "98", "4.10.2222": "98 SE", "4.90": "ME"}


def check_miniport(pe):
    """Check a SCSI miniport for Windows 9x; return whether it is bad."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                        "scsiport9x-exports.txt")
    with open(path) as f:
        have = {line.strip().split("@")[0] for line in f
                if line.strip() and not line.startswith("#")}
    bad = False
    if pe.subsystem != NATIVE:
        print("  error: not a driver (native subsystem)")
        bad = True
    if pe.subsystem_version[0] > 4:
        print("  error: SCSIPORT.PDR loads only subsystem version 4.x or "
              "older")
        bad = True
    for dll, name in pe.imports():
        if dll.lower() != "scsiport.sys":
            print("  error: %s!%s: a miniport for Windows 9x imports only "
                  "from SCSIPORT.SYS" % (dll, name))
            bad = True
        elif name not in have:
            print("  error: %s!%s is not one of the functions of Windows "
                  "9x's SCSIPORT" % (dll, name))
            bad = True
    return bad


def check_wdm(pe, which):
    """Check a WDM driver for Windows 98 or ME; return whether it is bad."""
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                        "wdm9x-exports.txt")
    have = {}
    with open(path) as f:
        for line in f:
            if line.startswith("#") or not line.strip():
                continue
            module, name, *versions = line.split()
            have[(module, name)] = versions
    want = WDM_VERSIONS[which]
    # 98 SE's own drivers (port class, kernel streaming, USBD, HID) are
    # listed from its binaries, which dropped some functions of 98's: for
    # those modules only the 98 SE list counts. The kernel's (NTKERN's)
    # are 98's.
    se_modules = {m for (m, _), v in have.items() if "4.10.2222" in v}
    # The versions each module has a list for: 98's NDIS.SYS functions
    # come from 98 SE's NDIS.VXD alone, USBCAMD.SYS's from 98's library.
    coverage = {}
    for (m, _), v in have.items():
        coverage.setdefault(m, set()).update(v)
    unchecked = set()
    label = "Windows " + WDM_NAMES[max(want)]
    bad = False
    if pe.subsystem != NATIVE:
        print("  error: not a driver (native subsystem)")
        bad = True
    if pe.subsystem_version[0] > 4:
        print("  error: %s loads only subsystem version 4.x or older"
              % label)
        bad = True
    for dll, name in pe.imports():
        versions = have.get((dll.lower(), name))
        need = want
        if "4.10.2222" in want and dll.lower() in se_modules:
            need = {"4.10.2222"}
        if dll.lower() in coverage and not need & coverage[dll.lower()]:
            if dll.lower() not in unchecked:
                unchecked.add(dll.lower())
                print("  warning: %s's functions are not checked: "
                      "wdm9x-exports.txt has them only for %s"
                      % (dll, " and ".join(WDM_NAMES[v] for v in
                                           sorted(coverage[dll.lower()]))))
        elif versions is None:
            print("  error: %s!%s is not one of the WDM functions of %s"
                  % (dll, name, label))
            bad = True
        elif not need & set(versions):
            print("  error: %s!%s is in the WDM of %s, not %s"
                  % (dll, name, " and ".join(WDM_NAMES[v] for v in versions),
                     label))
            bad = True
    return bad


def check_nt(pe, nt, versions):
    """Check PE for Windows NT version NT; return whether something is bad."""
    bad = False
    want = "%d.%02d" % nt
    if tuple(pe.subsystem_version) > nt:
        print("  error: Windows NT %s loads only subsystem version %s or "
              "older" % (want, want))
        bad = True
    if nt < (4, 0) and any(not pe.is_writable(iat)
                           for iat in pe.import_tables()):
        print("  error: the import address table is in a read-only section; "
              "the NT 3.x loader predates the IAT directory that later "
              "loaders use to make it writable while they fill it in")
        bad = True
    kernel = load_kernel_versions() if pe.subsystem == NATIVE else None
    msvcrt = load_msvcrt_versions() if nt >= (4, 0) else None
    for dll, name in pe.imports():
        if kernel is not None:
            bad = check_kernel_import(dll, name, nt, kernel) or bad
            continue
        ldll = dll.lower()
        if ldll == "msvcrt.dll" and msvcrt is None:
            print("  error: %s!%s: Windows NT 3.x has no msvcrt.dll; use the "
                  "crtdll sysroot" % (dll, name))
            bad = True
            continue
        if ldll == "msvcrt.dll" and not name.startswith("#"):
            added = msvcrt.get(name)
            if added is None:
                print("  warning: %s!%s is not in any system msvcrt.dll "
                      "that msvcrt-versions.txt knows" % (dll, name))
            elif added[0] > nt:
                print("  error: %s!%s is in the msvcrt.dll of %s and later, "
                      "not Windows NT %s" % (dll, name, added[1], want))
                bad = True
        added = NT_ADDED.get(name) if ldll == "kernel32.dll" else None
        if added and added > nt:
            print("  error: %s!%s needs Windows NT %d.%02d"
                  % ((dll, name) + added))
            bad = True
        if versions:
            missing = [v for v, dlls in versions.items()
                       if ldll in dlls and name not in dlls[ldll]]
            if missing:
                print("  error: %s!%s is missing on %s"
                      % (dll, name, ", ".join(missing)))
                bad = True
    return bad


if __name__ == "__main__":
    sys.exit(main())
