"""Checks the PNG the dumper writes, independently of the game.

The dumper builds its PNG by hand (stored deflate blocks, Adler-32, CRC-32 chunks). That is
easy to get subtly wrong -- the first version ended the stream with a CRC-32 instead of an
Adler-32, so every file was rejected by Python and Pillow while .NET's lenient decoder read
them anyway. This rebuilds the same bytes here and insists a strict decoder accepts them.
"""
import struct
import zlib

# The same two helpers as runtime/src/gs/gpu/gpu.cpp.


def crc32_of(data, seed=0xFFFFFFFF):
    return zlib.crc32(data, seed) ^ 0xFFFFFFFF


def adler32_of(data):
    a, b = 1, 0
    for byte in data:
        a = (a + byte) % 65521
        b = (b + a) % 65521
    return (b << 16) | a


def put_be32(out, value):
    out += struct.pack(">I", value)


def png_chunk(out, ctype, body):
    put_be32(out, len(body))
    start = len(out)
    out += ctype
    out += body
    put_be32(out, zlib.crc32(bytes(out[start:])) & 0xFFFFFFFF)


def deflate_stored(data):
    out = bytearray()
    out += b"\x78\x01"
    at = 0
    while True:
        take = min(len(data) - at, 65535)
        last = at + take >= len(data)
        out += bytes([1 if last else 0])
        out += struct.pack("<H", take)
        out += struct.pack("<H", (~take) & 0xFFFF)
        out += data[at:at + take]
        at += take
        if at >= len(data):
            break
    put_be32(out, adler32_of(data))
    return bytes(out)


def make_png(w, h, pixels):
    """pixels: a flat list of (r, g, b, a) tuples, row major."""
    raw = bytearray()
    for y in range(h):
        raw.append(0)   # filter: none
        for x in range(w):
            r, g, b, a = pixels[y * w + x]
            raw += bytes((r, g, b, a))
    png = bytearray(b"\x89PNG\r\n\x1a\n")
    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    png_chunk(png, b"IHDR", ihdr)
    png_chunk(png, b"IDAT", deflate_stored(bytes(raw)))
    png_chunk(png, b"IEND", b"")
    return bytes(png)


failures = 0


def check(what, ok):
    global failures
    print(("ok   " if ok else "FAIL ") + what)
    if not ok:
        failures += 1


# A few sizes, including ones that cross the 65535-byte stored-block boundary.
for w, h in ((1, 1), (8, 2), (32, 32), (64, 64), (512, 100), (128, 129)):
    pixels = [((x * 7) & 255, (y * 11) & 255, (x ^ y) & 255, 255)
              for y in range(h) for x in range(w)]
    png = make_png(w, h, pixels)

    # 1. The signature and the chunk CRCs.
    check(f"{w}x{h}: signature", png[:8] == b"\x89PNG\r\n\x1a\n")
    at, chunks = 8, []
    while at < len(png):
        length = struct.unpack_from(">I", png, at)[0]
        ctype = png[at + 4:at + 8]
        body = png[at + 8:at + 8 + length]
        crc = struct.unpack_from(">I", png, at + 8 + length)[0]
        chunks.append((ctype, body))
        check(f"{w}x{h}: {ctype.decode()} CRC", crc == zlib.crc32(ctype + body) & 0xFFFFFFFF)
        at += 12 + length
        if ctype == b"IEND":
            break

    # 2. A strict inflate of the IDAT stream. This is what caught the bug.
    idat = b"".join(body for ctype, body in chunks if ctype == b"IDAT")
    try:
        raw = zlib.decompress(idat)
        check(f"{w}x{h}: IDAT inflates (Adler-32)", True)
    except zlib.error as exc:
        check(f"{w}x{h}: IDAT inflates (Adler-32) -- {exc}", False)
        continue

    # 3. The pixels survive the round trip.
    check(f"{w}x{h}: raw length", len(raw) == h * (1 + w * 4))
    want = bytes(c for px in pixels for c in px)
    got = bytearray()
    stride = 1 + w * 4
    for y in range(h):
        check_filter = raw[y * stride]
        if check_filter != 0:
            check(f"{w}x{h}: row {y} filter 0", False)
            break
        got += raw[y * stride + 1:(y + 1) * stride]
    check(f"{w}x{h}: pixels identical", bytes(got) == want)

# 4. Pillow, the decoder that rejected the broken files.
try:
    from PIL import Image
    import io
    pixels = [(10, 20, 30, 255)] * (16 * 16)
    img = Image.open(io.BytesIO(make_png(16, 16, pixels)))
    img.load()
    check("pillow decodes it", img.size == (16, 16) and img.convert("RGBA").getpixel((0, 0)) == (10, 20, 30, 255))
except ImportError:
    print("skip pillow (not installed)")

# 5. The specific bug: an Adler-32 is not a CRC-32.
data = b"the quick brown fox" * 100
check("adler32 differs from crc32 on this data",
      adler32_of(data) != (zlib.crc32(data) & 0xFFFFFFFF))
check("adler32 matches zlib", adler32_of(data) == zlib.adler32(data) & 0xFFFFFFFF)

print()
print("ALL OK" if failures == 0 else f"{failures} FAILURE(S)")
raise SystemExit(0 if failures == 0 else 1)
