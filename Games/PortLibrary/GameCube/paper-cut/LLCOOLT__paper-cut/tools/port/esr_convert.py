#!/usr/bin/env python3
"""Convert the Real-ESRGAN realesr-animevideov3 weights (SRVGGNetCompact; BSD-3-Clause, Xintao Wang) into Paper
Cut's own compact file (port/assets/hd/realesr-animevideov3.pcsr), read by port/src/hd/hd_net.cpp. Run once by
us; inference only, no training. Standard library only.

  esr_convert.py MODEL.param MODEL.bin OUT.pcsr     (the ncnn export of the network, x4 variant)

The ncnn export holds the same weights as the project's .pth: 18 3x3 convolutions (3->64, 16 x 64->64, 64->48),
a PReLU after each but the last, a 4x pixel shuffle and the nearest-upsampled input added. Its .bin stores each
convolution's weights as fp16 (tag 0x01306B47) or fp32 (tag 0), then the bias (fp32), then each PReLU's slopes
(fp32).

The .pcsr layout (little-endian):
  'PCSR'  u32 version (1)  u32 layer count  u32 scale (4)  u32 features (64)
  per layer: u32 in, u32 out, u32 prelu (0/1),
             fp16 weights [out][in][3][3], fp32 bias [out], fp32 slopes [out] if prelu
  u32 FNV-1a of everything before it
"""
import struct
import sys

TAG_F16 = 0x01306B47


def half_to_float(h):
    return struct.unpack("<e", struct.pack("<H", h))[0]


def parse_param(path):
    layers = []
    for line in open(path, encoding="ascii").read().split("\n")[2:]:
        f = line.split()
        if not f:
            continue
        kind = f[0]
        nin, nout = int(f[2]), int(f[3])
        kv = dict(x.split("=", 1) for x in f[4 + nin + nout:])
        layers.append((kind, kv))
    return layers


def convert(param, binpath, out):
    layers = parse_param(param)
    data = open(binpath, "rb").read()
    o = 0
    convs = []
    last_in = 3
    for kind, kv in layers:
        if kind == "Convolution":
            nout, k, n = int(kv["0"]), int(kv["1"]), int(kv["6"])
            assert k == 3 and kv.get("5") == "1" and kv.get("4") == "1", "3x3 convolutions with bias and padding 1"
            nin = n // (nout * 9)
            assert nin == last_in, "layer %d: %d inputs, expected %d" % (len(convs), nin, last_in)
            tag = struct.unpack_from("<I", data, o)[0]
            o += 4
            if tag == TAG_F16:
                w = list(struct.unpack_from("<%dH" % n, data, o))
                o += n * 2
            elif tag == 0:
                w = [struct.unpack("<H", struct.pack("<e", v))[0] for v in struct.unpack_from("<%df" % n, data, o)]
                o += n * 4
            else:
                raise SystemExit("unknown weight tag %08x at %d" % (tag, o - 4))
            o = (o + 3) & ~3
            bias = list(struct.unpack_from("<%df" % nout, data, o))
            o += nout * 4
            convs.append({"in": nin, "out": nout, "w": w, "b": bias, "slope": None})
            last_in = nout
        elif kind == "PReLU":
            n = int(kv["0"])
            convs[-1]["slope"] = list(struct.unpack_from("<%df" % n, data, o))
            o += n * 4
        elif kind == "PixelShuffle":
            assert int(kv["0"]) == 4
    assert o == len(data), "%d bytes left over in the .bin" % (len(data) - o)
    assert len(convs) == 18 and convs[-1]["out"] == 48 and convs[-1]["slope"] is None
    blob = bytearray(b"PCSR" + struct.pack("<4I", 1, len(convs), 4, 64))
    for c in convs:
        blob += struct.pack("<3I", c["in"], c["out"], 1 if c["slope"] else 0)
        blob += struct.pack("<%dH" % len(c["w"]), *c["w"])
        blob += struct.pack("<%df" % c["out"], *c["b"])
        if c["slope"]:
            blob += struct.pack("<%df" % c["out"], *c["slope"])
    h = 0x811C9DC5
    for byte in blob:
        h = ((h ^ byte) * 0x01000193) & 0xFFFFFFFF
    blob += struct.pack("<I", h)
    open(out, "wb").write(blob)
    print("%s: %d layers, %d weights, %d bytes, fnv %08x" % (out, len(convs), sum(len(c["w"]) for c in convs),
                                                           len(blob), h))


if __name__ == "__main__":
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    convert(*sys.argv[1:])
