#!/usr/bin/env python3
"""Generate the pipelines the campaign can ask for from the shader databases on the disc.

usage: generate_shader_store.py DISC_IMAGE RECORDED_STORE OUT_DIR [--xxhash DIR] [--levels PREFIX]

RECORDED_STORE is a folder with a store recorded while playing the first mission (454107F9.xsh and
454107F9.metal.xpso); it shows which render states, texture decodings and engine textures go with
each kind of permutation. OUT_DIR gets that store plus a record for every permutation in the
levels' databases. Hashing needs XXH3: the Python package "xxhash", or --xxhash with the folder of
xxhash.h in a XeniOS checkout (third_party/xxhash), which is compiled with cc.

Every level archive (.fbrb) holds one Dx9ShaderDatabase: the vertex and pixel shaders, the vertex
declaration of each vertex shader, the materials with their texture names, and the permutations
(flags, mask, vertex shader, pixel shader, material). Direct3D rewrites the vertex fetches of a
vertex shader for its declaration before the GPU sees it; patch_fetches repeats that. The output
holds the game's own shader code: keep it private."""
import argparse, collections, ctypes, os, re, struct, subprocess, sys, tempfile, zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from merge_shader_store import shader_entries  # noqa: E402
from verify_disc import DiscImage  # noqa: E402

TITLE = "454107F9"
RULES_LEVEL = "sp_01"


# --- Hashing -------------------------------------------------------------------------------------
def make_hash(folder):
    if folder:
        build = tempfile.mkdtemp()
        source, library = os.path.join(build, "xxh.c"), os.path.join(build, "xxh.dylib")
        with open(source, "w") as f:
            f.write('#define XXH_INLINE_ALL\n#include "xxhash.h"\n'
                    "unsigned long long h(const void* p, unsigned long n) { return XXH3_64bits(p, n); }\n")
        subprocess.run(["cc", "-O2", "-shared", "-I", folder, "-o", library, source], check=True)
        function = ctypes.CDLL(library).h
        function.restype, function.argtypes = ctypes.c_ulonglong, [ctypes.c_char_p, ctypes.c_ulong]
        return lambda data: function(bytes(data), len(data))
    import xxhash
    return lambda data: xxhash.xxh3_64_intdigest(bytes(data))


# --- Disc and archives ---------------------------------------------------------------------------
def archives(image):
    """(path, entry) of every .fbrb archive that can hold textures or shaders."""
    def walk(directory, path):
        for name, entry in sorted(image.read_directory(directory).items()):
            if entry.directory:
                if entry.length and name.lower() != "$systemupdate":
                    yield from walk(entry, f"{path}{name}/")
            elif name.lower().endswith(".fbrb") and "streaming_sounds" not in name.lower():
                yield (path + name).lower(), entry
    yield from walk(image.root, "")


def gunzip_all(data):
    out = []
    while data[:2] == b"\x1f\x8b":
        stream = zlib.decompressobj(31)
        out.append(stream.decompress(data))
        data = stream.unused_data
    return b"".join(out)


def resources(data):
    """(name, type, bytes) of every resource in a Frostbite 1 archive: 'FbRB', the size of a gzip
    index, the index (version, strings, 24-byte entries) and a gzip body."""
    size = struct.unpack_from(">I", data, 4)[0]
    index, body = gunzip_all(data[8:8 + size]), data[8 + size:]
    if body[:2] == b"\x1f\x8b":
        body = gunzip_all(body)
    strings_size = struct.unpack_from(">I", index, 4)[0]
    strings = index[8:8 + strings_size]
    text = lambda at: strings[at:strings.index(b"\0", at)].decode("latin1")
    position = 8 + strings_size
    for i in range(struct.unpack_from(">I", index, position)[0]):
        name, _, offset, length, _, kind = struct.unpack_from(">6I", index, position + 4 + 24 * i)
        yield text(name), text(kind), body[offset:offset + length]


def read_disc(path, prefix):
    """({texture name: (format, gamma)}, {level: shader database})"""
    textures, databases = {}, {}
    with open(path, "rb") as stream:
        image = DiscImage(stream, os.path.getsize(path))
        for name, entry in archives(image):
            level = name.split("/")[-2] if "/levels/" in name else ""
            for resource, kind, data in resources(image.read(entry.offset, entry.length)):
                if kind == "XenonTexture" and data[:4] == b"\0\0\0\3":
                    key = resource.lower().rsplit(".", 1)[0]
                    textures.setdefault(key, struct.unpack_from(">2I", data, 8))
                elif (kind == "Dx9ShaderDatabase" and level.startswith(prefix) and
                      name.split("/")[-1].startswith("level") and "minimap" not in resource.lower()):
                    databases[level] = data
    return textures, databases


# --- Shader database -----------------------------------------------------------------------------
SAMPLER = 3  # D3DX register set


def constants(data, at):
    """[(name, register set, register)] of a D3DX constant table."""
    base, out = at + 4, []
    count, info = struct.unpack_from(">II", data, base + 12)
    for i in range(count):
        name, register_set, register = struct.unpack_from(">IHH", data, base + info + 20 * i)
        end = data.index(b"\0", base + name)
        out.append((data[base + name:end].decode("latin1"), register_set, register))
    return out


def parse_shaders(data):
    vertex, pixel, end = [], [], 0
    for match in re.finditer(rb"\x10\x2a\x11[\x00\x01]", data):
        at = match.start()
        if at < end:
            continue
        virtual, physical = struct.unpack_from(">II", data, at + 4)
        table, _, header = struct.unpack_from(">III", data, at + 0x10)
        end = at + virtual + physical
        shader = {"ucode": data[at + virtual:end],
                  "header": struct.unpack_from(f">{(virtual - header) // 4}I", data, at + header),
                  "constants": constants(data, at + table) if table else []}
        if data[at + 3] == 1:  # vertex shader, followed by its declaration
            declaration, position = [], end + 16
            while True:
                element = struct.unpack_from(">HHII", data, position)
                position += 12
                if element[0] == 0xFF:
                    break
                declaration.append(element)
            shader["declaration"] = declaration
            shader["strides"] = data[position:position + 16]
            vertex.append(shader)
        else:
            pixel.append(shader)
    return vertex, pixel, end


def parse_materials(data):
    """[{sampler register: texture name}] per material."""
    count, position, out = struct.unpack_from(">I", data, 5)[0], 9, []
    for _ in range(count):
        size, names = struct.unpack_from(">I", data, position)[0], {}
        first = position + 32
        for at in range(first, first + 140 * data[position + 27], 140):
            names[struct.unpack_from("<I", data, at)[0]] = (
                data[at + 4:at + 132].split(b"\0")[0].decode("latin1").lower())
        out.append(names)
        position += size
    return out


# --- Vertex fetches ------------------------------------------------------------------------------
# Dwords of each vertex format, and the formats with two 16-bit components in a dword, which the
# dword endian swap exchanges.
SIZE = {0x06: 1, 0x07: 1, 0x10: 1, 0x11: 1, 0x1A: 2, 0x19: 1, 0x1F: 1, 0x20: 2, 0x21: 1, 0x22: 2,
        0x23: 4, 0x24: 1, 0x25: 2, 0x26: 4, 0x39: 3}
SWAP16 = {0x19, 0x1A, 0x1F, 0x20}


def fetch_inputs(shader):
    """[(instruction slot, declaration usage)]"""
    header = shader["header"]
    return [(x & 0xFFF, (x >> 12 & 0xF) << 16 | (x >> 16 & 0xF) << 8)
            for x in header[10:10 + header[7]]]


def patch_fetches(shader):
    """The code of a vertex shader as Direct3D hands it to the GPU for its vertex declaration."""
    code = bytearray(shader["ucode"][shader["header"][0]:])
    elements = {e[3]: e for e in shader["declaration"]}
    fetches = []  # (slot, stream, dword offset, format, declaration type, dwords)
    for slot, usage in fetch_inputs(shader):
        stream, offset, kind, _ = elements[usage]
        fetches.append((slot, stream, offset // 4, kind & 0x3F, kind, SIZE[kind & 0x3F]))
    target = lambda slot: struct.unpack_from(">I", code, slot * 12)[0] >> 12 & 0x7F

    def order(begin, end, key):
        moved = sorted(fetches[begin:end], key=key)
        words = [bytes(code[f[0] * 12:f[0] * 12 + 12]) for f in moved]
        base = fetches[begin][0]
        for i, fetch in enumerate(moved):
            fetches[begin + i] = (base + i,) + fetch[1:]
            code[(base + i) * 12:(base + i) * 12 + 12] = words[i]

    def runs(same):
        begin = 0
        while begin < len(fetches):
            end = begin + 1
            while (end < len(fetches) and fetches[end][0] == fetches[end - 1][0] + 1 and
                   same(begin, end)):
                end += 1
            yield begin, end
            begin = end

    # Neighbouring fetches go in the order of their place in the vertex.
    for begin, end in runs(lambda b, e: fetches[e][1] == fetches[b][1]):
        if fetches[begin][2] > min(f[2] for f in fetches[begin:end]):
            order(begin, end, lambda f: f[2])
    for begin, end in runs(lambda b, e: target(fetches[e][0]) == target(fetches[e - 1][0])):
        order(begin, end, lambda f: (f[1], f[2]))
    # One full fetch reads up to eight dwords, and the fetches after it that lie inside are minis.
    groups = []
    for fetch in fetches:
        first = groups[-1][0] if groups else None
        if (first and first[1] == fetch[1] and fetch[2] > first[2] and
                fetch[2] + fetch[5] - first[2] <= 8 and groups[-1][-1][0] + 1 == fetch[0]):
            groups[-1].append(fetch)
        else:
            groups.append([fetch])
    for group in groups:
        for i, (slot, stream, offset, kind, declared, _) in enumerate(group):
            a, b, _ = struct.unpack_from(">3I", code, slot * 12)
            swizzle = 0
            for component in range(4):
                select = b >> 3 * component & 7
                if select < 4:
                    select = declared >> 10 + 3 * select & 7
                    if kind in SWAP16 and select < 4:
                        select ^= 1
                swizzle |= select << 3 * component
            b = b & ~0xFFF | swizzle | (declared >> 8 & 3) << 12 | kind << 16
            if i:
                b |= 1 << 30
            else:
                count = max(f[2] + f[5] for f in group) - offset - 1 if len(group) > 1 else 0
                a = a & ~(7 << 27) | count << 27
            constant = 95 - stream
            a = a & ~(0x7F << 20) | (constant // 3) << 20 | (constant % 3) << 25
            struct.pack_into(">3I", code, slot * 12, a, b,
                             offset << 8 | shader["strides"][stream] // 4)
    return bytes(code)


# --- Pipeline descriptions -----------------------------------------------------------------------
# PipelineDescription of the renderer's metal_pipeline_cache.h, after the 8-byte hash.
FIELDS = [("vs", 8), ("vs_mod", 8), ("ps", 8), ("ps_mod", 8), ("color_formats", 16),
          ("depth_stencil", 8), ("blend", 16), ("color_mask", 4), ("samples", 4),
          ("vs_finite", 8), ("ps_finite", 8), ("vs_endian", 32), ("vs_bool", 32), ("ps_bool", 32),
          ("vs_loop", 128), ("ps_loop", 128), ("vs_scale", 128), ("ps_scale", 128),
          ("vs_decode", 128), ("ps_decode", 128), ("bits", 4)]
RECORD = 8 + sum(size for _, size in FIELDS)
STATE = ("color_formats", "depth_stencil", "blend", "color_mask", "samples")
COMPARED = [name for name, _ in FIELDS if name not in ("vs_finite", "ps_finite", "bits")]
# bits: both stages' fetch states compiled in, finite multiplies on. finite_multiply_one_sided
# stays clear, which makes the renderer build the variant that every draw of the pair can use.
VERTEX_STATES, PIXEL_STATES, FINITE, SHADER_BLEND = 0x100, 0x200, 0x400, 0x800
FIXED16, FEEDBACK = 0x80000000, 0x40000000  # pixel modification, high half
HALF_FLOAT, FIXED_POINT = 0x73, 0x70  # MTLPixelFormat RGBA16Float, RGBA16Snorm
# The terrain's height map, vertex sampler 0, is fetch constant 22 with this scale.
HEIGHT_MAP = ("sampler_heightmap", 22, 0x5000000)
# Weapons, hands and characters are also drawn to the 16-bit fixed point target.
NEAR_KINDS, NEAR_TEXTURES = (0x80, 0x81, 0x83), ("textures/weapons/", "textures/objects/weapons",
                                                "weapons/", "characters/", "objects/characters")


def load_records(data):
    out = []
    for at in range(12, len(data) - RECORD + 1, RECORD):
        record, position = {}, at + 8
        for name, size in FIELDS:
            record[name] = data[position:position + size]
            position += size
        out.append(record)
    return out


identity = lambda record: tuple(record[name] for name in COMPARED)
number = lambda data: struct.unpack("<Q", data)[0]


class Level:
    def __init__(self, data, textures, digest):
        self.textures = textures
        self.vertex, self.pixel, end = parse_shaders(data)
        self.materials = parse_materials(data)
        count = struct.unpack_from(">I", data, end + 12)[0]
        # After a 16-byte ID: flags, mask, hash, 0, vertex shader, pixel shader, kind, material.
        rows = [struct.unpack_from(">8I", data, end + 32 + 48 * i) for i in range(count)]
        self.permutations = [(r[0], r[1], r[4], r[5], r[7]) for r in rows]
        for shader in self.vertex:
            try:
                shader["code"] = patch_fetches(shader)[:shader["header"][1]]
            except KeyError:
                shader["code"] = None
        for shader in self.pixel:
            begin, size = shader["header"][:2]
            shader["code"] = shader["ucode"][begin:begin + size]
        for shader in self.vertex + self.pixel:
            shader["hash"] = digest(shader["code"]) if shader["code"] is not None else None

    def samplers(self, pixel, material):
        """(register, what decides its decoding) of each texture a pixel shader reads."""
        names = self.materials[material]
        for name, register_set, register in pixel["constants"]:
            if register_set == SAMPLER and register < 32:
                if register in names:
                    yield register, ("texture", self.textures.get(names[register]))
                else:
                    yield register, ("engine", name)


def streams(shader):
    elements = {e[3]: e[0] for e in shader["declaration"]}
    return tuple(sorted({elements[usage] for _, usage in fetch_inputs(shader)}))


def interpolators(pixel):
    word = pixel["header"][6]
    return word >> 16 or word & 0xFFFF


def generated_parameters(pixel):
    header = pixel["header"]
    return 0x80 | (header[3] >> 8 & 0xF) << 8 if header[2] >> 18 & 1 else 0


class Rules:
    """What the recorded pipelines show for each permutation kind, texture format and stream set."""

    def __init__(self, records, level):
        self.state, self.decode, self.endian = (collections.defaultdict(collections.Counter)
                                                for _ in range(3))
        pairs = collections.defaultdict(list)
        for p in level.permutations:
            pairs[level.vertex[p[2]]["hash"], level.pixel[p[3]]["hash"]].append(p)
        for record in records:
            decode = struct.unpack("<32I", record["ps_decode"])
            scale = struct.unpack("<32I", record["ps_scale"])
            modification = number(record["ps_mod"]) >> 32
            kinds = set()
            for p in pairs.get((number(record["vs"]), number(record["ps"])), ()):
                if p[:2] not in kinds:
                    kinds.add(p[:2])
                    state = tuple(record[name] for name in STATE) + (modification & ~0xF80,)
                    self.state[p[:2]][state] += 1
                self.endian[streams(level.vertex[p[2]])][record["vs_endian"]] += 1
                for register, source in level.samplers(level.pixel[p[3]], p[4]):
                    self.decode[source][decode[register], scale[register]] += 1

    def states(self, flags, mask, share):
        seen = self.state.get((flags, mask))
        if not seen:
            seen = sum((c for (f, _), c in self.state.items() if f == flags), collections.Counter())
        total = sum(seen.values())
        return [state for state, count in seen.most_common() if count >= share * total]


def predict(level, rules, permutation, share):
    flags, mask, vertex, pixel, material = permutation
    vertex, pixel = level.vertex[vertex], level.pixel[pixel]
    endian = rules.endian.get(streams(vertex)) if vertex["hash"] is not None else None
    if not endian:
        return
    decode, scale, vertex_scale = [0] * 32, [0] * 32, [0] * 32
    samplers = list(level.samplers(pixel, material))
    for register, source in samplers:
        if not rules.decode.get(source):
            return
        decode[register], scale[register] = rules.decode[source].most_common(1)[0][0]
    for name, register_set, _ in vertex["constants"]:
        if register_set == SAMPLER and name == HEIGHT_MAP[0]:
            vertex_scale[HEIGHT_MAP[1]] = HEIGHT_MAP[2]
    near = (flags & 0xFF in NEAR_KINDS and
            any(n.startswith(NEAR_TEXTURES) for n in level.materials[material].values()))
    blank, words = {name: bytes(size) for name, size in FIELDS}, struct.Struct("<32I")
    for state in rules.states(flags, mask, share):
        targets = [state]
        if near and state[0][0] == HALF_FLOAT:
            bits = FIXED16 | (FEEDBACK if flags & 3 else 0)
            targets.append((bytes([FIXED_POINT]) + state[0][1:],) + state[1:5] + (state[5] | bits,))
        for *fields, modification in targets:
            modification |= generated_parameters(pixel)
            # A pixel shader without textures may or may not have states; the renderer drops the
            # record that does not match.
            for pixel_states in ((PIXEL_STATES,) if samplers else (PIXEL_STATES, 0)):
                bits = VERTEX_STATES | pixel_states | FINITE
                if modification & FEEDBACK:
                    bits |= SHADER_BLEND
                yield dict(
                    blank, **dict(zip(STATE, fields)), vs=struct.pack("<Q", vertex["hash"]),
                    vs_mod=struct.pack("<Q", interpolators(pixel)),
                    ps=struct.pack("<Q", pixel["hash"]),
                    ps_mod=struct.pack("<Q", interpolators(pixel) | modification << 32),
                    vs_endian=endian.most_common(1)[0][0], vs_scale=words.pack(*vertex_scale),
                    ps_scale=words.pack(*scale), ps_decode=words.pack(*decode),
                    bits=struct.pack("<I", bits)), vertex, pixel


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("disc"), parser.add_argument("recorded"), parser.add_argument("out")
    parser.add_argument("--xxhash", help="folder of xxhash.h, when the Python package is missing")
    parser.add_argument("--levels", default="sp_", help="level name prefix (default: the campaign)")
    parser.add_argument("--share", type=float, default=0.1,
                        help="least share of a permutation kind's recordings a state needs")
    args = parser.parse_args()
    digest = make_hash(args.xxhash)
    names = f"{TITLE}.xsh", f"{TITLE}.metal.xpso"
    shaders, pipelines = (bytearray(Path(args.recorded, n).read_bytes()) for n in names)
    records = load_records(bytes(pipelines))
    textures, databases = read_disc(args.disc, args.levels)
    levels = {name: Level(data, textures, digest) for name, data in sorted(databases.items())}
    rules_level = next((l for n, l in levels.items() if n.startswith(RULES_LEVEL)), None)
    if not rules_level:
        sys.exit(f"the rules need level {RULES_LEVEL}")
    rules = Rules(records, rules_level)
    known_shaders = {h for h, _ in shader_entries(bytes(shaders))}
    # A pair recorded with exact finite multiplies still gets a record for its general variant, so a
    # draw that needs another combination never waits.
    known = {(identity(r), r["bits"]) for r in records}
    before = len(known_shaders), len(records)
    added = 0
    for name, level in levels.items():
        first = added
        for permutation in level.permutations:
            for record, vertex, pixel in predict(level, rules, permutation, args.share):
                key = identity(record), record["bits"]
                if key in known:
                    continue
                known.add(key)
                body = b"".join(record[field] for field, _ in FIELDS)
                pipelines += struct.pack("<Q", digest(body)) + body
                added += 1
                for shader, is_pixel in ((vertex, 0), (pixel, 1)):
                    if shader["hash"] not in known_shaders:
                        known_shaders.add(shader["hash"])
                        shaders += struct.pack("<QI", shader["hash"],
                                               len(shader["code"]) // 4 | is_pixel << 31)
                        shaders += shader["code"]
        print(f"{name}: {len(level.permutations)} permutations, {added - first} new pipelines")
    Path(args.out).mkdir(parents=True, exist_ok=True)
    for name, data in zip(names, (shaders, pipelines)):
        Path(args.out, name).write_bytes(data)
    print(f"{before[0]} + {len(known_shaders) - before[0]} shaders, "
          f"{before[1]} + {added} pipelines in {args.out}")


if __name__ == "__main__":
    main()
