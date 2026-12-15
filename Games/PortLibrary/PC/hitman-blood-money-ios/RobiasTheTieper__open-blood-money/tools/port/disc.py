#!/usr/bin/env python3
import argparse
import fnmatch
import io
import struct
import sys
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SECTOR = 2048
ISO_NAME = 'Hitman - Blood Money (Europe).iso'


def default_iso():
    candidates = [ROOT / ISO_NAME, Path.home() / 'projects' / 'OpenBloodMoney' / ISO_NAME]
    for candidate in candidates:
        if candidate.exists():
            return candidate
    return candidates[-1]


def read_sectors(disc, sector, size):
    disc.seek(sector * SECTOR)
    return disc.read(size)


def directory_entries(disc, sector, size):
    data = read_sectors(disc, sector, size)
    offset = 0
    while offset < len(data):
        length = data[offset]
        if length == 0:
            offset = (offset // SECTOR + 1) * SECTOR
            continue
        record = data[offset:offset + length]
        extent, = struct.unpack_from('<I', record, 2)
        data_size, = struct.unpack_from('<I', record, 10)
        flags = record[25]
        name_length = record[32]
        name = record[33:33 + name_length]
        offset += length
        if name in (b'\0', b'\1'):
            continue
        text = name.decode('ascii', 'replace').split(';')[0]
        yield text, extent, data_size, bool(flags & 2)


def walk(disc):
    descriptor = read_sectors(disc, 16, SECTOR)
    root = descriptor[156:156 + 34]
    extent, = struct.unpack_from('<I', root, 2)
    size, = struct.unpack_from('<I', root, 10)
    pending = [('', extent, size)]
    while pending:
        prefix, extent, size = pending.pop()
        for name, child_extent, child_size, is_directory in directory_entries(disc, extent, size):
            path = f'{prefix}{name}'
            if is_directory:
                pending.append((path + '/', child_extent, child_size))
            else:
                yield path, child_extent, child_size


def find(disc, path):
    wanted = path.upper().lstrip('/')
    for name, extent, size in walk(disc):
        if name.upper() == wanted:
            return extent, size
    raise SystemExit(f'not on the disc: {path}')


def read_file(disc, path):
    extent, size = find(disc, path)
    return read_sectors(disc, extent, size)


def split_member(path):
    for suffix in ('.ZIP', '.zip'):
        marker = suffix + '/'
        if marker in path:
            archive, member = path.split(marker, 1)
            return archive + suffix, member
    return path, None


def read_path(disc, path):
    archive, member = split_member(path)
    data = read_file(disc, archive)
    if member is None:
        return data
    with zipfile.ZipFile(io.BytesIO(data)) as bundle:
        for info in bundle.infolist():
            if info.filename.replace('\\', '/').upper() == member.upper():
                return bundle.read(info)
    raise SystemExit(f'not in {archive}: {member}')


def list_paths(disc, pattern):
    for name, _, size in sorted(walk(disc)):
        if fnmatch.fnmatch(name.upper(), pattern.upper()):
            print(f'{size:>12} {name}')


def list_archive(disc, path, pattern):
    with zipfile.ZipFile(io.BytesIO(read_file(disc, path))) as bundle:
        for info in bundle.infolist():
            name = info.filename.replace('\\', '/')
            if fnmatch.fnmatch(name.upper(), pattern.upper()):
                print(f'{info.file_size:>12} {path}/{name}')


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--iso', type=Path, default=default_iso())
    commands = parser.add_subparsers(dest='command', required=True)
    listing = commands.add_parser('list')
    listing.add_argument('pattern', nargs='?', default='*')
    archive = commands.add_parser('zip')
    archive.add_argument('path')
    archive.add_argument('pattern', nargs='?', default='*')
    extract = commands.add_parser('extract')
    extract.add_argument('path')
    extract.add_argument('output', type=Path)
    arguments = parser.parse_args()
    with arguments.iso.open('rb') as disc:
        if arguments.command == 'list':
            list_paths(disc, arguments.pattern)
        elif arguments.command == 'zip':
            list_archive(disc, arguments.path, arguments.pattern)
        else:
            data = read_path(disc, arguments.path)
            if str(arguments.output) == '-':
                sys.stdout.buffer.write(data)
            else:
                arguments.output.parent.mkdir(parents=True, exist_ok=True)
                arguments.output.write_bytes(data)


if __name__ == '__main__':
    main()
