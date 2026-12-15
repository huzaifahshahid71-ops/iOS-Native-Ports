// SPDX-License-Identifier: Apache-2.0
using System;
using System.Buffers.Binary;
using System.Collections.Generic;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Security.Cryptography;
using System.Text.Json;
using Godot;

internal enum Wa2ChapterProgressMode { Off, Playthrough, Completion }

internal readonly record struct Wa2ChapterPercentage(int Percent, bool Approximate, bool BelowOne = false)
{
    public string Label => BelowOne ? "<1%" : (Approximate ? "~" : "") + Percent + "%";
}

// Authored narrative IDs from the original script, with validated aliases for
// the split scripts distributed in the two supported English patches.
internal sealed class Wa2ChapterProgress
{
    public const string Preference = "chapter_progress";
    public const string CatalogFile = "chapter-progress.json";
    private readonly Dictionary<string, (string Script, int Offset, int ZeroSlot)> _aliases = new(StringComparer.OrdinalIgnoreCase);
    private readonly Dictionary<(string Script, int Message), Passage> _passages = new();
    private readonly Dictionary<string, int> _chapterByScript = new(StringComparer.OrdinalIgnoreCase);
    private readonly bool[] _verifiedCompletion = new bool[3];
    private readonly int[] _total = new int[3];
    private readonly int[] _seenCount = new int[3];
    private readonly byte[] _seen;
    private readonly string _ledgerPath;
    private bool _dirty;
    private bool _ledgerAvailable = true;

    private readonly record struct Passage(int Chapter, int Index, int Lower, int Upper);

    private static readonly Lazy<byte[]> BuiltInCatalog = new(() =>
    {
        using var packed = typeof(Wa2ChapterProgress).Assembly.GetManifestResourceStream("WA2.ChapterAddresses");
        if (packed == null) return null;
        using var unpacked = new GZipStream(packed, CompressionMode.Decompress);
        using var catalog = new MemoryStream();
        unpacked.CopyTo(catalog);
        return catalog.ToArray();
    });

    private Wa2ChapterProgress(byte[] catalog, string storageDirectory, Wa2GameData game)
    {
        using var json = JsonDocument.Parse(catalog);
        var root = json.RootElement;
        if (root.GetProperty("version").GetInt32() != 1)
            throw new InvalidDataException("Unsupported chapter progress index version.");
        if (game.Language == "en" && !root.GetProperty("english").GetBoolean())
            throw new InvalidDataException("The chapter progress index has no verified English script mapping.");
        CheckArchive(game, "IC/script.pak", root.GetProperty("ic").GetString());
        CheckArchive(game, "script.pak", root.GetProperty("main").GetString());
        int count = 0;
        foreach (var script in root.GetProperty("scripts").EnumerateObject())
        {
            if (script.Name.Length is < 4 or > 8 || script.Name[0] is < '1' or > '3' ||
                script.Name.Any(c => !char.IsAsciiDigit(c) && c != '_') || _chapterByScript.ContainsKey(script.Name))
                throw new InvalidDataException("Invalid chapter progress script.");
            int chapter = script.Name[0] - '1';
            _chapterByScript.Add(script.Name, chapter);
            foreach (var entry in script.Value.EnumerateArray())
            {
                if (entry.GetArrayLength() != 3 || count >= 500000)
                    throw new InvalidDataException("Invalid chapter progress entry.");
                int message = entry[0].GetInt32(), lower = entry[1].GetInt32(), upper = entry[2].GetInt32();
                if (message is < 1 or >= 4096 || lower < 0 || upper < lower || upper > 10000 ||
                    !_passages.TryAdd((script.Name, message), new Passage(chapter, count, lower, upper)))
                    throw new InvalidDataException("Invalid chapter progress address.");
                _total[chapter]++;
                count++;
            }
        }
        foreach (var alias in root.GetProperty("aliases").EnumerateObject())
        {
            if(alias.Value.GetArrayLength()!=3)throw new InvalidDataException("Invalid chapter progress alias.");
            string original = alias.Value[0].GetString();
            int offset=alias.Value[1].GetInt32();
            int zeroSlot=alias.Value[2].GetInt32();
            if (original == null || !_chapterByScript.ContainsKey(original) ||
                !alias.Name.StartsWith(original + "_", StringComparison.Ordinal) ||
                offset is < 0 or >= 4096 || zeroSlot is < 0 or > 100000 || !char.IsAsciiDigit(alias.Name[^1]) ||
                alias.Name.Length != original.Length + 2 || !_aliases.TryAdd(alias.Name, (original,offset,zeroSlot)))
                throw new InvalidDataException("Invalid chapter progress alias.");
        }
        foreach (var chapter in root.GetProperty("verifiedCompletion").EnumerateArray())
        {
            int index = chapter.GetInt32() - 1;
            if (index < 0 || index >= 3 || _total[index] == 0) throw new InvalidDataException("Invalid chapter coverage.");
            _verifiedCompletion[index] = true;
        }
        if (count == 0) throw new InvalidDataException("The chapter progress index is empty.");

        // Bind the bit addresses to this exact ordered catalog. A different
        // catalog can never interpret an earlier edition's bits as progress.
        _ledgerPath = Path.Combine(storageDirectory, Convert.ToHexString(SHA256.HashData(catalog)) + ".sav");
        _seen = new byte[(count + 7) / 8];
        string readable = ReaderSaveStore.Resolve(_ledgerPath, ValidateLedger);
        if (readable == null)
        {
            _ledgerAvailable = !File.Exists(_ledgerPath) && !File.Exists(_ledgerPath + ".previous");
            return;
        }
        ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(readable)).AsSpan(4).CopyTo(_seen);
        foreach (var passage in _passages.Values)
            if (HasSeen(passage.Index)) _seenCount[passage.Chapter]++;
    }

    public static Wa2ChapterProgress TryOpen(Wa2GameData game, string translation, string directory)
    {
        if (game == null || game.IsSpecialContents || !(game.Language == "ja" || IsEnglishRevision(translation))) return null;
        try
        {
            string path = game.Resolve(CatalogFile);
#if DEBUG
            if (Wa2UiInspection.Enabled)
            {
                string fixture = Path.Combine(Wa2UiInspection.Root, CatalogFile);
                if (File.Exists(fixture)) path = fixture;
            }
#endif
            // A compatible local catalog still supports custom editions. Use
            // the built-in map when there is no valid local override.
            if (File.Exists(path))
            {
                try { return new Wa2ChapterProgress(ReaderSaveStore.ReadBounded(path), directory, game); }
                catch (Exception ex) when (InvalidCatalog(ex))
                { GD.PushWarning("Ignoring local chapter index: " + ex.Message); }
            }
            var builtIn = BuiltInCatalog.Value;
            return builtIn == null ? null : new Wa2ChapterProgress(builtIn, directory, game);
        }
        catch (Exception ex) when (InvalidCatalog(ex))
        {
            GD.PushWarning("Chapter progress is unavailable: " + ex.Message);
            return null;
        }
    }

    private static bool InvalidCatalog(Exception ex) => ex is IOException or UnauthorizedAccessException or
        InvalidDataException or JsonException or InvalidOperationException or KeyNotFoundException or ArgumentException or FormatException;

    private static bool IsEnglishRevision(string hash) => hash is Wa2TranslationProfiles.MaoHash or Wa2TranslationProfiles.TodokanaiHash;

    private static void CheckArchive(Wa2GameData game, string path, string expected)
    {
        using var archive = File.OpenRead(game.Resolve(path));
        if (!string.Equals(Convert.ToHexString(SHA256.HashData(archive)), expected, StringComparison.OrdinalIgnoreCase))
            throw new InvalidDataException("The chapter progress index belongs to a different edition.");
    }

    private bool HasSeen(int index) => (_seen[index / 8] & (1 << (index % 8))) != 0;

    public void Mark(string script, int message, int textSlot)
    {
        if (!_ledgerAvailable || !TryPassage(script, message, textSlot, out var passage)) return;
        Mark(passage);
    }

    private void Mark(Passage passage)
    {
        if (HasSeen(passage.Index)) return;
        _seen[passage.Index / 8] |= (byte)(1 << (passage.Index % 8));
        _seenCount[passage.Chapter]++;
        _dirty = true;
    }

    internal void MergeReadHistory(Wa2GlobalProgress history, Wa2SupplementalReadProgress supplemental)
    {
        if (history != null) MergeReadHistory(history.ReadByte, supplemental);
    }

    internal void MergeReadProfile(string path)
    {
        string readable = ReaderSaveStore.Resolve(Path.Combine(path, "sys.sav"), Wa2GlobalProgress.Validate);
        if (readable == null) return;
        try
        {
            var history = ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(readable));
            Wa2GlobalProgress.Validate(history);
            Wa2SupplementalReadProgress supplemental = null;
            try { supplemental = new Wa2SupplementalReadProgress(Path.Combine(path, "read-status/supplemental-shared.sav")); }
            catch (Exception ex) when (InvalidCatalog(ex)) { GD.PushWarning("Supplemental progress history was skipped: " + ex.Message); }
            MergeReadHistory(index => history[index], supplemental);
        }
        catch (Exception ex) when (InvalidCatalog(ex)) { GD.PushWarning("Existing chapter read history was skipped: " + ex.Message); }
    }

    private void MergeReadHistory(Func<int, byte> history, Wa2SupplementalReadProgress supplemental)
    {
        if (!_ledgerAvailable) return;
        var scriptIndices = Wa2Def.ScriptList.Select((script, index) => (script, index))
            .Where(entry => entry.index < 1024).ToLookup(entry => entry.script, entry => entry.index, StringComparer.OrdinalIgnoreCase);
        bool IsRead(int script, int message) =>
            (history(script * 512 + message / 8) & (0x80 >> (message % 8))) != 0;
        foreach (var (address, passage) in _passages)
        {
            foreach (int script in scriptIndices[address.Script])
                if (IsRead(script, address.Message)) { Mark(passage); break; }
        }
        foreach (var (name, alias) in _aliases)
        foreach (int script in scriptIndices[name])
        {
            // Bit zero alone can represent other inserted lines. Require the
            // supplemental bank slot before crediting an addressed zero.
            if (alias.ZeroSlot > 0 && supplemental?.Read(script, alias.ZeroSlot) == true)
                Mark(name, 0, alias.ZeroSlot);
            for (int message = 1; message < 4096 - alias.Offset; message++)
                if (IsRead(script, message)) Mark(name, message, 0);
        }
    }

    private string CanonicalScript(string script) => _aliases.TryGetValue(script, out var alias) ? alias.Script : script;

    private bool TryPassage(string script, int message, int textSlot, out Passage passage)
    {
        if (_aliases.TryGetValue(script,out var alias) &&
            (message>0 || message==0 && textSlot>0 && textSlot==alias.ZeroSlot))
            (script,message)=(alias.Script,message+alias.Offset);
        return _passages.TryGetValue((script.ToLowerInvariant(),message),out passage);
    }

    public Wa2ChapterPercentage? Estimate(string script, int message, int slot = 0, bool uncertain = false)
    {
        if (!TryPassage(script, message, slot, out var passage)) return null;
        bool approximate = uncertain || !_verifiedCompletion[passage.Chapter] || passage.Lower != passage.Upper;
        return new Wa2ChapterPercentage(Math.Min(approximate?99:100,passage.Lower/100),approximate,passage.Lower is > 0 and < 100);
    }

    public Wa2ChapterPercentage? Completion(string script)
    {
        if (!_ledgerAvailable || !_chapterByScript.TryGetValue(CanonicalScript(script), out int chapter) ||
            !_verifiedCompletion[chapter] || _seenCount[chapter] == 0) return null;
        int percentage = 100 * _seenCount[chapter] / _total[chapter];
        return new Wa2ChapterPercentage(percentage, false, percentage == 0);
    }

    private static (int Message, int Slot)? MessageAt(Wa2SaveFormat.ScriptLocation location)
    {
        var code = Wa2Resource.LoadFileBuffer(location.Name + ".bnr");
        if (code == null || location.Position < 40 || location.Position > code.Length) return null;
        int position=(int)location.Position;
        var line=ReadDialogueCommand(code.AsSpan(position-40,40));
        if(line!=null)return line;
        // A PC route-choice save has no current dialogue ID. Use the closest
        // verifiable dialogue before that choice as an approximate position.
        if(BinaryPrimitives.ReadUInt32LittleEndian(code.AsSpan(position-8))!=4 ||
            BinaryPrimitives.ReadUInt32LittleEndian(code.AsSpan(position-4))!=0xd1)return null;
        for(int offset=position-44;offset>=Math.Max(0,position-8192);offset-=4)
            if(ReadDialogueCommand(code.AsSpan(offset,40)) is {} previous)return previous;
        return null;
    }

    private static (int Message, int Slot)? ReadDialogueCommand(ReadOnlySpan<byte> command)
    {
        Span<uint> operands = stackalloc uint[10];
        for (int i = 0; i < operands.Length; i++) operands[i] = BinaryPrimitives.ReadUInt32LittleEndian(command[(4*i)..]);
        if (operands[0] != 3 || operands[1] is 0 or > 100000 || operands[2] != 5 || operands[3] != 3 ||
            operands[4] >= 4096 || operands[5] != 5 || operands[6] != 3 || operands[8] != 4 ||
            operands[9] is not (0x82 or 0x83 or 0x85)) return null;
        return ((int)operands[4], (int)operands[1]);
    }

    public static Wa2ChapterPercentage? DescribeSave(Wa2EngineMain engine, string path)
    {
        var mode = (Wa2ChapterProgressMode)engine.Prefs.GetConfig(Preference);
        if (mode is not (Wa2ChapterProgressMode.Playthrough or Wa2ChapterProgressMode.Completion) ||
            engine.ChapterProgress is not {} progress) return null;
        try
        {
            var payload = ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(path));
            var locations = Wa2SaveFormat.Inspect(payload, out int message, out string translation, out var origin);
            Wa2ChapterPercentage? completion=null;
            if (mode == Wa2ChapterProgressMode.Completion)
            {
                var chapterScene = locations.FirstOrDefault(location => progress._chapterByScript.ContainsKey(progress.CanonicalScript(location.Name)));
                if(chapterScene.Name!=null)completion=progress.Completion(chapterScene.Name);
                if(completion is {Percent:>0})return completion;
            }
            var estimate=progress.DescribeSavedPosition(locations,message,translation,origin);
            if(mode==Wa2ChapterProgressMode.Playthrough)return estimate;
            // The slot records a resume point. Read history belongs to the
            // profile, so an imported slot alone cannot establish coverage.
            return estimate is {} position && (completion==null || position.Percent>0)
                ? position with {Approximate=true} : completion;
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException or InvalidDataException)
        {
            return null;
        }
    }

    private Wa2ChapterPercentage? DescribeSavedPosition(List<Wa2SaveFormat.ScriptLocation> locations, int message, string translation,
        (string Script, int Slot) origin)
    {
        bool unidentified=string.IsNullOrEmpty(translation);
        if(!unidentified && !IsEnglishRevision(translation))return null;
        var current=locations[0];
        int slot=string.Equals(origin.Script,current.Name,StringComparison.OrdinalIgnoreCase)?origin.Slot:0;
        bool uncertain=translation==null || unidentified && Wa2GameData.Current?.Language!="ja";
        var estimate=Estimate(current.Name,message,slot,uncertain:uncertain);
        if(estimate!=null && (message>0 || slot>0))return estimate;
        // Prefer the script cursor when a legacy save has no current message
        // ID. Only interpret addresses against the matching installed script.
        if(unidentified || translation==Wa2TextOrigin.ActiveHash())
            foreach(var location in locations)
                if(MessageAt(location) is {} line &&
                    Estimate(location.Name,line.Message,line.Slot,uncertain:true) is {} recovered)return recovered;
        return estimate;
    }

    private void ValidateLedger(byte[] bytes)
    {
        if (bytes.Length != _seen.Length + 4 || !bytes.AsSpan(0,4).SequenceEqual("W2C1"u8))
            throw new InvalidDataException("Invalid chapter coverage file.");
    }

    public void Flush()
    {
        if (!_dirty) return;
        Directory.CreateDirectory(Path.GetDirectoryName(_ledgerPath));
        byte[] payload = new byte[_seen.Length + 4];
        "W2C1"u8.CopyTo(payload);
        _seen.CopyTo(payload, 4);
        ReaderSaveStore.Write(_ledgerPath, payload, ValidateLedger);
        _dirty = false;
    }
}
