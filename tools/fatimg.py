#!/usr/bin/env python3
"""Make a hard disk image with one FAT16 partition that holds some files.

    fatimg.py [--size MB] [--label NAME] IMAGE [FILE...]

The image has a master boot record with one primary FAT16 partition
(type 0x06), so that Windows NT sees it as a fixed disk. The files go in
the root directory, with their names in upper case. Each name must be a
valid 8.3 name. The tool needs only the Python standard library.

tools/es40-test.py uses this module to give the test programs to Windows
NT in the es40 Alpha emulator.

Part of clang-retro win32-sdk.
SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""
import argparse
import os
import struct
import sys
import time

SECTOR = 512
# The first sector of the partition. Sector 63 is the start of the first
# track on a disk with 63 sectors per track, as older systems expect.
PART_START = 63
HEADS = 16
SECTORS_PER_TRACK = 63
RESERVED = 1
NUM_FATS = 2
ROOT_ENTRIES = 512
SHORT_NAME_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!#$%&'()-@^_`{}~")


def short_name(name):
    """Return the 11-byte directory name of NAME, or raise ValueError if
    NAME is not a valid 8.3 name."""
    base, dot, ext = name.upper().partition(".")
    if not base or len(base) > 8 or len(ext) > 3 or "." in ext:
        raise ValueError("not an 8.3 name: %s" % name)
    if not set(base + ext) <= SHORT_NAME_CHARS:
        raise ValueError("not an 8.3 name: %s" % name)
    return (base.ljust(8) + ext.ljust(3)).encode("ascii")


def cluster_sectors(part_sectors):
    """Return the sectors per cluster for a FAT16 partition of
    PART_SECTORS sectors: the smallest power of two that keeps the
    cluster count below 65525."""
    spc = 1
    while part_sectors // spc >= 65525 and spc < 64:
        spc *= 2
    return spc


def dos_time(t):
    """Return the FAT (time, date) words of the time T (seconds since the
    epoch, local time)."""
    tm = time.localtime(t)
    year = max(tm.tm_year, 1980)
    tword = (tm.tm_hour << 11) | (tm.tm_min << 5) | (tm.tm_sec // 2)
    dword = ((year - 1980) << 9) | (tm.tm_mon << 5) | tm.tm_mday
    return tword, dword


def chs(lba):
    """Return the 3-byte CHS address of the sector LBA for a partition
    table entry (0xFE 0xFF 0xFF if it does not fit)."""
    cyl = lba // (HEADS * SECTORS_PER_TRACK)
    if cyl > 1023:
        return b"\xfe\xff\xff"
    head = (lba // SECTORS_PER_TRACK) % HEADS
    sect = lba % SECTORS_PER_TRACK + 1
    return bytes([head, sect | ((cyl >> 2) & 0xC0), cyl & 0xFF])


def make_image(path, files, size_mb=32, label="TESTS"):
    """Write a disk image of SIZE_MB megabytes to PATH. FILES is a list of
    (name, data) pairs that go in the root directory of the partition."""
    total = size_mb * 1024 * 1024 // SECTOR
    part = total - PART_START
    spc = cluster_sectors(part)
    root_sectors = ROOT_ENTRIES * 32 // SECTOR
    # The FAT size: two bytes for each cluster, plus the two first entries.
    clusters = part // spc
    fat_sectors = (2 * (clusters + 2) + SECTOR - 1) // SECTOR
    data_start = RESERVED + NUM_FATS * fat_sectors + root_sectors
    clusters = (part - data_start) // spc
    if not 4085 <= clusters < 65525:
        raise ValueError("the image size does not give a FAT16 partition")
    if len(files) > ROOT_ENTRIES - 1:
        raise ValueError("too many files")

    img = bytearray(total * SECTOR)
    # The master boot record: no boot code, one active FAT16 partition.
    entry = (b"\x80" + chs(PART_START) + b"\x06" + chs(total - 1) +
             struct.pack("<II", PART_START, part))
    img[446:462] = entry
    img[510:512] = b"\x55\xaa"

    base = PART_START * SECTOR
    vol_label = label.upper().encode("ascii")[:11].ljust(11)
    boot = bytearray(SECTOR)
    boot[0:3] = b"\xeb\x3c\x90"
    boot[3:11] = b"RETROFAT"
    struct.pack_into("<HBHBHHBHHHII", boot, 11, SECTOR, spc, RESERVED,
                     NUM_FATS, ROOT_ENTRIES, 0 if part > 0xFFFF else part,
                     0xF8, fat_sectors, SECTORS_PER_TRACK, HEADS,
                     PART_START, part if part > 0xFFFF else 0)
    boot[36] = 0x80
    boot[38] = 0x29
    struct.pack_into("<I", boot, 39, int(time.time()) & 0xFFFFFFFF)
    boot[43:54] = vol_label
    boot[54:62] = b"FAT16   "
    boot[510:512] = b"\x55\xaa"
    img[base:base + SECTOR] = boot

    fat = bytearray(fat_sectors * SECTOR)
    struct.pack_into("<HH", fat, 0, 0xFFF8, 0xFFFF)
    root = bytearray(root_sectors * SECTOR)
    # The volume label entry.
    root[0:11] = vol_label
    root[11] = 0x08
    tword, dword = dos_time(time.time())
    next_cluster = 2
    data_base = base + data_start * SECTOR
    cluster_bytes = spc * SECTOR
    for i, (name, data) in enumerate(files, start=1):
        count = (len(data) + cluster_bytes - 1) // cluster_bytes
        if next_cluster + count > clusters + 2:
            raise ValueError("the files do not fit in the image")
        first = next_cluster if count else 0
        for c in range(next_cluster, next_cluster + count):
            nxt = c + 1 if c + 1 < next_cluster + count else 0xFFFF
            struct.pack_into("<H", fat, 2 * c, nxt)
        off = data_base + (next_cluster - 2) * cluster_bytes
        img[off:off + len(data)] = data
        next_cluster += count
        struct.pack_into("<11sBBBHHHHHHHI", root, 32 * i, short_name(name),
                         0x20, 0, 0, tword, dword, dword, 0, tword, dword,
                         first, len(data))

    for n in range(NUM_FATS):
        off = base + (RESERVED + n * fat_sectors) * SECTOR
        img[off:off + len(fat)] = fat
    off = base + (RESERVED + NUM_FATS * fat_sectors) * SECTOR
    img[off:off + len(root)] = root
    with open(path, "wb") as f:
        f.write(img)


def main():
    """Parse the command line and write the image."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--size", type=int, default=32, help="size in MB")
    ap.add_argument("--label", default="TESTS", help="volume label")
    ap.add_argument("image")
    ap.add_argument("files", nargs="*")
    args = ap.parse_args()
    files = []
    for p in args.files:
        with open(p, "rb") as f:
            files.append((os.path.basename(p), f.read()))
    try:
        make_image(args.image, files, args.size, args.label)
    except ValueError as e:
        sys.exit("fatimg.py: %s" % e)


if __name__ == "__main__":
    main()
