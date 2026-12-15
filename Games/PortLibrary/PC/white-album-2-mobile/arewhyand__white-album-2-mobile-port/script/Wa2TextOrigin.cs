// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.Linq;

// A text-bank address is stable across the two verified English revisions.
// It is presentation metadata: never execute a script to recover old dialogue.
public sealed record Wa2TextOrigin(string Script, int Slot)
{
    // Earlier versions of the port read the first operand triplet again when an
    // inserted English message followed without clearing VM operands. Repair
    // only that unambiguous paused-save signature, using the saved operands and
    // verified bytecode. Never replay commands or rewrite the source save.
    public static bool RepairRepeatedMessageSave(Wa2EngineMain game)
    {
        var script=game.Script;
        if(ActiveHash().Length==0 || script==null || script.Args.Count<6 || game.DialogueOrigins.Count!=1) return false;
        var args=script.Args;var origin=game.DialogueOrigins[0];
        if(args[0].CmdType!=CmdType.STR_VAR || args[^3].CmdType!=CmdType.STR_VAR ||
            origin.Script!=script.ScriptName || origin.Slot!=args[0].IntValue || origin.Slot==args[^3].IntValue ||
            args[^2].Get()!=0 || args[^1].Get()!=1 || game.CurMessageIdx!=args[1].Get()) return false;
        int slot=args[^3].IntValue;
        if(slot<=0 || slot>=script.Texts.Count) return false;
        byte[] code=Wa2Resource.LoadFileBuffer(script.ScriptName+".bnr");
        if(code==null || script.ScriptPos<40 || script.ScriptPos>code.Length ||
            BitConverter.ToUInt32(code,(int)script.ScriptPos-8)!=4 ||
            BitConverter.ToUInt32(code,(int)script.ScriptPos-4) is not (0x82 or 0x83 or 0x85)) return false;
        ReadOnlySpan<uint> operands=[3,(uint)slot,5,3,0,5,3,1];
        for(int n=0;n<operands.Length;n++)
            if(BitConverter.ToUInt32(code,(int)script.ScriptPos-40+n*4)!=operands[n]) return false;
        string previous=game.AdvMain.TextLabel.Text;
        if(previous!=script.Texts[origin.Slot]) return false;
        var replacement=new Wa2TextOrigin(script.ScriptName,slot);
        game.AdvMain.TextLabel.Clear();game.AdvMain.TextLabel.Text=script.Texts[slot];
        game.AdvMain.TextLabel.Segment=1;game.AdvMain.TextProgress=0;
        game.CurMessageIdx=0;game.DialogueOrigins=new(){replacement};
        var last=game.Backlogs.LastOrDefault();
        if(last?.Text==previous && last.Origins.Count==1 && last.Origins[0]==origin)
        {last.Text=script.Texts[slot];last.Origins=new(){replacement};last.Segment=0;}
        game.AdvMain.WaitKey=Pages(script.Texts[slot])>1;
        return true;
    }

    public static Wa2TextOrigin Capture(Wa2EngineMain game, Wa2Var argument) =>
        argument?.CmdType == CmdType.STR_VAR && argument.IntValue > 0 && argument.IntValue < game.Script.Texts.Count
            ? new(game.Script.ScriptName, argument.IntValue) : null;

    public static string ActiveHash()
    {
        if (Wa2GameData.Current?.Language != "en" || Wa2GameData.Current.IsSpecialContents) return "";
        if (!Wa2Resource.FileDic.TryGetValue("1001.txt", out var entry)) return "";
        string path = System.IO.Path.GetFullPath(System.IO.Path.Combine(Wa2Resource.ResPath, entry.PkgPath));
        return Wa2TranslationProfiles.VerifiedHash(path);
    }

    // Old saves lack addresses. Recover only when ALL possible matches in
    // BOTH verified banks yield the same pair of translations. Never mount the
    // comparison archive or execute a story command during this operation.
    public static bool RecoverLegacy(Wa2EngineMain game, string directory = null)
    {
        if (game.LegacyOriginsChecked) return false;
        game.LegacyOriginsChecked = true;
        if (ActiveHash().Length == 0) return false;
        directory ??= Wa2GameData.Current.Directory;
        var profiles = Wa2TranslationProfiles.List(directory);
        var todokanai = profiles.Find(p => p.Hash == Wa2TranslationProfiles.TodokanaiHash);
        var mao = profiles.Find(p => p.Hash == Wa2TranslationProfiles.MaoHash);
        if (todokanai == null || mao == null) return false;
        var wanted = new HashSet<string>(StringComparer.Ordinal);
        void Want(string text)
        {
            if (string.IsNullOrEmpty(text)) return;
            string[] parts = text.Split("\\k", StringSplitOptions.None);
            if (parts.Length > 64) return;
            for (int a = 0; a < parts.Length; a++) for (int b = a + 1; b <= parts.Length; b++)
                wanted.Add(string.Join("\\k", parts[a..b]));
        }
        if (game.DialogueOrigins.Count == 0) Want(game.AdvMain.TextLabel.Text);
        if (game.NameOrigin == null) Want(game.AdvMain.NameLabel.Text);
        foreach (var entry in game.Backlogs)
        {
            if (entry.Origins.Count == 0) Want(entry.Text);
            if (entry.NameOrigin == null) Want(entry.Name);
        }
        if (wanted.Count == 0) return false;
        var left = new Dictionary<string, FileEntry>(); var right = new Dictionary<string, FileEntry>();
        Wa2Resource.LoadPak(System.IO.Path.Combine(directory, todokanai.Archive), left);
        Wa2Resource.LoadPak(System.IO.Path.Combine(directory, mao.Archive), right);
        var matches = new Dictionary<string, (Wa2TextOrigin Origin, string Left, string Right)>(StringComparer.Ordinal);
        var ambiguous = new HashSet<string>();
        foreach (var pair in left)
        {
            if (!pair.Key.EndsWith(".txt", StringComparison.Ordinal) || !right.TryGetValue(pair.Key, out var other)) continue;
            string[] x = game.Wa2Encoding.GetString(Wa2Resource.LoadFileBuffer(pair.Value)).Split(',');
            string[] y = game.Wa2Encoding.GetString(Wa2Resource.LoadFileBuffer(other)).Split(',');
            if (x.Length != y.Length) continue;
            for (int i = 1; i < x.Length; i++) foreach (string text in new[] { x[i], y[i] })
            {
                if (!wanted.Contains(text)) continue;
                if (matches.TryGetValue(text, out var previous) && (previous.Left != x[i] || previous.Right != y[i])) ambiguous.Add(text);
                else matches[text] = (new(pair.Key[..^4], i), x[i], y[i]);
            }
        }
        List<Wa2TextOrigin> Find(string text)
        {
            if (string.IsNullOrEmpty(text)) return new();
            string[] parts = text.Split("\\k", StringSplitOptions.None);
            if (parts.Length > 64) return new();
            var paths = new Dictionary<int, (List<Wa2TextOrigin> Origins, string Left, string Right)>();
            var bad = new HashSet<int>(); paths[0] = (new(), "", "");
            for (int b = 1; b <= parts.Length; b++) for (int a = 0; a < b; a++)
            {
                if (!paths.TryGetValue(a, out var path)) continue;
                string key = string.Join("\\k", parts[a..b]);
                if (!matches.TryGetValue(key, out var found)) continue;
                string l = path.Left + (a == 0 ? "" : "\\k") + found.Left;
                string r = path.Right + (a == 0 ? "" : "\\k") + found.Right;
                if (bad.Contains(a) || ambiguous.Contains(key) || paths.TryGetValue(b, out var old) && (old.Left != l || old.Right != r)) bad.Add(b);
                paths[b] = (new(path.Origins) { found.Origin }, l, r);
            }
            return !bad.Contains(parts.Length) && paths.TryGetValue(parts.Length, out var result) ? result.Origins : new();
        }
        if (game.DialogueOrigins.Count == 0) game.DialogueOrigins = Find(game.AdvMain.TextLabel.Text);
        Wa2TextOrigin FindName(string text) { var matches = Find(text); return matches.Count == 1 ? matches[0] : null; }
        game.NameOrigin ??= FindName(game.AdvMain.NameLabel.Text);
        foreach (var entry in game.Backlogs)
        {
            if (entry.Origins.Count == 0) entry.Origins = Find(entry.Text);
            entry.NameOrigin ??= FindName(entry.Name);
        }
        // Legacy fixed fields truncate long dialogue/names. The final history
        // entry retains the full passage; use it only when its prefix agrees.
        var last = game.Backlogs.LastOrDefault();
        if (last?.Origins.Count > 0 && game.DialogueOrigins.Count == 0 && game.AdvMain.TextLabel.Text?.Length == 512 &&
            last.Text.StartsWith(game.AdvMain.TextLabel.Text, StringComparison.Ordinal))
        {
            game.DialogueOrigins = new(last.Origins); game.AdvMain.TextLabel.Text = last.Text;
        }
        if (last?.NameOrigin != null && game.NameOrigin == null && game.AdvMain.NameLabel.Text?.Length == 8 &&
            last.Name.StartsWith(game.AdvMain.NameLabel.Text, StringComparison.Ordinal))
        { game.NameOrigin = last.NameOrigin; game.AdvMain.NameLabel.Text = last.Name; }
        return true;
    }

    public static int Rebind(Wa2EngineMain game, string sourceHash, bool recoveredLegacy = false)
    {
        string targetHash = ActiveHash();
        if (targetHash.Length == 0 || !recoveredLegacy && (sourceHash == targetHash || Wa2TranslationProfiles.Identify(sourceHash).Length == 0)) return 0;
        var banks = new Dictionary<string, string[]>();
        string Resolve(Wa2TextOrigin origin)
        {
            if (origin == null) return null;
            if (!banks.TryGetValue(origin.Script, out var bank))
            {
                byte[] bytes = Wa2Resource.LoadFileBuffer(origin.Script + ".txt");
                if (bytes == null) return null;
                bank = game.Wa2Encoding.GetString(bytes).Split(','); banks[origin.Script] = bank;
            }
            return origin.Slot > 0 && origin.Slot < bank.Length ? bank[origin.Slot] : null;
        }
        string Passage(List<Wa2TextOrigin> origins)
        {
            if (origins.Count == 0) return null;
            var parts = origins.Select(Resolve).ToArray();
            return parts.Any(p => p == null) ? null : string.Join("\\k", parts);
        }
        int unresolved = 0;
        string previousCurrent = game.AdvMain.TextLabel.Text;
        string text = Passage(game.DialogueOrigins);
        if (text != null)
        {
            // Different page boundaries have no exact offset correspondence.
            // Reopen this passage from its first page rather than skip wording.
            if (Pages(text) != Pages(game.AdvMain.TextLabel.Text)) game.AdvMain.TextLabel.Segment = 1;
            game.AdvMain.TextLabel.Segment = Math.Clamp(game.AdvMain.TextLabel.Segment, 1, Pages(text) + 1);
            game.AdvMain.WaitKey = game.AdvMain.TextLabel.Segment <= Pages(text);
            game.AdvMain.TextProgress = 0;
            game.AdvMain.TextLabel.Text = text;
        }
        else if (!string.IsNullOrEmpty(game.AdvMain.TextLabel.Text)) unresolved++;
        if (Resolve(game.NameOrigin) is { } name) game.AdvMain.NameLabel.Text = name;
        foreach (var entry in game.Backlogs)
        {
            if (Passage(entry.Origins) is { } translated)
            {
                if (Pages(translated) != Pages(entry.Text)) entry.Segment =
                    ReferenceEquals(entry, game.Backlogs.LastOrDefault()) && entry.Text == previousCurrent
                        ? Math.Max(0, game.AdvMain.TextLabel.Segment - 1)
                        : entry.Segment >= Pages(entry.Text) ? Pages(translated) : 0;
                entry.Text = translated;
            }
            else if (!string.IsNullOrEmpty(entry.Text)) unresolved++;
            if (Resolve(entry.NameOrigin) is { } speaker) entry.Name = speaker;
        }
        return unresolved;
    }
    private static int Pages(string text) => (text ?? "").Split("\\k", StringSplitOptions.None).Length - 1;
}
