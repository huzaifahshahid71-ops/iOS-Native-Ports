"""Synthesised sounds for new levels, written as 16-bit mono PCM WAV files.

Every sound is computed from its parameters alone, so the same spec gives the same
bytes on every run. tools/port/scene/mission.py writes them into the mod's sounds/
folder and reads them back with snd.read_pcm_wav, as it would a WAV someone recorded.

    python -I tools/port/scene/synth.py hum OUT.wav [--seconds 2 --rate 22050]
    python -I tools/port/scene/synth.py alarm OUT.wav

`hum` is an electrical hum: a fundamental and two harmonics with a slow swell. Its
length is a whole number of periods of every component, so it loops without a click.
`alarm` is a two-tone siren with a short fade at each end.
"""
import argparse
import math
import struct
import sys
import wave

TAU = 2.0 * math.pi


def _clip(value):
    return max(-32768, min(32767, int(round(value * 32767.0))))


def hum(seconds=2.0, rate=22050, base=110.0, level=0.45, swell=0.5):
    """Loopable hum: base, 2 x base and 3 x base, amplitude-modulated at `swell` Hz.
    Every frequency times `seconds` should be an integer so the loop is seamless."""
    count = int(round(seconds * rate))
    out = []
    for i in range(count):
        t = i / rate
        mod = 0.75 + 0.25 * math.sin(TAU * swell * t)
        v = (0.6 * math.sin(TAU * base * t) + 0.3 * math.sin(TAU * 2 * base * t + 0.4)
             + 0.1 * math.sin(TAU * 3 * base * t + 1.1))
        out.append(_clip(level * mod * v))
    return out


def alarm(seconds=1.6, rate=22050, high=880.0, low=660.0, step=0.2, level=0.6, fade=0.02):
    """Two-tone siren: `high` and `low` Hz alternating every `step` seconds, each a
    soft square wave (odd harmonics 1, 3, 5), with `fade` seconds of ramp at both ends."""
    count = int(round(seconds * rate))
    out = []
    phase = 0.0
    for i in range(count):
        t = i / rate
        freq = high if int(t / step) % 2 == 0 else low
        phase += TAU * freq / rate
        v = math.sin(phase) + math.sin(3 * phase) / 3.0 + math.sin(5 * phase) / 5.0
        env = min(1.0, t / fade, (seconds - t) / fade)
        out.append(_clip(level * 0.8 * env * v))
    return out


KINDS = {"hum": hum, "alarm": alarm}


def make(kind, **params):
    """The samples and rate of one synthesised sound."""
    if kind not in KINDS:
        raise ValueError(f"unknown synth kind {kind!r}; known: {', '.join(sorted(KINDS))}")
    rate = int(params.get("rate", 22050))
    return KINDS[kind](**params), rate


def write_wav(path, samples, rate):
    with wave.open(str(path), "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(struct.pack(f"<{len(samples)}h", *samples))


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("kind", choices=sorted(KINDS))
    parser.add_argument("out")
    parser.add_argument("--seconds", type=float)
    parser.add_argument("--rate", type=int, default=22050)
    args = parser.parse_args(argv)
    params = {"rate": args.rate}
    if args.seconds:
        params["seconds"] = args.seconds
    samples, rate = make(args.kind, **params)
    write_wav(args.out, samples, rate)
    print(f"{args.out}: {len(samples)} samples at {rate} Hz")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
