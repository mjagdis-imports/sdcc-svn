#!/usr/bin/env python
# test-c1mode-debug.py - regression test for bug #4034
#
#   Two fixes are covered here:
#   1. --c1mode combined with --debug used to crash with a NULL pointer
#      dereference (dwFindFileIndex() had no filename to fall back on).
#   2. --c1mode-src <file> is a new option that lets the caller tell
#      sdcc the name of the original source file when the code is fed
#      to --c1mode via stdin (used for the DWARF output).
#
# This doesn't fit the per-port compile/link/simulate iteration model
# used for the rest of the regression suite (it pipes source through
# stdin and only checks the exit code), so it is run directly as a
# small standalone script instead.  It is written in Python (rather
# than a shell script) so that it also works on Windows/win32.

from __future__ import print_function

import os
import subprocess
import sys
import tempfile

SDCC = os.environ.get("SDCC", os.path.join("..", "..", "bin", "sdcc"))
PORT = os.environ.get("PORT", "stm8")

SOURCE = b"int foo(int x) { return x + 1; }\n"


def run(args, stdin_data):
    proc = subprocess.Popen(args, stdin=subprocess.PIPE,
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    out, _ = proc.communicate(stdin_data)
    return proc.returncode, out


def main():
    tmpdir = tempfile.mkdtemp(prefix="c1mode-debug-")
    src_path = os.path.join(tmpdir, "c1mode_test.c")
    with open(src_path, "wb") as f:
        f.write(SOURCE)

    tests = [
        ("--c1mode --debug without --c1mode-src",
         [SDCC, "-m" + PORT, "--std-c2y", "--debug", "--out-fmt-elf",
          "--c1mode", "-o", os.path.join(tmpdir, "test1.asm")]),
        ("--c1mode --debug with --c1mode-src",
         [SDCC, "-m" + PORT, "--std-c2y", "--debug", "--out-fmt-elf",
          "--c1mode", "--c1mode-src", src_path,
          "-o", os.path.join(tmpdir, "test2.asm")]),
    ]

    failed = False
    for name, args in tests:
        print("Test: %s" % name)
        rc, out = run(args, SOURCE)
        if rc == 0:
            print("  PASS")
        else:
            print("  FAIL: exit %d" % rc)
            print(out.decode(errors="replace"))
            failed = True

    if failed:
        print("--- Summary: 1/1/1: c1mode-debug")
        return 1

    print("All --c1mode tests passed")
    print("--- Summary: 1/0/0: c1mode-debug")
    return 0


if __name__ == "__main__":
    sys.exit(main())
