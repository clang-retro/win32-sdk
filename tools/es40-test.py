#!/usr/bin/env python3
"""Run the C tests of win32-sdk in Windows NT on the es40 Alpha emulator.

    es40-test.py --es40 ES40 --config MACHINE.cfg --image TESTS.img
                 [--cc CLANG] [--clang-config nt4-alpha.cfg]
                 [--serial-port 21264] [--qmp-port 4444] [--timeout 900]
                 [--es40-command "{es40} {config}"] [--tests "hello libc"]

The script compiles each test (tests/NAME.c) for the Alpha, writes the
programs and RUNTESTS.BAT to the disk image TESTS.img (tools/fatimg.py),
starts es40 with your machine configuration, and reads the results from
the first serial port of the emulated machine. Then it stops es40 through
QMP and prints PASS or FAIL for each test. The exit code is 0 only if all
the tests pass.

You must supply the emulator, the firmware and an installed Windows NT
(your own media). Nothing of these is in this repository, and the CI never
runs this script. docs/es40.md tells how to prepare the machine once.

Part of clang-retro win32-sdk.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
import argparse
import json
import os
import shlex
import socket
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import fatimg  # noqa: E402

# The text that each test prints when it passes (as in tests/run-tests.sh).
WANT = {
    "hello": "hello, world",
    "libc": "ALL PASSED",
    "tchar": "ALL PASSED",
}
BEGIN = "@@ES40-BEGIN"
END = "@@ES40-END"
IAC = 0xFF


def batch_file(names):
    """Return RUNTESTS.BAT (CRLF lines) for the programs NAMES. The batch
    file runs each program, sends its output and its exit code to COM1,
    and marks the start and the end of the results."""
    lines = [
        "@echo off",
        "rem Made by tools/es40-test.py. Runs the tests, writes to COM1.",
        "%~d0",
        "cd \\",
        "mode COM1: BAUD=9600 PARITY=N DATA=8 STOP=1 >NUL",
        "echo %s >COM1" % BEGIN,
    ]
    for n in names:
        up = n.upper()
        lines += [
            "echo @@TEST %s >COM1" % up,
            "%s.EXE >COM1 2>&1" % up,
            "echo @@EXIT %s %%ERRORLEVEL%% >COM1" % up,
        ]
    lines.append("echo %s >COM1" % END)
    return ("\r\n".join(lines) + "\r\n").encode("ascii")


def build_tests(args, work):
    """Compile each test of args.tests into WORK and return the list of
    (8.3 name, program bytes) for the disk image."""
    files = []
    for name in args.tests:
        src = os.path.join(HERE, "..", "tests", name + ".c")
        exe = os.path.join(work, name.upper() + ".EXE")
        cmd = [args.cc, "--config=" + args.clang_config, "-O2", src, "-o", exe]
        print("+ " + " ".join(shlex.quote(c) for c in cmd))
        subprocess.run(cmd, check=True)
        with open(exe, "rb") as f:
            files.append((name.upper() + ".EXE", f.read()))
    return files


def strip_telnet(data):
    """Return DATA without the Telnet commands (IAC sequences) that the
    serial port of es40 can send."""
    out = bytearray()
    i = 0
    while i < len(data):
        b = data[i]
        if b != IAC:
            out.append(b)
            i += 1
        elif i + 1 < len(data) and data[i + 1] == IAC:
            out.append(IAC)
            i += 2
        elif i + 1 < len(data) and 251 <= data[i + 1] <= 254:
            i += 3  # WILL, WONT, DO or DONT and an option.
        else:
            i += 2
    return bytes(out)


def connect(port, deadline):
    """Connect to the TCP port PORT on the local host. Try again until the
    time DEADLINE, because es40 opens the port some time after it starts."""
    while True:
        try:
            return socket.create_connection(("127.0.0.1", port), timeout=5)
        except OSError:
            if time.time() > deadline:
                raise
            time.sleep(1)


def read_results(port, deadline):
    """Read the serial port until the end mark or until the time DEADLINE.
    Return the text after the start mark."""
    sock = connect(port, deadline)
    sock.settimeout(5)
    buf = b""
    with sock:
        while time.time() < deadline:
            try:
                chunk = sock.recv(4096)
            except socket.timeout:
                continue
            if not chunk:
                break
            buf += strip_telnet(chunk)
            if END.encode() in buf:
                break
    text = buf.decode("latin-1").replace("\r", "")
    if BEGIN in text:
        text = text[text.index(BEGIN):]
    return text


def qmp_quit(port):
    """Stop es40 through its QMP port. Return True if the command went."""
    try:
        with socket.create_connection(("127.0.0.1", port), timeout=5) as s:
            f = s.makefile("rw", newline="\n")
            f.readline()  # The greeting.
            for cmd in ("qmp_capabilities", "quit"):
                f.write(json.dumps({"execute": cmd}) + "\n")
                f.flush()
                f.readline()
        return True
    except OSError:
        return False


def parse(text, names):
    """Return {name: (passed, output)} from the serial text TEXT."""
    results = {}
    current = None
    output = {}
    codes = {}
    for line in text.split("\n"):
        word = line.strip().split()
        if word[:1] == ["@@TEST"] and len(word) == 2:
            current = word[1].lower()
            output[current] = []
        elif word[:1] == ["@@EXIT"] and len(word) == 3:
            codes[word[1].lower()] = word[2]
            current = None
        elif current is not None:
            output[current].append(line)
    for n in names:
        out = "\n".join(output.get(n, []))
        ok = codes.get(n) == "0" and WANT.get(n, "") in out
        results[n] = (ok, out if n in output else "(no output: not run)")
    return results


def main():
    """Parse the command line, run the tests in es40 and print the
    results."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--es40", required=True, help="the es40 program")
    ap.add_argument("--config", required=True,
                    help="your es40 machine configuration")
    ap.add_argument("--image", required=True,
                    help="the test disk image that the configuration attaches")
    ap.add_argument("--cc", default="clang")
    ap.add_argument("--clang-config", default="nt4-alpha.cfg")
    ap.add_argument("--serial-port", type=int, default=21264)
    ap.add_argument("--qmp-port", type=int, default=0,
                    help="the qmp.port of the configuration (0: kill es40)")
    ap.add_argument("--timeout", type=int, default=900, help="seconds")
    ap.add_argument("--es40-command", default="{es40} {config}",
                    help='the command line, for example "{es40} --run {config}"')
    ap.add_argument("--tests", default=" ".join(WANT),
                    help="the tests to run (names in tests/)")
    ap.add_argument("--work", default="build-es40-tests")
    args = ap.parse_args()
    args.tests = args.tests.split()
    for n in args.tests:
        if n not in WANT:
            sys.exit("es40-test.py: unknown test %s" % n)

    os.makedirs(args.work, exist_ok=True)
    files = build_tests(args, args.work)
    files.append(("RUNTESTS.BAT", batch_file(args.tests)))
    fatimg.make_image(args.image, files)
    print("wrote %s" % args.image)

    cfg = os.path.abspath(args.config)
    cmd = [c.format(es40=args.es40, config=cfg)
           for c in shlex.split(args.es40_command)]
    print("+ " + " ".join(shlex.quote(c) for c in cmd))
    proc = subprocess.Popen(cmd, cwd=os.path.dirname(cfg))
    try:
        text = read_results(args.serial_port, time.time() + args.timeout)
    finally:
        if not (args.qmp_port and qmp_quit(args.qmp_port)):
            proc.terminate()
        try:
            proc.wait(timeout=60)
        except subprocess.TimeoutExpired:
            proc.kill()

    with open(os.path.join(args.work, "serial.log"), "w") as f:
        f.write(text)
    if END not in text:
        print("FAIL: no end mark from the guest in %d seconds" % args.timeout)
    failed = END not in text
    for n, (ok, out) in parse(text, args.tests).items():
        print("%s %s" % ("PASS" if ok else "FAIL", n))
        if not ok:
            failed = True
            for line in out.split("\n")[:20]:
                print("    " + line)
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
