// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;

// One engine checkpoint policy, shared with the phone Save button. A recovery
// save never finishes animations or advances the script to manufacture safety.
public partial class Wa2EngineMain
{
    public bool CanSavePassage => Script != null && State == GameState.GAME && ReplayMode == 0 && !DemoMode &&
        AdvMain.State == Wa2AdvMain.AdvState.WAIT_CLICK && !WaitTimer.IsActive() &&
        !AnimatorMgr.WaitAnimation() && !IsMovieActive;
    private string _lastRecoveryKey, _stableRecoveryKey;
    private double _recoveryStableTime, _recoveryElapsed = 10;
    public bool RecoveryEnabled = true;
    private ReaderRecoveryStore Recovery => new(ProjectSettings.GlobalizePath(SavPath + "recovery"), Wa2SaveFormat.Validate);
    public bool HasRecovery => Recovery.Latest != null;
    private string RecoveryKey => CanSavePassage ? $"{Script.ScriptName}:{Script.ScriptPos}:{CurMessageIdx}:{AdvMain.TextLabel.Segment}:{AdvMain.WaitKey}:{Wa2GameData.Current?.TranslationId}" : null;
    public void TickRecovery(double delta, bool force = false)
    {
        if (!RecoveryEnabled) return;
        _recoveryElapsed += delta;
        // A history voice replay or modal screen is not the live story's audio
        // state. Wait until that interface has relinquished ownership.
        if (UiMgr.UiQueue.Count == 0 || UiMgr.UiQueue.Peek() != AdvMain) return;
        string key = RecoveryKey;
        if (key == null) { _stableRecoveryKey = null; _recoveryStableTime = 0; return; }
        if (key != _stableRecoveryKey) { _stableRecoveryKey = key; _recoveryStableTime = 0; }
        else _recoveryStableTime += delta;
        if (key == _lastRecoveryKey || (!force && (_recoveryStableTime < 0.5 || _recoveryElapsed < 10))) return;
        try
        {
            Recovery.Publish(GameSav.SaveRecovery);
            _lastRecoveryKey = key;
        }
        catch (Exception ex) when (ex is IOException or UnauthorizedAccessException)
        { PersistenceNotice = "Automatic recovery could not be saved. Your earlier saves are retained. " + ex.Message; GD.PushError(PersistenceNotice); }
        finally { _recoveryElapsed = 0; }
    }
    public bool ResumeRecovery()
    {
        var recovery = Recovery;
        string path = recovery.Latest;
        if (path == null) return false;
        HideVideo(); SoundMgr.StopAll(); UiMgr.OpenGame();
        GameSav.LoadRecovery(path);
        if (path != recovery.NewestPath) PersistenceNotice = "The newest recovery save was damaged. An earlier reading point was restored; manual saves were not changed.";
        _lastRecoveryKey = RecoveryKey;
        _stableRecoveryKey = null; _recoveryStableTime = 0;
        return true;
    }
}
