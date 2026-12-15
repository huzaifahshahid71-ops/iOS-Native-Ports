"""Read existing ISO9660 root extents and replace same-size files in a copy.

No filesystem is remastered. The original sectors, UDF descriptors, directory
records, timestamps, file order, padding, and unrelated files are preserved.
"""

from dataclasses import dataclass
import hashlib
import os
from pathlib import Path
import shutil
import tempfile

BLOCK = 2048
CHUNK = 8 * 1024 * 1024


def both_endian(data, offset, width):
    little = int.from_bytes(data[offset:offset + width], "little")
    big = int.from_bytes(data[offset + width:offset + width * 2], "big")
    if little != big:
        raise ValueError("ISO9660 little/big-endian fields disagree")
    return little


@dataclass(frozen=True)
class DiscFile:
    name: str
    offset: int
    size: int


def root_files(path):
    """Read contiguous, noninterleaved root files; reject unsupported layouts."""
    size = Path(path).stat().st_size
    with Path(path).open("rb") as stream:
        primary = None
        for sector in range(16, 256):
            stream.seek(sector * BLOCK)
            data = stream.read(BLOCK)
            if len(data) != BLOCK or data[1:6] != b"CD001" or data[6] != 1:
                break
            if data[0] == 1:
                primary = data
                break
            if data[0] == 255:
                break
        if primary is None or both_endian(primary, 128, 2) != BLOCK:
            raise ValueError("Expected an ISO9660 primary descriptor with 2048-byte blocks")
        root = primary[156:156 + primary[156]]
        if len(root) < 34 or not root[25] & 2 or root[1] or root[26] or root[27]:
            raise ValueError("Unsupported ISO9660 root directory record")
        root_offset = both_endian(root, 2, 4) * BLOCK
        root_size = both_endian(root, 10, 4)
        if root_offset < 16 * BLOCK or root_offset + root_size > size:
            raise ValueError("ISO9660 root directory lies outside the image")
        stream.seek(root_offset)
        directory = stream.read(root_size)
    result = {}
    position = 0
    while position < len(directory):
        length = directory[position]
        if length == 0:
            position = (position // BLOCK + 1) * BLOCK
            continue
        row = directory[position:position + length]
        if (length < 34 or len(row) != length or 33 + row[32] > length
                or position % BLOCK + length > BLOCK):
            raise ValueError("Malformed ISO9660 directory record")
        position += length
        if row[25] & 2:
            continue
        if row[1] or row[25] & 128 or row[26] or row[27]:
            raise ValueError("Extended attributes, multiple extents, and interleaving are unsupported")
        if both_endian(row, 28, 2) != 1:
            raise ValueError("Multi-volume ISO9660 images are unsupported")
        name = row[33:33 + row[32]].decode("ascii")
        offset, length = both_endian(row, 2, 4) * BLOCK, both_endian(row, 10, 4)
        if offset < 16 * BLOCK or offset + length > size or name in result:
            raise ValueError("Invalid, duplicate, or out-of-range ISO9660 file")
        result[name] = DiscFile(name, offset, length)
    return result


def write_hybrid_iso(source, destination, replacements):
    """Copy the disc, then insert each (DiscFile, original, rebuilt) tuple.

    Compiled mismatches are written as-is; there is no fallback to old bytes.
    The original image is never opened for writing.
    """
    source, destination = Path(source), Path(destination)
    if source.resolve() == destination.resolve() or (
            destination.exists() and os.path.samefile(source, destination)):
        raise ValueError("Output ISO must be different from the original")
    files = root_files(source)
    ordered = sorted(replacements, key=lambda row: row[0].offset)
    previous_end = 0
    with source.open("rb") as stream:
        for entry, original, rebuilt in ordered:
            if files.get(entry.name) != entry:
                raise ValueError("Replacement extent is not the named disc file")
            if len(original) != entry.size or len(rebuilt) != entry.size:
                raise ValueError(f"{entry.name}: same-size replacement required")
            if entry.offset < previous_end:
                raise ValueError("Disc replacement extents overlap")
            previous_end = entry.offset + entry.size
            stream.seek(entry.offset)
            if stream.read(entry.size) != original:
                raise ValueError(f"{entry.name}: disc contents differ from executable template")
    destination.parent.mkdir(parents=True, exist_ok=True)
    fd, temporary = tempfile.mkstemp(prefix="." + destination.name + ".", suffix=".tmp",
                                     dir=destination.parent)
    os.close(fd)
    temporary = Path(temporary)
    try:
        shutil.copyfile(source, temporary)
        with temporary.open("r+b") as stream:
            for entry, _, rebuilt in ordered:
                stream.seek(entry.offset)
                stream.write(rebuilt)
            stream.flush()
            os.fsync(stream.fileno())
        temporary.replace(destination)
    finally:
        temporary.unlink(missing_ok=True)


def compare_files(original, rebuilt):
    """Compare every byte, while calculating both complete-file SHA-256 hashes."""
    hashes = [hashlib.sha256(), hashlib.sha256()]
    sizes = [0, 0]
    first = None
    differences = position = 0
    with Path(original).open("rb") as left, Path(rebuilt).open("rb") as right:
        while True:
            a, b = left.read(CHUNK), right.read(CHUNK)
            if not a and not b:
                break
            hashes[0].update(a)
            hashes[1].update(b)
            sizes[0] += len(a)
            sizes[1] += len(b)
            if a != b:
                if first is None:
                    first = position + next((i for i, (x, y) in enumerate(zip(a, b))
                                             if x != y), min(len(a), len(b)))
                differences += sum(x != y for x, y in zip(a, b)) + abs(len(a) - len(b))
            position += max(len(a), len(b))
    return {"exact": differences == 0, "different_bytes": differences,
            "first_difference": first, "original_size": sizes[0], "rebuilt_size": sizes[1],
            "original_sha256": hashes[0].hexdigest(), "rebuilt_sha256": hashes[1].hexdigest()}
