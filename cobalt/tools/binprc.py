"""Puts PilRC's resource files (TYPEnnnn.bin, the id in hex) into a resource
database (.prc) with no code, for GenerateXRD to turn into Cobalt XML.

    python3 -I binprc.py OUT.prc NAME TYPE CREATOR FILE.bin...
"""
import os
import re
import struct
import sys


def main(argv):
    out, name, dbtype, creator, files = argv[1], argv[2], argv[3], argv[4], argv[5:]
    res = []
    for f in sorted(files):
        m = re.fullmatch(r"(.{4})([0-9a-fA-F]{4})\.bin", os.path.basename(f))
        if not m:
            raise SystemExit("not a PilRC resource file: " + f)
        with open(f, "rb") as fh:
            res.append((m.group(1).encode("latin-1"), int(m.group(2), 16), fh.read()))
    header = struct.pack(">32sHHIIIIII4s4sIIH", name.encode("latin-1")[:31], 0x0001, 1,
                         0, 0, 0, 0, 0, 0, dbtype.encode(), creator.encode(), 0, 0, len(res))
    offset = len(header) + 10 * len(res) + 2
    entries, data = b"", b""
    for t, i, d in res:
        entries += struct.pack(">4sHI", t, i, offset + len(data))
        data += d
    with open(out, "wb") as fh:
        fh.write(header + entries + b"\0\0" + data)


if __name__ == "__main__":
    main(sys.argv)
