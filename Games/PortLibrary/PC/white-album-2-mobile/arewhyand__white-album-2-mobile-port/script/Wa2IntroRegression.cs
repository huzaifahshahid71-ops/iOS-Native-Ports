// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using GDict = Godot.Collections.Dictionary;
public partial class Wa2EngineMain
{
    public async void VerifyIntroSurround()
    {
        RecoveryEnabled = false;
        var stage = new Wa2PhoneStage(); GetTree().Root.AddChild(stage);
        SetAnchorsAndOffsetsPreset(Control.LayoutPreset.TopLeft);
        Size = new Vector2(1280,720); Scale = Vector2.One * (440f/1280f); Position = new Vector2(0,140);
        stage.Configure(this,new Vector2(440,956),62,false,false,true,false);
        for (int n=0;n<2400;n++) {
            await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
            if (IsMovieActive) SkipCurrentMovie();
            if (AdvMain.State != Wa2AdvMain.AdvState.WAIT_CLICK || AdvMain.TextLabel.VisiblePlainText.Length == 0) continue;
            SetProcess(false);
            for (int f=0;f<8;f++) await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
            var report = new GDict { ["script"] = Script.ScriptName, ["background"] = BgInfo.Path,
                ["current"] = BgTexture.GetCurTexture()?.ResourceName ?? "", ["mask"] = MaskTexture.GetCurTexture()?.ResourceName ?? "",
                ["overlays"] = BmpContainer.GetChildCount(), ["regular"] = stage.InspectPresentation() };
            stage.Configure(this,new Vector2(440,956),62,false,true,true,false);
            for (int f=0;f<8;f++) await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
            report["experimental"] = stage.InspectPresentation();
            System.IO.File.WriteAllText(ProjectSettings.GlobalizePath("res://build/intro-phone-state.json"),Json.Stringify(report,"  "));
            GD.Print("INTRO_SURROUND ",Json.Stringify(report)); GetTree().Quit(); return;
        }
        GD.PushError("Opening probe did not reach a dialogue boundary."); GetTree().Quit(1);
    }
}
#endif
