// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2EngineMain
{
    public void SaveInspectionReadingPoint(int slot, bool quick)
    {
        if (!Wa2UiInspection.Enabled || !CanSavePassage || slot is < 0 or >= 100)
            throw new InvalidOperationException("A validated inspection fixture at a readable passage is required.");
        GameSav.SaveData(slot);
        if(quick)GameSav.SaveRecovery(SavPath+"quick.sav");
    }

    public GDict VerifyChapterProgressFixture()
    {
        if(!Wa2UiInspection.Enabled || Wa2GameData.Current==null)
            throw new InvalidOperationException("A validated chapter progress fixture is required.");
        using var index = System.Text.Json.JsonDocument.Parse(
            System.IO.File.ReadAllBytes(Path.Combine(Wa2UiInspection.Root, Wa2ChapterProgress.CatalogFile)));
        var data = index.RootElement.GetProperty("scripts");
        string store = Path.Combine(Wa2UiInspection.Root, "coverage-check", Guid.NewGuid().ToString("N"));
        var progress = Wa2ChapterProgress.TryOpen(Wa2GameData.Current, Wa2TextOrigin.ActiveHash(), store);
        var checks = new GDict {
            ["split_patch_addresses_shares_original_estimate"] = progress.Estimate("1012_030_2",1)
                == progress.Estimate("1012_030",310) && progress.Estimate("1012_030",310) != null,
            ["unknown_passage_is_omitted"] = progress.Estimate("9999",1) == null
        };
        foreach (char chapter in "123")
        {
            var ids = data.EnumerateObject().Where(s=>s.Name[0]==chapter)
                .SelectMany(s=>s.Value.EnumerateArray().Select(row=>(script:s.Name,id:row[0].GetInt32()))).ToArray();
            foreach (var address in ids[..^1])
            {
                progress.Mark(address.script,address.id,0);
                progress.Mark(address.script,address.id,0);
            }
            string representative = ids[0].script;
            checks[$"chapter_{chapter}_duplicates_cannot_reach_100_percent"] = progress.Completion(representative)?.Percent == 99;
            var last = ids[^1];
            progress.Mark(last.script,last.id,0);
            checks[$"chapter_{chapter}_all_canonical_passages_reach_100_percent"] = progress.Completion(representative)?.Percent == 100;
        }
        progress.Flush();
        progress = Wa2ChapterProgress.TryOpen(Wa2GameData.Current, Wa2TextOrigin.ActiveHash(), store);
        checks["coverage_survives_an_independent_store_load"] =
            progress.Completion("1001")?.Percent==100 && progress.Completion("2001")?.Percent==100 &&
            progress.Completion("3001")?.Percent==100;
        return checks;
    }

    public GDict InspectSavedChapterProgress()
    {
        if (!Wa2UiInspection.Enabled) throw new InvalidOperationException("An isolated inspection fixture is required.");
        var results = new GDict();
        int preference = Prefs.GetConfig(Wa2ChapterProgress.Preference);
        try
        {
            foreach (string path in System.IO.Directory.EnumerateFiles(ProjectSettings.GlobalizePath(SavPath), "*.sav"))
            {
                string name = Path.GetFileName(path);
                if (name != "quick.sav" && !name.StartsWith("sav", StringComparison.Ordinal)) continue;
                if (!ReaderSaveStore.IsValid(path, Wa2SaveFormat.Validate)) continue;
                var modes = new GDict();
                foreach (var mode in new[]{ Wa2ChapterProgressMode.Off, Wa2ChapterProgressMode.Playthrough, Wa2ChapterProgressMode.Completion })
                {
                    Prefs.SetConfig(Wa2ChapterProgress.Preference, (int)mode);
                    modes[mode.ToString()] = Wa2ChapterProgress.DescribeSave(this, path)?.Label ?? "";
                }
                results[name] = modes;
            }
        }
        finally { Prefs.SetConfig(Wa2ChapterProgress.Preference, preference); }
        return results;
    }

    public void SeekLocalReadingFixture(int position)
    {
        if(!Wa2UiInspection.Enabled || Script==null || position<0)
            throw new InvalidOperationException("This probe requires an isolated reading fixture.");
        Script.Args.Clear();
        Script.ScriptPos=(uint)position;
        AdvMain.State=Wa2AdvMain.AdvState.END;
    }

    public void SetLocalUnrestrictedReader(bool unrestricted)
    {
        if(!Wa2UiInspection.Enabled || !unrestricted)
            throw new InvalidOperationException("This comparison requires an isolated reading fixture.");
        AdvMain.FitsReadingPage=(_,_)=>true;
    }

    public GDict InspectStartupThemeWork()
    {
        if(!Wa2UiInspection.Enabled)throw new InvalidOperationException("An isolated inspection fixture is required.");
        var clock=System.Diagnostics.Stopwatch.StartNew();
        var full=Wa2PhoneTheme.Export(Path.Combine(Wa2UiInspection.Root,"theme-full"));
        long fullMs=clock.ElapsedMilliseconds;
        clock.Restart();
        var tap=Wa2PhoneTheme.Export(Path.Combine(Wa2UiInspection.Root,"theme-tap"),tapOnly:true);
        return new GDict {["full_ms"]=fullMs,["deferred_ms"]=clock.ElapsedMilliseconds,
            ["full_files"]=full.Count,["deferred_files"]=tap.Count};
    }

    public GDict VerifyPhoneTheme()
    {
        var results = new GDict();
        string directory = ProjectSettings.GlobalizePath("res://build/phone-theme-check");
        byte[] original = Wa2Resource.LoadFileBuffer("sys_03102.tga");
        var theme = Wa2PhoneTheme.Export(directory);
        using Image clean = Image.LoadFromFile(theme["sys_03102"].AsString());
        using Image source = Wa2Resource.DecodeTga(original);
        results["button_matte_removed"] = clean.GetPixel(458, 14).A == 0;
        float edge = clean.GetPixel(460, 16).A;
        results["button_edge_retains_antialiasing"] = edge > 0 && edge < 1;
        results["opaque_button_art_preserved"] = clean.GetPixel(470, 26).IsEqualApprox(source.GetPixel(470, 26));
        results["button_atlas_source_untouched"] = original.SequenceEqual(Wa2Resource.LoadFileBuffer("sys_03102.tga"));
        results["active_voice_meter_exported"] = theme.ContainsKey("sys_03211") && System.IO.File.Exists(theme["sys_03211"].AsString());
        using Image font = Image.LoadFromFile(theme["本体80"].AsString());
        using Image originalFont = Wa2Resource.DecodeTga(Wa2Resource.LoadFileBuffer("本体80.tga"));
        font.Convert(Image.Format.Rgba8); originalFont.Convert(Image.Format.Rgba8);
        results["phone_font_pixels_preserved"] = font.GetData().SequenceEqual(originalFont.GetData());
        using Image glow = Image.LoadFromFile(theme["t0101"].AsString());
        results["title_uses_original_soft_button_highlight"] = glow.GetWidth() == 320 && glow.GetHeight() == 80 && glow.GetPixel(0,20).A == 0 && glow.GetPixel(160,20).A > 0.5;
        using Image songs = Image.LoadFromFile(theme["sys_00300"].AsString());
        using Image musicMeter = Image.LoadFromFile(theme["sys_00301"].AsString());
        results["music_hud_uses_original_title_atlas_and_meter"] = songs.GetHeight() / 16 == Wa2Def.BgmSlot.Length && musicMeter.GetWidth() == 192 && musicMeter.GetHeight() == 8;
        results["title_retains_original_publisher_credit"] = theme.ContainsKey("t0020");
        return results;
    }

    public GDict VerifyPhoneReading()
    {
        var checks = new GDict();
        var lines = new List<BacklogEntry> {
            new() { Name = "Earlier", Text = "Read paragraph.", Segment = 0 },
            new() { Name = "Current", Text = "Do not expose this unrevealed text", Segment = 0 }
        };
        string page = Wa2PhoneUi.BuildReadingPrefix(lines);
        checks["book_page_retains_completed_paragraphs"] = page.Contains("Earlier:\nRead paragraph.");
        checks["book_page_never_exposes_live_entry"] = !page.Contains("unrevealed");
        var japanese=new List<BacklogEntry> {
            new() {Name="春希",Text="こんにちは。",Segment=0},
            new() {Name="春希",Text="行こう。",Segment=0},
            new() {Name="雪菜",Text="待って。",Segment=0},
            new() {Name="春希",Text="うん。",Segment=0},
            new() {Name="",Text="Narration",Segment=0},
            new() {Name="春希",Text="分かった。",Segment=0},
            new() {Name="",Text="Current passage",Segment=0}
        };
        string jpPage=Wa2PhoneUi.BuildReadingPrefix(japanese);
        checks["full_page_recognizes_unfinished_translated_clauses"] =
            Wa2AdvMain.IsSplitReadingSentence("after dark~", " or went") &&
            Wa2AdvMain.IsSplitReadingSentence("after dark,", "^or went") &&
            Wa2AdvMain.IsSplitReadingSentence("I breathed", " the air");
        checks["full_page_keeps_scripted_and_sentence_boundaries"] =
            !Wa2AdvMain.IsSplitReadingSentence("What do I do?", "If I lose") &&
            !Wa2AdvMain.IsSplitReadingSentence("Wait...", "before you") &&
            !Wa2AdvMain.IsSplitReadingSentence("I thought--", "perhaps") &&
            !Wa2AdvMain.IsSplitReadingSentence("finished.\"", "she said") &&
            !Wa2AdvMain.IsSplitReadingSentence("the bell\\k", " rang") &&
            !Wa2AdvMain.IsSplitReadingSentence("the bell", "\\k rang") &&
            !Wa2AdvMain.IsSplitReadingSentence("the bell", "\nrang") &&
            !Wa2AdvMain.IsSplitReadingSentence("ベルが", "鳴った。");
        checks["book_groups_unicode_names_and_resets_after_narration"] =
            jpPage=="春希:\nこんにちは。\n\n行こう。\n\n雪菜:\n待って。\n\n春希:\nうん。\n\nNarration\n\n春希:\n分かった。\n\n";
        using (var label = new Wa2Label()) {
            label.SetText("Fade into the next line.", 12);
            checks["phone_reveal_opacity_matches_engine_glyphs"] = label.VisibleGlyphAlpha.Length == label.VisiblePlainText.Length && label.VisibleGlyphAlpha.Any(a => a > 0 && a < 1);
            label.SetText("Fade into the next line.",-1);
            checks["instant_text_has_no_lingering_fade"] = label.VisibleGlyphAlpha.All(a => a == 1);
            if(label.EnglishLayout)
            {
                label.PixelWidth=350;
                label.SetText("I'm just\\nhelping.");
                float authoredHeight=label.TextBounds.End.Y;
                label.ReflowPageProse=true;
                label.SetText("I'm just\\nhelping.");
                checks["full_page_reflows_pc_hints_with_logical_spaces"] =
                    label.TextBounds.End.Y<authoredHeight && label.VisiblePlainText=="I'm just helping.";
                label.SetText("First paragraph.\\nSecond paragraph.");
                checks["full_page_preserves_paragraph_boundaries"] = label.TextBounds.End.Y==authoredHeight;
                var shortPause=label.SetText("Stay for a\\k\\nmoment.");
                checks["short_continuation_keeps_original_segment"] = shortPause.WaitKey && shortPause.ShortContinuation;
                checks["short_fragment_can_continue_into_a_later_entry"] =
                    label.SetText("I spoke with\\k\\nher ").ShortContinuation;
                checks["desktop_page_continuation_is_not_limited_to_three_words"] =
                    label.SetText("We finally revived\\k\\nthe conversation we'd let die.").ShortContinuation;
                label.SetText("Stay for a\\k\\nmoment.");
                label.Segment=1;
                label.SetText(label.Text);
                checks["full_page_reflows_across_wait_newline"] =
                    label.TextBounds.End.Y<authoredHeight && label.VisiblePlainText=="Stay for a moment.";
                label.Segment=0;
                checks["standalone_and_vm_waits_are_preserved"] =
                    !label.SetText("Stay here.\\k\\nI'll come back.").ShortContinuation &&
                    !label.SetText("Stay for a\\k moment.").ShortContinuation &&
                    !label.SetText("Stay for a\\k\\nNew question.").ShortContinuation &&
                    !label.SetText("And then…\\k\\nshe left.").ShortContinuation &&
                    !label.SetText("I thought--\\k\\nperhaps.").ShortContinuation &&
                    !label.SetText("If this fails~\\k\\nwe leave.").ShortContinuation;
                var padded=label.InspectLayout(" ^First paragraph.\\n ^Second paragraph.",-1,0);
                var starts=padded["glyphs"].AsGodotArray().Select(glyph=>glyph.AsGodotDictionary())
                    .GroupBy(glyph=>glyph["y"].AsInt32()).Select(row=>row.First()["x"].AsInt32());
                checks["full_page_removes_pc_padding_but_preserves_paragraphs"] =
                    starts.SequenceEqual(new[]{0,0}) && label.VisiblePlainText=="First paragraph. Second paragraph.";
                // Separate script entries share a line in the full-page reader.
                // The second entry can include PC padding in its reveal stream.
                label.SetText("I breathed");
                bool hasJoin=label.TryGetReadingContinuation(out var join);
                int space=Wa2EnglishText.Advance(' ',label.FontSize,label.LineSpacing);
                label.FirstLineIndent=(int)join.X;
                var plainJoin=label.InspectLayout("the air",-1,0);
                var paddedJoin=label.InspectLayout(" ^the air",-1,0);
                var firstGlyph=paddedJoin["glyphs"].AsGodotArray()[0].AsGodotDictionary();
                checks["full_page_join_uses_one_separator_with_or_without_source_padding"] =
                    hasJoin && firstGlyph["character"].AsString()=="t" && firstGlyph["x"].AsInt32()==(int)join.X &&
                    plainJoin["end"].AsVector2()==paddedJoin["end"].AsVector2() && label.VisiblePlainText=="the air";
                label.PixelWidth=(int)join.X+3*space;
                var exactFit=label.InspectLayout(" the",-1,0)["glyphs"].AsGodotArray()[0].AsGodotDictionary();
                label.PixelWidth--;
                var wrapped=label.InspectLayout(" the",-1,0)["glyphs"].AsGodotArray()[0].AsGodotDictionary();
                checks["joined_word_uses_remaining_width_and_wraps_at_left_margin"] =
                    exactFit["x"].AsInt32()==(int)join.X && exactFit["y"].AsInt32()==0 &&
                    wrapped["x"].AsInt32()==0 && wrapped["y"].AsInt32()>0;
                var joinedHistory=new List<BacklogEntry> {
                    new() {Text="I breathed",Segment=0,JoinsNextInBook=true},
                    new() {Text=" ^the air.",Segment=0}, new() {Text="Next passage.",Segment=0}
                };
                checks["native_history_uses_one_separator_after_live_entry_advances"] =
                    Wa2PhoneUi.BuildReadingPrefix(joinedHistory)=="I breathed the air.\n\n";
                label.FirstLineIndent=0;
                label.ReflowPageProse=false;
                label.SetText(" the");
                checks["normal_dialogue_retains_source_prefix"]=label.VisiblePlainText==" the";
            }
            else
            {
                label.PixelWidth=70;
                label.ReflowPageProse=true;
                var punctuation=label.InspectLayout("春の風\\n、雪。",-1,0);
                var glyphs=punctuation["glyphs"].AsGodotArray();
                checks["full_page_keeps_japanese_punctuation_with_its_glyph"]=
                    glyphs[2].AsGodotDictionary()["y"].AsInt32()==glyphs[3].AsGodotDictionary()["y"].AsInt32();
            }
        }
        int multi = Array.FindIndex(Wa2Def.CgSlot, ids => ids.Length > 1);
        int allowed = Wa2Def.CgSlot[multi][1];
        checks["gallery_never_exposes_locked_variations"] = Wa2PhoneUi.UnlockedCgVariants(multi, id => id == allowed ? 1 : 0).SequenceEqual(new[] { allowed });
        checks["gallery_rejects_invalid_slots"] = Wa2PhoneUi.UnlockedCgVariants(-1, _ => 1).Length == 0;
        var progress = SysSav; var perPatch = TranslationReadProgress;
        int script = ScriptIdx, message = CurMessageIdx, policy = Prefs.GetConfig("read_per_translation");
        bool wasRead = HasReadMessage, oldShared = _messageWasReadShared, oldPatch = _messageWasReadTranslation;
        var readEntry = _readEntry; int readScript = _readScript, readMessage = _readMessage;
        string root = Path.Combine(Path.GetTempPath(), "wa2-read-check-" + Guid.NewGuid().ToString("N")); Directory.CreateDirectory(root);
        try {
            SysSav = new Wa2GlobalProgress(Path.Combine(root,"sys.sav"));
            TranslationReadProgress = new Wa2ReadProgress(Path.Combine(root,"patch.sav"));
            ScriptIdx = 0; CurMessageIdx = 4000; _readMessage = -1;
            Prefs.SetConfig("read_per_translation",0); BeginReadMessage();
            checks["first_read_is_not_previously_read"] = !HasReadMessage && GetReadMessage(4000);
            SetScriptIdx(Wa2Def.ScriptList[0]);
            checks["script_helper_does_not_reclassify_visible_text"] = !HasReadMessage;
            BeginReadMessage(); checks["same_passage_continuation_stays_unread"] = !HasReadMessage;
            CurMessageIdx = 4001; BeginReadMessage(); CurMessageIdx = 4000; BeginReadMessage();
            checks["returning_to_earlier_passage_is_read"] = HasReadMessage;
            TranslationReadProgress = new Wa2ReadProgress(Path.Combine(root,"other-patch.sav")); _readMessage = -1;
            Prefs.SetConfig("read_per_translation",1); BeginReadMessage();
            checks["different_translation_keeps_separate_read_state"] = !HasReadMessage && GetReadMessage(4000);
            Prefs.SetConfig("read_per_translation",0); RefreshReadPolicy();
            checks["shared_read_policy_restores_shared_history"] = HasReadMessage;
            Prefs.SetConfig("read_per_translation",1); RefreshReadPolicy();
            checks["policy_change_does_not_reclassify_current_first_read"] = !HasReadMessage;
            TranslationReadProgress.Flush();
            checks["translation_read_history_survives_restart"] = new Wa2ReadProgress(Path.Combine(root,"other-patch.sav")).Read(0,4000);
        } finally {
            SysSav = progress; TranslationReadProgress = perPatch; ScriptIdx = script; CurMessageIdx = message; Prefs.SetConfig("read_per_translation",policy);
            HasReadMessage = wasRead; _messageWasReadShared = oldShared; _messageWasReadTranslation = oldPatch;
            _readEntry = readEntry; _readScript = readScript; _readMessage = readMessage;
            Directory.Delete(root,true);
        }
        return checks;
    }

    public GDict VerifyEnglishPhoneFonts(string maoPak)
    {
        var index = new Dictionary<string, FileEntry>(Wa2Resource.FileDic);
        string[] names = { "本体80.tga", "袋影80.tga", "14pt本体.tga", "14pt袋.tga" };
        var before = names.Select(Wa2Resource.LoadFileBuffer).ToArray();
        try
        {
            Wa2Resource.LoadPak(maoPak);
            return new GDict { ["english_patch_font_atlases_identical"] = names.Select((name, n) =>
                before[n] != null && before[n].SequenceEqual(Wa2Resource.LoadFileBuffer(name) ?? Array.Empty<byte>())).All(same => same) };
        }
        finally
        {
            Wa2Resource.FileDic.Clear(); foreach (var pair in index) Wa2Resource.FileDic[pair.Key] = pair.Value;
        }
    }

    public GDict VerifyPhoneOptions()
    {
        var result = new GDict(); var previous = Prefs.ConfigFile;
        using var fixture = new ConfigFile(); fixture.Parse(previous.EncodeToText());
        try
        {
            Prefs.ConfigFile = fixture; Prefs.EnsureConfigDefaults();
            result["reject_unknown_setting"] = !Wa2PhoneOptions.TrySet(Prefs, "arbitrary_path", 1);
            result["reject_obsolete_character_level"] = !Wa2PhoneOptions.TrySet(Prefs, "char_level0", 128);
            result["reject_invalid_toggle"] = !Wa2PhoneOptions.TrySet(Prefs, "ero_voice", 2);
            fixture.EraseSectionKey("DEFAULT", "reader_spacing"); Prefs.EnsureConfigDefaults();
            result["older_settings_keep_standard_leading"] = Prefs.GetConfig("reader_spacing") == 1 && Prefs.ReaderLineSpacing(19,7) == 7;
            result["reject_invalid_line_spacing"] = !Wa2PhoneOptions.TrySet(Prefs, "reader_spacing", -1) && !Wa2PhoneOptions.TrySet(Prefs, "reader_spacing", 3) && Prefs.GetConfig("reader_spacing") == 1;
            Wa2PhoneOptions.TrySet(Prefs, "reader_spacing", 2);
            using var spacingRoundtrip = new ConfigFile(); spacingRoundtrip.Parse(fixture.EncodeToText());
            result["line_spacing_survives_settings_roundtrip"] = spacingRoundtrip.GetValue("DEFAULT", "reader_spacing").AsInt32() == 2;
            Wa2PhoneOptions.TrySet(Prefs, "reader_spacing", 1);
            fixture.EraseSectionKey("DEFAULT", "dock_style");
            fixture.EraseSectionKey("DEFAULT", "dock_left_handed");
            fixture.EraseSectionKey("DEFAULT", "dock_quick_shortcuts");
            Prefs.EnsureConfigDefaults();
            result["older_settings_keep_standard_dock"] = Prefs.GetConfig("dock_left_handed") == 0 && Prefs.GetConfig("dock_quick_shortcuts") == 1 &&
                Prefs.GetConfig("dock_style")== (int)Wa2DockStyle.Classic;
            result["invalid_dock_selections_rejected"] = !Wa2PhoneOptions.TrySet(Prefs, "dock_left_handed", -1) &&
                !Wa2PhoneOptions.TrySet(Prefs, "dock_quick_shortcuts", 2) && !Wa2PhoneOptions.TrySet(Prefs, "dock_style", 3);
            Wa2PhoneOptions.TrySet(Prefs,"dock_style",(int)Wa2DockStyle.Immersive);
            Wa2PhoneOptions.TrySet(Prefs, "dock_left_handed", 1);
            Wa2PhoneOptions.TrySet(Prefs, "dock_quick_shortcuts", 0);
            using var dockRoundtrip = new ConfigFile(); dockRoundtrip.Parse(fixture.EncodeToText());
            result["dock_preferences_survive_settings_roundtrip"] = dockRoundtrip.GetValue("DEFAULT", "dock_left_handed").AsInt32() == 1 &&
                dockRoundtrip.GetValue("DEFAULT", "dock_quick_shortcuts").AsInt32() == 0 &&
                dockRoundtrip.GetValue("DEFAULT","dock_style").AsInt32() == (int)Wa2DockStyle.Immersive;
            fixture.EraseSectionKey("DEFAULT", "reader_next_swipe");
            fixture.EraseSectionKey("DEFAULT", "reader_backlog_swipe");
            fixture.EraseSectionKey("DEFAULT","reader_tap_anywhere");
            Prefs.EnsureConfigDefaults();
            result["older_settings_have_no_swipe_bindings"] = Prefs.GetConfig("reader_next_swipe")==0 &&
                Prefs.GetConfig("reader_backlog_swipe")==0;
            result["background_tap_defaults_to_on"]=Prefs.GetConfig("reader_tap_anywhere")==1 &&
                !Wa2PhoneOptions.TrySet(Prefs,"reader_tap_anywhere",2);
            Wa2PhoneOptions.TrySet(Prefs,"reader_tap_anywhere",0);
            Prefs.EnsureConfigDefaults();
            result["swipe_bindings_validate_range_and_conflicts"] = Wa2PhoneOptions.TrySet(Prefs,"reader_next_swipe",1) &&
                !Wa2PhoneOptions.TrySet(Prefs,"reader_backlog_swipe",1) &&
                !Wa2PhoneOptions.TrySet(Prefs,"reader_backlog_swipe",3) && Prefs.GetConfig("reader_backlog_swipe")==0 &&
                Wa2PhoneOptions.TrySet(Prefs,"reader_backlog_swipe",2);
            using var swipeRoundtrip = new ConfigFile(); swipeRoundtrip.Parse(fixture.EncodeToText());
            result["background_tap_off_survives_settings_roundtrip"]=swipeRoundtrip.GetValue("DEFAULT","reader_tap_anywhere").AsInt32()==0;
            result["swipe_bindings_survive_settings_roundtrip"] = swipeRoundtrip.GetValue("DEFAULT","reader_next_swipe").AsInt32()==1 &&
                swipeRoundtrip.GetValue("DEFAULT","reader_backlog_swipe").AsInt32()==2;
            fixture.SetValue("DEFAULT","hide_save_previews",1);
            Prefs.EnsureConfigDefaults();
            result["retired_save_preview_preference_is_removed"]=!fixture.HasSectionKey("DEFAULT","hide_save_previews") &&
                !Wa2PhoneOptions.TrySet(Prefs,"hide_save_previews",1);
            fixture.EraseSectionKey("DEFAULT","background_dim");
            Prefs.EnsureConfigDefaults();
            result["older_settings_default_to_undimmed_background"]=Prefs.GetConfig("background_dim")==0;
            result["background_dimming_validates_range"]=!Wa2PhoneOptions.TrySet(Prefs,"background_dim",-1) &&
                !Wa2PhoneOptions.TrySet(Prefs,"background_dim",4) && Wa2PhoneOptions.TrySet(Prefs,"background_dim",2);
            using var dimRoundtrip=new ConfigFile();
            dimRoundtrip.Parse(fixture.EncodeToText());
            result["background_dimming_survives_settings_roundtrip"]=dimRoundtrip.GetValue("DEFAULT","background_dim").AsInt32()==2;
            result["portrait_position_is_validated_and_has_no_landscape_effect"]=
                Wa2PhoneOptions.TrySet(Prefs,"portrait_scene_y",1) && !Wa2PhoneOptions.TrySet(Prefs,"portrait_scene_y",3) &&
                Wa2PhoneOptions.PortraitOffset(Prefs,"portrait_scene_y",true,44)==-44 &&
                Wa2PhoneOptions.PortraitOffset(Prefs,"portrait_scene_y",false,44)==0;
            result["auto_delay_range"] = Wa2PhoneOptions.TrySet(Prefs, "auto_max", 256) && Prefs.GetConfig("auto_max") == 600;
            int[] ids = { 0,2,1,3,4,5,10,11,12,14 };
            bool groups = true;
            for (int n = 0; n < ids.Length; n++)
            {
                groups &= Wa2Prefs.CharacterGroup(ids[n]) == n;
                Wa2PhoneOptions.TrySet(Prefs, "char_voice" + n, 0);
                groups &= !Prefs.CanPlayCharVoice(ids[n]);
            }
            result["all_character_groups"] = groups;
            fixture.SetValue("DEFAULT","char_level1",64);
            using var voice = new Wa2VoiceAudio { Chr = 2 };
            voice.SetVolume(192, 0); voice._Process(0);
            result["older_gain_is_ignored_without_altering_script_volume"] = voice.Volume == 192 &&
                Mathf.IsEqualApprox(Mathf.DbToLinear(voice.VolumeDb),0.75f) && Prefs.GetConfig("char_level1")==64;
            voice.SetVolume(192, 0.1f); voice._Process(0.05);
            result["authored_voice_fade_is_preserved"] = voice.Volume == 192 &&
                Mathf.IsEqualApprox(Mathf.DbToLinear(voice.VolumeDb),0.375f);
            var rows = new Godot.Collections.Array(); Wa2PhoneOptions.Add(rows, Prefs);
            result["adult_and_page_voice_controls"] = rows.Select(r => r.AsGodotDictionary()).Count(r => r["action"].AsString() is "setting:ero_voice" or "setting:page_voice") == 2;
            var characterRows = rows.Select(r => r.AsGodotDictionary()).Where(r => r["page"].AsInt32() == 2).ToArray();
            result["character_controls_exposed"] = characterRows.Length == 10 && characterRows.Select((r, n) =>
                r["kind"].AsString() == "voice" && r["action"].AsString() == "setting:char_voice" + n &&
                r["voiceOn"].AsBool() == (Prefs.GetConfig("char_voice" + n) != 0) &&
                !r.ContainsKey("value")).All(v => v);
        }
        finally { Prefs.ConfigFile = previous; }
        return result;
    }

    public GDict VerifyTranslationProfiles(string maoArchive)
    {
        using var testPreview = DisplayServer.GetName() == "headless" ? Image.CreateEmpty(256, 144, false, Image.Format.Rgb8) : null;
        GameSav.PreviewForTests = testPreview;
        var results = new GDict();
        string root = ProjectSettings.GlobalizePath("res://build/translation-profile-test-" + Guid.NewGuid().ToString("N"));
        System.IO.Directory.CreateDirectory(root);
        System.IO.Directory.CreateDirectory(Path.Combine(root, "IC"));
        string selection = ProjectSettings.GlobalizePath("user://translation.cfg");
        byte[] oldSelection = System.IO.File.Exists(selection) ? System.IO.File.ReadAllBytes(selection) : null;
        var originalIndex = new Dictionary<string, FileEntry>(Wa2Resource.FileDic);
        string oldScriptName = Script.ScriptName;
        int[] slots = { 9003, 9004 };
        foreach (int slot in slots)
            if (System.IO.File.Exists(ProjectSettings.GlobalizePath(SavPath + $"sav{slot}.sav"))) throw new IOException("Diagnostic slot already exists.");
        SetProcess(false);
        try
        {
            var first = Wa2TranslationProfiles.Import(root, Wa2GameData.Current.Resolve("en.pak"));
            results["first_patch_installed_as_base"] = first.Id == "installed" && first.Archive == "en.pak" &&
                new Wa2GameData(root, "en").TranslationLabel == "Todokanai TL";
            var imported = Wa2TranslationProfiles.Import(root, maoArchive);
            results["detect_imported_mao"] = imported.Label == "MAO TL 2.1.0" && imported.Verified;
            results["original_pack_preserved"] = Wa2TranslationProfiles.List(root).Find(p => p.Id == "installed").Hash == Wa2TranslationProfiles.TodokanaiHash;
            string subtitles = Path.Combine(root, "translations/mao/subtitles");
            results["matching_subtitles_imported"] = Wa2EnglishSubtitles.Parse(System.IO.File.ReadAllText(subtitles)).Sum(t => t.Content.Count) == 339;
            Wa2TranslationProfiles.Select(root, "mao");
            var selected = new Wa2GameData(root, "en");
            results["selection_restored_on_launch"] = selected.ScriptArchive == "translations/mao/en.pak" && selected.EnglishSubtitlePath == "translations/mao/subtitles";
            results["save_namespace_unchanged"] = selected.SaveProfile == Wa2GameData.Current.SaveProfile;
            bool needsGame = false;
            try { selected.Mount(); } catch (FileNotFoundException) { needsGame = true; }
            results["patch_alone_cannot_launch"] = needsGame;

            Script = new Wa2Script("1002"); ScriptStack.Clear(); ScriptStack.Push(Script);
            string todokanai = Script.Texts[24];
            AdvMain.TextLabel.Text = todokanai; AdvMain.TextLabel.Segment = 1;
            DialogueOrigins = new() { new("1002", 24) };
            Backlogs.Clear();
            Backlogs.Add(new() { Text = todokanai, Name = "", Origins = new() { new("1002", 24) },
                VoiceInfos = new() { new() { Chr = 2, Id = 1, Label = 1002, Volume = 192 } } });
            string joined = todokanai + "\\k" + Script.Texts[25];
            Backlogs.Add(new() { Text = joined, Name = "", Origins = new() { new("1002", 24), new("1002", 25) } });
            AdvMain.NameLabel.Text = ""; AdvMain.State = Wa2AdvMain.AdvState.WAIT_CLICK;
            Script.GloInts[7] = 391; GameFlags[4] = 17;
            uint position = Script.ScriptPos;
            GameSav.SaveData(9003);
            Wa2Resource.LoadPak(Path.Combine(root, imported.Archive));
            GameSav.LoadData(9003);
            string mao = Script.Texts[24];
            results["todokanai_save_under_mao"] = Script.ScriptName == "1002" && Script.ScriptPos == position &&
                Script.GloInts[7] == 391 && GameFlags[4] == 17 && AdvMain.TextLabel.Text == mao && mao != todokanai;
            results["history_retranslated_with_voice_preserved"] = Backlogs[0].Text == mao && Backlogs[0].VoiceInfos[0].Volume == 192;
            results["joined_history_retranslated"] = Backlogs[1].Text == mao + "\\k" + Script.Texts[25];
            results["page_break_difference_exercised"] = !todokanai.Contains("\\k") && mao.Contains("\\k");
            AdvMain.Update();
            results["translated_first_page_visible_and_next_page_waits"] = AdvMain.TextLabel.VisiblePlainText.Length > 0 && AdvMain.TextLabel.Segment == 1 && AdvMain.WaitKey;
            AdvMain.TextLabel.Text = mao; AdvMain.TextLabel.Segment = 2; AdvMain.WaitKey = false;
            GameSav.SaveData(9004);
            Wa2Resource.FileDic.Clear(); foreach (var pair in originalIndex) Wa2Resource.FileDic[pair.Key] = pair.Value;
            GameSav.LoadData(9004);
            results["mao_save_under_todokanai"] = Script.ScriptPos == position && Script.GloInts[7] == 391 && GameFlags[4] == 17 &&
                AdvMain.TextLabel.Text == todokanai && AdvMain.TextLabel.Segment == 1 && !AdvMain.WaitKey && Script.Texts[24] == todokanai;
            results["history_switches_back"] = Backlogs[0].Text == todokanai && Backlogs[1].Text == joined;
            DialogueOrigins.Clear(); foreach (var line in Backlogs) line.Origins.Clear(); LegacyOriginsChecked = false;
            bool recovered = Wa2TextOrigin.RecoverLegacy(this, root);
            results["legacy_exact_and_joined_references_recovered"] = recovered && DialogueOrigins.Count == 1 && Backlogs[1].Origins.Count > 0;
            Wa2Resource.LoadPak(Path.Combine(root, imported.Archive));
            Wa2TextOrigin.Rebind(this, Wa2TranslationProfiles.TodokanaiHash, recovered);
            results["legacy_current_and_history_can_switch"] = AdvMain.TextLabel.Text == mao && Backlogs[0].Text == mao;
            Backlogs.Add(new() { Text = "Unmatched diagnostic history", Name = "" }); LegacyOriginsChecked = false;
            recovered = Wa2TextOrigin.RecoverLegacy(this, root);
            int unmapped = Wa2TextOrigin.Rebind(this, Wa2TranslationProfiles.TodokanaiHash, recovered);
            results["unmatched_legacy_history_is_preserved_and_reported"] = unmapped > 0 && Backlogs[^1].Text == "Unmatched diagnostic history";
            Wa2Resource.FileDic.Clear(); foreach (var pair in originalIndex) Wa2Resource.FileDic[pair.Key] = pair.Value;
            Wa2TranslationProfiles.Select(root, "installed");
            results["switch_back_persists"] = Wa2TranslationProfiles.Selected(root).Hash == Wa2TranslationProfiles.TodokanaiHash;
            string invalid = Path.Combine(root, "invalid.pak"); System.IO.File.WriteAllBytes(invalid, new byte[32]);
            bool rejected = false; try { Wa2TranslationProfiles.Import(root, invalid); } catch (InvalidDataException) { rejected = true; }
            results["unknown_patch_rejected_without_replacing_base"] = rejected && Wa2TranslationProfiles.List(root).Find(p => p.Id == "installed").Hash == Wa2TranslationProfiles.TodokanaiHash;
            var duplicate = Wa2TranslationProfiles.Import(root, Wa2GameData.Current.Resolve("en.pak"));
            results["identical_import_uses_installed_archive"] = duplicate.Id == "installed" &&
                !System.IO.File.Exists(Path.Combine(root, "translations/todokanai/en.pak"));
            System.IO.File.Copy(Path.Combine(root, imported.Archive), Path.Combine(root, "en.pak"), true);
            results["mao_patched_install_detected"] = new Wa2GameData(root, "en").TranslationLabel == "MAO TL 2.1.0";
            Wa2TranslationProfiles.Import(root, Wa2GameData.Current.Resolve("en.pak"));
            Wa2TranslationProfiles.Select(root, "todokanai");
            var reverse = new Wa2GameData(root, "en");
            results["todokanai_selectable_from_mao_install"] = reverse.TranslationLabel == "Todokanai TL" && reverse.SaveProfile == selected.SaveProfile;
            System.IO.Directory.CreateDirectory(Path.Combine(root, "languages"));
            System.IO.File.WriteAllText(Path.Combine(root, "languages/en.cfg"), "[language]\nscript_archive=\"en.pak\"\n");
            rejected = false; try { Wa2TranslationProfiles.Select(root, "installed"); } catch (InvalidDataException) { rejected = true; }
            results["custom_profile_cannot_silently_ignore_selection"] = rejected && Wa2TranslationProfiles.SelectedId(root) == "todokanai";
            System.IO.File.Delete(Path.Combine(root, "languages/en.cfg"));
            System.IO.File.WriteAllBytes(Path.Combine(root, "en.pak"), new byte[33]);
            rejected = false; try { Wa2TranslationProfiles.Select(root, "mao"); } catch (InvalidDataException) { rejected = true; }
            results["unverified_base_cannot_switch"] = rejected;
            rejected = false; try { Wa2TranslationProfiles.Import(root, maoArchive); } catch (InvalidDataException) { rejected = true; }
            results["unverified_base_cannot_import"] = rejected;
        }
        finally
        {
            GameSav.PreviewForTests = null;
            Wa2Resource.FileDic.Clear(); foreach (var pair in originalIndex) Wa2Resource.FileDic[pair.Key] = pair.Value;
            if (oldSelection == null) System.IO.File.Delete(selection); else System.IO.File.WriteAllBytes(selection, oldSelection);
            foreach (int slot in slots) foreach (string suffix in new[] { "", ".previous", ".pending", ".previous.pending" })
                System.IO.File.Delete(ProjectSettings.GlobalizePath(SavPath + $"sav{slot}.sav" + suffix));
            SetProcess(true);
        }
        return results;
    }
}
#endif
