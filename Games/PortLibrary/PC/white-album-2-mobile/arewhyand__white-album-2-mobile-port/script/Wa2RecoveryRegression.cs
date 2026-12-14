// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using System.IO;
using System.Linq;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2EngineMain
{
    public GDict VerifyRecoveryAndPreferences()
    {
        var checks = new GDict();
        string folder = ProjectSettings.GlobalizePath("res://build/recovery-check-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(folder);
        string oldPath = SavPath; var oldProgress = SysSav;
        using var preview = Image.CreateEmpty(256, 144, false, Image.Format.Rgb8);
        SetProcess(false);
        try
        {
            SavPath = folder + "/"; SysSav = new Wa2GlobalProgress(Path.Combine(folder, "sys.sav"));
            GameSav.PreviewForTests = preview;
            UiMgr.OpenGame(); HideVideo();
            Script = new Wa2Script("1002"); ScriptStack.Clear(); ScriptStack.Push(Script);
            AdvMain.TextLabel.Text = Script.Texts[24]; DialogueOrigins = new() { new("1002", 24) };
            AdvMain.State = Wa2AdvMain.AdvState.WAIT_CLICK; AdvMain.WaitKey = false;
            WaitTimer.DeActive(); AnimatorMgr.FinishAll();
            uint position = Script.ScriptPos;
            string directory = Path.Combine(folder, "recovery");
            for (int n = 0; n < 4; n++)
            {
                Script.ScriptPos = position + (uint)n; Script.GloInts[7] = 100 + n;
                TickRecovery(10); TickRecovery(0.6);
            }
            checks["recovery_rotates_three_valid_generations"] = Directory.GetFiles(directory, "*.sav").Length == 3;
            int count = Directory.GetFiles(directory).Length;
            TickRecovery(20); checks["stationary_dialogue_does_not_rewrite_recovery"] = Directory.GetFiles(directory).Length == count;
            Script.ScriptPos++; AdvMain.State = Wa2AdvMain.AdvState.NONE;
            TickRecovery(20, true);
            checks["unsafe_state_does_not_create_checkpoint"] = Directory.GetFiles(directory).Length == count;
            AdvMain.State = Wa2AdvMain.AdvState.WAIT_CLICK;
            checks["recovery_restores_position_and_flags"] = ResumeRecovery() && Script.ScriptPos == position + 3 && Script.GloInts[7] == 103;
            string newest = new ReaderRecoveryStore(directory, Wa2SaveFormat.Validate).Latest;
            System.IO.File.WriteAllBytes(newest, new byte[4]);
            checks["corrupt_newest_recovers_previous_generation"] = ResumeRecovery() && Script.ScriptPos == position + 2 && Script.GloInts[7] == 102;
            checks["recovery_does_not_create_manual_slots"] = Directory.GetFiles(folder, "sav*.sav").Length == 0;

            var prefs = new Wa2Prefs(); prefs.Init(this); prefs.SetConfig("all_vol", 123); prefs.Save();
            prefs.SetConfig("all_vol", 77); prefs.Save();
            System.IO.File.WriteAllText(Path.Combine(folder, "SYSTEM.ini"), "[DEFAULT\nbroken");
            var recovered = new Wa2Prefs(); recovered.Init(this);
            checks["settings_recover_previous_valid_copy"] = recovered.GetConfig("all_vol") == 123 && PersistenceNotice != null;
            System.IO.File.WriteAllText(Path.Combine(folder, "SYSTEM.ini"), "[DEFAULT]\nall_vol=100\nmsg_cut_optin=1\n");
            var migrated = new Wa2Prefs(); migrated.Init(this);
            checks["partial_legacy_settings_fill_missing_defaults"] = migrated.GetConfig("all_vol") == 100 && migrated.GetConfig("voice_vol") == 256 && migrated.GetConfig("auto_resume") == 0;
            checks["legacy_settings_do_not_enable_unread_skipping"] = !migrated.AllowUnreadSkipping;
            migrated.SetConfig("auto_resume", 1);
            migrated.Save();
            var optedIn = new Wa2Prefs(); optedIn.Init(this);
            checks["explicit_resume_choice_survives_relaunch"] = optedIn.GetConfig("auto_resume") == 1;
        }
        finally { SysSav = oldProgress; SavPath = oldPath; GameSav.PreviewForTests = null; }
        return checks;
    }
}
#endif
