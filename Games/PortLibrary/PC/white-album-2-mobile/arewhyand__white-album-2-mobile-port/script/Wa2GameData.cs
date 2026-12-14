// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.IO;
using System.Text;
using System.Linq;

public sealed class Wa2GameData
{
    public static Wa2GameData Current { get; private set; }
    public string Directory { get; }
    public string Language { get; }
    public bool IsSpecialContents { get; }
    public string SaveProfile => IsSpecialContents && Language=="en" && TranslationId!="installed"
        ? "special/en-"+TranslationId : Wa2Content.SaveProfile(IsSpecialContents, Language);
    internal bool UsesExternalNovels { get; private set; }
    internal string DramaSubtitlePath => TranslationId=="installed" ? "subtitles/special.en.json" : $"translations/{TranslationId}/special.en.json";
    public string ScriptArchive { get; private set; }
    public string FontArchive { get; private set; }
    public Encoding TextEncoding { get; private set; }
    public string TranslationLabel { get; private set; } = "";
    public string TranslationId { get; private set; } = "installed";
    public string EnglishSubtitlePath { get; private set; } = "todokanai/subtitles";
    private Dictionary<string,FileEntry> _originalTextIndex;
    private string _originalBankName;
    private string[] _originalBank = Array.Empty<string>();

    internal bool OriginalTextHasNoWait(Wa2TextOrigin origin) => OriginalTextHasNoWait(origin,out _);

    internal bool OriginalTextHasNoWait(Wa2TextOrigin origin,out int originalSlotCount)
    {
        originalSlotCount = 0;
        if (_originalTextIndex == null)return false;
        string bank = origin.Script;
        if (!_originalTextIndex.TryGetValue(bank + ".txt", out var entry))
        {
            // Both verified English patches split several original scripts
            // without moving the original text-bank slots.
            if (Language!="en" || bank.Length<6 || bank[^2]!='_' || bank[^1] is < '2' or > '4' ||
                Wa2TextOrigin.ActiveHash().Length==0)return false;
            bank=bank[..^2];
            if (!_originalTextIndex.TryGetValue(bank+".txt",out entry))return false;
        }
        if (_originalBankName != bank)
        {
            _originalBankName = bank;
            _originalBank = Array.Empty<string>();
            try
            {
                var bytes = Wa2Resource.LoadFileBuffer(entry);
                if (bytes != null) _originalBank = Encoding.GetEncoding(932).GetString(bytes).Split(',');
            }
            catch (Exception ex) when (ex is IOException or ArgumentException or IndexOutOfRangeException)
            {
                // When an original comparison is unavailable, keep the wait.
                GD.PushWarning($"Could not compare original dialogue in {origin.Script}: {ex.Message}");
            }
        }
        originalSlotCount = _originalBank.Length;
        return origin.Slot > 0 && origin.Slot < originalSlotCount &&
            !string.IsNullOrWhiteSpace(_originalBank[origin.Slot]) &&
            !_originalBank[origin.Slot].Contains("\\k", StringComparison.Ordinal);
    }

    public Wa2GameData(string directory, string language)
    {
        Directory = Path.TrimEndingDirectorySeparator(Path.GetFullPath(directory));
        Language = Wa2LaunchOptions.NormalizeLanguage(language);
        IsSpecialContents = !System.IO.Directory.Exists(Resolve("IC"));
        Encoding.RegisterProvider(CodePagesEncodingProvider.Instance);
        ScriptArchive = Wa2Content.ScriptArchive(IsSpecialContents, Language);
        FontArchive = Language == "zh-Hans" ? "fon.pak" : "fnt.pak";
        TextEncoding = Language == "zh-Hans" ? new Wa2Encoding() : Encoding.GetEncoding(932);

        string profilePath = Path.Combine(Directory, "languages", Language + ".cfg");
        if (System.IO.File.Exists(profilePath))
        {
            var profile = new ConfigFile();
            if (profile.Load(profilePath) != Error.Ok)
                throw new InvalidDataException($"Cannot read language profile: {profilePath}");
            ScriptArchive = profile.GetValue("language", "script_archive", ScriptArchive).AsString();
            FontArchive = profile.GetValue("language", "font_archive", FontArchive).AsString();
            string encoding = profile.GetValue("language", "text_encoding", "shift_jis").AsString();
            TextEncoding = encoding == "ck-gal" ? new Wa2Encoding() : Encoding.GetEncoding(encoding);
        }
        else if (Language == "en" && Wa2TranslationProfiles.Selected(Directory) is { } translation)
        {
            if (IsSpecialContents ? Wa2TranslationProfiles.Identify(translation.Hash).Length>0 :
                translation.Hash is Wa2TranslationProfiles.SpecialMaoHash or Wa2TranslationProfiles.SpecialTodokanaiHash)
                throw new InvalidDataException("This English archive belongs to the other edition of WHITE ALBUM 2.");
            if (translation.Id != "installed" &&
                !Wa2TranslationProfiles.CanSelectAlternate(Directory, Wa2TranslationProfiles.List(Directory).Find(p => p.Id == "installed")))
                throw new InvalidDataException("The selected translation is not verified with this installation. Select the installed patch in Translations.");
            // The English archive supplies both the translated scripts and their fonts.
            ScriptArchive = FontArchive = translation.Archive;
            TranslationLabel = translation.Label;
            TranslationId = translation.Id;
            UsesExternalNovels = IsSpecialContents && translation.Hash == Wa2TranslationProfiles.SpecialTodokanaiHash;
            if (translation.Id != "installed") EnglishSubtitlePath = "translations/" + translation.Id + "/subtitles";
        }
        else if (Language is "en" or "zh-Hant")
            throw new InvalidDataException($"Provide your translation and languages/{Language}.cfg before selecting {Language}.");
    }

    public string Resolve(string relative)
    {
        if (Path.IsPathRooted(relative))
            throw new InvalidDataException("A resource path must be relative to the selected game folder.");
        string candidate = Path.GetFullPath(Path.Combine(Directory, relative));
        string relativePath = Path.GetRelativePath(Directory, candidate);
        if (relativePath is "." or ".." ||
            relativePath.StartsWith(".." + Path.DirectorySeparatorChar, StringComparison.Ordinal) ||
            Path.IsPathRooted(relativePath))
            throw new InvalidDataException("A resource path escapes the selected game folder.");
        string current = Directory;
        foreach (string part in relativePath.Split(Path.DirectorySeparatorChar))
        {
            string exact = Path.Combine(current, part);
            if (System.IO.File.Exists(exact) || System.IO.Directory.Exists(exact)) { current = exact; continue; }
            string match = null;
            if (System.IO.Directory.Exists(current))
                foreach (string item in System.IO.Directory.EnumerateFileSystemEntries(current))
                    if (string.Equals(Path.GetFileName(item), part, StringComparison.OrdinalIgnoreCase))
                    {
                        if (match != null) throw new InvalidDataException($"Ambiguous resource path: {relative}");
                        match = item;
                    }
            current = match ?? exact;
        }
        return current;
    }

    private string[] Archives() => IsSpecialContents
        ? new[] { "BGM.PAK", "bak.pak", "grp.pak", "char.pak", "VOICE.PAK", "SE.PAK", ScriptArchive, FontArchive }
        : new[] { "BGM.PAK", "IC/BGM.PAK", "IC/bak.pak", "IC/grp.pak",
        "IC/char.pak", "IC/VOICE.PAK", "IC/SE.PAK", "bak.pak", "grp.pak", "char.pak",
        "VOICE.PAK", "SE.PAK", ScriptArchive, FontArchive };

    public void ValidateArchives()
    {
        foreach (string archive in Archives())
            if (!System.IO.File.Exists(Resolve(archive)))
                throw new FileNotFoundException($"Missing game resource: {archive}", Resolve(archive));
    }

    public string[] MissingArchives() => Archives().Distinct(StringComparer.OrdinalIgnoreCase)
        .Where(archive=>!System.IO.File.Exists(Resolve(archive))).ToArray();

    public void CheckResources() => BuildIndex(out _);

    public void Mount()
    {
        var resources = BuildIndex(out _originalTextIndex);
        _originalBankName = null;
        _originalBank = Array.Empty<string>();
        Wa2Resource.InstallIndex(Directory + Path.DirectorySeparatorChar, resources);
        Current = this;
    }

    private Dictionary<string, FileEntry> BuildIndex(out Dictionary<string, FileEntry> originalTexts)
    {
        ValidateArchives();
        var resources = new Dictionary<string, FileEntry>(StringComparer.Ordinal);
        originalTexts = null;
        void Load(string archive) => Wa2Resource.LoadPak(Resolve(archive), resources);
        // Translation packs override original scripts; they need not repeat
        // every system script. Keep the original resources read-only.
        // Mount the original chapter scripts before any language overlay.
        // Original Japanese imports may keep IC exclusively in IC/script.pak.
        foreach (string archive in IsSpecialContents ? new[] { "script.pak" } : new[] { "IC/script.pak", "script.pak" })
            if (System.IO.File.Exists(Resolve(archive))) Load(archive);
        if (Language != "ja" && !IsSpecialContents)
            originalTexts = resources.Where(pair => pair.Key.EndsWith(".txt", StringComparison.Ordinal))
                .ToDictionary(pair => pair.Key, pair => pair.Value, StringComparer.OrdinalIgnoreCase);

        foreach (string archive in Archives().Distinct(StringComparer.OrdinalIgnoreCase)) Load(archive);
        if (IsSpecialContents)
        {
            foreach (string patch in new[] { "patch.pak", Language == "zh-Hans" ? "gcn.pak" : "" })
                if (patch.Length > 0 && System.IO.File.Exists(Resolve(patch))) Load(patch);
            // Fonts and scripts always take precedence over optional image patches.
            Load(ScriptArchive);
            if (!string.Equals(FontArchive, ScriptArchive, StringComparison.OrdinalIgnoreCase)) Load(FontArchive);
        }
        foreach (string chapter in IsSpecialContents ? new[] { "6001", "6101", "4000" } : new[] { "1001", "2001", "3001" })
            if (!resources.ContainsKey(chapter + ".bnr") || !resources.ContainsKey(chapter + ".txt"))
                throw new InvalidDataException($"The selected script archive is missing chapter {chapter}. Check your edition and language.");
        if (!resources.ContainsKey("本体80.tga") || !resources.ContainsKey("袋影80.tga"))
            throw new InvalidDataException("The selected game files are missing a dialogue font. Check your edition and language.");
        return resources;
    }
}
