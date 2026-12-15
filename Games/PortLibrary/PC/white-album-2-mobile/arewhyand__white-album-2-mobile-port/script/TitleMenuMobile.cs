// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

public partial class TitleMenu
{
    private Vector2 _mobileViewport;
    private Rect2 _mobileSafe;
    private bool _portraitTitle;
    private Tween _sectionTween;
    private Wa2Button _coveredButton;
    private Texture2D _coveredButtonNormal;
    private Texture2D _contextAtlas;
    private bool _skipOpeningAfterReset;
    private int? _openingTouch;
    private bool _openingMouse;
    private Vector2 _openingTouchStart;
    private bool _openingTouchMoved;
    public bool SectionTransitionBusy=>GodotObject.IsInstanceValid(_sectionTween) && _sectionTween.IsRunning();
    private bool OwnsTitleInput=>_engine.State==Wa2EngineMain.GameState.TITLE && IsVisibleInTree() &&
        _engine.UiMgr.UiQueue.TryPeek(out var active) && active==this;
    private bool CanNavigateTitle=>OwnsTitleInput && !_engine.UiMgr.Transition.Busy &&
        !AnimationPlayer.IsPlaying() && !SectionTransitionBusy;

    private bool CanSkipMobileOpening=>UsesSharedMobileLayout && OwnsTitleInput && AnimationPlayer.IsPlaying() &&
        AnimationPlayer.CurrentAnimation is "open" or "RESET";

    internal bool SkipMobileOpening()
    {
        if(!CanSkipMobileOpening)return false;
        _skipOpeningAfterReset=AnimationPlayer.CurrentAnimation=="RESET";
        AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength-AnimationPlayer.CurrentAnimationPosition+.001);
        return true;
    }

    public override void _Input(InputEvent input)
    {
        if(input is InputEventScreenTouch touch)
        {
            if(touch.Pressed && !touch.Canceled && !_openingTouch.HasValue && CanSkipMobileOpening)
            {
                _openingTouch=touch.Index;
                _openingTouchStart=touch.Position;
                _openingTouchMoved=false;
            }
            if(_openingTouch!=touch.Index)return;
            if(!touch.Pressed || touch.Canceled)
            {
                _openingTouch=null;
                if(!touch.Canceled && !_openingTouchMoved)SkipMobileOpening();
            }
            GetViewport().SetInputAsHandled();
        }
        else if(input is InputEventScreenDrag drag && _openingTouch==drag.Index)
        {
            if(drag.Position.DistanceSquaredTo(_openingTouchStart)>12*12)_openingTouchMoved=true;
            GetViewport().SetInputAsHandled();
        }
        else if(input is InputEventMouseButton { ButtonIndex:MouseButton.Left, Device:not -1 } mouse)
        {
            if(mouse.Pressed && CanSkipMobileOpening)_openingMouse=true;
            if(!_openingMouse)return;
            if(!mouse.Pressed){_openingMouse=false;SkipMobileOpening();}
            GetViewport().SetInputAsHandled();
        }
    }
    private void ShowSection(Wa2Button source, Control section)
    {
        if(!CanNavigateTitle || !source.IsVisibleInTree() || section.Visible)return;
        if(section==InitalStart)RefreshProgression();
        if(section==DigitalNovel)RefreshNovelAvailability();
        SetTitleFeedback(source,false);
        foreach(var group in new[]{MenuBttons,InitalStart,Special,DigitalNovel})group.Visible=group==section;
        if(!UsesSharedMobileLayout || !_engine.UiMgr.MobileMotionEnabled)return;
        // Original title submenus reveal their rows in order while the street,
        // logo and snow stay live. This is not the zoom used on initial entry.
        // Original cadence: 16/60 s per row, delayed by 2/60 s per row.
        _sectionTween=CreateTween().SetParallel();
        int row=0;
        foreach(var child in section.GetChildren().OfType<Control>()){
            if(!child.Visible)continue;
            child.Modulate=new Color(child.Modulate.R,child.Modulate.G,child.Modulate.B,0);
            if(child is Wa2Button button)button.MouseFilter=MouseFilterEnum.Ignore;
            _sectionTween.TweenProperty(child,"modulate:a",1,(16.0/60)*_engine.UiMgr.MobileMotionScale)
                .SetDelay((child is Wa2Button?row++*2.0/60:0)*_engine.UiMgr.MobileMotionScale);
        }
        _sectionTween.Chain().TweenCallback(Callable.From(()=>{
            foreach(var button in section.GetChildren().OfType<Wa2Button>())button.MouseFilter=MouseFilterEnum.Stop;
        }));
    }
    private void ResetSectionTransition()
    {
        _sectionTween?.Kill();_sectionTween=null;
        foreach(var group in new[]{MenuBttons,InitalStart,Special,DigitalNovel})
            foreach(var child in group.GetChildren().OfType<Control>()){
                child.Modulate=new Color(child.Modulate.R,child.Modulate.G,child.Modulate.B,1);
                if(child is Wa2Button button)
                {
                    button.MouseFilter=MouseFilterEnum.Stop;
                    SetTitleFeedback(button,false);
                }
                else if(child.Name=="ContextCaption")child.Hide();
            }
    }
    public bool UsesSharedMobileLayout => _mobileViewport.X>0;
    internal void OpenReplayParent(SceneReplayMenu replays)
    {
        CancelOpening();
        AnimationPlayer.Play("open");
        AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
        MenuBttons.Hide();
        InitalStart.Hide();
        DigitalNovel.Hide();
        Special.Show();
        replays.ConfigureMobileViewport(_mobileViewport,_mobileSafe);
        RetainCoveredSelection(SceneReplayButton);
    }
    public void ApplyMobileMotion()
    {
        if(!UsesSharedMobileLayout)return;
        if(!_engine.UiMgr.MobileMotionEnabled && SectionTransitionBusy)ResetSectionTransition();
        AnimationPlayer.SpeedScale=1/_engine.UiMgr.MobileMotionScale;
        if(!_engine.UiMgr.MobileMotionEnabled && AnimationPlayer.IsPlaying())AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
        var snow=GetNode<GpuParticles2D>("GPUParticles2D");
        bool showSnow=IsVisibleInTree() && _engine.State==Wa2EngineMain.GameState.TITLE && _engine.UiMgr.MobileMotionEnabled;
        snow.Visible=showSnow;
        // Keep title decoration out of the recovery handoff.
        if(snow.Emitting!=showSnow)snow.Emitting=showSnow;
    }
    public void ConfigureMobileViewport(Vector2 viewport, Rect2 safe)
    {
        if(_mobileViewport==viewport && _mobileSafe==safe)return;
        bool first=!UsesSharedMobileLayout;
        _mobileViewport=viewport;_mobileSafe=safe;
        _portraitTitle=UsesPortraitTitle(viewport,safe);
        TopLevel=true;SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        Position=Vector2.Zero;Scale=Vector2.One;Size=viewport;ClipContents=true;
        var background=GetNode<ColorRect>("ColorRect");
        float fill=Math.Max(viewport.X/1280f,viewport.Y/720f);
        background.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        background.Size=new Vector2(1280,720);background.Scale=Vector2.One*fill;
        background.Position=(viewport-background.Size*fill)/2;
        var logo=GetNode<TextureRect>("TextureRect");
        // The animation still owns Scale and Modulate. Change the rectangle,
        // not its animation transform, and keep the entire source proportional.
        float logoWidth=Math.Min(safe.Size.X-32,_portraitTitle ? 540 : safe.Size.Y*1.25f);
        logo.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
        logo.Size=new Vector2(logoWidth,logoWidth*448/752);
        logo.Position=new Vector2(safe.GetCenter().X-logoWidth/2,safe.Position.Y+(_portraitTitle ? 40 : -28));
        logo.PivotOffset=logo.Size/2;
        var copyright=GetNode<TextureRect>("TextureRect2");
        copyright.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
        copyright.Size=new Vector2(264,24)*0.75f;
        copyright.Position=new Vector2(safe.End.X-copyright.Size.X-8,safe.End.Y-copyright.Size.Y-4);
        copyright.MouseFilter=MouseFilterEnum.Ignore;
        QuitButton.Hide();
        if(first)_contextAtlas=Wa2Resource.GetTgaImage("T0200.tga");
        foreach(var group in new[]{MenuBttons,InitalStart,Special,DigitalNovel})
        {
            group.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);group.Scale=Vector2.One;
            var buttons=group.GetChildren().OfType<Wa2Button>().Where(b=>b!=QuitButton).ToArray();
            foreach(var button in buttons)
            {
                button.CancelHeldPhonePress();
                button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
                if(first)button.FocusMode=FocusModeEnum.None;
                if(first && button.TextureNormal is AtlasTexture atlas)
                {
                    var selected=new AtlasTexture {Atlas=atlas.Atlas,Region=new Rect2(atlas.Region.Position+new Vector2(320,0),atlas.Region.Size)};
                    button.TexturePressed=selected;button.HoverArtwork=selected;button.TextureFocused=selected;
                    button.TextureDisabled=button.TextureNormal;
                }
                if(button.GetNodeOrNull<TextureRect>("TextureRect") is {} glow)
                {
                    glow.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;glow.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
                    glow.MouseFilter=MouseFilterEnum.Ignore;
                    if(first && glow.Texture is AtlasTexture lighting)
                        glow.Texture=new AtlasTexture {Atlas=lighting.Atlas,Region=lighting.Region,FilterClip=true};
                }
            }
            var rule=group.GetNode<TextureRect>("TextureRect3");
            rule.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;rule.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
            rule.MouseFilter=MouseFilterEnum.Ignore;
            if(first && _contextAtlas!=null)
            {
                var caption=new TextureRect {Name="ContextCaption",Visible=false,MouseFilter=MouseFilterEnum.Ignore,
                    ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered};
                group.AddChild(caption);
            }
            if(first)
            {
                foreach(var button in buttons)
                {
                    button.ActionMode=BaseButton.ActionModeEnum.Release;
                    button.AuthoredHoverChanged+=active=>SetTitleFeedback(button,active);
                }
            }
            LayoutTitleRows(group);
        }
        LayoutTitleSnow(GetNode<GpuParticles2D>("GPUParticles2D"),viewport);
        GetNode<ColorRect>("ColorRect2").SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        // Build the responsive Options rows and lettering with the initial
        // title layout. The first tap should start its authored fade without
        // waiting for atlas readback, matte removal and font fitting.
        if(first)
        {
            ApplyMobileMotion();
            _engine.UiMgr.OptionsMenu.ConfigureMobileViewport(viewport,safe);
        }
    }
    internal static void LayoutTitleSnow(GpuParticles2D snow,Vector2 viewport)
    {
        // The original snow simulation covers a 1280x720 canvas. Uniformly
        // scale/crop that field, preserving round flakes in both orientations.
        float fill=Math.Max(viewport.X/1280f,viewport.Y/720f);
        // The custom weather shader writes source-canvas positions. World
        // coordinates bypass this node's mobile scale/crop and leave the snow
        // in the old 1280x720 region. Keep this title field in local coordinates.
        snow.LocalCoords=true;
        snow.Scale=Vector2.One*fill;snow.Position=(viewport-new Vector2(1280,720)*fill)/2+new Vector2(0,-48)*fill;
        snow.VisibilityRect=new Rect2(-1024,-512,4096,2048);
    }

    // Reserve the Specials row even while progression keeps the button hidden.
    private Wa2Button[] TitleRowButtons(Control group)=>group.GetChildren().OfType<Wa2Button>()
        .Where(b=>b!=QuitButton && (b.Visible || b==SpecialButton)).ToArray();

    private bool UsesPortraitTitle(Vector2 viewport,Rect2 safe)
    {
        if(viewport.Y<=viewport.X)return false;
        // The portrait stack is lifted from 43% of the safe height when it
        // must clear the bottom margin. In short portrait windows such as
        // Android split screen, the six Specials rows then cross the logo.
        // The PC title starts its rows 349 pixels into the 448-pixel logo
        // box. When the tallest portrait stack cannot keep that clearance,
        // use the landscape title composition (shorter rows, two Specials
        // columns, logo fitted to the safe height) instead.
        int rows=new[]{MenuBttons,InitalStart,Special,DigitalNovel}.Max(group=>TitleRowButtons(group).Length);
        float stackTop=Math.Min(safe.Position.Y+safe.Size.Y*.43f,safe.End.Y-(rows*50+24)-28);
        float logoHeight=Math.Min(safe.Size.X-32,540)*448/752;
        return stackTop>=safe.Position.Y+40+logoHeight*349/448;
    }

    private void LayoutTitleRows(Control group)
    {
        var safe=_mobileSafe;
        bool portrait=_portraitTitle;
        bool columns=group==Special && !portrait;
        group.CustomMinimumSize=Vector2.Zero;
        group.Size=new Vector2(Math.Min(columns?640:320,safe.Size.X-32),1);
        var buttons=TitleRowButtons(group);
        float row=portrait?50:44;
        int rows=columns?(buttons.Length+1)/2:buttons.Length;
        float width=group.Size.X/(columns?2:1);
        float groupHeight=rows*row+24;
        float y=portrait?safe.Position.Y+safe.Size.Y*.43f:safe.End.Y-groupHeight-30;
        group.Position=new Vector2(safe.GetCenter().X-group.Size.X/2,Math.Min(y,safe.End.Y-groupHeight-28));
        for(int i=0;i<buttons.Length;i++)
        {
            var button=buttons[i];
            button.Position=new Vector2(columns?(i/rows)*width:0,(columns?i%rows:i)*row);
            button.Size=new Vector2(width,row);
            if(button.GetNodeOrNull<TextureRect>("TextureRect") is {} glow)
            {
                glow.Position=new Vector2(0,(row-40)/2);
                glow.Size=new Vector2(width,40);
            }
        }
        var rule=group.GetNode<TextureRect>("TextureRect3");
        float captionScale=Math.Min(.9f,group.Size.X/288);
        rule.Size=new Vector2(288,40)*captionScale;
        rule.Position=new Vector2((group.Size.X-rule.Size.X)/2,rows*row+4);
        if(group.GetNodeOrNull<TextureRect>("ContextCaption") is {} context)
        {
            // The command caption and section label share the atlas origin.
            context.Position=rule.Position;
            context.Size=new Vector2(288,20)*captionScale;
        }
    }

    private void OpenMobilePage(Wa2Button source, BasePage page, Action open)
    {
        if(!CanNavigateTitle || !source.IsVisibleInTree())return;
        if(UsesSharedMobileLayout && (page is OptionsMenu || page is LoadSaveMenu || page is CGModeMenu || page is SceneReplayMenu || page is BgmModeMenu || page is VoiceMessageMenu))page.ConfigureMobileViewport(_mobileViewport,_mobileSafe);
        // Establish the final viewport before Open applies its first animation
        // frame or measures content. A later layout update is already too late.
        open();
        if(UsesSharedMobileLayout && _engine.UiMgr.UiQueue.Peek()==page)RetainCoveredSelection(source);
    }

    private void RetainCoveredSelection(Wa2Button button)
    {
        ClearCoveredSelection();
        // The translucent page keeps the source command lit. Use the archive
        // highlight as artwork only, without holding or latching the control.
        _coveredButton=button;
        _coveredButtonNormal=button.TextureNormal;
        button.TextureNormal=button.TexturePressed;
        SetTitleFeedback(button,true);
    }

    internal void ClearCoveredSelection()
    {
        if(_coveredButton==null)return;
        var button=_coveredButton;
        button.TextureNormal=_coveredButtonNormal;
        _coveredButton=null;
        _coveredButtonNormal=null;
        SetTitleFeedback(button,button.HasFocus());
    }

    internal void ReturnFromCoveredPage()
    {
        // Until controller focus returns, keep the same authored highlight
        // that was visible behind the closing page.
        if(!Wa2ControllerSettings.ControllerPresent)ClearCoveredSelection();
    }

    internal void CommitReturnedFocus()=>ClearCoveredSelection();
    internal Wa2Button CoveredControllerButton=>_coveredButton;

    private void SetTitleFeedback(Wa2Button button, bool active)
    {
        if(!UsesSharedMobileLayout || !active && _coveredButton==button)return;
        active=active && !button.Disabled && button.IsVisibleInTree();
        if(button.GetNodeOrNull<TextureRect>("TextureRect")?.Texture is AtlasTexture lighting &&
            lighting.Atlas.GetHeight()>=80)
        {
            var glowRegion=new Rect2(0,active?40:0,320,40);
            if(lighting.Region!=glowRegion)lighting.Region=glowRegion;
        }
        if(button.GetParent().GetNodeOrNull<TextureRect>("ContextCaption") is not {} caption)return;
        // Each 40-pixel T0100 button row corresponds to a 20-pixel
        // caption row, including the Back row shared across submenus.
        if(button.TextureNormal is not AtlasTexture label)return;
        var region=new Rect2(0,label.Region.Position.Y/2,288,20);
        if(region.End.Y>_contextAtlas.GetHeight())return;
        if(!active)
        {
            if(caption.Texture is AtlasTexture previous && previous.Region==region)caption.Hide();
            return;
        }
        if(caption.Texture is not AtlasTexture current || current.Region!=region)
            caption.Texture=new AtlasTexture {Atlas=_contextAtlas,Region=region,FilterClip=true};
        caption.Show();
    }
}
