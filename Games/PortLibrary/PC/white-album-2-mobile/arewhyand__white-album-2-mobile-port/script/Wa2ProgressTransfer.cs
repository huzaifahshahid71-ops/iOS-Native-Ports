// SPDX-License-Identifier: Apache-2.0
using System;
using System.Buffers.Binary;
using System.Collections.Generic;
using System.IO;
using System.Linq;

// The Windows main-game file ends after its 1,024 four-byte global flags.
// Mobile adds padding and an integrity footer, neither of which belongs here.
internal sealed class Wa2ProgressTransfer
{
    internal const int WindowsSize = Wa2GlobalProgress.FlagOffset + 1024 * 4;
    // Chapter clears, first Coda entry, route clears and the two in-game novels.
    // These persistent boolean flags are written by the shipped story scripts.
    private static readonly int[] ClearFlags = [0, 1, 3, 4, 5, 10, 11, 20, 21, 22, 23, 24, 25, 30, 31, 32, 33];
    private readonly int[] _images;
    private readonly int[] _galleryFlags;

    internal readonly record struct Changes(int Gallery, int Records)
    {
        public bool Any => Gallery != 0 || Records != 0;
    }

    public Wa2ProgressTransfer(IEnumerable<int> images, IEnumerable<int> music, IEnumerable<int> scenes)
    {
        _images = images.Distinct().ToArray();
        _galleryFlags = music.Select(id => 100 + id).Concat(scenes).Distinct().ToArray();
    }

    private static int AtFlag(int flag) => Wa2GlobalProgress.FlagOffset + 4 * flag;
    private static int ReadFlag(ReadOnlySpan<byte> data, int flag) =>
        BinaryPrimitives.ReadInt32LittleEndian(data[AtFlag(flag)..]);
    private static void WriteFlag(Span<byte> data, int flag, int value) =>
        BinaryPrimitives.WriteInt32LittleEndian(data[AtFlag(flag)..], value);

    public byte[] ReadWindowsFile(string path)
    {
        using var file = File.OpenRead(path);
        if (file.Length != WindowsSize)
            throw new InvalidDataException("Choose the Windows main game's Sys.sav. This file has a different format or size.");
        var bytes = new byte[WindowsSize];
        file.ReadExactly(bytes);
        foreach (int image in _images)
            if (bytes[Wa2GlobalProgress.CgOffset + image] > 1) throw InvalidLayout();
        foreach (int flag in _galleryFlags.Concat(ClearFlags))
            if (ReadFlag(bytes, flag) is not (0 or 1)) throw InvalidLayout();
        return bytes;
    }

    private static InvalidDataException InvalidLayout() =>
        new("This Sys.sav has unrecognized progress records. Use the Windows main game file for the matching edition.");

    public Changes Review(Wa2GlobalProgress current, byte[] incoming) =>
        Transfer(incoming, current.Snapshot, Span<byte>.Empty);

    public Changes Merge(Wa2GlobalProgress current, byte[] incoming)
    {
        byte[] updated = current.Snapshot.ToArray();
        Changes changes = Transfer(incoming, current.Snapshot, updated);
        if (changes.Any) current.CommitProgress(updated);
        return changes;
    }

    private Changes Transfer(ReadOnlySpan<byte> incoming, ReadOnlySpan<byte> existing, Span<byte> updated)
    {
        int gallery = 0, records = 0;
        foreach (int image in _images)
        {
            int offset = Wa2GlobalProgress.CgOffset + image;
            if (incoming[offset] != 1 || existing[offset] != 0) continue;
            if (!updated.IsEmpty) updated[offset] = 1;
            gallery++;
        }
        foreach (int flag in _galleryFlags)
        {
            if (ReadFlag(incoming, flag) != 1 || ReadFlag(existing, flag) != 0) continue;
            if (!updated.IsEmpty) WriteFlag(updated, flag, 1);
            gallery++;
        }
        foreach (int flag in ClearFlags)
        {
            if (ReadFlag(incoming, flag) != 1 || ReadFlag(existing, flag) != 0) continue;
            if (!updated.IsEmpty) WriteFlag(updated, flag, 1);
            records++;
        }
        return new(gallery, records);
    }

    public void Export(Wa2GlobalProgress current, string path)
    {
        var content = new byte[WindowsSize];
        Transfer(current.Snapshot, content, content);
        using var file = new FileStream(path, FileMode.CreateNew, FileAccess.Write, FileShare.None);
        file.Write(content);
        file.Flush(true);
    }

    public void Reset(Wa2GlobalProgress current)
    {
        byte[] updated = current.Snapshot.ToArray();
        foreach (int image in _images) updated[Wa2GlobalProgress.CgOffset + image] = 0;
        foreach (int flag in _galleryFlags.Concat(ClearFlags)) WriteFlag(updated, flag, 0);
        current.CommitProgress(updated);
    }
}
