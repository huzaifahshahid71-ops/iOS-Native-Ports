// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

// The existing AdvMain buttons and state indicators, moved out of the scaled
// desktop canvas. Shared reading/choice views and UIKit use this production dock.
public partial class Wa2MobileDock : Control
{
    private Wa2EngineMain _engine;
    private Wa2Button[] _buttons;
    private TextureRect[] _indicators;
    private Vector2 _viewport;
    private Rect2 _safe, _content;
    private Vector2 _sceneSpan;
    private bool _leftHanded, _showQuickShortcuts, _showStorageActions;
    private ulong _nextQuickLoadCheck;
    private Wa2Button _drawerButton,_heldButton;
    private Wa2Button _settingsRecovery;
    private bool _protectSettings;
    private Texture2D _footer;
    private float _footerOpacity;
    private float _portraitOffset;
    private Vector2 _placement;
    private bool _coveredByOptions;
    internal bool AcceptsInput=>IsVisibleInTree() && _engine.UiMgr.UiQueue.TryPeek(out var page) &&
        page==_engine.AdvMain && !_engine.Prefs.Placement.Editing;
    private Texture2D _drawerOpen,_drawerOpenPressed,_drawerClose,_drawerClosePressed;
    private Wa2DockStyle _style;
    private bool _expanded,_showFullDock,_controllerRevealed,_lastControllerReveal;
    private bool? _restoreDrawer;
    internal bool DrawerExpanded => _expanded;
    internal void RestoreDrawerAfterEditing(bool expanded) => _restoreDrawer=expanded;
    internal Wa2Button DrawerButton => _drawerButton;
    internal Wa2Button ControllerDefault=>_buttons[2];
    internal System.Collections.Generic.IEnumerable<Wa2Button> ControllerButtons=>_buttons;
    internal Wa2Button RecoveryButton=>_settingsRecovery;
    internal bool ControllerButtonInView(Wa2Button button)=>_safe.HasPoint(button.GetGlobalRect().GetCenter());
    internal float DefaultTop {get;private set;}
    internal float ReaderAnchorTop {get;private set;}
    internal float DialogueDockTop {get;private set;}
    public Rect2 InputRect => GetGlobalRect();
    public Rect2 TouchRect => _style==Wa2DockStyle.Immersive && !_showFullDock ? _drawerButton.GetGlobalRect() : InputRect;
    public Rect2 RecoveryRect => _settingsRecovery?.IsVisibleInTree()==true?_settingsRecovery.GetGlobalRect():default;
    public Wa2Button QuickSave => _buttons[0];
    public Wa2Button QuickLoad => _buttons[1];
    public void Initialize(Wa2EngineMain engine, Action<string> command)
    {
        _engine=engine;TopLevel=true;MouseFilter=MouseFilterEnum.Ignore;
        var adv=engine.AdvMain;
        _footer=Wa2Resource.GetTgaImage("sys_00013.tga");
        _buttons=new[]{adv.GetNode<Wa2Button>("HBoxContainer/QSave"),adv.GetNode<Wa2Button>("HBoxContainer/QLoad"),
            adv.OptionButton,adv.SaveButton,adv.LoadButton,adv.BackLogButton,adv.AutoButton,adv.SkipButton,adv.OffButton};
        adv.MobileCommand=command;
        QuickSave.Pressed+=()=>{
            if(!QuickSave.IsVisibleInTree() || QuickSave.Disabled)return;
            command("quick_save");
            _nextQuickLoadCheck=0;
            if(_quickPreview.Visible)_quickPreview.Refresh(_engine);
        };
        QuickLoad.Pressed+=()=>{
            if(QuickLoad.IsVisibleInTree() && !QuickLoad.Disabled)command("confirm_quick_load");
        };
        string[] labels={"Quick save","Quick load","Options","Save","Load","Backlog","Auto","Skip read text","Hide dialogue"};
        for(int i=0;i<_buttons.Length;i++)
        {
            var button=_buttons[i];button.Reparent(this,false);button.Show();
            button.CustomMinimumSize=Vector2.Zero;button.IgnoreTextureSize=true;
            button.StretchMode=TextureButton.StretchModeEnum.KeepCentered;
            button.FocusMode=FocusModeEnum.None;button.AccessibilityName=labels[i];button.SelfModulate=Colors.White;
            button.TooltipText="";
            button.MouseFilter=MouseFilterEnum.Stop;
            BindFooterPress(button);
            if(button.TextureNormal is AtlasTexture atlas)
            {
                button.TexturePressed=new AtlasTexture{Atlas=atlas.Atlas,Region=new Rect2(atlas.Region.Position+new Vector2(0,40),atlas.Region.Size)};
                button.ControllerHoverArtwork=button.TexturePressed;
                if(i==5)
                {
                    using var ink=atlas.GetImage();
                    ink.AdjustBcs(1.28f,1.07f,1.18f);
                    button.TexturePressed=button.ControllerHoverArtwork=ImageTexture.CreateFromImage(ink);
                }
                // Touch emulation leaves the pointer over the last tap. Do not
                // leave a hover highlight stuck on Auto/Skip after release.
                button.HoverArtwork=button.TextureNormal;button.TextureFocused=button.TextureNormal;
            }
            BindOriginalHover(button);
        }
        InitializeOriginalHover();
        _indicators=new[]{adv.IsReadTexture,adv.AutoModeTexture,adv.SkipModeTexture};
        foreach(var indicator in _indicators)
        {
            indicator.Reparent(this,false);indicator.MouseFilter=MouseFilterEnum.Ignore;
            indicator.CustomMinimumSize=Vector2.Zero;indicator.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
            indicator.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;indicator.SelfModulate=Colors.White;
        }
        // The English atlas stores ON separately from the circle. Reuse it;
        // do not substitute a blue selection rectangle behind the dock button.
        for(int i=1;i<3;i++)
        {
            var on=new TextureRect {Texture=new AtlasTexture {Atlas=Wa2Resource.GetTgaImage("sys_00011.tga"),Region=new Rect2(i==1?352:392,88,16,8)},
                Position=new Vector2(24,24),Size=new Vector2(16,8),ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore};
            _indicators[i].AddChild(on);
        }
    }
    public void Configure(Vector2 viewport, Rect2 safe, Rect2 content, Vector2 sceneSpan, bool hidden)
    {
        var adv=_engine.AdvMain;
        var ui=_engine.UiMgr;
        ui.UiQueue.TryPeek(out var page);
        var prefs=_engine.Prefs;
        bool behindOptions=!hidden && !prefs.Placement.Editing &&
            page is OptionsMenu or Wa2MobileExtrasMenu or UIConfirm &&
            ui.UiQueue.Contains(adv) && ui.UiQueue.Contains(ui.OptionsMenu);
        bool visible=!hidden && adv.IsVisibleInTree() && adv.Modulate.A>.05f && !_engine.DemoMode &&
            _engine.State==Wa2EngineMain.GameState.GAME && !_engine.IsMovieActive && !ui.Transition.Busy &&
            (page==adv || behindOptions);
        var style=(prefs.Placement.PreviewDockStyle ?? prefs.GetConfig("dock_style")) switch {
            (int)Wa2DockStyle.Compact=>Wa2DockStyle.Compact,(int)Wa2DockStyle.Immersive=>Wa2DockStyle.Immersive,
            _=>Wa2DockStyle.Classic};
        if(prefs.Placement.Editing)visible=true;
        if(style!=_style || !prefs.Placement.Editing && !_engine.UiMgr.UiQueue.Contains(adv) || _engine.IsMovieActive)_expanded=false;
        if (_restoreDrawer is bool restore && _engine.UiMgr.UiQueue.Contains(adv) && !_engine.IsMovieActive)
        {
            _expanded=restore;
            _restoreDrawer=null;
        }
        bool editing=prefs.Placement.Editing;
        if(!visible || editing)_controllerRevealed=false;
        // Freeze the revealed appearance while Options takes controller focus.
        bool controllerAppearance=_controllerRevealed || behindOptions && _lastControllerReveal;
        bool full=style==Wa2DockStyle.Classic || _expanded || controllerAppearance || (editing && !prefs.Placement.Previewing);
        bool leftHanded=prefs.GetConfig("dock_left_handed")==1;
        bool storage=_engine.ReplayMode==0 && !_engine.DemoMode;
        bool quick=storage && prefs.GetConfig("dock_quick_shortcuts")==1;
        float portraitOffset=Wa2PhoneOptions.PortraitOffset(prefs,"portrait_dock_y",viewport.Y>viewport.X,18);
        var placement=prefs.Placement.Offset(viewport,"dock");
        var factor=prefs.Placement.Factor(viewport,"dock");
        bool protect=prefs.Placement.ProtectsDock(viewport);
        bool layoutChanged=Scale!=factor || protect!=_protectSettings || placement!=_placement || _viewport!=viewport || _safe!=safe || _content!=content || _sceneSpan!=sceneSpan ||
            _leftHanded!=leftHanded || _showQuickShortcuts!=quick || _showStorageActions!=storage || _style!=style || _showFullDock!=full ||
            _portraitOffset!=portraitOffset || _lastControllerReveal!=controllerAppearance;
        bool coverageChanged=_coveredByOptions!=behindOptions;
        _coveredByOptions=behindOptions;
        if(layoutChanged || coverageChanged || (Visible && !visible)){
            Wa2Button.ClearPointerHover();
            foreach(var button in _buttons)button.CancelHeldPhonePress();
            _drawerButton?.CancelHeldPhonePress();
        }
        Visible=visible;
        if(style!=Wa2DockStyle.Classic && _drawerButton==null)CreateDrawerButton();
        if(_drawerButton!=null)
        {
            _drawerButton.Visible=style!=Wa2DockStyle.Classic;
            _drawerButton.MouseFilter=behindOptions?MouseFilterEnum.Ignore:MouseFilterEnum.Stop;
        }
        if(coverageChanged)
            foreach(var button in _buttons)
            {
                button.MouseFilter=behindOptions?MouseFilterEnum.Ignore:MouseFilterEnum.Stop;
                if(behindOptions)button.EndControllerHover();
            }
        if(behindOptions && GetIndex()>ui.OptionsMenu.GetIndex())
            ui.MoveChild(this,ui.OptionsMenu.GetIndex());

        float opacity=prefs.GetConfig("win_alpha_command")/256f;
        var artTint=new Color(1,1,1,editing || controllerAppearance?Math.Max(.65f,opacity):opacity*adv.Modulate.A);
        float footerOpacity=_engine.DemoMode && !editing?0:artTint.A;
        if(_footerOpacity!=footerOpacity)
        {
            _footerOpacity=footerOpacity;
            QueueRedraw();
        }
        for(int i=0;i<_buttons.Length;i++){
            bool show=i switch {
                0 or 1=>full && quick,
                3 or 4=>full && storage,
                _=>style!=Wa2DockStyle.Immersive || full};
            _buttons[i].Visible=show;
            _buttons[i].Modulate=artTint;
        }
        if(_drawerButton!=null)_drawerButton.Modulate=new Color(1,1,1,Math.Max(.66f,opacity)*(editing?1:adv.Modulate.A));
        QuickSave.Disabled=adv.SaveButton.Disabled=!_engine.CanSavePassage;
        ulong now=Time.GetTicksMsec();
        if(QuickLoad.Visible && (now>=_nextQuickLoadCheck || !_showQuickShortcuts || !_showFullDock))
        {
            QuickLoad.Disabled=!ReaderSaveStore.HasCandidate(ProjectSettings.GlobalizePath(_engine.SavPath+"quick.sav"));
            _nextQuickLoadCheck=now+1000;
        }
        foreach(var indicator in _indicators)indicator.Modulate=artTint;
        _indicators[0].Visible=editing || _engine.HasReadMessage && adv.Visible;
        _indicators[1].Visible=editing || _engine.AutoMode && adv.Visible;
        _indicators[2].Visible=editing || (_engine.SkipMode || _engine.Skipping) && adv.Visible;
        if(!layoutChanged)
        {
            UpdateSettingsRecovery(visible && !editing && !behindOptions);
            return;
        }

        _viewport=viewport;_safe=safe;_content=content;_sceneSpan=sceneSpan;
        _portraitOffset=portraitOffset;
        _placement=placement;
        _lastControllerReveal=controllerAppearance;
        _protectSettings=protect;
        Scale=factor;
        _leftHanded=leftHanded;_showQuickShortcuts=quick;_showStorageActions=storage;_style=style;_showFullDock=full;
        if(style==Wa2DockStyle.Classic)LayoutClassic();
        else LayoutDrawer();
        if(protect && safe.Intersects(GetGlobalRect()))KeepSettingsInside();
        if(controllerAppearance && safe.Intersects(GetGlobalRect()))KeepControllerButtonsInside();
        UpdateSettingsRecovery(visible && !editing && !behindOptions);
        QueueRedraw();
    }

    internal void RevealForController(bool reveal,bool collapseDrawer=false)
    {
        if(_controllerRevealed==reveal || reveal && (!IsVisibleInTree() || _engine.Prefs.Placement.Editing))return;
        if(collapseDrawer)_expanded=false;
        _controllerRevealed=reveal;
        Configure(_viewport,_safe,_content,_sceneSpan,hidden:!Visible);
    }

    private void KeepControllerButtonsInside()
    {
        Rect2 bounds=default;
        foreach(var button in _buttons)
        {
            if(!button.Visible)continue;
            Rect2 rect=button.GetGlobalRect();
            bounds=bounds.HasArea()?bounds.Merge(rect):rect;
        }
        if(bounds.HasArea() && bounds.Size.X<=_safe.Size.X && bounds.Size.Y<=_safe.Size.Y)
            Position+=bounds.Position.Clamp(_safe.Position,_safe.End-bounds.Size)-bounds.Position;
    }

    private Wa2Button SettingsAccess => _style==Wa2DockStyle.Immersive && !_showFullDock ? _drawerButton : _buttons[2];

    private void KeepSettingsInside()
    {
        Rect2 target=SettingsAccess.GetGlobalRect();
        if(target.Size.X<=_safe.Size.X && target.Size.Y<=_safe.Size.Y)
            Position+=target.Position.Clamp(_safe.Position,_safe.End-target.Size)-target.Position;
    }

    private void UpdateSettingsRecovery(bool reading)
    {
        Rect2 target=SettingsAccess.GetGlobalRect();
        bool canReach=_safe.Encloses(target) && target.Size.X>=40 && target.Size.Y>=40 &&
            SettingsAccess.Modulate.A>=.25f;
        if(!reading || canReach)
        {
            _settingsRecovery?.Hide();
            return;
        }
        if(_settingsRecovery==null)
        {
            var gear=_buttons[2];
            _settingsRecovery=new Wa2Button {Name="RecoverReadingSettings",TopLevel=true,ZIndex=12,
                AccessibilityName="Options",IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepCentered,
                ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=gear.ClickStream,
                TextureNormal=gear.TextureNormal,HoverArtwork=gear.TextureNormal,TexturePressed=gear.TexturePressed};
            AddChild(_settingsRecovery);
            _settingsRecovery.Pressed+=()=>_engine.AdvMain.OnOptionButtonDown();
        }
        _settingsRecovery.Size=new Vector2(48,48);
        _settingsRecovery.Position=new Vector2(_leftHanded?_safe.Position.X+8:_safe.End.X-56,_safe.End.Y-52);
        _settingsRecovery.Show();
    }

    private void BindFooterPress(Wa2Button button)
    {
        button.ButtonDown+=()=>{_heldButton=button;QueueRedraw();};
        button.ButtonUp+=()=>{if(_heldButton==button){_heldButton=null;QueueRedraw();}};
    }

    public override void _Draw()
    {
        if(_footer==null || _footerOpacity<=0)return;
        // In the PC layout the strip begins eight pixels above the buttons
        // and reaches the scene's bottom edge. Keep it continuous across the
        // scene, and carry it through the home-indicator inset on a phone.
        bool portrait=_viewport.Y>_viewport.X;
        float left=portrait?0:Math.Max(0,_sceneSpan.X);
        float right=portrait?_viewport.X:Math.Min(_viewport.X,_sceneSpan.Y);
        float firstRow=Size.Y-44;
        foreach(var button in _buttons)
            if(button.Visible)firstRow=Math.Min(firstRow,button.Position.Y);
        float top=Math.Max(0,Position.Y+firstRow*Scale.Y-8);
        if(right<=left || top>=_viewport.Y)return;
        float opacity=_heldButton==null?_footerOpacity:Math.Min(_engine.AdvMain.Modulate.A,_footerOpacity*1.5f);
        DrawTextureRect(_footer,new Rect2((new Vector2(left,top)-Position)/Scale,new Vector2(right-left,_viewport.Y-top)/Scale),
            false,new Color(1,1,1,opacity));
    }

    internal bool TogglePreviewDrawer(Vector2 at)
    {
        if(!_engine.Prefs.Placement.Editing || _drawerButton?.IsVisibleInTree()!=true || !_drawerButton.GetGlobalRect().HasPoint(at))return false;
        _expanded=!_expanded;
        Configure(_viewport,_safe,_content,_sceneSpan,false);
        return true;
    }

    private void CreateDrawerButton()
    {
        _drawerButton=new Wa2Button {Name="ReadingControls",IgnoreTextureSize=true,FocusMode=FocusModeEnum.None,
            StretchMode=TextureButton.StretchModeEnum.KeepCentered,
            ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)};
        AddChild(_drawerButton);
        BindFooterPress(_drawerButton);
        BindDrawerHover();
        // Rotate the imported history glyph, then reflect it below the circle.
        // The original scanline alpha sets the reflection's depth and falloff.
        var history=(AtlasTexture)_engine.AdvMain.BackLogButton.TextureNormal;
        using var atlas=history.Atlas.GetImage();
        atlas.Convert(Image.Format.Rgba8);
        var origin=(Vector2I)history.Region.Position;
        var pressed=origin+new Vector2I(0,40);
        _drawerOpen=ReflectDrawerGlyph(atlas,origin,ClockDirection.Clockwise);
        _drawerOpenPressed=ReflectDrawerGlyph(atlas,pressed,ClockDirection.Clockwise);
        _drawerClose=ReflectDrawerGlyph(atlas,origin,ClockDirection.Counterclockwise);
        _drawerClosePressed=ReflectDrawerGlyph(atlas,pressed,ClockDirection.Counterclockwise);
        _drawerButton.Pressed+=()=>{
            if(!_drawerButton.IsVisibleInTree() || !_engine.UiMgr.UiQueue.TryPeek(out var page) || page!=_engine.AdvMain)return;
            _expanded=!_showFullDock;
            Configure(_viewport,_safe,_content,_sceneSpan,hidden:false);
        };
    }

    private static ImageTexture ReflectDrawerGlyph(Image atlas,Vector2I origin,ClockDirection direction)
    {
        const int cell=40,reflectionTop=29;
        using var glyph=atlas.GetRegion(new Rect2I(origin+new Vector2I(5,0),new Vector2I(30,29)));
        glyph.Rotate90(direction);
        for(int y=0;y<glyph.GetHeight();y++)
        for(int x=0;x<glyph.GetWidth();x++)
        {
            var ink=glyph.GetPixel(x,y);
            if(ink.A>0 && ink.S>.05f)
                glyph.SetPixel(x,y,Color.FromHsv(.53f,ink.S,ink.V,ink.A));
        }
        using var output=Image.CreateEmpty(cell,cell,false,Image.Format.Rgba8);
        int left=(cell-glyph.GetWidth())/2;
        output.BlitRect(glyph,new Rect2I(0,0,glyph.GetWidth(),reflectionTop),new Vector2I(left,0));
        for(int y=reflectionTop;y<cell;y++)
        {
            float alpha=0;
            for(int x=0;x<cell;x++)alpha=Math.Max(alpha,atlas.GetPixel(origin.X+x,origin.Y+y).A);
            for(int x=0;x<glyph.GetWidth();x++)
            {
                var pixel=glyph.GetPixel(x,2*reflectionTop-1-y);
                pixel.A*=alpha;
                output.SetPixel(left+x,y,pixel);
            }
        }
        return ImageTexture.CreateFromImage(output);
    }

    private void LayoutDrawer()
    {
        const float buttonWidth=48,statusWidth=132;
        bool narrowPortrait=_viewport.Y>_viewport.X && _content.Size.X<600;
        bool collapsedImmersive=!_showFullDock && _style==Wa2DockStyle.Immersive;
        var all=_buttons.Where(button=>button.Visible).ToArray();
        int storageCount=_showStorageActions?(_showQuickShortcuts?4:2):0;
        const float minCompactWidth=buttonWidth+5*44;
        float width=Math.Min(narrowPortrait?360:740,
            Math.Min(_content.Size.X,Math.Max(minCompactWidth,_content.Size.X-24)));
        bool stacked=_showFullDock && storageCount>0 &&
            (narrowPortrait || width<44*(5+storageCount)+buttonWidth);
        int utilityCount=stacked?storageCount+1:0;
        var utility=all[..utilityCount];
        var reading=all[utilityCount..];
        var (badgeWidth,inlinePortrait,statusBeside)=DrawerStatus(width,reading.Length,narrowPortrait,collapsedImmersive,stacked);
        float readGutter=inlinePortrait?32:0;
        float height=44+(stacked?44:0)+(statusBeside || inlinePortrait?0:36);
        PlaceDock(width,height,narrowPortrait);
        bool immersive=_style==Wa2DockStyle.Immersive;
        // The compact dock omits the four save/load actions, and Immersive
        // omits the remaining actions too. Keep that baseline when expanded.
        var (_,compactInline,compactBeside)=DrawerStatus(width,immersive?0:_buttons.Length-4,narrowPortrait,immersive,false);
        ReaderAnchorTop=DockTop(44+(compactBeside || compactInline?0:36),narrowPortrait)+(DialogueDockTop-DockTop(Size.Y,narrowPortrait));
        float toggleX=_leftHanded?0:width-buttonWidth;
        _drawerButton.Position=new Vector2(toggleX,height-44);
        _drawerButton.Size=new Vector2(buttonWidth,44);
        var idleGlyph=_showFullDock?_drawerClose:_drawerOpen;
        var activeGlyph=_showFullDock?_drawerClosePressed:_drawerOpenPressed;
        _drawerButton.TextureNormal=_drawerButton.TextureFocused=_showFullDock?activeGlyph:idleGlyph;
        _drawerButton.HoverArtwork=activeGlyph;
        _drawerButton.TexturePressed=activeGlyph;
        _drawerButton.AccessibilityName=_showFullDock?Wa2MenuText.Local("Collapse dock","ドックを閉じる"):
            Wa2MenuText.Local("Expand dock","ドックを開く");
        UpdateDrawerCaption();
        if(utility.Length>0)PlaceDrawerRow(utility,_leftHanded?0:readGutter,width-readGutter,height-88);
        float gutter=statusBeside?statusWidth:inlinePortrait?badgeWidth+(stacked?0:readGutter):0;
        float readingLeft=_leftHanded?buttonWidth:gutter;
        PlaceDrawerRow(reading,readingLeft,width-buttonWidth-gutter,height-44,nextToDrawer:true);
        if(narrowPortrait && collapsedImmersive)
            PlaceIndicators(width-buttonWidth-38,height-38,-36,_leftHanded);
        else if(inlinePortrait)
        {
            PlacePortraitBadge(0,0,stacked?0:height-44,32,32);
            float badgeX=stacked?0:readGutter;
            PlacePortraitBadge(1,badgeX,height-44,badgeWidth/2,40);
            PlacePortraitBadge(2,badgeX+badgeWidth/2,height-44,badgeWidth/2,40);
        }
        else if(narrowPortrait)
        {
            int columns=Math.Max(3,storageCount+1);
            PlacePortraitIndicators(columns,Math.Min(58,Mathf.Floor(width/columns)),statusBeside?height-38:3);
        }
        else PlaceIndicators((_leftHanded?width-statusWidth:0)+8,statusBeside?height-38:0);
        if(collapsedImmersive)
        {
            // Align the talisman with the arrow above its reflection.
            var talisman=_indicators[0];
            talisman.Position=new Vector2(talisman.Position.X,_drawerButton.Position.Y+17-15.5f*talisman.Scale.Y);
        }
    }

    private static (float BadgeWidth,bool InlinePortrait,bool StatusBeside) DrawerStatus(
        float width,int buttons,bool portrait,bool collapsedImmersive,bool stacked)
    {
        const float toggleWidth=48,statusWidth=132;
        float badgeWidth=Math.Min(64,width-toggleWidth-44*buttons-(stacked?0:32));
        bool inlinePortrait=portrait && !collapsedImmersive && badgeWidth>=32;
        bool statusBeside=width>=statusWidth+toggleWidth+44*buttons && (!portrait || buttons==0);
        return (badgeWidth,inlinePortrait,statusBeside);
    }

    private void PlaceDrawerRow(Wa2Button[] row,float x,float width,float y,bool nextToDrawer=false)
    {
        if(row.Length==0)return;
        float cell=Math.Min(58,Mathf.Floor(width/row.Length));
        float buttonWidth=Math.Max(44,cell-2);
        // Group the last row with the reveal icon, keeping that hit target
        // under the same thumb in both the compact and expanded layouts.
        float free=width-cell*row.Length;
        float left=x+(nextToDrawer?(_leftHanded?0:free):free/2);
        for(int i=0;i<row.Length;i++){
            int column=_leftHanded?row.Length-1-i:i;
            row[i].Position=new Vector2(left+column*cell+(cell-buttonWidth)/2,y);
            row[i].Size=new Vector2(buttonWidth,44);
        }
    }

    private void PlaceDock(float width,float height,bool portrait)
    {
        Size=new Vector2(width,height);
        float margin=(_content.Size.X-width)/2;
        DialogueDockTop=ReaderAnchorTop=DockTop(height,portrait);
        float top=Math.Min(_safe.End.Y-height-2,DialogueDockTop+_portraitOffset);
        Position=new Vector2(_content.Position.X+(_leftHanded?Math.Min(12,margin):margin),top);
        DefaultTop=top;
        Position=_engine.Prefs.Placement.Transform(new Rect2(Position,Size),_safe,_viewport,"dock").Position;
    }

    private float DockTop(float height,bool narrowPortrait) =>
        _safe.End.Y-height-(narrowPortrait?20:8);

    private void PlaceIndicators(float start,float y,float step=44,bool mirror=false)
    {
        for(int i=0;i<_indicators.Length;i++){
            float x=start+i*step;
            _indicators[i].Position=new Vector2(mirror?Size.X-x-32:x,y);
            _indicators[i].Size=new Vector2(32,32);
            _indicators[i].Scale=Vector2.One;
        }
    }

    private void PlacePortraitIndicators(int columns,float cell,float y)
    {
        // Put the status row on the same column centers as the dock controls.
        // The read talisman follows the leading column for either hand.
        PlaceIndicators((Size.X-(columns-1)*cell)/2-16,y,cell,_leftHanded);
    }

    private void PlacePortraitBadge(int index,float fromLeading,float rowY,float available,float artWidth)
    {
        float scale=Math.Min(1,available/artWidth);
        float start=fromLeading+(available-artWidth*scale)/2;
        var indicator=_indicators[index];
        indicator.Size=new Vector2(32,32);
        indicator.Scale=Vector2.One*scale;
        // The 8-pixel ON caption extends to the right of its circle.
        float x=_leftHanded?Size.X-start-artWidth*scale:start;
        // The reflected buttons sit above the middle of their hit targets.
        // Align visible ink with the row's 17-point icon center.
        indicator.Position=new Vector2(x,rowY+17-(index==0?15.5f:15)*scale);
    }

    private void LayoutClassic()
    {
        // Stack only when the available scene width requires it. A portrait
        // tablet can retain the complete original row and its status gutter.
        bool portrait=_viewport.Y>_viewport.X && _content.Size.X<600;
        int first=_showQuickShortcuts?0:2;
        var buttons=_buttons.Skip(first).Where(button=>_showStorageActions ||
            (button!=_engine.AdvMain.SaveButton && button!=_engine.AdvMain.LoadButton)).ToArray();
        int buttonCount=buttons.Length;
        if(portrait)
        {
            int utilityCount=_showStorageActions?buttonCount-4:0;
            var utility=buttons[..utilityCount];
            var reading=buttons[utilityCount..];
            float portraitMax=_showQuickShortcuts?360:_showStorageActions?304:336;
            float portraitWidth=Math.Min(_content.Size.X,Math.Max(44*reading.Length+64,Math.Min(portraitMax,_content.Size.X-24)));
            float readGutter=32;
            float badges=Math.Min(64,portraitWidth-reading.Length*44-(utility.Length==0?readGutter:0));
            bool inline=badges>=32;
            float utilityY=inline?0:36,readingY=utility.Length>0?utilityY+44:utilityY;
            PlaceDock(portraitWidth,readingY+44,true);
            if(utility.Length>0)
                PlaceDrawerRow(utility,_leftHanded||!inline?0:readGutter,portraitWidth-(inline?readGutter:0),utilityY);
            float badgeOffset=utility.Length==0?readGutter:0;
            float gutter=inline?badges+badgeOffset:0;
            PlaceDrawerRow(reading,_leftHanded?0:gutter,portraitWidth-gutter,readingY);
            if(inline)
            {
                PlacePortraitBadge(0,0,utilityY,readGutter,32);
                PlacePortraitBadge(1,badgeOffset,readingY,badges/2,40);
                PlacePortraitBadge(2,badgeOffset+badges/2,readingY,badges/2,40);
            }
            else PlacePortraitIndicators(buttonCount,44,3);
            return;
        }
        const float statusWidth=132;
        float maxWidth=696-(_buttons.Length-buttonCount)*44;
        float width=Math.Max(buttonCount*44+statusWidth,Math.Min(_content.Size.X-24,maxWidth));
        // Keep each button >=44 pt. At the supported compact landscape size
        // the original 16:9 scene still fits the complete nine-button dock.
        float cell=(width-statusWidth)/buttonCount;
        PlaceDock(width,44,false);
        for(int i=0;i<buttonCount;i++)
        {
            float x=_leftHanded?(buttonCount-1-i)*cell:statusWidth+i*cell;
            buttons[i].Position=new Vector2(x,0);
            buttons[i].Size=new Vector2(cell,44);
        }
        PlaceIndicators((_leftHanded?width-statusWidth:0)+8,6);
    }
}
