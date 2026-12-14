// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Buffers.Binary;
using System.Security.Cryptography;

// Engine-independent local storage. Callers own their game/profile directory and
// payload validation. No Godot, UIKit, game resources or VM serialization here.
public static class ReaderSaveStore
{
    public const int MaxBytes = 16 * 1024 * 1024;
    private const int FooterSize = 52;
    internal const int MaxSealedPayloadBytes = MaxBytes - FooterSize;
    private static ReadOnlySpan<byte> Magic => "VNRSAVE1"u8;

    public static byte[] Payload(byte[] data)
    {
        if (data.Length > MaxBytes) throw new InvalidDataException("Save exceeds the size limit.");
        if (data.Length < FooterSize || !data.AsSpan(data.Length - FooterSize, 8).SequenceEqual(Magic))
            return data; // Older engine saves have no integrity footer.
        var footer = data.AsSpan(data.Length - FooterSize);
        if (BinaryPrimitives.ReadUInt32LittleEndian(footer[8..]) != 1)
            throw new InvalidDataException("Unsupported save version.");
        int size = data.Length - FooterSize;
        if (BinaryPrimitives.ReadUInt64LittleEndian(footer[12..]) != (ulong)size ||
            !CryptographicOperations.FixedTimeEquals(SHA256.HashData(data.AsSpan(0, size)), footer[20..]))
            throw new InvalidDataException("Save integrity check failed.");
        return data.AsSpan(0, size).ToArray();
    }

    public static byte[] ReadBounded(string path)
    {
        using var stream = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.Read);
        if (stream.Length > MaxBytes) throw new InvalidDataException("Save exceeds the size limit.");
        byte[] bytes = new byte[checked((int)stream.Length)];
        stream.ReadExactly(bytes);
        return bytes;
    }

    public static bool IsValid(string path, Action<byte[]> validate)
    {
        try { validate(Payload(ReadBounded(path))); return true; }
        catch (Exception ex) when (ex is IOException or InvalidDataException or UnauthorizedAccessException) { return false; }
    }

    public static string Resolve(string destination, Action<byte[]> validate)
    {
        if (IsValid(destination, validate)) return destination;
        string previous = destination + ".previous";
        return IsValid(previous, validate) ? previous : null;
    }

    // Lightweight availability for a visible shortcut. The load action still
    // validates the selected generation before opening it.
    public static bool HasCandidate(string destination) =>
        File.Exists(destination) || File.Exists(destination + ".previous");

    // The existing engine serializer writes a sibling pending file. Validate it,
    // add a backward-compatible versioned checksum, flush, then atomically rename.
    // Retain the last VALID destination; a corrupt primary never replaces backup.
    // Interrupted pending files are ignored. No delete-then-move fallback is safe.
    public static void Commit(string pending, string destination, Action<byte[]> validate,
        Action<string, string> beforePublish = null, bool seal = true, bool replace = true)
    {
        pending = Path.GetFullPath(pending);
        destination = Path.GetFullPath(destination);
        string staging = destination + ".pending";
        if (pending != staging && (!pending.StartsWith(staging + "-", StringComparison.Ordinal) ||
            !Guid.TryParseExact(pending.AsSpan(staging.Length + 1), "N", out _)))
            throw new ArgumentException("Save staging must be a sibling pending file.");
        byte[] payload = Payload(ReadBounded(pending));
        validate(payload);
        if (payload.Length > MaxSealedPayloadBytes) throw new InvalidDataException("Save exceeds the size limit.");
        byte[] sealedData = new byte[payload.Length + FooterSize];
        payload.CopyTo(sealedData, 0);
        var footer = sealedData.AsSpan(payload.Length);
        Magic.CopyTo(footer);
        BinaryPrimitives.WriteUInt32LittleEndian(footer[8..], 1);
        BinaryPrimitives.WriteUInt64LittleEndian(footer[12..], (ulong)payload.Length);
        SHA256.HashData(payload).CopyTo(footer[20..]);
        WriteFlushed(pending, seal ? sealedData : payload);
        if (replace && IsValid(destination, validate))
        {
            string backup = destination + ".previous";
            WriteFlushed(backup + ".pending", ReadBounded(destination));
            File.Move(backup + ".pending", backup, true);
        }
        beforePublish?.Invoke(pending, destination);
        File.Move(pending, destination, replace);
    }

    public static void Write(string destination, byte[] payload, Action<byte[]> validate, bool seal = true)
    {
        validate(payload);
        if (payload.Length > MaxBytes - FooterSize) throw new InvalidDataException("Save exceeds the size limit.");
        WriteFlushed(destination + ".pending", payload);
        Commit(destination + ".pending", destination, validate, seal: seal);
    }

    private static void WriteFlushed(string path, byte[] data)
    {
        using var stream = new FileStream(path, FileMode.Create, FileAccess.Write, FileShare.None);
        stream.Write(data);
        stream.Flush(flushToDisk: true);
    }
}
