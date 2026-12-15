// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.IO;
using System.Security.Cryptography;
using System.Text;

public readonly record struct ReaderSaveLabel(string Name, bool Bookmarked);

// These optional records follow the bytes of a saved passage. Numbered saves
// keep their existing format and can be transferred without their labels.
public static class ReaderSaveLabels
{
    public const int MaxNameLength = 48;
    private const string Header = "VNRSLOT1";
    private static readonly UTF8Encoding Utf8 = new(false, true);

    public static string Fingerprint(string readableSave) =>
        Convert.ToHexString(SHA256.HashData(ReaderSaveStore.ReadBounded(readableSave)));

    public static bool HasCatalog(string slotPath) => ReaderSaveStore.HasCandidate(slotPath+".labels");

    public static ReaderSaveLabel Read(string slotPath, string readableSave)
    {
        string path = slotPath + ".labels";
        if (readableSave == null || !HasCatalog(slotPath)) return default;
        try
        {
            var labels = ReadCatalog(path);
            return labels.Count > 0 && labels.TryGetValue(Fingerprint(readableSave), out var label) ? label : default;
        }
        catch (Exception ex) when (ex is IOException or InvalidDataException or UnauthorizedAccessException)
        {
            return default;
        }
    }

    public static void Set(string slotPath, string readableSave, string expectedFingerprint, ReaderSaveLabel label)
    {
        if (readableSave == null || Fingerprint(readableSave) != expectedFingerprint)
            throw new InvalidDataException("This slot changed while the editor was open. Close the editor and select it again.");
        string name = (label.Name ?? "").Trim();
        if (!IsValidName(name)) throw new InvalidDataException("Use a single line of up to 48 characters.");
        string path = slotPath + ".labels";
        var labels = ReadCatalog(path);
        labels.Remove(expectedFingerprint);
        // Keep at most the current and previous labels for this slot. An old
        // entry cannot leak onto a different generation, even after a restore.
        string other = readableSave == slotPath ? slotPath + ".previous" : slotPath;
        var serialized = new StringBuilder(Header).Append('\n');
        if (labels.Count > 0 && File.Exists(other))
        {
            try
            {
                string otherFingerprint = Fingerprint(other);
                if (labels.TryGetValue(otherFingerprint, out var previous))
                    Append(serialized, otherFingerprint, previous);
            }
            catch (Exception ex) when (ex is IOException or InvalidDataException or UnauthorizedAccessException)
            {
                // An unreadable prior generation cannot block labeling the
                // valid save the reader selected.
            }
        }
        if (name.Length > 0 || label.Bookmarked)
            Append(serialized, expectedFingerprint, new ReaderSaveLabel(name, label.Bookmarked));
        byte[] payload;
        try { payload=Utf8.GetBytes(serialized.ToString()); }
        catch(EncoderFallbackException ex) { throw new InvalidDataException("The name contains invalid text.",ex); }
        ReaderSaveStore.Write(path, payload, Validate);
    }

    private static void Append(StringBuilder output, string fingerprint, ReaderSaveLabel label) =>
        output.Append(fingerprint).Append('\t').Append(label.Bookmarked ? '1' : '0').Append('\t').Append(label.Name).Append('\n');

    private static Dictionary<string, ReaderSaveLabel> ReadCatalog(string path)
    {
        string readable = ReaderSaveStore.Resolve(path, Validate);
        return readable == null ? new() : Parse(ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(readable)));
    }

    private static void Validate(byte[] payload) => Parse(payload);

    private static Dictionary<string, ReaderSaveLabel> Parse(byte[] payload)
    {
        if (payload.Length > 1024) throw new InvalidDataException("Save label data is too large.");
        string[] rows;
        try { rows = Utf8.GetString(payload).Split('\n'); }
        catch (DecoderFallbackException ex) { throw new InvalidDataException("Save label text is damaged.", ex); }
        if (rows.Length is < 2 or > 4 || rows[0] != Header || rows[^1] != "")
            throw new InvalidDataException("Unknown save label data.");
        var result = new Dictionary<string, ReaderSaveLabel>();
        for (int i = 1; i < rows.Length - 1; i++)
        {
            string[] fields = rows[i].Split('\t');
            if (fields.Length != 3 || fields[0].Length != 64 || fields[1] is not ("0" or "1") ||
                !IsValidName(fields[2]) || !result.TryAdd(fields[0], new(fields[2], fields[1] == "1")))
                throw new InvalidDataException("Invalid save label entry.");
        }
        return result;
    }

    private static bool IsValidName(string name)
    {
        int characters = 0;
        foreach (var rune in name.EnumerateRunes())
        {
            if (++characters > MaxNameLength || Rune.IsControl(rune) || rune.Value is 0x2028 or 0x2029)
                return false;
        }
        return true;
    }
}
