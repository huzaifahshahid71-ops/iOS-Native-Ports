"""Reading the game's QOI pictures (TTYD_USER_SHOT_FORMAT=qoi bursts) fast, the same pixels as Pillow.

Pillow's QOI reader is a Python loop: about 1.75 s a 1280x720 picture, so a clip check that read each of an online
row's ~1800 pictures twice held a test slot for over an hour. ffmpeg's QOI decoder (C) gives the same RGB pixels
(the alpha channel, which the checks never use, dropped) in milliseconds; these read through it when it is there
and fall back to Pillow, picture by picture, when it is not or its output doesn't come out one for one.

  open_picture(path)   one picture as a loaded PIL image (RGB for a QOI one; Image.open's own for the others)
  pictures(files, step) files[::step]'s pictures in order, one ffmpeg run streaming them (a generator)
"""

import os
import re
import shutil
import struct
import subprocess

_FF = []


def ffmpeg():
    """ffmpeg's path ($PAPERCUT_FFMPEG, else on PATH, else WinGet's link), or None"""
    if not _FF:
        cands = [os.environ.get("PAPERCUT_FFMPEG"), shutil.which("ffmpeg"),
                 os.path.expandvars(r"%LOCALAPPDATA%\Microsoft\WinGet\Links\ffmpeg.exe")]
        _FF.append(next((c for c in cands if c and os.path.isfile(c)), None))
    return _FF[0]


def qoi_size(path):
    """a QOI file's (width, height) from its header, or None when it isn't one"""
    try:
        with open(path, "rb") as fh:
            head = fh.read(14)
    except OSError:
        return None
    if len(head) < 14 or head[:4] != b"qoif":
        return None
    return struct.unpack(">II", head[4:12])


def _pillow(path):
    from PIL import Image
    im = Image.open(path)
    im.load()
    return im


def _ffmpeg_raw(cmd, size):
    r = subprocess.run(cmd, capture_output=True)
    return r.stdout if r.returncode == 0 and len(r.stdout) == size else None


def open_picture(path):
    """path's picture, loaded: through ffmpeg (RGB) for a QOI file when it is there, else Pillow"""
    wh = qoi_size(path)
    ff = ffmpeg() if wh else None
    if ff:
        from PIL import Image
        raw = _ffmpeg_raw([ff, "-hide_banner", "-loglevel", "error", "-i", path, "-frames:v", "1",
                           "-f", "rawvideo", "-pix_fmt", "rgb24", "-"], wh[0] * wh[1] * 3)
        if raw is not None:
            return Image.frombytes("RGB", wh, raw)
    return _pillow(path)


def pictures(files, step=1):
    """files[::step]'s pictures in order (RGB for QOI ones): QOI files numbered one after another (burst_%05d) and
    all one size are streamed by one ffmpeg run, at full size; any ffmpeg doesn't give, one for one, are read
    picture by picture instead"""
    from PIL import Image
    files = list(files)
    want = files[::step]
    done = 0
    ff = ffmpeg()
    nums = [re.fullmatch(r"burst_(\d{5})\.qoi", os.path.basename(f)) for f in files]
    first = int(nums[0].group(1)) if files and nums[0] else 0
    sizes = {qoi_size(f) for f in files} if ff and files and all(nums) else set()
    if (len(sizes) == 1 and None not in sizes and len({os.path.dirname(f) for f in files}) == 1
            and [int(m.group(1)) for m in nums] == list(range(first, first + len(files)))):
        w, h = sizes.pop()
        size = w * h * 3
        cmd = [ff, "-hide_banner", "-loglevel", "error", "-start_number", str(first),
               "-i", os.path.join(os.path.dirname(files[0]), "burst_%05d.qoi"), "-frames:v", str(len(want))]
        if step > 1:  # (every step-th picture only: the others decoded but not handed over)
            cmd += ["-vf", f"select=not(mod(n\\,{step}))", "-fps_mode", "passthrough"]
        cmd += ["-f", "rawvideo", "-pix_fmt", "rgb24", "-"]
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
        try:
            while done < len(want):
                buf = p.stdout.read(size)
                if len(buf) != size:
                    break
                yield Image.frombytes("RGB", (w, h), buf)
                done += 1
        finally:
            p.stdout.close()
            if p.poll() is None:
                p.kill()
            p.wait()
    for f in want[done:]:
        yield open_picture(f)
