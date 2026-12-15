#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Align English SRT from user-supplied Special Contents media to mounted radio chapters."""
import argparse
from array import array
from collections import defaultdict
from hashlib import sha256
from html import unescape
import io
import json
from math import log1p, sqrt
from pathlib import Path
import re
from statistics import mean, median
import struct
import sys


SAMPLE_RATE = 4000
STEP = 0.02
FRAME_SAMPLES = round(SAMPLE_RATE * STEP)
CHAPTER_NAME = re.compile(r'bgm_(08[0-5])(?:_([a-z]))?\.ogg')
STYLE_TAG = re.compile(r'</?(?:[biu]|font)\b[^>]*>', flags=re.IGNORECASE)


def archive_index(stream):
    size = stream.seek(0, 2)
    stream.seek(0)
    header = stream.read(8)
    if len(header) != 8 or header[:4] != b'LAC\0':
        raise ValueError('Expected the Special Contents grouped BGM.PAK archive')
    count, = struct.unpack_from('<I', header, 4)
    index_end = 8 + count * 40
    if index_end > size:
        raise ValueError('Incomplete BGM archive index')
    groups = defaultdict(dict)
    for _ in range(count):
        entry = stream.read(40)
        name = bytes(255 - ch if ch else 0 for ch in entry[:32]).split(b'\0', 1)[0].decode('cp932').lower()
        match = CHAPTER_NAME.fullmatch(name)
        if match is None:
            continue
        band, suffix = match.groups()
        number = ord(suffix) - ord('a') if suffix else 0
        length, start = struct.unpack_from('<II', entry, 32)
        if start < index_end or start + length > size or number in groups[int(band)]:
            raise ValueError(f'Invalid or duplicate archive chapter {name}')
        groups[int(band)][number] = (start, length)
    if not groups:
        raise ValueError('The archive contains no supported radio chapters')
    return groups


def audio_signature(av, source):
    with av.open(source) as media:
        resampler = av.AudioResampler(format='s16', layout='mono', rate=SAMPLE_RATE)
        origin = None
        samples = array('h')
        for frame in media.decode(audio=0):
            for pcm in resampler.resample(frame):
                if origin is None:
                    origin = pcm.time or 0.0
                samples.frombytes(bytes(pcm.planes[0])[:pcm.samples * 2])
        if origin is None:
            raise ValueError('Media contains no decoded audio')
        for pcm in resampler.resample(None):
            samples.frombytes(bytes(pcm.planes[0])[:pcm.samples * 2])
        envelope = [log1p(sum(map(abs, samples[i:i + FRAME_SAMPLES])) / FRAME_SAMPLES)
                    for i in range(0, len(samples) - FRAME_SAMPLES + 1, FRAME_SAMPLES)]
        return origin, envelope, len(samples) / SAMPLE_RATE


def alignment(chapter, source, expected, radius):
    chapter_origin, signal, _ = chapter
    source_origin, reference, _ = source
    center = round((expected + chapter_origin - source_origin) / STEP)
    search = round(radius / STEP)
    marks = []
    window_size = 110
    for fraction in (0.06, 0.35, 0.68, 0.9):
        start = max(0, min(len(signal) - window_size, round(len(signal) * fraction)))
        window = signal[start:start + window_size]
        if len(window) < window_size:
            continue
        average = mean(window)
        weights = [point - average for point in window]
        power = sum(weight * weight for weight in weights)
        if power < 2:
            continue
        best = (-1.0, 0)
        for shift in range(center - search, center + search + 1):
            offset = start + shift
            if offset < 0 or offset + window_size > len(reference):
                continue
            candidate = reference[offset:offset + window_size]
            average = sum(candidate) / window_size
            denominator = power * sum((point - average) ** 2 for point in candidate)
            if denominator:
                score = sum(point * weight for point, weight in zip(candidate, weights)) / sqrt(denominator)
                best = max(best, (score, shift))
        if best[0] >= 0:
            marks.append(best)
    if len(marks) < 3:
        return None
    scores, shifts = zip(*marks)
    if min(scores) < 0.78 or mean(scores) < 0.86 or max(shifts) - min(shifts) > 2:
        return None
    return median(shifts) * STEP + source_origin - chapter_origin


def read_cues(av, source):
    with av.open(str(source)) as media:
        matches = [track for track in media.streams.subtitles
                   if track.codec_context.name in ('subrip', 'srt') and track.metadata.get('language') == 'eng']
        if len(matches) != 1:
            return []
        cues = []
        for packet in media.demux(matches[0]):
            if not packet.size or packet.pts is None or not packet.duration:
                continue
            begin = round(packet.pts * packet.time_base * 1000)
            end = round((packet.pts + packet.duration) * packet.time_base * 1000)
            text = unescape(STYLE_TAG.sub('', bytes(packet).decode('utf-8'))).strip()
            if end > begin and text:
                cues.append((begin, end, text))
        return sorted(cues)


def rebase(cues, offset, duration):
    offset_ms, duration_ms = round(offset * 1000), int(duration * 1000)
    result = []
    for begin, end, text in cues:
        begin, end = max(0, begin - offset_ms), min(duration_ms, end - offset_ms)
        if end > begin:
            result.append({'begin': begin, 'end': end, 'text': text})
    return result


def prepare(av, installation):
    candidates = []
    for source in sorted((installation / 'Audio Drama').glob('*.mkv')):
        cues = read_cues(av, source)
        if cues:
            candidates.append((source, cues, audio_signature(av, str(source))))
    chapters = []
    with (installation / 'BGM.PAK').open('rb') as archive:
        for band, entries in sorted(archive_index(archive).items()):
            signals = []
            for chapter, (start, length) in sorted(entries.items()):
                archive.seek(start)
                raw = archive.read(length)
                signals.append((chapter, sha256(raw).hexdigest(), audio_signature(av, io.BytesIO(raw))))
            total = sum(signal[2] for _, _, signal in signals)
            elapsed = 0.0
            for chapter, digest, signal in signals:
                duration = signal[2]
                matches = []
                for source, cues, signature in candidates:
                    difference = abs(signature[2] - duration)
                    offsets = set()
                    if abs(signature[2] - total) < 2:
                        offsets.add((elapsed, 2))
                    if difference < 12:
                        offsets.add((0, difference + 1))
                    aligned = next((offset for center, radius in sorted(offsets)
                                    if (offset := alignment(signal, signature, center, radius)) is not None), None)
                    if aligned is not None:
                        matches.append((source, aligned, rebase(cues, aligned, duration)))
                if len(matches) == 1 and matches[0][2]:
                    source, offset, cues = matches[0]
                    chapters.append({'id': band, 'chapter': chapter, 'audioSha256': digest, 'cues': cues})
                    print(f'{band}/{chapter + 1}: {len(cues)} cues, {offset:.3f}s from {source.name}', flush=True)
                else:
                    print(f'{band}/{chapter + 1}: no uniquely aligned captions', file=sys.stderr, flush=True)
                elapsed += duration
    return {'version': 1, 'chapters': chapters}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('installation', type=Path)
    parser.add_argument('destination', type=Path, help='A fresh special.en.json inside the staged data subtitles folder')
    parser.add_argument('--python-modules', type=Path, help='Optional path to a local PyAV installation')
    args = parser.parse_args()
    installation, destination = args.installation.resolve(), args.destination.resolve()
    repository = Path(__file__).resolve().parents[1]
    if destination.is_relative_to(installation) or destination.is_relative_to(repository) or destination.exists():
        parser.error('Choose a fresh output outside the game installation and repository')
    if args.python_modules:
        sys.path.insert(0, str(args.python_modules.resolve()))
    try:
        import av
    except ImportError:
        parser.error('PyAV is required for offline preparation')
    payload = prepare(av, installation)
    if not payload['chapters']:
        parser.error('No uniquely aligned chapters found')
    encoded = json.dumps(payload, ensure_ascii=False, indent=2)
    if len(encoded.encode('utf-8')) > 2_000_000:
        parser.error('Aligned data exceeds the player’s subtitle size limit')
    destination.parent.mkdir(parents=True, exist_ok=True)
    with destination.open('x', encoding='utf-8', newline='\n') as output:
        output.write(encoded + '\n')
    print(f'Prepared captions for {len(payload["chapters"])} chapters in {destination}')


if __name__ == '__main__':
    main()
