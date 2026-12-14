import array
import base64
import binascii
import functools
import hashlib
import io
import math
import re
import struct
import sys
import wave
from pathlib import Path

from tools.port.editor.mission_logic import lua_table
from tools.port.scene import synth

PRESETS = {"hum": "Ventilation hum", "alarm": "Alarm pulse"}
MAX_CLIP = 12 * 1024 * 1024
MAX_LIBRARY = 32 * 1024 * 1024
ACTIONS = ("sound_play", "sound_stop", "sound_toggle")


def emitters(project):
    return [item for item in project.get("objects", ()) if item.get("kind") == "Sound"]


def clip_keys(project):
    clips = {o["clip"] for o in emitters(project)}
    for prefab in project.get("prefabs", {}).values():
        clips.update(o["clip"] for o in prefab["members"] if o.get("kind") == "Sound")
    return clips


def content_key(key):
    return isinstance(key, str) and re.fullmatch("[0-9a-f]{64}", key) is not None


def validate_item(item):
    if not isinstance(item.get("clip"), str) or item["clip"] not in PRESETS and not content_key(item["clip"]):
        raise ValueError(f"Choose an audio clip for {item['name']}.")
    label = item.get("clipName", "")
    if not isinstance(label, str) or len(label) > 80 or label and not label.isprintable():
        raise ValueError("Choose an audio clip with a printable name.")
    if item.get("spread") not in ("point", "room") or any(type(item.get(k)) is not bool for k in ("enabled", "loop")):
        raise ValueError(f"Choose the playback settings for {item['name']}.")
    for key, low, high in (("volume", 0, 2), ("range", 20, 50000), ("fade", 0, 30)):
        n = item.get(key)
        if type(n) not in (int, float) or not low <= n <= high:
            raise ValueError(f"{item['name']} needs {key} between {low} and {high}.")


def pcm(data):
    if not 44 <= len(data) <= MAX_CLIP:
        raise ValueError("Choose a PCM WAV up to 12 MiB.")
    try:
        with wave.open(io.BytesIO(data), "rb") as wav:
            channels, width, rate, frames = wav.getnchannels(), wav.getsampwidth(), wav.getframerate(), wav.getnframes()
            if wav.getcomptype() != "NONE" or channels not in (1, 2) or width not in (1, 2, 3, 4) or not 8000 <= rate <= 96000:
                raise ValueError("Choose mono or stereo PCM WAV at 8–96 kHz.")
            raw = wav.readframes(min(frames, MAX_CLIP // (channels * width)))
            if not frames or len(raw) != frames * channels * width:
                raise ValueError("The WAV contains an incomplete sample.")
            return channels, width, rate, raw
    except (EOFError, wave.Error, struct.error) as exc:
        raise ValueError("Choose an uncompressed PCM WAV file.") from exc


def import_clip(path):
    if path.stat().st_size > MAX_CLIP:
        raise ValueError("Choose a PCM WAV up to 12 MiB.")
    data = path.read_bytes()
    channels, width, rate, raw = pcm(data)
    key = hashlib.sha256(data).hexdigest()
    return key, base64.b64encode(data).decode("ascii"), len(raw) / (channels * width * rate)


def validate_library(project):
    sources = project.get("audioSources", {})
    if not isinstance(sources, dict) or set(sources) != clip_keys(project) - PRESETS.keys():
        raise ValueError("The project must contain the WAV source of each imported clip.")
    total = 0
    for key, value in sources.items():
        if not content_key(key) or not isinstance(value, str) or len(value) > (MAX_CLIP + 2) // 3 * 4:
            raise ValueError("The imported WAV source is invalid.")
        try:
            data = base64.b64decode(value, validate=True)
        except (ValueError, binascii.Error) as exc:
            raise ValueError("The imported WAV source is invalid.") from exc
        if hashlib.sha256(data).hexdigest() != key:
            raise ValueError("The imported WAV differs from its fingerprint.")
        pcm(data)
        total += len(data)
    if total > MAX_LIBRARY:
        raise ValueError("Use up to 32 MiB of imported WAV audio per project.")


@functools.lru_cache(maxsize=2)
def preset_clip(key):
    samples, rate = synth.make(key)
    output = io.BytesIO()
    with wave.open(output, "wb") as wav:
        wav.setparams((1, 2, rate, 0, "NONE", "not compressed"))
        wav.writeframes(struct.pack(f"<{len(samples)}h", *samples))
    return output.getvalue()


def clip_data(clip, sources):
    return preset_clip(clip) if clip in PRESETS else base64.b64decode(sources[clip], validate=True)


def filename(clip):
    if clip not in PRESETS and not content_key(clip):
        raise ValueError("Invalid sound clip.")
    return "editor_" + clip + ".wav"


def write_clips(project, directory):
    rows = []
    for clip in sorted({o["clip"] for o in emitters(project)}):
        directory.mkdir(exist_ok=True, parents=True)
        name = filename(clip)
        (directory / name).write_bytes(clip_data(clip, project.get("audioSources", {})))
        rows.append(dict(name=name[:-4], wav="sounds/" + name))
    return rows


def script(project, level_id, rooms):
    entries = {}
    for item in emitters(project):
        room = rooms.get(item["id"], "").rsplit("\\", 1)[-1]
        if item["spread"] == "room" and not room:
            raise ValueError(f"Place {item['name']} inside a room.")
        entries[item["id"]] = dict(file="levels/" + level_id + "/sounds/" + filename(item["clip"]), volume=item["volume"],
                                   range=item["range"], fade=item["fade"], loop=item["loop"], enabled=item["enabled"],
                                   room=room if item["spread"] == "room" else "", x=item["x"], y=item["y"], z=item["z"])
    return "local editorSounds = " + lua_table(entries) + "\n" + Path(__file__).with_name("sound.lua").read_text(encoding="utf-8")


def gains(item, listener, right, room_match=True):
    volume = item["volume"]
    if item["spread"] == "room":
        return (volume, volume) if room_match else (0, 0)
    delta = [item[k] - value for k, value in zip(("x", "y", "z"), listener)]
    distance = math.hypot(*delta)
    attenuation = max(0, 1 - distance / item["range"]) ** 2
    pan = min(1, max(-1, sum(d * v for d, v in zip(delta, right)) / distance)) if distance > 1 else 0
    return tuple(volume * attenuation * min(1.25, max(.15, 1 + sign * pan * .65)) for sign in (-1, 1))


def audition_wav(data, gain, target, cancelled=None):
    channels, width, rate, raw = pcm(data)
    step = 8192 * channels * width
    with wave.open(str(target), "wb") as wav:
        wav.setparams((2, 2, rate, 0, "NONE", "not compressed"))
        for start in range(0, len(raw), step):
            if cancelled and cancelled.is_set():
                break
            block = raw[start:start+step]
            if width == 2:
                values = array.array("h", block)
                if sys.byteorder != "little":
                    values.byteswap()
            elif width == 1:
                values = [(v - 128) << 8 for v in block]
            else:
                values = [int.from_bytes(block[i:i+width], "little", signed=True) >> (8 * width - 16) for i in range(0, len(block), width)]
            stereo = array.array("h")
            for i in range(0, len(values), channels):
                stereo.append(min(32767, max(-32768, round(values[i] * gain[0]))))
                stereo.append(min(32767, max(-32768, round(values[i + channels - 1] * gain[1]))))
            if sys.byteorder != "little":
                stereo.byteswap()
            wav.writeframesraw(stereo.tobytes())
    return target


def clip_info(data):
    channels, width, rate, raw = pcm(data)
    count = len(raw) // (width * channels)
    bins = []
    for i in range(128):
        start = min(count - 1, i * count // 128)
        end = max(start + 1, (i + 1) * count // 128)
        peak = 0
        for frame in range(start, end, max(1, (end - start) // 96)):
            for ch in range(channels):
                pos = (frame * channels + ch) * width
                value = raw[pos] - 128 if width == 1 else int.from_bytes(raw[pos:pos+width], "little", signed=True)
                peak = max(peak, abs(value))
        bins.append(round(peak / (1 << (width * 8 - 1)), 4))
    return dict(seconds=count / rate, channels=channels, rate=rate, bits=width * 8, peaks=bins)
