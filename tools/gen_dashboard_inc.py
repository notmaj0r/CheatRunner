#!/usr/bin/env python3
# Build-time helper: turns a dashboard source file into a .inc of C string
# literals, one per line, that the C sources #include.
#
# Usage: gen_dashboard_inc.py <source_path> <inc_out_path>

import sys

ESCAPES = {0x22: '\\"', 0x5C: "\\\\", 0x0A: "\\n", 0x0D: "\\r", 0x09: "\\t"}


def c_literal(line):
    # Three-digit octal never swallows the character after it, unlike \x.
    return '"%s"\n' % "".join(
        ESCAPES.get(b) or (chr(b) if 0x20 <= b < 0x7F else "\\%03o" % b) for b in line)


def main():
    src, out = sys.argv[1:3]
    with open(src, "rb") as f:
        data = f.read()
    with open(out, "w", encoding="ascii", newline="\n") as f:
        f.writelines(c_literal(line + b"\n") for line in data.removesuffix(b"\n").split(b"\n"))


if __name__ == "__main__":
    main()
