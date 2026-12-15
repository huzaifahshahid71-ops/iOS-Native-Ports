// SPDX-License-Identifier: Apache-2.0
// Archive layouts and LZSS decoding adapted from the upstream WA2 port.
using System;
using System.Collections.Generic;
using System.IO;
using System.Text;

public class FileEntry
{
    public uint Crypted { get; init; }
    public string FileName { get; init; }
    public uint Offset { get; init; }
    public uint Size { get; init; }
    public string PkgPath { get; init; }
}

internal static class Wa2Pak
{
    internal const int MaxMemberBytes = 128 * 1024 * 1024;
    private const int MaxEntries = 250_000;
    private const uint PackMagic = 0x5041434B;
    private const uint LacMagic = 0x0043414C;
    private const int CompressionHeaderBytes = 8;

    internal static Dictionary<string, FileEntry> ReadIndex(string archive, string resourcePath)
    {
        using var file = File.OpenRead(archive);
        using var reader = new BinaryReader(file);
        string label = Path.GetFileName(archive);
        try
        {
            uint magic = reader.ReadUInt32();
            if (magic != PackMagic && magic != LacMagic)
                throw new InvalidDataException($"Unsupported game archive: {label}. Copy the original archive again.");
            bool packed = magic == PackMagic;
            if (packed) reader.ReadUInt64();
            uint count = reader.ReadUInt32();
            long indexEnd = file.Position + count * (packed ? 44L : 40L);
            if (count > MaxEntries || indexEnd > file.Length)
                throw new InvalidDataException($"Invalid index in {label}. Copy the archive again.");

            var encoding = Encoding.GetEncoding(932);
            var index = new Dictionary<string, FileEntry>((int)count, StringComparer.Ordinal);
            for (int i = 0; i < count; i++)
            {
                uint compressed = packed ? reader.ReadUInt32() : 0;
                byte[] nameBytes = reader.ReadBytes(packed ? 24 : 32);
                if (!packed)
                    for (int j = 0; j < nameBytes.Length; j++)
                        if (nameBytes[j] != 0) nameBytes[j] = (byte)~nameBytes[j];
                if (packed) reader.ReadUInt64();
                uint first = reader.ReadUInt32(), second = reader.ReadUInt32();
                uint offset = packed ? first : second, size = packed ? second : first;
                string name = encoding.GetString(nameBytes).Replace("\0", "").ToLowerInvariant();
                // Some genuine KCAP archives contain zero-length placeholders
                // with unused flags and offsets. They carry no resource data.
                if (size == 0) continue;
                if (offset < indexEnd || !MemberFits(file.Length, offset, size, compressed, MaxMemberBytes))
                    throw new InvalidDataException($"Invalid resource bounds in {label}. Copy the archive again.");
                if (name.Length > 0)
                    index[name] = new FileEntry { PkgPath = resourcePath, Offset = offset, Size = size, Crypted = compressed, FileName = name };
            }
            return index;
        }
        catch (EndOfStreamException ex)
        {
            throw new InvalidDataException($"Incomplete archive: {label}. Copy the archive again.", ex);
        }
    }

    private static bool MemberFits(long length, uint offset, uint size, uint compressed, int limit) =>
        size <= limit && compressed <= 1 && (compressed == 0 || size > CompressionHeaderBytes) &&
        (long)offset + size <= length;

    internal static byte[] ReadMember(string archive, FileEntry entry, int limit = MaxMemberBytes)
    {
        if (entry.Size == 0) return Array.Empty<byte>();
        using var file = File.OpenRead(archive);
        using var reader = new BinaryReader(file);
        string label = Path.GetFileName(archive);
        try
        {
            if (!MemberFits(file.Length, entry.Offset, entry.Size, entry.Crypted, limit))
                throw new InvalidDataException($"Invalid resource bounds in {label}. Copy the archive again.");
            file.Position = entry.Offset;
            if (entry.Crypted == 0) return ReadExactly(reader, (int)entry.Size);

            // Both KCAP sizes include the eight-byte compression header.
            uint storedBytes = reader.ReadUInt32(), decodedBytes = reader.ReadUInt32();
            int inputLength = (int)entry.Size - CompressionHeaderBytes;
            if (storedBytes != entry.Size || decodedBytes == 0 || decodedBytes > limit ||
                decodedBytes > inputLength * 9L)
                throw new InvalidDataException($"Invalid compressed resource in {label}. Copy the archive again.");
            var input = ReadExactly(reader, inputLength);
            return Decode(input, (int)decodedBytes);
        }
        catch (EndOfStreamException ex)
        {
            throw new InvalidDataException($"Incomplete resource in {label}. Copy the archive again.", ex);
        }
    }

    private static byte[] ReadExactly(BinaryReader reader, int size)
    {
        byte[] bytes = reader.ReadBytes(size);
        if (bytes.Length != size) throw new EndOfStreamException();
        return bytes;
    }

    private static byte[] Decode(byte[] input, int length)
    {
        var window = new byte[0x1000];
        Array.Fill(window, (byte)0x20, 0, 0xFEE);
        var output = new byte[length];
        int cursor = 0, written = 0, windowCursor = 0xFEE;
        while (written < output.Length)
        {
            if (cursor == input.Length) throw new EndOfStreamException();
            int flags = input[cursor++];
            for (int bit = 0; bit < 8 && written < output.Length; bit++, flags >>= 1)
            {
                if (cursor == input.Length) throw new EndOfStreamException();
                int first = input[cursor++];
                if ((flags & 1) != 0)
                {
                    output[written++] = window[windowCursor++ & 0xFFF] = (byte)first;
                    continue;
                }
                if (cursor == input.Length) throw new EndOfStreamException();
                int second = input[cursor++];
                int source = first | ((second & 0xF0) << 4), count = (second & 0xF) + 3;
                if (count > output.Length - written) throw new EndOfStreamException();
                for (int i = 0; i < count; i++)
                    output[written++] = window[windowCursor++ & 0xFFF] = window[(source + i) & 0xFFF];
            }
        }
        return output;
    }
}
