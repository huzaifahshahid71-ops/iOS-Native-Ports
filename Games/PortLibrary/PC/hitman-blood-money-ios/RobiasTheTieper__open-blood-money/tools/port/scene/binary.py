"""Little-endian binary reading and writing shared by the scene format modules."""
import struct


class Reader:
    """Reads little-endian values from bytes, keeping a position."""

    def __init__(self, data, offset=0):
        self.data = data
        self.offset = offset

    def tell(self):
        return self.offset

    def seek(self, offset):
        self.offset = offset

    def remaining(self):
        return len(self.data) - self.offset

    def read(self, size):
        if self.offset + size > len(self.data):
            raise ValueError(f"read of {size} bytes at {self.offset:#x} runs past the end ({len(self.data):#x})")
        chunk = self.data[self.offset:self.offset + size]
        self.offset += size
        return chunk

    def unpack(self, fmt):
        fmt = "<" + fmt
        size = struct.calcsize(fmt)
        if self.offset + size > len(self.data):
            raise ValueError(f"read of {size} bytes at {self.offset:#x} runs past the end ({len(self.data):#x})")
        values = struct.unpack_from(fmt, self.data, self.offset)
        self.offset += size
        return values

    def u8(self):
        return self.unpack("B")[0]

    def u16(self):
        return self.unpack("H")[0]

    def u32(self):
        return self.unpack("I")[0]

    def i32(self):
        return self.unpack("i")[0]

    def f32(self):
        return self.unpack("f")[0]

    def cstring(self, encoding="latin-1"):
        end = self.data.index(b"\0", self.offset)
        text = self.data[self.offset:end].decode(encoding)
        self.offset = end + 1
        return text

    def align(self, alignment):
        self.offset = (self.offset + alignment - 1) // alignment * alignment


class Writer:
    """Builds little-endian bytes."""

    def __init__(self):
        self.parts = bytearray()

    def tell(self):
        return len(self.parts)

    def write(self, data):
        self.parts += data

    def pack(self, fmt, *values):
        self.parts += struct.pack("<" + fmt, *values)

    def u8(self, value):
        self.pack("B", value)

    def u16(self, value):
        self.pack("H", value)

    def u32(self, value):
        self.pack("I", value)

    def i32(self, value):
        self.pack("i", value)

    def f32(self, value):
        self.pack("f", value)

    def cstring(self, text, encoding="latin-1"):
        self.parts += text.encode(encoding) + b"\0"

    def align(self, alignment, fill=b"\0"):
        while len(self.parts) % alignment:
            self.parts += fill

    def patch_u32(self, offset, value):
        struct.pack_into("<I", self.parts, offset, value)

    def getvalue(self):
        return bytes(self.parts)
