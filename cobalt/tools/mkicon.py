#!/usr/bin/env python3
"""Write the Cobalt launcher icons from the artwork (no image library needed).

Input: icons/FuelLog.png, the 1024x1024 RGBA rendering of icons/FuelLog.svg
(`sips -s format png icons/FuelLog.svg --out icons/FuelLog.png` on a Mac).
Output: 24-bit BMPs that PalmRc converts to 16 bits, magenta (255,0,255) for
transparent, the round badge centred in each Palm icon box:

  icon-large-144.bmp  50x44, badge 44   (double density)
  icon-large-72.bmp   25x22, badge 22
  icon-small-144.bmp  30x18, badge 18
  icon-small-72.bmp   15x9,  badge 9

Each pixel is the area average of the source pixels it covers (premultiplied
by alpha); a pixel at least half covered is kept, blended over white, which is
the Cobalt launcher's background; the rest is transparent.

usage: mkicon.py [icons-dir]
"""
import os
import struct
import sys
import zlib

MAGENTA = (255, 0, 255)
SIZES = [  # file, box width, box height, badge size
    ("icon-large-144.bmp", 50, 44, 44),
    ("icon-large-72.bmp", 25, 22, 22),
    ("icon-small-144.bmp", 30, 18, 18),
    ("icon-small-72.bmp", 15, 9, 9),
]


def read_png(path):
    """8-bit RGBA or RGB, non-interlaced: returns width, height, rows of (r,g,b,a)."""
    data = open(path, "rb").read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        sys.exit(f"{path}: not a PNG")
    pos, idat, w = 8, b"", 0
    while pos < len(data):
        n, kind = struct.unpack(">I4s", data[pos:pos + 8])
        body = data[pos + 8:pos + 8 + n]
        if kind == b"IHDR":
            w, h, depth, ctype, _, _, interlace = struct.unpack(">IIBBBBB", body)
            if depth != 8 or ctype not in (2, 6) or interlace:
                sys.exit(f"{path}: need 8-bit RGB(A), not interlaced")
            bpp = 4 if ctype == 6 else 3
        elif kind == b"IDAT":
            idat += body
        pos += 12 + n
    raw = zlib.decompress(idat)
    stride = w * bpp
    rows, prev = [], bytearray(stride)
    for y in range(h):
        f = raw[y * (stride + 1)]
        line = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if f == 1: line[i] = (line[i] + a) & 255
            elif f == 2: line[i] = (line[i] + b) & 255
            elif f == 3: line[i] = (line[i] + (a + b) // 2) & 255
            elif f == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append([tuple(line[x * bpp:x * bpp + bpp]) + ((255,) if bpp == 3 else ()) for x in range(w)])
        prev = line
    return w, h, rows


def downsample(src, sw, sh, size):
    """Area average to size x size, premultiplied; returns rows of (r,g,b,a) floats 0..1."""
    out = []
    sx, sy = sw / size, sh / size
    for ty in range(size):
        y0, y1 = ty * sy, (ty + 1) * sy
        row = []
        for tx in range(size):
            x0, x1 = tx * sx, (tx + 1) * sx
            acc = [0.0, 0.0, 0.0, 0.0]
            area = 0.0
            for y in range(int(y0), min(sh, int(y1 + 0.999999))):
                wy = min(y + 1, y1) - max(y, y0)
                if wy <= 0: continue
                line = src[y]
                for x in range(int(x0), min(sw, int(x1 + 0.999999))):
                    wx = min(x + 1, x1) - max(x, x0)
                    if wx <= 0: continue
                    r, g, b, a = line[x]
                    wgt = wx * wy
                    al = a / 255.0
                    acc[0] += r * al * wgt; acc[1] += g * al * wgt; acc[2] += b * al * wgt; acc[3] += al * wgt
                    area += wgt
            row.append(tuple(v / area for v in acc))
        out.append(row)
    return out


def write_bmp(path, pixels, w, h):
    """24-bit bottom-up BMP with a BITMAPINFOHEADER."""
    pad = (4 - (w * 3) % 4) % 4
    body = bytearray()
    for y in range(h - 1, -1, -1):
        for x in range(w):
            r, g, b = pixels[y][x]
            body += bytes((b, g, r))
        body += b"\0" * pad
    head = struct.pack("<2sIHHI", b"BM", 54 + len(body), 0, 0, 54)
    info = struct.pack("<IiiHHIIiiII", 40, w, h, 1, 24, 0, len(body), 2835, 2835, 0, 0)
    open(path, "wb").write(head + info + body)


def main():
    d = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", "icons")
    sw, sh, src = read_png(os.path.join(d, "FuelLog.png"))
    for name, bw, bh, size in SIZES:
        small = downsample(src, sw, sh, size)
        ox, oy = (bw - size) // 2, (bh - size) // 2
        pix = [[MAGENTA] * bw for _ in range(bh)]
        for y in range(size):
            for x in range(size):
                r, g, b, a = small[y][x]
                if a >= 0.5:
                    # premultiplied colour over white; never exactly magenta
                    c = tuple(min(255, int(round(v + 255 * (1 - a)))) for v in (r, g, b))
                    pix[oy + y][ox + x] = (254, 0, 254) if c == MAGENTA else c
        write_bmp(os.path.join(d, name), pix, bw, bh)
        print(f"{name}: {bw}x{bh}")


if __name__ == "__main__":
    main()
