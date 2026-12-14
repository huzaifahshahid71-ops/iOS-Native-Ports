// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2Launcher
{
    public async void VerifyTranslationReload()
    {
        var checks = new GDict();
        using var preview = DisplayServer.GetName() == "headless" ? Image.CreateEmpty(256, 144, false, Image.Format.Rgb8) : null;
        var preserved = new Dictionary<string, byte[]>();
        string config = ProjectSettings.GlobalizePath("user://translation.cfg");
        preserved[config] = System.IO.File.Exists(config) ? System.IO.File.ReadAllBytes(config) : null;
        string saveRoot = ProjectSettings.GlobalizePath("user://saves/" + new Wa2GameData(PhoneResourceDirectory, "en").SaveProfile + "/");
        foreach (string name in new[] { "translation-resume.sav", "translation-resume.sav.previous", "SYSTEM.ini", "SYSTEM.ini.previous", "sys.sav", "sys.sav.previous" })
        {
            string path = Path.Combine(saveRoot, name);
            preserved[path] = System.IO.File.Exists(path) ? System.IO.File.ReadAllBytes(path) : null;
        }
        try
        {
            Wa2TranslationProfiles.Select(PhoneResourceDirectory, "installed");
            PhonePlay(); PhonePlay(); PhonePlay();
            var first = Wa2EngineMain.Engine;
            checks["queued_play_creates_one_engine"] = GetTree().Root.GetChildren().OfType<Wa2EngineMain>().Count() == 1;
            if (first.State == Wa2EngineMain.GameState.NONE) first.InitGame();
            first.GameSav.PreviewForTests = preview;
            first.HideVideo(); first.State = Wa2EngineMain.GameState.LOGO;
            first.PlayMovie("mv00");
            first.SkipOpening(); // Also cancel an opening whose decoder is still loading.
            for (int n = 0; n < 30; n++) await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
            checks["skip_cancels_loading_movie"] = first.State == Wa2EngineMain.GameState.TITLE && !first.VideoPlayer.IsOpen() && !first.VideoPlayer.IsPlaying;
            first.SetProcess(false);
            first.StartScript("1002"); first.UiMgr.OpenGame();
            uint beforeMovie = first.Script.ScriptPos;
            first.PlayMovie("mv00"); first.SkipCurrentMovie();
            for (int n = 0; n < 30; n++) await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
            checks["story_movie_skip_cancels_decoder_without_returning_to_title"] = !first.IsMovieActive && first.State == Wa2EngineMain.GameState.GAME && first.Script.ScriptPos == beforeMovie;
            first.BgInfo.Path = "";
            first.AdvMain.TextLabel.Text = first.Script.Texts[24]; first.AdvMain.TextLabel.Segment = 1;
            first.DialogueOrigins = new() { new("1002", 24) };
            first.AdvMain.State = Wa2AdvMain.AdvState.WAIT_CLICK;
            first.Backlogs.Add(new() { Text = first.Script.Texts[24], Origins = new() { new("1002", 24) } });
            first.Script.GloInts[7] = 391; first.GameFlags[4] = 17;
            uint position = first.Script.ScriptPos;
            string original = first.AdvMain.TextLabel.Text;
            // Allow the viewport to produce a real save thumbnail.
            await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
            Wa2TranslationProfiles.Select(PhoneResourceDirectory, "mao");
            var scriptBeforeFailure = first.Script;
            first.Script = null;
            bool checkpointRejected = false;
            try { await ReloadTranslation(true); } catch { checkpointRejected = true; }
            first.Script = scriptBeforeFailure;
            checks["checkpoint_failure_keeps_live_game"] = checkpointRejected && GodotObject.IsInstanceValid(first) && ReferenceEquals(Wa2EngineMain.Engine, first) && !IsReloading;
            await ReloadTranslation(true);
            var mao = Wa2EngineMain.Engine; mao.SetProcess(false);
            mao.GameSav.PreviewForTests = preview;
            checks["reload_retires_old_engine"] = !GodotObject.IsInstanceValid(first) && GetTree().Root.GetChildren().OfType<Wa2EngineMain>().Count() == 1;
            checks["mao_active_and_english"] = Wa2GameData.Current.TranslationId == "mao" && mao.Lang == Wa2EngineMain.Language.EN;
            checks["mao_passage_and_history_rebound"] = mao.AdvMain.TextLabel.Text != original && mao.AdvMain.TextLabel.Text == mao.Script.Texts[24] && mao.Backlogs.Last().Text == mao.Script.Texts[24];
            checks["mao_position_and_flags_preserved"] = mao.Script.ScriptPos == position && mao.Script.GloInts[7] == 391 && mao.GameFlags[4] == 17;
            checks["reload_does_not_start_opening"] = !mao.VideoPlayer.IsOpen() && !mao.VideoPlayer.IsPlaying && mao.State == Wa2EngineMain.GameState.GAME;
            string maoFont = Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(Wa2Resource.LoadFileBuffer("本体80.tga")));
            Wa2TranslationProfiles.Select(PhoneResourceDirectory, "installed");
            await ReloadTranslation(true);
            var restored = Wa2EngineMain.Engine; restored.SetProcess(false);
            checks["return_to_todokanai_preserves_passage_and_history"] = restored.AdvMain.TextLabel.Text == original && restored.Backlogs.Last().Text == original && restored.Script.ScriptPos == position;
            checks["english_font_same_across_profiles"] = maoFont == Convert.ToHexString(System.Security.Cryptography.SHA256.HashData(Wa2Resource.LoadFileBuffer("本体80.tga"))) && restored.Lang == Wa2EngineMain.Language.EN;
            checks["one_engine_after_round_trip"] = GetTree().Root.GetChildren().OfType<Wa2EngineMain>().Count() == 1;
            restored.UiMgr.OpenTitleMenu();
            restored.UiMgr.OpenGame();
            for (int n = 0; n < 180; n++) await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
            checks["title_animation_cannot_reopen_title"] = restored.State == Wa2EngineMain.GameState.GAME && !restored.UiMgr.TitleMenu.Visible && !restored.UiMgr.TitleMenu.AnimationPlayer.IsPlaying();
            restored.ReplayMode = 1;
            restored.UiMgr.OpenTitleMenu();
            for (int n = 0; n < 180; n++) await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
            checks["phone_replay_return_clears_replay_mode_without_desktop_overlay"] = restored.ReplayMode == 0 &&
                restored.UiMgr.UiQueue.Peek() == restored.UiMgr.TitleMenu && !restored.UiMgr.SceneReplayMenu.Visible;
        }
        catch (Exception ex) { GD.PrintErr(ex); checks["exception"] = false; }
        finally
        {
            await RetireGame(Wa2EngineMain.Engine);
            foreach (var pair in preserved)
                if (pair.Value != null) System.IO.File.WriteAllBytes(pair.Key, pair.Value);
                else if (System.IO.File.Exists(pair.Key)) System.IO.File.Delete(pair.Key);
            System.IO.File.WriteAllText(ProjectSettings.GlobalizePath("res://build/translation-reload.json"), Json.Stringify(checks, "  "));
            foreach (var pair in checks) GD.Print("RELOAD ", pair.Key, "=", pair.Value);
            GetTree().Quit(checks.Values.Any(value => !value.AsBool()) ? 1 : 0);
        }
    }
}
#endif
