// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Buffers.Binary;
using System.Collections.Generic;
using System.Security.Cryptography;
using System.IO.Compression;
using System.Linq;
using Godot;

// Data is supplied by the reader, never shipped in the player. These two
// revisions were compared across all 206 BNR programs and 165,297 text slots.
// Page breaks differ: Wa2TextOrigin rebinds saved passages by bank address and
// reopens a passage from its beginning when its page boundaries change.
public static class Wa2TranslationProfiles
{
    public sealed record Profile(string Id, string Label, string Archive, string Hash, bool Verified);
    public const string TodokanaiHash = "671408427341185c1331731e4cdc0e3d793b9754beb8e4c1e77e89d3db21ddf3";
    public const string MaoHash = "1eadc347e90e2886e979515e6ed855b8a5192645d4c9ac82d92fe63a817278e8";
    public const string SpecialTodokanaiHash = "c13ecdf5a43d1e42f32400c491189aa2a39386a468d3b12e226211affe31da99";
    public const string SpecialMaoHash = "2c6372af56a53939c950ba18a703eb61ac4703d074a1f54f7552e36669183ddc";
    internal static bool IsSpecialFolder(string directory) =>
        !Directory.Exists(Path.Combine(directory,"IC")) && System.IO.File.Exists(Path.Combine(directory,"script.pak"))
        && (System.IO.File.Exists(Path.Combine(directory,"BGM.PAK")) || Path.GetFileName(directory).Equals("Wa2SC",StringComparison.OrdinalIgnoreCase));
    private static string IdentifyForEdition(string directory,string hash) => IsSpecialFolder(directory)
        ? hash switch { SpecialTodokanaiHash=>"todokanai", SpecialMaoHash=>"mao", _=>"" } : Identify(hash);
    private const long MaxPackBytes = 256L * 1024 * 1024;
    private const long MaxZipBytes = 1024L * 1024 * 1024;
    private const int MaxZipEntries = 10_000;
    private const int MaxZipDirectoryBytes = 4 * 1024 * 1024;
    private static readonly Dictionary<string, (long Size, DateTime Time, string Hash)> Hashes = new();
    public static string Identify(string hash) => hash switch { TodokanaiHash => "todokanai", MaoHash => "mao", _ => "" };
    public static string VerifiedHash(string path)
    {
        string hash = Hash(path);
        return Identify(hash).Length > 0 ? hash : "";
    }
    private static string Hash(string path)
    {
        var file = new FileInfo(path);
        long size = file.Length;
        var time = file.LastWriteTimeUtc;
        if (size < 16 || size > MaxPackBytes) return "";
        if (Hashes.TryGetValue(path, out var cached) && cached.Size == size && cached.Time == time) return cached.Hash;
        using var stream = System.IO.File.OpenRead(path);
        if (stream.Length != size) throw new IOException("The English patch changed while it was being checked.");
        string hash = CalculateHash(stream);
        Hashes[path] = (size, time, hash);
        return hash;
    }
    private static string CalculateHash(Stream source) => Convert.ToHexString(SHA256.HashData(source)).ToLowerInvariant();

    public static List<Profile> List(string directory)
    {
        var profiles = new List<Profile>();
        foreach (string relative in new[] { "en.pak", "translations/todokanai/en.pak", "translations/mao/en.pak" })
        {
            string path = Path.Combine(directory, relative);
            if (!System.IO.File.Exists(path)) continue;
            string hash = Hash(path), identity = IdentifyForEdition(directory,hash);
            string id = relative == "en.pak" ? "installed" : relative.Split('/')[1];
            string label = identity switch { "todokanai" => "Todokanai TL", "mao" => "MAO TL 2.1.0", _ => "Installed English patch (unverified revision)" };
            if (relative != "en.pak" && id != identity) continue;
            profiles.Add(new(id, label, relative, hash, identity.Length > 0));
        }
        return profiles;
    }
    public static string SelectedId(string directory)
    {
        var config = new ConfigFile();
        string section = Path.GetFileName(Path.TrimEndingDirectorySeparator(directory));
        if (config.Load(Wa2UiInspection.TranslationConfig) == Error.Ok && config.HasSectionKey(section, "profile"))
            return config.GetValue(section, "profile").AsString();
        if (Wa2UiInspection.Enabled && Wa2UiInspection.Plan().TryGetValue("translation", out var fixture))
            return fixture.AsString();
        if (IsSpecialFolder(directory) && !System.IO.File.Exists(Path.Combine(directory, "en.pak")))
            return List(directory).FirstOrDefault()?.Id ?? "installed";
        return "installed";
    }
    internal static bool CanSelectAlternate(string directory, Profile installed) =>
        installed?.Verified == true || installed == null && IsSpecialFolder(directory);
    public static Profile Selected(string directory)
    {
        var profiles = List(directory); string selected = SelectedId(directory);
        return profiles.Find(p => p.Id == selected) ?? profiles.Find(p => p.Id == "installed");
    }
    public static void Select(string directory, string id)
    {
        if (System.IO.File.Exists(Path.Combine(directory, "languages", "en.cfg")))
            throw new InvalidDataException("This installation uses a custom English language profile. Translation switching is unavailable until that profile has been checked; no files were changed.");
        var profiles = List(directory);
        var selected = profiles.Find(p => p.Id == id) ?? throw new InvalidDataException("That translation is not installed.");
        var installed = profiles.Find(p => p.Id == "installed");
        if (id != "installed" && (!CanSelectAlternate(directory, installed) || !selected.Verified))
            throw new InvalidDataException("This patch revision has not been verified for shared saves. Your current translation was kept.");
        var config = new ConfigFile(); config.Load(Wa2UiInspection.TranslationConfig);
        config.SetValue(Path.GetFileName(directory.TrimEnd(Path.DirectorySeparatorChar)), "profile", id);
        string destination = ProjectSettings.GlobalizePath(Wa2UiInspection.TranslationConfig);
        string pending = destination + ".pending";
        if (config.Save(pending) != Error.Ok) throw new IOException("Cannot save the translation selection.");
        System.IO.File.Move(pending, destination, true);
    }
    public static Profile Import(string directory, string source)
    {
        if (!Directory.Exists(directory))
            throw new InvalidDataException("Copy your game folder into Documents before importing a translation.");
        if (System.IO.File.Exists(Path.Combine(directory, "languages", "en.cfg")))
            throw new InvalidDataException("This installation uses a custom English language profile. Patch import is unavailable for that profile.");
        var installed = List(directory).Find(p => p.Id == "installed");
        if (installed is { Verified: false })
            throw new InvalidDataException("The installed English revision has not been verified for shared saves.");
        using var file = System.IO.File.OpenRead(source);
        if (file.Length < 16 || file.Length > MaxZipBytes)
            throw new InvalidDataException("Choose en.pak or a supported patch ZIP smaller than 1 GB.");
        bool zip = file.ReadByte() == 'P' && file.ReadByte() == 'K';
        file.Position = 0;
        if (zip) return ImportZip(directory, installed, file);
        if (file.Length > MaxPackBytes) throw new InvalidDataException("The English patch exceeds the import size limit.");
        return Install(directory, installed, file, null);
    }

    private static Profile ImportZip(string directory, Profile installed, Stream source)
    {
        CheckZipDirectory(source);
        using var zip = new ZipArchive(source, ZipArchiveMode.Read, leaveOpen: true);
        if (zip.Entries.Count > MaxZipEntries) throw new InvalidDataException("This archive contains too many files.");
        string suffix=IsSpecialFolder(directory)?"/WHITE ALBUM 2 Special Contents/patch/en.pak":"/Windows/game files/en.pak";
        var matches = zip.Entries
            .Where(entry => ("/"+entry.FullName).EndsWith(suffix, StringComparison.OrdinalIgnoreCase))
            .Take(2).ToArray();
        if (matches.Length == 0)
            matches = zip.Entries.Where(entry => entry.Name == "en.pak").Take(2).ToArray();
        if (matches.Length != 1)
            throw new InvalidDataException("Choose an archive with one identifiable English patch, or select en.pak directly.");
        var pack = matches[0];
        if (pack.Length < 16 || pack.Length > MaxPackBytes)
            throw new InvalidDataException("The English patch exceeds the import size limit.");
        string subtitleName = pack.FullName[..^"en.pak".Length] + "todokanai/subtitles";
        var captions = zip.GetEntry(subtitleName);
        byte[] subtitleBytes = null;
        if (captions != null)
        {
            if (captions.Length > Wa2EnglishSubtitles.MaxFileBytes)
                throw new InvalidDataException("The supplementary subtitle file is too large.");
            using var input = captions.Open();
            using var output = new MemoryStream();
            CopyBounded(input, output, Wa2EnglishSubtitles.MaxFileBytes);
            subtitleBytes = output.ToArray();
            Wa2EnglishSubtitles.ParseUtf8(subtitleBytes);
        }
        using var patch = pack.Open();
        return Install(directory, installed, patch, subtitleBytes);
    }

    private static void CheckZipDirectory(Stream source)
    {
        // ZipArchive enumerates the directory into memory before exposing the
        // entry count. Check the ordinary single-volume ZIP footer first.
        const int footerSize = 22;
        var tail = new byte[(int)Math.Min(source.Length, ushort.MaxValue + footerSize)];
        source.Position = source.Length - tail.Length;
        source.ReadExactly(tail);
        for (int i = tail.Length - footerSize; i >= 0; i--)
        {
            var footer = tail.AsSpan(i);
            if (BinaryPrimitives.ReadUInt32LittleEndian(footer) != 0x06054B50 ||
                BinaryPrimitives.ReadUInt16LittleEndian(footer[20..]) != tail.Length - i - footerSize)
                continue;
            uint disk = BinaryPrimitives.ReadUInt32LittleEndian(footer[4..]);
            int diskEntries = BinaryPrimitives.ReadUInt16LittleEndian(footer[8..]);
            int entries = BinaryPrimitives.ReadUInt16LittleEndian(footer[10..]);
            long bytes = BinaryPrimitives.ReadUInt32LittleEndian(footer[12..]);
            long offset = BinaryPrimitives.ReadUInt32LittleEndian(footer[16..]);
            long footerPosition = source.Length - tail.Length + i;
            if (disk == 0 && diskEntries == entries && entries <= MaxZipEntries &&
                bytes <= MaxZipDirectoryBytes && offset + bytes == footerPosition)
            {
                source.Position = 0;
                return;
            }
            break;
        }
        throw new InvalidDataException("This ZIP is incomplete or has an unsupported directory. Choose the patch's en.pak directly.");
    }

    private static Profile Install(string directory, Profile installed, Stream source, byte[] subtitles)
    {
        string pending = Path.Combine(directory, ".translation-" + Guid.NewGuid().ToString("N") + ".pending");
        string pendingSubtitles = null;
        try
        {
            string hash;
            using (var staged = new FileStream(pending, FileMode.CreateNew, System.IO.FileAccess.ReadWrite, FileShare.None))
            {
                CopyBounded(source, staged, MaxPackBytes);
                staged.Position = 0;
                hash = CalculateHash(staged);
                staged.Flush(flushToDisk: true);
            }
            string identity = IdentifyForEdition(directory,hash);
            if (identity.Length == 0)
                throw new InvalidDataException("This English patch revision is unsupported. Choose a verified Todokanai or MAO TL 2.1.0 pack.");
            string primarySubtitles = Path.Combine(directory, "todokanai/subtitles");
            if (installed?.Hash==hash && subtitles==null) return installed;
            bool companion = IsSpecialFolder(directory);
            bool namedCompanion = installed == null && companion && List(directory).Count > 0;
            bool installPrimary = (installed == null && !namedCompanion) ||
                (installed?.Hash == hash && (companion || !System.IO.File.Exists(primarySubtitles)));
            string id = installPrimary ? "installed" : identity;
            string relative = installPrimary ? "en.pak" : $"translations/{identity}/en.pak";
            string target = Path.Combine(directory, relative);
            Directory.CreateDirectory(Path.GetDirectoryName(target));
            bool alreadyInstalled = System.IO.File.Exists(target);
            if (alreadyInstalled)
            {
                using var existing = System.IO.File.OpenRead(target);
                if (existing.Length > MaxPackBytes || CalculateHash(existing) != hash)
                    throw new IOException("Another file occupies this translation location. Keep a backup before removing it.");
            }
            string subtitleTarget = installPrimary ? primarySubtitles : Path.Combine(directory, $"translations/{identity}/subtitles");
            if (subtitles != null && !System.IO.File.Exists(subtitleTarget))
            {
                Directory.CreateDirectory(Path.GetDirectoryName(subtitleTarget));
                pendingSubtitles = subtitleTarget + "." + Guid.NewGuid().ToString("N") + ".pending";
                using var staged = new FileStream(pendingSubtitles, FileMode.CreateNew, System.IO.FileAccess.Write, FileShare.None);
                staged.Write(subtitles);
                staged.Flush(flushToDisk: true);
            }
            // Existing data always wins. The ZIP may be retried to attach
            // optional subtitles if their publication is interrupted.
            if (!alreadyInstalled) System.IO.File.Move(pending, target);
            if (pendingSubtitles != null) System.IO.File.Move(pendingSubtitles, subtitleTarget);
            Hashes.Remove(target);
            return new(id, identity == "mao" ? "MAO TL 2.1.0" : "Todokanai TL", relative, hash, true);
        }
        finally
        {
            CleanStaging(pending);
            if (pendingSubtitles != null) CleanStaging(pendingSubtitles);
        }
    }

    private static void CleanStaging(string path)
    {
        try { System.IO.File.Delete(path); }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
        { GD.PushWarning("Could not remove a temporary translation import file."); }
    }

    private static void CopyBounded(Stream source, Stream target, long limit)
    {
        byte[] buffer = new byte[65536];
        long total = 0;
        int count;
        while ((count = source.Read(buffer, 0, buffer.Length)) > 0)
        {
            total += count;
            if (total > limit) throw new InvalidDataException("The patch exceeds the supported import size.");
            target.Write(buffer, 0, count);
        }
    }
}
