#!/usr/bin/env python3
"""Minimal VCDIFF (RFC 3284) decoder for the xdelta3 patches of the Berserk mods.

The translation patches are plain xdelta3 files (no secondary compression, default code table). Decoding window by
window lets the port turn a patch into a sparse sector overlay without ever writing a patched 4 GB ISO.
"""
from __future__ import annotations

import struct
import zlib
from dataclasses import dataclass
from typing import BinaryIO, Iterator

VCD_SOURCE, VCD_TARGET, VCD_ADLER32 = 1, 2, 4
NOOP, ADD, RUN, COPY = 0, 1, 2, 3


def _default_table():
    table = [((NOOP, 0, 0), (NOOP, 0, 0))] * 256
    entries = []
    entries.append(((RUN, 0, 0), (NOOP, 0, 0)))
    entries.append(((ADD, 0, 0), (NOOP, 0, 0)))
    for size in range(1, 18):
        entries.append(((ADD, size, 0), (NOOP, 0, 0)))
    for mode in range(9):
        entries.append(((COPY, 0, mode), (NOOP, 0, 0)))
        for size in range(4, 19):
            entries.append(((COPY, size, mode), (NOOP, 0, 0)))
    for mode in range(6):
        for add_size in range(1, 5):
            for copy_size in range(4, 7):
                entries.append(((ADD, add_size, 0), (COPY, copy_size, mode)))
    for mode in range(6, 9):
        for add_size in range(1, 5):
            entries.append(((ADD, add_size, 0), (COPY, 4, mode)))
    for mode in range(9):
        entries.append(((COPY, 4, mode), (ADD, 1, 0)))
    assert len(entries) == 256
    return entries


TABLE = _default_table()


def varint(data: bytes, pos: int) -> tuple[int, int]:
    value = 0
    while True:
        byte = data[pos]
        pos += 1
        value = (value << 7) | (byte & 0x7F)
        if not byte & 0x80:
            return value, pos


def read_varint(stream: BinaryIO) -> int:
    value = 0
    while True:
        byte = stream.read(1)
        if not byte:
            raise EOFError
        value = (value << 7) | (byte[0] & 0x7F)
        if not byte[0] & 0x80:
            return value


def adler32(data: bytes) -> int:
    return zlib.adler32(data) & 0xFFFFFFFF


@dataclass
class Window:
    index: int
    target_offset: int
    target_length: int
    indicator: int
    source_length: int
    source_offset: int
    checksum: int | None
    data: bytes
    inst: bytes
    addr: bytes

    @property
    def identity(self) -> bool:
        """A window that only copies the same bytes of the source to the same place (unchanged region)."""
        if not self.indicator & VCD_SOURCE or self.data:
            return False
        if self.source_offset != self.target_offset or self.source_length != self.target_length:
            return False
        # One COPY of the whole source segment from address 0.
        try:
            code = self.inst[0]
            (t1, s1, m1), (t2, _, _) = TABLE[code]
            if t1 != COPY or t2 != NOOP:
                return False
            pos = 1
            size = s1
            if not size:
                size, pos = varint(self.inst, pos)
            if pos != len(self.inst) or size != self.target_length:
                return False
            address, _ = varint(self.addr, 0) if m1 == 0 else (None, 0)
            return address == 0
        except (IndexError, ValueError):
            return False


def windows(stream: BinaryIO) -> Iterator[Window]:
    magic = stream.read(4)
    if magic[:3] != b"\xd6\xc3\xc4" or magic[3] != 0:
        raise ValueError("not a VCDIFF file")
    indicator = stream.read(1)[0]
    if indicator & 1:
        raise ValueError("secondary compression is not supported")
    if indicator & 2:
        raise ValueError("custom code tables are not supported")
    if indicator & 4:
        length = read_varint(stream)
        stream.read(length)
    target = 0
    index = 0
    while True:
        first = stream.read(1)
        if not first:
            return
        win_indicator = first[0]
        source_length = source_offset = 0
        if win_indicator & (VCD_SOURCE | VCD_TARGET):
            source_length = read_varint(stream)
            source_offset = read_varint(stream)
        read_varint(stream)  # delta encoding length
        target_length = read_varint(stream)
        delta_indicator = stream.read(1)[0]
        if delta_indicator:
            raise ValueError("compressed delta sections are not supported")
        data_length = read_varint(stream)
        inst_length = read_varint(stream)
        addr_length = read_varint(stream)
        checksum = struct.unpack(">I", stream.read(4))[0] if win_indicator & VCD_ADLER32 else None
        data = stream.read(data_length)
        inst = stream.read(inst_length)
        addr = stream.read(addr_length)
        yield Window(index, target, target_length, win_indicator, source_length, source_offset, checksum, data, inst, addr)
        target += target_length
        index += 1


def decode(window: Window, source: bytes | None, *, verify: bool = True) -> bytes:
    """Decode one window. `source` holds the window's source segment (or None when it has none)."""
    if window.indicator & VCD_TARGET:
        raise ValueError("target-sourced windows are not supported")
    seg = source or b""
    if len(seg) != window.source_length:
        raise ValueError(f"window {window.index}: source segment is {len(seg)} bytes, expected {window.source_length}")
    out = bytearray()
    near = [0] * 4
    near_slot = 0
    same = [0] * (3 * 256)
    data_pos = inst_pos = addr_pos = 0
    inst, addr, data = window.inst, window.addr, window.data

    def decode_address(here: int, mode: int) -> int:
        nonlocal addr_pos, near_slot
        if mode == 0:
            value, addr_pos = varint(addr, addr_pos)
        elif mode == 1:
            value, addr_pos = varint(addr, addr_pos)
            value = here - value
        elif 2 <= mode < 6:
            value, addr_pos = varint(addr, addr_pos)
            value += near[mode - 2]
        else:
            value = same[(mode - 6) * 256 + addr[addr_pos]]
            addr_pos += 1
        near[near_slot] = value
        near_slot = (near_slot + 1) % 4
        same[value % (3 * 256)] = value
        return value

    while inst_pos < len(inst):
        code = inst[inst_pos]
        inst_pos += 1
        for kind, size, mode in TABLE[code]:
            if kind == NOOP:
                continue
            if size == 0:
                size, inst_pos = varint(inst, inst_pos)
            if kind == ADD:
                out += data[data_pos:data_pos + size]
                data_pos += size
            elif kind == RUN:
                out += bytes([data[data_pos]]) * size
                data_pos += 1
            else:
                here = len(seg) + len(out)
                address = decode_address(here, mode)
                if address + size <= len(seg):
                    out += seg[address:address + size]
                else:
                    for k in range(size):
                        at = address + k
                        out.append(seg[at] if at < len(seg) else out[at - len(seg)])
    if len(out) != window.target_length:
        raise ValueError(f"window {window.index}: decoded {len(out)} bytes, expected {window.target_length}")
    if verify and window.checksum is not None and adler32(bytes(out)) != window.checksum:
        raise ValueError(f"window {window.index}: adler32 mismatch")
    return bytes(out)
