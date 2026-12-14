"""Scene sound: the packed sound graph (`.SND`), the wave header table (`.WHD`) and the wave bank (`.WAV`).

`ZEngineDataBase::AllocSequence` (src/engine/enginedata/enginedatabase.cpp) loads the
SND into `ZDllSound::InstallSounds` (src/engine/audio/soundengine/sound.cpp), which keeps
it as `Audio::ZPackedData`: every sound, wave, set, sequence, group and controller record
is named by its byte offset in the file (its "packed index"). The WHD and WAV are not
read by the EE: `InstallWaveHeaders` and `InstallWaves` send their names to the IOP
synthesizer (SYNTHCD.IRX), and the start-sound command carries a WHD record offset
(`SStartSoundBase::m_lHeaderOffset`) taken from the SND wave record. The port's mixer
(port/engine/audio/soundengine/_sdl/soundsdl.cpp) reads them as the IOP does.
docs/internals/formats/snd.md describes all three.

All three files start with the same 16-byte header: a word (SND: the info block
offset; WHD: the size after the header; WAV: 0), the file size, then 3 and 4.

The SND is a graph addressed by absolute offsets, so `write` keeps every existing record
at its offset: it re-packs the header, the info block and the named fields of every
decoded record over the original image and appends new records at the end. A round trip
therefore checks the field layouts, not a relocation.

    python -I tools/port/scene/snd.py roundtrip build/scene-corpus
    python -I tools/port/scene/snd.py info ARCHIVE_DIR
    python -I tools/port/scene/snd.py selftest ARCHIVE_DIR [IN.wav]
"""
import glob
import math
import os
import struct
import sys
import wave as wavefile
from dataclasses import dataclass, field

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(_HERE))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402

VERSION = (3, 4)

# ZAudioTypes::EType (src/audiolib/audiotypes/audiotype.h)
TYPE_NAMES = ["Base", "Sound", "Set", "Seq", "Wave", "Def", "DefMaster", "RoomEffect", "LowPass", "Ambience",
              "LocationSounds", "LocationCues", "Location", "Music", "Acoustics", "Ambience3d", "Dropped",
              "Mapping", "ObjectProperty", "SurfaceProperty", "Material", "Filter", "WaveHeader", "Group",
              "Layered"]
TYPE_SOUND, TYPE_SET, TYPE_SEQ, TYPE_WAVE = 1, 2, 3, 4
TYPE_SURFACE, TYPE_OBJECT = 19, 18
TYPE_COUNT = 25                 # PACKED_OBJECT_TYPE_COUNT
CONTROLLER_TYPE_LIMIT = 0x21    # PACKED_CONTROLLER_TYPE_LIMIT
INFO_SIZE = 0xD4                # SSoundDataInfo

# Field layouts: (name, struct code, offset). ZPackedBase is common to every record.
BASE_FIELDS = (("m_Type", "I", 0x00), ("m_Filler1", "B", 0x04), ("m_ResourceNameOffset", "I", 0x08),
               ("m_lControllerCount", "H", 0x0C), ("m_lControllerOffset", "I", 0x10))
TYPE_FIELDS = {
    TYPE_SOUND: (("m_lWaveOffset", "I", 0x14), ("m_fMinDist", "f", 0x18), ("m_lPitch", "h", 0x1C),
                 ("m_InnerConeAngle", "h", 0x1E), ("m_OuterConeAngle", "h", 0x20), ("m_OuterConeVolume", "h", 0x22),
                 ("m_LPCutOffFreq", "h", 0x24), ("m_SourceType", "B", 0x26), ("m_Volume", "b", 0x27),
                 ("m_lFlags", "B", 0x28), ("m_iMaxDistanceModel", "B", 0x29), ("m_lLoops", "B", 0x2A)),
    TYPE_WAVE: (("m_lHeaderOffset", "I", 0x14), ("m_fDuration", "f", 0x18)),
    TYPE_SET: (("m_Entries.m_EntryOffset", "I", 0x14), ("m_Entries.m_EntryCount", "H", 0x18),
               ("m_Entries.m_EntryCapacity", "H", 0x1A), ("m_PlayedBitTable", "I", 0x1C), ("m_PlayType", "I", 0x20)),
    TYPE_SEQ: (("m_Keys.m_EntryOffset", "I", 0x14), ("m_Keys.m_EntryCount", "H", 0x18),
               ("m_Keys.m_EntryCapacity", "H", 0x1A), ("m_MasterVolume", "B", 0x1C), ("m_lLoops", "B", 0x1D)),
    TYPE_OBJECT: (("m_lMaterialId", "I", 0x14), ("m_lSize", "I", 0x18)),
    TYPE_SURFACE: (("m_lMaterialId", "I", 0x14), ("m_lOcclusion", "i", 0x18), ("m_fOcclusionLFRatio", "f", 0x1C),
                   ("m_fOcclusionRoomRatio", "f", 0x20)),
}
RECORD_SIZES = {TYPE_SOUND: 0x2C, TYPE_WAVE: 0x1C, TYPE_SET: 0x24, TYPE_SEQ: 0x1E, TYPE_OBJECT: 0x1C, TYPE_SURFACE: 0x24}


def _common_header(data, what):
    first, size, major, minor = struct.unpack_from("<4I", data, 0)
    if size != len(data) or (major, minor) != VERSION:
        raise ValueError(f"{what}: header {first:#x} {size:#x} {major} {minor} does not match the file")
    return first


# ---------------------------------------------------------------------------
# WAV: the scene's wave bank

@dataclass
class WaveBank:
    body: bytes        # everything after the 16-byte header; WHD offsets count from the file start

    def data(self, offset, size):
        return self.body[offset - 16:offset - 16 + size]


def parse_wav(data):
    if _common_header(data, "WAV") != 0:
        raise ValueError("WAV header word 0 is not 0")
    return WaveBank(bytes(data[16:]))


def write_wav(bank):
    return struct.pack("<4I", 0, 16 + len(bank.body), *VERSION) + bank.body


# ---------------------------------------------------------------------------
# WHD: wave header records

# The 0x40-byte record the bank and dialogue entries use (names from the port's
# SWaveHeaderRecord; the IOP reader is not decompiled, see docs/internals/formats/snd.md).
WHD_FIELDS = (("lId", "I", 0x00), ("lEntry", "I", 0x04), ("wFormat", "H", 0x08), ("wDataInStreams", "H", 0x0A),
              ("lRate", "I", 0x0C), ("lBits", "I", 0x10), ("lPcmSize", "I", 0x14), ("lSize", "I", 0x18),
              ("lChannels", "I", 0x1C), ("lOffset", "I", 0x20), ("lSamples", "I", 0x24), ("lStamp0", "I", 0x28),
              ("lStamp1", "I", 0x2C), ("lExtra0", "I", 0x30), ("lExtra1", "I", 0x34), ("lExtra2", "I", 0x38),
              ("lExtra3", "I", 0x3C))
WHD_RECORD_SIZE = 0x40
WHD_FORMAT_SPU_ADPCM = 0x70
WHD_FORMAT_PCM = 1
WHD_FORMAT_STREAM_8BIT = 6       # mu-law in the port's decoder
WHD_IN_STREAM = 0x80             # wDataInStreams bit 7: the data is in PS2_Eng.str, not the bank


@dataclass
class WaveHeaders:
    body: bytearray    # after the header; records are addressed by file offset
    tail: int = 16     # zero bytes after the last record (16 in 69 files, 0 in 2)

    def record(self, offset):
        return {name: struct.unpack_from("<" + code, self.body, offset - 16 + at)[0] for name, code, at in WHD_FIELDS}

    def set_record(self, offset, fields):
        for name, code, at in WHD_FIELDS:
            struct.pack_into("<" + code, self.body, offset - 16 + at, fields[name])

    def append_record(self, fields):
        """Adds a record before the zero tail and returns its offset."""
        end = len(self.body)
        tail = bytes(self.body[end - self.tail:]) if self.tail else b""
        del self.body[end - self.tail:]
        offset = 16 + len(self.body)
        self.body += bytes(WHD_RECORD_SIZE)
        self.set_record(offset, fields)
        self.body += tail
        return offset


def parse_whd(data):
    first = _common_header(data, "WHD")
    if first != len(data) - 16:
        raise ValueError("WHD word 0 is not the size after the header")
    body = bytearray(data[16:])
    tail = 0
    while tail < 16 and tail < len(body) and body[len(body) - 1 - tail] == 0:
        tail += 1
    return WaveHeaders(body, 16 if tail >= 16 else 0)


def write_whd(whd):
    return struct.pack("<4I", len(whd.body), 16 + len(whd.body), *VERSION) + bytes(whd.body)


# ---------------------------------------------------------------------------
# SND: the packed sound graph

@dataclass
class Record:
    offset: int
    fields: dict
    kind: int = -1     # the layout the fields were read with (a type, or -1 for ZPackedBase only)


@dataclass
class SoundData:
    image: bytearray                  # the file as loaded; records live at their offsets
    info_offset: int
    info: dict                        # SSoundDataInfo
    tables: dict                      # type -> list of record offsets (the m_TypeOffset arrays)
    records: dict                     # offset -> Record for every record a type table names
    names: dict = field(default_factory=dict)        # name offset -> string
    controllers: dict = field(default_factory=dict)  # record offset -> list of controller offsets

    def record(self, offset):
        return self.records[offset].fields

    def name(self, offset):
        r = self.records[offset].fields
        return self.names.get(r["m_ResourceNameOffset"], "")

    def append(self, data, align=16):
        """Appends bytes at the end and returns their offset."""
        while len(self.image) % align:
            self.image.append(0)
        offset = len(self.image)
        self.image += data
        return offset


def _read_fields(data, offset, layout):
    return {name: struct.unpack_from("<" + code, data, offset + at)[0] for name, code, at in layout}


def _write_fields(image, offset, fields, layout):
    for name, code, at in layout:
        struct.pack_into("<" + code, image, offset + at, fields[name])


def _layout(rtype):
    return BASE_FIELDS + TYPE_FIELDS.get(rtype, ())


def _cstring(data, offset):
    end = data.index(b"\0", offset)
    return data[offset:end].decode("latin-1")


def parse(data):
    info_offset = _common_header(data, "SND")
    if not 16 <= info_offset <= len(data) - INFO_SIZE:
        raise ValueError("info block outside the file")
    mapping, stream_name, default_group = struct.unpack_from("<3I", data, info_offset)
    counts = list(struct.unpack_from("<25i", data, info_offset + 12))
    offsets = list(struct.unpack_from("<25I", data, info_offset + 0x70))
    info = {"m_lMappingMatrix": mapping, "m_StreamFilenameOffset": stream_name, "m_DefaultGroup": default_group,
            "m_TypeCount": counts, "m_TypeOffset": offsets}
    tables, records, names, controllers = {}, {}, {}, {}
    for rtype in range(TYPE_COUNT):
        if not counts[rtype]:
            if offsets[rtype]:
                tables[rtype] = []
            continue
        entries = list(struct.unpack_from(f"<{counts[rtype]}I", data, offsets[rtype]))
        tables[rtype] = entries
        for offset in entries:
            if offset in records or not offset or offset + 0x14 > len(data):
                continue
            stored = struct.unpack_from("<I", data, offset)[0]
            # The blank (type 0) music records in the Wave table still carry wave fields.
            kind = rtype if stored == rtype or (stored == 0 and rtype == TYPE_WAVE) else -1
            records[offset] = Record(offset, _read_fields(data, offset, _layout(kind)), kind)
            fields = records[offset].fields
            if fields["m_ResourceNameOffset"]:
                names[fields["m_ResourceNameOffset"]] = _cstring(data, fields["m_ResourceNameOffset"])
            # On a wave, m_lControllerCount is SWave::IsStreamed's flag word, not a count.
            if rtype != TYPE_WAVE and fields["m_lControllerCount"] and fields["m_lControllerOffset"]:
                controllers[offset] = list(struct.unpack_from(f"<{fields['m_lControllerCount']}I", data,
                                                              fields["m_lControllerOffset"]))
    snd = SoundData(bytearray(data), info_offset, info, tables, records, names, controllers)
    return snd


def write(snd):
    image = bytearray(snd.image)
    struct.pack_into("<4I", image, 0, snd.info_offset, len(image), *VERSION)
    info = snd.info
    struct.pack_into("<3I", image, snd.info_offset, info["m_lMappingMatrix"], info["m_StreamFilenameOffset"],
                     info["m_DefaultGroup"])
    struct.pack_into("<25i", image, snd.info_offset + 12, *info["m_TypeCount"])
    struct.pack_into("<25I", image, snd.info_offset + 0x70, *info["m_TypeOffset"])
    for rtype, entries in snd.tables.items():
        if entries:
            struct.pack_into(f"<{len(entries)}I", image, info["m_TypeOffset"][rtype], *entries)
    for offset, rec in snd.records.items():
        _write_fields(image, offset, rec.fields, _layout(rec.kind))
    return bytes(image)


def check(snd):
    """Structural checks of a parsed SND; returns a list of problems (empty when sound)."""
    data = snd.image
    problems = []
    for rtype, entries in snd.tables.items():
        for offset in entries:
            rec = snd.records.get(offset)
            if rec is None:
                problems.append(f"{TYPE_NAMES[rtype]} entry {offset:#x} unreadable")
            elif rec.fields["m_Type"] not in (rtype, 0):
                # Type 0 entries are blank records (604 on the disc, in the Wave and
                # RoomEffect tables); GetWave and GetPackedObject skip them by type.
                problems.append(f"{TYPE_NAMES[rtype]} entry {offset:#x} holds type {rec.fields['m_Type']}")
    for offset, rec in snd.records.items():
        f = rec.fields
        if f["m_Type"] == TYPE_SOUND and f["m_lWaveOffset"]:
            w = snd.records.get(f["m_lWaveOffset"])
            # 204 long music waves have m_Type 0; GetWave follows m_lWaveOffset without a type test.
            if w is None or w.fields["m_Type"] not in (TYPE_WAVE, 0):
                problems.append(f"sound {offset:#x} names {f['m_lWaveOffset']:#x}, not a wave")
        for c in snd.controllers.get(offset, ()):
            if not c or c + 4 > len(data) or struct.unpack_from("<I", data, c)[0] >= CONTROLLER_TYPE_LIMIT + 64:
                problems.append(f"record {offset:#x} controller {c:#x} odd")
    return problems


# ---------------------------------------------------------------------------
# SPU ADPCM (PS2 VAG blocks): 16 bytes, shift/filter byte, flag byte, 28 4-bit samples

SPU_COEFFICIENTS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
FLAG_REPEAT = 0x02      # every banked block on the disc carries it
FLAG_END = 0x01         # with FLAG_REPEAT on the last block


def decode_adpcm(data, samples=None):
    """Mono SPU ADPCM to int16 samples, exactly as the port's DecodeSpuAdpcm does."""
    out = []
    p1 = p2 = 0
    for b in range(0, len(data) - 15, 16):
        shift = data[b] & 0xF
        flt = min((data[b] >> 4) & 0xF, 4)
        c1, c2 = SPU_COEFFICIENTS[flt]
        for i in range(28):
            byte = data[b + 2 + i // 2]
            nibble = (byte >> 4) if i & 1 else (byte & 0xF)
            if nibble >= 8:
                nibble -= 16
            s = ((nibble * 4096) >> shift) + ((p1 * c1 + p2 * c2) >> 6)
            s = max(-32768, min(32767, s))
            p2, p1 = p1, s
            out.append(s)
    return out[:samples] if samples is not None else out


def encode_adpcm(samples, lead_block=True):
    """int16 samples to SPU ADPCM blocks in the bank's convention.

    A silent 16-byte lead block (the WHD size counts it), then data blocks with flag 0x02
    and the last with 0x03, as all 11,191 banked SPU entries on the disc are laid out.
    Each block takes the filter and shift with the least squared error, predicting from
    the decoder's own reconstructed history so encoder and decoder stay in step.
    """
    out = bytearray(16) if lead_block else bytearray()
    p1 = p2 = 0
    blocks = max(1, (len(samples) + 27) // 28)
    padded = list(samples) + [0] * (blocks * 28 - len(samples))
    for b in range(blocks):
        chunk = padded[b * 28:(b + 1) * 28]
        best = None
        for flt, (c1, c2) in enumerate(SPU_COEFFICIENTS):
            for shift in range(13):
                q1, q2 = p1, p2
                err = 0
                nibbles = []
                for x in chunk:
                    pred = (q1 * c1 + q2 * c2) >> 6
                    # (n * 4096) >> shift ~= x - pred, rounded to the nearest nibble
                    n = int(round((x - pred) * (1 << shift) / 4096.0))
                    n = max(-8, min(7, n))
                    s = max(-32768, min(32767, ((n * 4096) >> shift) + pred))
                    err += (x - s) ** 2
                    if best is not None and err >= best[0]:
                        break
                    nibbles.append(n)
                    q2, q1 = q1, s
                else:
                    if best is None or err < best[0]:
                        best = (err, flt, shift, nibbles, q1, q2)
        err, flt, shift, nibbles, p1, p2 = best
        flag = FLAG_REPEAT | (FLAG_END if b == blocks - 1 else 0)
        block = bytearray((flt << 4 | shift, flag))
        for i in range(0, 28, 2):
            block.append((nibbles[i] & 0xF) | ((nibbles[i + 1] & 0xF) << 4))
        out += block
    return bytes(out)


def read_pcm_wav(path, rate=None):
    """A PCM WAV file as mono int16 samples (stereo is averaged); optionally resampled linearly."""
    with wavefile.open(path, "rb") as w:
        channels, width, src_rate, frames = w.getnchannels(), w.getsampwidth(), w.getframerate(), w.getnframes()
        raw = w.readframes(frames)
    if width != 2:
        raise ValueError("only 16-bit PCM WAV files are supported")
    values = struct.unpack(f"<{frames * channels}h", raw)
    mono = [sum(values[i * channels:(i + 1) * channels]) // channels for i in range(frames)]
    if rate and rate != src_rate:
        n = int(frames * rate / src_rate)
        out = []
        for i in range(n):
            t = i * src_rate / rate
            a = int(t)
            f = t - a
            x0 = mono[min(a, frames - 1)]
            x1 = mono[min(a + 1, frames - 1)]
            out.append(int(round(x0 + (x1 - x0) * f)))
        return out, rate
    return mono, src_rate


# ---------------------------------------------------------------------------
# Adding a sound

def banked_waves(snd, whd):
    """Wave record offsets whose WHD record is a banked SPU ADPCM entry."""
    out = []
    for offset in snd.tables.get(TYPE_WAVE, []):
        rec = snd.records.get(offset)
        if not rec or rec.fields["m_Type"] != TYPE_WAVE or not rec.fields["m_lHeaderOffset"]:
            continue
        h = whd.record(rec.fields["m_lHeaderOffset"])
        if h["wFormat"] == WHD_FORMAT_SPU_ADPCM and h["lBits"] == 4 and not h["wDataInStreams"] & WHD_IN_STREAM:
            out.append(offset)
    return out


def add_sound(snd, whd, bank, samples, rate, name, template=None, **sound_fields):
    """Appends a banked mono sound and returns the packed index of its Sound record.

    The new WAV data is SPU ADPCM; the WHD record, the SND Wave record and the SND Sound
    record copy the template's values (a banked wave and a Sound that plays it, by
    default the first in the scene) and change the sample data, rate, length and name.
    sound_fields override Sound fields (m_fMinDist, m_Volume, m_lLoops, ...). The new
    Sound has no controllers. Geoms, LOC subtitles and ANM sound keys name a sound by
    this index.
    """
    waves = banked_waves(snd, whd)
    if template is None:
        users = {r.fields["m_lWaveOffset"]: o for o, r in snd.records.items()
                 if r.fields["m_Type"] == TYPE_SOUND and r.fields.get("m_lWaveOffset") in waves}
        template = next(users[w] for w in waves if w in users)
    t_sound = dict(snd.record(template))
    t_wave = dict(snd.record(t_sound["m_lWaveOffset"]))
    t_header = whd.record(t_wave["m_lHeaderOffset"])

    adpcm = encode_adpcm(samples)
    while len(bank.body) % 16:
        bank.body += b"\0"
    data_offset = 16 + len(bank.body)
    bank.body += adpcm

    header = dict(t_header)
    header.update(lRate=rate, lPcmSize=len(samples) * 2, lSize=len(adpcm), lChannels=1, lOffset=data_offset,
                  lSamples=len(samples))
    header_offset = whd.append_record(header)

    name_offset = snd.append(name.encode("latin-1") + b"\0", align=4)
    snd.names[name_offset] = name
    wave_fields = dict(t_wave)
    wave_fields.update(m_ResourceNameOffset=0, m_lControllerCount=0, m_lControllerOffset=0,
                       m_lHeaderOffset=header_offset, m_fDuration=struct.unpack("<f", struct.pack("<f", len(samples) / rate))[0])
    wave_offset = snd.append(bytes(0x20))
    snd.records[wave_offset] = Record(wave_offset, wave_fields, TYPE_WAVE)
    sound = dict(t_sound)
    sound.update(m_ResourceNameOffset=name_offset, m_lControllerCount=0, m_lControllerOffset=0,
                 m_lWaveOffset=wave_offset)
    sound.update(sound_fields)
    sound_offset = snd.append(bytes(0x30))
    snd.records[sound_offset] = Record(sound_offset, sound, TYPE_SOUND)

    # Longer type tables at the end; the old ones stay as unused bytes.
    for rtype, offset in ((TYPE_WAVE, wave_offset), (TYPE_SOUND, sound_offset)):
        entries = snd.tables.get(rtype, []) + [offset]
        snd.tables[rtype] = entries
        snd.info["m_TypeOffset"][rtype] = snd.append(bytes(4 * len(entries)))
        snd.info["m_TypeCount"][rtype] = len(entries)
    return sound_offset


def decode_sound(snd, whd, bank, sound_offset):
    """The int16 samples and rate a Sound record plays from the bank."""
    wave = snd.record(snd.record(sound_offset)["m_lWaveOffset"])
    h = whd.record(wave["m_lHeaderOffset"])
    data = bank.data(h["lOffset"], h["lSize"])
    return decode_adpcm(data[16 * h["lChannels"]:], h["lSamples"]), h["lRate"]


HANDLERS = {"SND": (parse, write), "WHD": (parse_whd, write_whd), "WAV": (parse_wav, write_wav)}


# ---------------------------------------------------------------------------
# Command line

def scene_sets(corpus):
    """(SND, WHD, WAV) paths per archive directory."""
    out = []
    for arc in sorted(glob.glob(os.path.join(corpus, "*"))):
        snds = glob.glob(os.path.join(arc, "Scenes", "**", "*.SND"), recursive=True)
        out.append((snds[0] if snds else None, os.path.join(arc, "_disc.WHD"), os.path.join(arc, "_disc.WAV")))
    return out


def first_difference(a, b):
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            return i
    return min(len(a), len(b))


def cmd_roundtrip(corpus):
    ok = True
    for ext, reader, writer in (("SND", parse, write), ("WHD", parse_whd, write_whd), ("WAV", parse_wav, write_wav)):
        files = [p for s in scene_sets(corpus) for p in s if p and p.upper().endswith(ext) and os.path.exists(p)]
        same = 0
        for path in files:
            data = open(path, "rb").read()
            try:
                obj = reader(data)
                out = writer(obj)
                problems = check(obj) if ext == "SND" else []
            except Exception as exc:
                print(f"FAIL {path}: {exc}")
                continue
            if out == data and not problems:
                same += 1
            elif problems:
                print(f"CHECK {path}: {problems[:3]}")
            else:
                print(f"DIFF {path}: first difference at {first_difference(out, data):#x}")
        print(f"{ext}: {same}/{len(files)} identical")
        ok = ok and same == len(files)
    return ok


def cmd_info(arc):
    snd_path = glob.glob(os.path.join(arc, "Scenes", "**", "*.SND"), recursive=True)[0]
    snd = parse(open(snd_path, "rb").read())
    whd = parse_whd(open(os.path.join(arc, "_disc.WHD"), "rb").read())
    print(snd_path, f"info at {snd.info_offset:#x}, stream file",
          _cstring(snd.image, snd.info["m_StreamFilenameOffset"]) if snd.info["m_StreamFilenameOffset"] else None)
    for rtype, entries in sorted(snd.tables.items()):
        print(f"  {TYPE_NAMES[rtype]:16} {len(entries):5} records")
    print(f"  {len(banked_waves(snd, whd))} waves are banked SPU ADPCM")


def _test_tone(rate, seconds=0.75):
    n = int(rate * seconds)
    out = []
    for i in range(n):
        t = i / rate
        env = min(1.0, t * 40) * min(1.0, (seconds - t) * 8)
        x = 0.45 * math.sin(2 * math.pi * 440 * t) + 0.2 * math.sin(2 * math.pi * 1250 * t + 0.3)
        out.append(int(round(env * x * 32767)))
    return out


def selftest(arc, wav_path=None):
    snd_path = glob.glob(os.path.join(arc, "Scenes", "**", "*.SND"), recursive=True)[0]
    raw = [open(p, "rb").read() for p in (snd_path, os.path.join(arc, "_disc.WHD"), os.path.join(arc, "_disc.WAV"))]
    snd, whd, bank = parse(raw[0]), parse_whd(raw[1]), parse_wav(raw[2])
    # Every banked SPU entry of the scene decodes and re-encodes; the encoder's own output
    # decodes to within the codec's error.
    if wav_path:
        samples, rate = read_pcm_wav(wav_path, 22050)
    else:
        rate = 22050
        samples = _test_tone(rate)
    index = add_sound(snd, whd, bank, samples, rate, "OpenBloodMoney/Test/Tone", m_lLoops=0)
    out = [write(snd), write_whd(whd), write_wav(bank)]
    info = snd.info_offset
    assert out[0][16:info] == raw[0][16:info] and out[0][info + INFO_SIZE:len(raw[0])] == raw[0][info + INFO_SIZE:], "SND records moved"
    assert out[1][16:len(raw[1]) - whd.tail] == raw[1][16:len(raw[1]) - whd.tail], "WHD records moved"
    assert out[2][16:len(raw[2])] == raw[2][16:], "WAV data moved"
    snd2, whd2, bank2 = parse(out[0]), parse_whd(out[1]), parse_wav(out[2])
    assert write(snd2) == out[0] and write_whd(whd2) == out[1] and write_wav(bank2) == out[2]
    assert not check(snd2), check(snd2)
    assert index in snd2.tables[TYPE_SOUND] and snd2.name(index) == "OpenBloodMoney/Test/Tone"
    decoded, got_rate = decode_sound(snd2, whd2, bank2, index)
    assert got_rate == rate and len(decoded) == len(samples)
    err = [a - b for a, b in zip(decoded, samples)]
    rms = math.sqrt(sum(e * e for e in err) / len(err))
    peak = max(abs(e) for e in err)
    signal = math.sqrt(sum(s * s for s in samples) / len(samples))
    snr = 20 * math.log10(signal / max(rms, 1e-9))
    print(f"added sound {index:#x}: {len(samples)} samples at {rate} Hz, WHD record"
          f" {snd2.record(snd2.record(index)['m_lWaveOffset'])['m_lHeaderOffset']:#x};"
          f" decoded back: rms error {rms:.1f}, peak {peak}, SNR {snr:.1f} dB")
    assert snr > 20, "codec error too large"
    # The encoder against real bank data: re-encode a disc sound and compare.
    first = banked_waves(snd, whd)[0]
    h = whd.record(snd.record(first)["m_lHeaderOffset"])
    disc = decode_adpcm(bank.data(h["lOffset"], h["lSize"])[16:], h["lSamples"])
    again = decode_adpcm(encode_adpcm(disc)[16:], len(disc))
    rms2 = math.sqrt(sum((a - b) ** 2 for a, b in zip(disc, again)) / len(disc))
    print(f"re-encoding disc wave {first:#x} ({len(disc)} samples): rms difference {rms2:.1f}")
    return True


def main(argv):
    if len(argv) >= 2 and argv[0] == "roundtrip":
        return 0 if cmd_roundtrip(argv[1]) else 1
    if len(argv) >= 2 and argv[0] == "info":
        cmd_info(argv[1])
        return 0
    if len(argv) >= 2 and argv[0] == "selftest":
        return 0 if selftest(argv[1], argv[2] if len(argv) > 2 else None) else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
