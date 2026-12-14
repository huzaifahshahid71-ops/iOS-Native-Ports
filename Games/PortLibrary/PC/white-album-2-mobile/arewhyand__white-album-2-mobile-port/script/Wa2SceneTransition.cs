// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Threading.Tasks;

// One cover survives menu-stack changes. It is presentation only: scripts,
// movie continuation and save validation remain in their existing controllers.
public partial class Wa2SceneTransition : CanvasLayer
{
    private ColorRect _cover;
    private bool _startupCovered;
    private bool _directResume;
    public bool Busy { get; private set; }
    public float Opacity => _cover?.Color.A ?? 0;
    public override void _Ready()
    {
        Layer=90;
        _cover=new ColorRect {Color=new Color(0,0,0,0),MouseFilter=Control.MouseFilterEnum.Stop,Visible=false};
        AddChild(_cover);_cover.SetAnchorsAndOffsetsPreset(Control.LayoutPreset.FullRect);
    }
    internal void CoverStartup(bool directResume)
    {
        _startupCovered=true;
        _directResume=directResume;
        _cover.Color=Colors.Black;
        _cover.Show();
    }
    internal async void RevealStartup()
    {
        if(!_startupCovered)return;
        _startupCovered=false;
        // The caption, portrait stage and reading dock update late in the
        // frame. Draw them under the cover before showing the resumed scene.
        await ToSignal(RenderingServer.Singleton,RenderingServer.SignalName.FramePostDraw);
        if(!IsInstanceValid(this) || !IsInsideTree() || Busy)return;
        var ui=GetParent<Wa2UiMgr>();
        await Fade(0,!_directResume && ui.MobileMotionEnabled?.20*ui.MobileMotionScale:0);
        if(IsInstanceValid(this) && !Busy)_cover.Hide();
    }
    private async Task Fade(float alpha, double duration)
    {
        if(duration<=0){_cover.Color=new Color(0,0,0,alpha);return;}
        var tween=CreateTween();tween.TweenProperty(_cover,"color:a",alpha,duration);
        await ToSignal(tween,Tween.SignalName.Finished);
    }
    public async Task<bool> Run(Action changeScene)
    {
        if(Busy)return false;
        Busy=true;_cover.Show();_cover.Color=new Color(0,0,0,0);
        try
        {
            // Original title close is a one-second fade. Do not first dismiss
            // the menu and expose a stale title frame underneath it.
            var ui=GetParent<Wa2UiMgr>();
            double scale=ui.MobileMotionEnabled ? ui.MobileMotionScale : 0;
            await Fade(1,scale);
            await ToSignal(RenderingServer.Singleton,RenderingServer.SignalName.FramePostDraw);
            changeScene();
            await ToSignal(RenderingServer.Singleton,RenderingServer.SignalName.FramePostDraw);
            await Fade(0,0.3*scale);
            return true;
        }
        catch
        {
            // A rejected save leaves the existing scene intact. Reveal it
            // smoothly before the caller presents its recoverable error.
            var ui=GetParent<Wa2UiMgr>();
            await Fade(0,ui.MobileMotionEnabled?0.3*ui.MobileMotionScale:0);
            throw;
        }
        finally { _cover.Hide();_cover.Color=new Color(0,0,0,0);Busy=false; }
    }
}
