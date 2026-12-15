// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;

public partial class Wa2PhoneUi
{
    private Wa2HudEditor _hudEditor;
    internal Wa2LayoutSample LayoutSample {get;private set;}
    internal Rect2 CastPlacementBand => LayoutSample?.CastBand??_stage?.CastPlacementBand??default;
    private bool CanOpenHudEditor=>Wa2EngineMain.Engine is { } game &&
        (game.State==Wa2EngineMain.GameState.TITLE ||
        game.State==Wa2EngineMain.GameState.GAME && game.UiMgr.UiQueue.Contains(game.AdvMain) && !game.IsMovieActive);

    private void OpenHudEditor()
    {
        var game=Wa2EngineMain.Engine;
        if(_hudEditor!=null || !CanOpenHudEditor || SharedReader==null || SharedDock==null ||
            !game.UiMgr.UiQueue.TryPeek(out var page) || page is not (OptionsMenu or Wa2MobileExtrasMenu))return;
        bool title=game.State==Wa2EngineMain.GameState.TITLE;
        int readerZ=SharedReader.ZIndex,dockZ=SharedDock.ZIndex;
        if(title) {
            LayoutSample=new Wa2LayoutSample {Name="LayoutSample",TopLevel=true,ZIndex=7,MouseFilter=Control.MouseFilterEnum.Ignore};
            game.UiMgr.AddChild(LayoutSample);
            SharedReader.ZIndex=8;SharedDock.ZIndex=9;
        }
        bool wasExpanded=SharedDock?.DrawerExpanded==true;
        game.Prefs.Placement.Begin();
        page.Hide();
        _hudEditor=new Wa2HudEditor { Name="ReadingLayoutEditor", TopLevel=true, ZIndex=100 };
        var editor=_hudEditor;
        game.UiMgr.AddChild(editor);
        editor.TreeExiting+=()=>{
            if(_hudEditor!=editor)return;
            game.Prefs.Placement.Finish(false);
            _hudEditor=null;
            LayoutSample=null;
        };
        editor.Initialize(this,game,save=>{
            game.Prefs.Placement.Finish(save);
            if(LayoutSample!=null){
                LayoutSample.Hide();LayoutSample.QueueFree();LayoutSample=null;
                SharedReader.ZIndex=readerZ;SharedDock.ZIndex=dockZ;
            }else SharedDock?.RestoreDrawerAfterEditing(wasExpanded);
            _hudEditor=null;
            editor.Hide();
            editor.QueueFree();
            if(IsInstanceValid(page))page.Show();
        });
        _hudEditor.Arrange(_screen,_safeArea,_stage?.Recomposed==true,game.BgInfo.Type!=1,SharedReader.ReaderLayout);
    }
}

public partial class Wa2HudEditor : Control
{
    private Wa2EngineMain _game;
    private Wa2PhoneUi _bridge;
    private Action<bool> _finish;
    private static readonly Color IdleControls = new(1,1,1,.82f);
    private static readonly Color DragControls = new(.86f,.88f,.89f,.25f);
    private Control _chrome,_toolbarIcon;
    private Wa2HudControllerHints _controllerHint;
    private Wa2MenuSmallCaps _contextHint;
    private Wa2MobileChoices _choiceSample;
    private readonly Dictionary<string,Wa2Button> _controls=new();
    private static readonly string[] ElementTabs=["Scene","Dialogue","Choices","Dock","Toolbar"];
    private const float RowHeight=44,ToolbarHeight=3*RowHeight;
    private string _lastShoulderTab="Dialogue";
    private string _group="dialogue";
    private bool _preview, _showChoices, _experimental, _layered;
    private Wa2ReaderLayout _readerLayout;
    private bool FullPage=>_readerLayout!=Wa2ReaderLayout.Dialogue;
    private Rect2 _safe;
    private (bool Scene,bool Reader,bool Dock)? _availability;
    private int? _pointer,_second;
    private readonly HashSet<int> _captured=new();
    private int? _toolFinger;
    private Wa2Button _pressedTool;
    private Vector2 _toolPoint;
    private Vector2 _firstPoint,_secondPoint,_pinchCenter,_pinchAnchor;
    private float _pinchDistance;
    private bool _toolsBelow;
    private Vector2 _origin,_start,_factor;
    private Rect2 _initialRect;
    private bool _snap=true,_resize;
    private Vector2 _moveStick,_scaleStick;
    private (Vector2 View,string Group,Vector2 Offset,Vector2 Scale,Rect2 Frame)? _adjustment;
    private Vector2 _controllerOffset,_controllerSnap;
    private (JoyButton Button,Vector2 Direction)? _heldDirection;
    private double _heldTime,_nextNudge;
    private enum Confirmation { None, Discard, Element, All }
    private Confirmation _pending;
    private bool _confirmed;
    private string _resetGroup;
    private Vector2 _resetView;
    private Vector2I _edges;
    private float? _guideX,_guideY;
    internal bool ControllerAdjusting=>_adjustment.HasValue;
    internal bool InPreview=>_preview;
    internal Wa2ReaderLayout? ReaderPreview {get;private set;}
    internal BaseButton LastControllerTool {get;set;}

    internal void Initialize(Wa2PhoneUi bridge,Wa2EngineMain game,Action<bool> finish)
    {
        _game=game;_bridge=bridge;_finish=finish;
        MouseFilter=MouseFilterEnum.Stop;
        _chrome=new Control {MouseFilter=MouseFilterEnum.Ignore,Modulate=IdleControls};AddChild(_chrome);
        foreach(string label in new[]{"Scene","Dialogue","Choices","Dock","Toolbar","Move","Size","Snap","Restore","Preview","Reset","Cancel","Apply","Edit"})
        {
            var button=new Wa2Button {Name=label, AccessibilityName=label, IgnoreTextureSize=true,
                ClickStream=Wa2Resource.GetSeStream(9212),
                ActionMode=BaseButton.ActionModeEnum.Release,FocusMode=FocusModeEnum.All};
            _chrome.AddChild(button);_controls.Add(label,button);
            button.SetMeta("hud_toolbar",true);
            bool tab=Array.IndexOf(ElementTabs,label)>=0;
            var art=Wa2MobileSettingsButtonArt.AddCaption(button,label,15,26,tab,15);
            var glyph=new Control {Name="Glyph",MouseFilter=MouseFilterEnum.Ignore};
            art.AddChild(glyph);
            glyph.Draw+=()=>DrawToolIcon(glyph,label);
            button.Resized+=glyph.QueueRedraw;
            if(label=="Toolbar")_toolbarIcon=glyph;
            button.Pressed+=()=>Command(label);
        }
        _controllerHint=new Wa2HudControllerHints {Name="ControllerInstructions",
            Frame=game.UiMgr.OptionsMenu.ExitBtn.TextureNormal,MouseFilter=MouseFilterEnum.Ignore,Visible=false};
        _contextHint=new Wa2MenuSmallCaps {Name="ToolbarContextHint",FontSize=14,Centered=true,
            Tint=new Color(.80f,.94f,.96f),Visible=false};
        _chrome.AddChild(_controllerHint);
        _chrome.AddChild(_contextHint);
    }

    private void DrawToolIcon(Control art,string command)
    {
        // Keep the pictograms centered in the strip beside each caption.
        const float factor=.72f;
        var center=art.Size/2;
        var ink=new Color(.72f,.93f,.94f);
        void Path(params Vector2[] points)
        {
            for(int i=1;i<points.Length;i++)
                art.DrawLine(center+points[i-1]*factor,center+points[i]*factor,ink,1.35f,true);
        }
        void Outline(float x,float y,float width,float height)=>
            art.DrawRect(new Rect2(center+new Vector2(x,y)*factor,new Vector2(width,height)*factor),ink,false,1.2f,true);
        const float stroke=1.25f;
        void JoinedPath(params Vector2[] points)
        {
            for(int i=0;i<points.Length;i++)points[i]=center+points[i]*factor;
            art.DrawPolyline(points,ink,stroke,true);
        }

        switch(command)
        {
            case "Scene":
                Outline(-9,-6,18,12);
                Path(new(-6,4),new(-1,-3),new(6,4));
                break;
            case "Dialogue":
            case "Dock":
                Outline(-9,-6,18,12);
                Path(new(-6,0),new(6,0));
                if(command=="Dock")Path(new(-6,4),new(6,4));
                break;
            case "Choices":
                foreach(int y in new[]{-5,0,5})
                {
                    art.DrawCircle(center+new Vector2(-7,y)*factor,1,ink,antialiased:true);
                    Path(new(-3,y),new(7,y));
                }
                break;
            case "Toolbar":
                Path(new(-9,-4),new(9,-4));
                if(_toolsBelow)Path(new(-5,2),new(0,-2),new(5,2));
                else Path(new(-5,3),new(0,8),new(5,3));
                break;
            case "Move":
                Path(new(-9,0),new(9,0));Path(new(0,-8),new(0,8));
                Path(new(-3,-5),new(0,-8),new(3,-5));Path(new(-3,5),new(0,8),new(3,5));
                Path(new(-6,-3),new(-9,0),new(-6,3));Path(new(6,-3),new(9,0),new(6,3));
                break;
            case "Size":
                Path(new(-8,8),new(8,-8));
                Path(new(2,-8),new(8,-8),new(8,-2));Path(new(-8,2),new(-8,8),new(-2,8));
                break;
            case "Snap":
                Outline(-3.5f,-3.5f,7,7);
                JoinedPath(new(0,-9),new(0,-5.5f));
                JoinedPath(new(0,5.5f),new(0,9));
                JoinedPath(new(-9,0),new(-5.5f,0));
                JoinedPath(new(5.5f,0),new(9,0));
                break;
            case "Restore":
            case "Reset":
                JoinedPath(new(-4,-8),new(-9,-3),new(-4,2));
                JoinedPath(new(-8,-3),new(4,-3));
                art.DrawArc(center+new Vector2(4,1.5f)*factor,4.5f*factor,-Mathf.Pi/2,Mathf.Pi/2,14,ink,stroke,true);
                JoinedPath(new(4,6),new(-3,6));
                break;
            case "Preview":
            case "Edit":
                JoinedPath(new(-10,0),new(-7,-3),new(-3,-5.5f),new(3,-5.5f),new(7,-3),new(10,0),
                    new(7,3),new(3,5.5f),new(-3,5.5f),new(-7,3),new(-10,0));
                art.DrawCircle(center,2.1f*factor,ink,antialiased:true);
                break;
            case "Cancel":
                Path(new(-6,-6),new(6,6));Path(new(-6,6),new(6,-6));break;
            case "Apply":
                Path(new(-7,0),new(-2,5),new(8,-6));break;
        }
    }

    private static void CenterToolCaption(Wa2MobileSettingsButtonArt art)
    {
        var caption=art.Caption;
        var glyph=art.GetNode<Control>("Glyph");
        const float iconWidth=17,gap=3;
        float textWidth=caption.NaturalWidth+4;
        float contentWidth=iconWidth+gap+textWidth;
        float scale=Math.Min(1,Math.Max(1,art.Button.Size.X-10)/contentWidth);
        float left=(art.Button.Size.X-contentWidth*scale)/2;
        var contentScale=Vector2.One*scale;
        glyph.Size=new Vector2(iconWidth,RowHeight);
        glyph.Scale=contentScale;
        glyph.Position=new Vector2(left,(RowHeight-RowHeight*scale)/2);
        glyph.QueueRedraw();
        caption.Size=new Vector2(textWidth,RowHeight);
        caption.Scale=contentScale;
        caption.Position=new Vector2(left+(iconWidth+gap)*scale,RowHeight/2-caption.InkCenterY()*scale);
        caption.QueueRedraw();
    }
    internal void Cancel() {
        if(_pending!=Confirmation.None)_game.UiMgr.UIConfirm.OnCancelBtnDown();
        else Command("Cancel");
    }
    internal void ControllerBack()
    {
        if(ControllerAdjusting)EndControllerAdjustment(cancel:true);
        else if(_preview)Command("Edit");
        else Cancel();
    }
    internal BaseButton StepControllerTab(int direction)
    {
        if(ControllerAdjusting || _preview)return null;
        var tabs=Array.FindAll(ElementTabs,label=>_controls[label].Visible && !_controls[label].Disabled);
        if(tabs.Length==0)return null;
        string current=_lastShoulderTab??(_group switch {"dock"=>"Dock","scene" or "cast"=>"Scene",_=>"Dialogue"});
        int index=Array.IndexOf(tabs,current);
        string next=tabs[(index<0?direction>0?0:tabs.Length-1:(index+direction+tabs.Length)%tabs.Length)];
        _controls[next].EmitSignal(BaseButton.SignalName.Pressed);
        _lastShoulderTab=next;
        return _controls[next];
    }

    internal void ControllerRestore()
    {
        if(!_preview && !ControllerAdjusting && !_controls["Restore"].Disabled)
            _controls["Restore"].EmitSignal(BaseButton.SignalName.Pressed);
    }
    internal void BeginControllerAdjustment(BaseButton tool)
    {
        if((tool!=_controls["Move"] && tool!=_controls["Size"]) || !GroupVisible() || _captured.Count!=0)return;
        ReadPlacement();
        if(!_initialRect.HasArea())return;
        _adjustment=(Size,_group,_start,_factor,_initialRect);
        _controllerOffset=_start;_controllerSnap=Vector2.Zero;
        UpdateContextHint();
    }
    internal void EndControllerAdjustment(bool cancel=false)
    {
        ClearControllerSticks();
        _heldDirection=null;
        if(!ControllerAdjusting)return;
        if(cancel && _adjustment is { } before)
        {
            _game.Prefs.Placement.Move(before.View,before.Group,before.Offset);
            _game.Prefs.Placement.Resize(before.View,before.Group,before.Scale);
            UpdateApply();
        }
        _adjustment=null;
        UpdateContextHint();
        _guideX=_guideY=null;
        QueueRedraw();
    }
    internal bool SetControllerStick(JoyAxis axis,float value)
    {
        switch(axis)
        {
            case JoyAxis.LeftX:_moveStick.X=value;break;
            case JoyAxis.LeftY:_moveStick.Y=value;break;
            case JoyAxis.RightX:_scaleStick.X=value;break;
            case JoyAxis.RightY:_scaleStick.Y=value;break;
            default:return false;
        }
        return true;
    }

    internal void ClearControllerSticks()=>_moveStick=_scaleStick=Vector2.Zero;

    internal void HoldControllerDirection(JoyButton button,Vector2 direction)
    {
        if(!ControllerAdjusting)return;
        _heldDirection=(button,direction);
        _heldTime=0;_nextNudge=.26;
    }

    internal void ReleaseControllerDirection(JoyButton button)
    {
        if(_heldDirection?.Button==button)_heldDirection=null;
    }

    private static Vector2 StickMotion(Vector2 stick)
    {
        const float deadzone=.30f;
        float length=stick.Length();
        return length<=deadzone?Vector2.Zero:stick/length*((Math.Min(1,length)-deadzone)/(1-deadzone));
    }

    public override void _Process(double delta)
    {
        if(_toolsBelow && _controllerHint.Visible!=Wa2ControllerSettings.ControllerPresent)StyleButtons();
        if(_game==null || !IsVisibleInTree())return;
        UpdateContextHint();
        if(_preview || _pending!=Confirmation.None ||
            _pointer.HasValue || _toolFinger.HasValue || !GroupVisible())return;
        if(_heldDirection is { } held)
        {
            _heldTime+=delta;
            if(_heldTime>=_nextNudge)
            {
                Nudge(held.Direction);
                _nextNudge=_heldTime+(_heldTime<.6?.065:.035);
            }
        }
        var move=StickMotion(_moveStick);
        var scale=StickMotion(_scaleStick);
        if(move==Vector2.Zero && scale==Vector2.Zero)return;
        float elapsed=(float)Math.Min(delta,.05);
        var placement=_game.Prefs.Placement;
        if(move!=Vector2.Zero)MoveByController(move*(240*elapsed));
        if(scale!=Vector2.Zero)
        {
            float direction=Mathf.Abs(scale.X)>=Mathf.Abs(scale.Y)?scale.X:-scale.Y;
            ResizeProportionally(placement.Factor(Size,_group),Mathf.Exp(direction*elapsed*1.55f));
        }
        UpdateApply();
        QueueRedraw();
    }

    internal void Nudge(Vector2 direction)
    {
        if(!ControllerAdjusting || !GroupVisible())return;
        if(_resize)ResizeProportionally(_game.Prefs.Placement.Factor(Size,_group),Mathf.Exp((direction.X-direction.Y)*.035f));
        else MoveByController(direction*4);
        UpdateApply();
        QueueRedraw();
    }

    private void MoveByController(Vector2 delta)
    {
        var placement=_game.Prefs.Placement;
        if(_adjustment is not { } before)
        {
            placement.Move(Size,_group,placement.Offset(Size,_group)+delta);
            return;
        }
        _controllerOffset=(_controllerOffset+delta).Clamp(-Size,Size);
        var rect=before.Frame;
        rect.Position+=_controllerOffset-before.Offset;
        if(_snap)
        {
            if(delta.X!=0)_controllerSnap.X=SnapAxis(0,rect.Position.X,rect.Size.X,false,out _guideX);
            if(delta.Y!=0)_controllerSnap.Y=SnapAxis(1,rect.Position.Y,rect.Size.Y,false,out _guideY);
        }
        placement.Move(Size,_group,_controllerOffset+_controllerSnap);
    }

    private float ResizeProportionally(Vector2 factor,float ratio)
    {
        ratio=Wa2HudPlacement.ConstrainRatio(factor,ratio);
        _game.Prefs.Placement.Resize(Size,_group,factor*ratio);
        return ratio;
    }
    public override void _ExitTree()
    {
        if (_pending != Confirmation.None) _game.UiMgr.UIConfirm.Closed -= FinishPrompt;
    }
    private void Ask(Confirmation kind,string message) {
        var prompt=_game.UiMgr.UIConfirm;
        if(prompt.Visible)return;
        _pending=kind;_confirmed=false;
        Hide();
        prompt.Closed+=FinishPrompt;
        _game.UiMgr.OpenConfirm(message,"",true,()=>_confirmed=true);
        prompt.ConfigureMobileViewport(Size,_safe);
    }
    private void FinishPrompt() {
        _game.UiMgr.UIConfirm.Closed-=FinishPrompt;
        var kind=_pending;_pending=Confirmation.None;
        if(_confirmed){
            if(kind==Confirmation.Discard){_finish(false);return;}
            if(kind==Confirmation.Element)_game.Prefs.Placement.ResetElement(_resetView,_resetGroup);
            if(kind==Confirmation.All)_game.Prefs.Placement.ResetAll();
        }
        Show();StyleButtons();
    }
    private void Command(string label)
    {
        bool repeatDialogue=label=="Dialogue" && _lastShoulderTab==label && !_showChoices &&
            _group is "dialogue" or "reader";
        if(Array.IndexOf(ElementTabs,label)>=0)_lastShoulderTab=label;
        EndControllerAdjustment();
        EndDrag();
        switch(label){
            case "Apply":_game.Prefs.Placement.Apply();break;
            case "Cancel":
                if(!_game.Prefs.Placement.HasUnsavedChanges){_finish(false);return;}
                Ask(Confirmation.Discard,"Discard unsaved layout changes?");return;
            case "Preview":_game.Prefs.Placement.Previewing=_preview=true;break;
            case "Edit":_game.Prefs.Placement.Previewing=_preview=false;break;
            case "Choices":_showChoices=!_showChoices;break;
            case "Dock":
                if(!_showChoices && _group=="dock")_game.Prefs.Placement.PreviewDockStyle=((_game.Prefs.Placement.PreviewDockStyle??_game.Prefs.GetConfig("dock_style"))+1)%3;
                _showChoices=false;
                _group="dock";break;
            case "Toolbar":_toolsBelow=!_toolsBelow;_toolbarIcon.QueueRedraw();break;
            case "Move":_resize=false;break;
            case "Size":_resize=true;break;
            case "Snap":_snap=!_snap;break;
            case "Restore":
                _resetView=Size;_resetGroup=_group;
                string element=_group switch {"cast"=>"立ち絵","reader"=>"全画面テキスト","dialogue"=>"テキスト","dock"=>"コマンドアイコン",_=>"シーン"};
                Ask(Confirmation.Element,Wa2MenuText.Local("Restore "+(_group=="cast"?"portraits":_group)+" in "+(Size.Y>Size.X?"portrait?":"landscape?"),
                    $"{(Size.Y>Size.X?"縦画面":"横画面")}の{element}を初期設定に戻しますか？"));return;
            case "Reset":Ask(Confirmation.All,"Reset all elements in both orientations?");return;
            case "Scene":
                if(!_showChoices && _bridge.LayoutSample!=null && Size.Y>Size.X && _group is "scene" or "cast")
                {
                    _bridge.LayoutSample.PreviewPortraits=_group=="scene";
                    _group=_group=="scene"?"cast":"scene";
                }
                else _group=_experimental?"cast":"scene";
                _showChoices=false;
                break;
            case "Dialogue":
                _showChoices=false;
                if(repeatDialogue)ReaderPreview=_readerLayout switch {
                    Wa2ReaderLayout.Dialogue=>Wa2ReaderLayout.Book,
                    Wa2ReaderLayout.Book=>Wa2ReaderLayout.Scripted,
                    _=>Wa2ReaderLayout.Dialogue
                };
                _group=FullPage?"reader":"dialogue";
                break;
            default:_group=label.ToLowerInvariant();break;
        }
        StyleButtons();
    }

    internal void ArrangeChoicePreview(Rect2 artwork,float dockTop,float font)
    {
        if(!_showChoices)
        {
            _choiceSample?.Hide();
            return;
        }
        if(_choiceSample==null)
        {
            _choiceSample=new Wa2MobileChoices {Name="MaximumChoicePreview",ZIndex=10};
            AddChild(_choiceSample);
            _choiceSample.InitializePreview(_game);
        }
        // A choice replaces the reading panel. The real reader retains
        // its layout and state while the editor draws the sample instead.
        _bridge.SharedReader.Modulate=Colors.Transparent;
        Rect2 safe=_safe;
        if(!_preview)
        {
            float tools=ToolbarHeight+(_controllerHint.Visible?24:0);
            safe.Size=new Vector2(safe.Size.X,safe.Size.Y-tools);
            if(!_toolsBelow)safe.Position+=new Vector2(0,tools);
        }
        dockTop=Math.Clamp(dockTop,safe.Position.Y+Math.Min(64,safe.Size.Y),safe.End.Y);
        _choiceSample.ArrangePreview(Size,safe,dockTop,artwork,font);
        _choiceSample.Show();
    }

    internal void Arrange(Vector2 size,Rect2 safe,bool experimental,bool layered,Wa2ReaderLayout readerLayout)
    {
        bool sceneAvailable=layered;
        var available=(sceneAvailable,_bridge.SharedReader?.IsVisibleInTree()==true,_bridge.SharedDock?.IsVisibleInTree()==true);
        if(Size==size && _safe==safe && _experimental==experimental && _layered==layered && _readerLayout==readerLayout && _availability==available){QueueRedraw();return;}
        _availability=available;EndControllerAdjustment(cancel:true);EndDrag();
        Size=size; Position=Vector2.Zero;_safe=safe;
        _experimental=experimental;_layered=layered;_readerLayout=readerLayout;
        if(_group is "dialogue" or "reader")_group=FullPage?"reader":"dialogue";
        if(_group=="scene" && experimental)_group="cast";
        if(_group=="cast" && !experimental)_group="scene";
        if((_group=="cast" || _group=="scene") && !SceneAvailable())_group=FullPage?"reader":"dialogue";
        StyleButtons();
    }
    private bool SceneAvailable() => _availability?.Scene==true;
    private static readonly Color DisabledTint=new(.75f,.8f,.82f,.55f);
    private void UpdateApply()
    {
        var apply=_controls["Apply"];
        apply.Disabled=!_game.Prefs.Placement.HasUnsavedChanges;
        apply.Modulate=apply.Disabled?DisabledTint:Colors.White;
        var restore=_controls["Restore"];
        restore.Disabled=_showChoices || !_game.Prefs.Placement.CanResetElement(Size,_group);
        restore.Modulate=restore.Disabled?DisabledTint:Colors.White;
        var reset=_controls["Reset"];
        reset.Disabled=!_game.Prefs.Placement.CanResetAll;
        reset.Modulate=reset.Disabled?DisabledTint:Colors.White;
    }
    private void UpdateContextHint()
    {
        if(_contextHint==null)return;
        bool controller=Wa2ControllerSettings.ControllerPresent;
        _controllerHint.Visible=controller;
        _controllerHint.Position=new Vector2(_safe.Position.X+8,_safe.End.Y-26);
        _controllerHint.Size=new Vector2(_safe.Size.X-16,24);
        if(controller)_controllerHint.SetMode(_preview?"preview":ControllerAdjusting?_resize?"resize":"move":"toolbar",
            !_controls["Restore"].Disabled);
        if(_preview)_controls["Edit"].Visible=!controller;
        string detail=_showChoices?"":_group switch {
            "dock"=>DockPreviewHint(),
            "dialogue"=>Wa2MenuText.Local("Select Dialogue again for the full-page reader","テキストをもう一度選ぶと全画面表示になります"),
            "reader" when _readerLayout==Wa2ReaderLayout.Scripted=>Wa2MenuText.Local("Select Scripted again for the dialogue window","脚本表示をもう一度選ぶとテキストウィンドウに戻ります"),
            "reader"=>Wa2MenuText.Local("Select Reader again for scripted full-page scenes","リーダーをもう一度選ぶと脚本の全画面表示になります"),
            "scene" or "cast" when _bridge.LayoutSample!=null && Size.Y>Size.X=>
                _group=="scene"?"Select Scene again to preview portraits":"Select Portraits again to preview the original framing",
            _=>""};
        _contextHint.Text=detail;
        bool overlapsReader=_group=="reader" && _bridge.SharedReader.InputRect.Intersects(_contextHint.GetGlobalRect());
        _contextHint.Visible=detail.Length>0 && !_preview && !controller && !overlapsReader;
    }

    private string DockPreviewHint()
    {
        string style=((Wa2DockStyle)(_game.Prefs.Placement.PreviewDockStyle??_game.Prefs.GetConfig("dock_style"))).ToString();
        return Wa2MenuText.Local($"{style} dock · Select Dock again to switch preview",
            $"{Wa2MenuText.Display(style)}・コマンドをもう一度選ぶと表示を切り替えます");
    }

    private void StyleButtons()
    {
        if(_controls.Count==0)return;
        var shown=new HashSet<Wa2Button>();
        _chrome.Modulate=IdleControls;
        float width=Math.Min(390,_safe.Size.X-12);
        float x=_safe.GetCenter().X-width/2;
        float top=_toolsBelow?_safe.End.Y-ToolbarHeight-(Wa2ControllerSettings.ControllerPresent?24:0):_safe.Position.Y;
        var hintPosition=new Vector2(x,_preview?_safe.End.Y-26:_toolsBelow?top-24:top+ToolbarHeight);
        _contextHint.Position=hintPosition;
        _contextHint.Size=new Vector2(width,24);

        string Caption(string label)=>label switch {
            "Scene" when _experimental=>"Portraits",
            "Dialogue" when _readerLayout==Wa2ReaderLayout.Scripted=>"Scripted",
            "Dialogue" when FullPage=>"Reader","Size"=>"Resize",_=>label};

        void Row(string[] labels,float y)
        {
            float cell=width/labels.Length;
            float xPosition=x;
            bool tabs=ReferenceEquals(labels,ElementTabs);
            bool tabIcons=cell>=72;
            float tabLeft=tabIcons?23:5;
            const float tabRight=14;
            var tabWidths=new float[labels.Length];
            float tabTotal=0;
            if(tabs)
            {
                for(int i=0;i<labels.Length;i++)
                {
                    var caption=_controls[labels[i]].GetChild<Wa2MobileSettingsButtonArt>(0).Caption;
                    caption.Text=Caption(labels[i]);
                    caption.FontSize=labels[i]=="Choices"?13:14;
                    tabWidths[i]=caption.NaturalWidth+tabLeft+tabRight+8;
                    tabTotal+=tabWidths[i];
                }
            }
            // Longer tool captions need more room beside the icon on a
            // compact phone. Keep the short tools full-height and readable.
            float captionRoom=labels.Length==5?Mathf.Clamp((72-cell)*.55f,0,6):0;
            for(int i=0;i<labels.Length;i++)
            {
                string label=labels[i];
                var button=_controls[label];
                float span=tabs?width*tabWidths[i]/tabTotal:cell+(label switch {
                    "Restore" or "Preview"=>captionRoom,
                    "Move" or "Snap"=>-captionRoom,
                    _=>0});
                button.Position=new Vector2(xPosition+1.5f,y);
                button.Size=new Vector2(span-3,RowHeight);
                xPosition+=span;
                button.Show();shown.Add(button);
                button.Disabled=label switch {
                    "Scene"=>!SceneAvailable(),"Dialogue"=>_availability?.Reader!=true,"Dock"=>_availability?.Dock!=true,
                    "Move" or "Size" or "Snap"=>_showChoices,
                    "Reset"=>!_game.Prefs.Placement.CanResetAll,_=>false};
                button.Modulate=button.Disabled?DisabledTint:Colors.White;
                string caption=Caption(label);
                button.AccessibilityName=label switch {
                    "Toolbar"=>_toolsBelow?"Raise toolbar":"Lower toolbar",
                    "Snap"=>_snap?"Snap on":"Snap off",
                    "Restore"=>"Restore selected element",
                    "Reset"=>"Reset all elements",
                    "Choices"=>"Preview three dialogue choices",
                    _=>caption};
                var art=button.GetChild<Wa2MobileSettingsButtonArt>(0);
                art.Caption.Text=caption;
                if(tabs)
                {
                    // Keep the caption clear of the glyph and the sloping
                    // edge without clipping the outer characters.
                    var glyph=art.GetNode<Control>("Glyph");
                    glyph.Visible=tabIcons;
                    glyph.Position=new Vector2(4,0);
                    glyph.Size=new Vector2(17,RowHeight);
                    glyph.QueueRedraw();
                    float available=Math.Max(1,button.Size.X-tabLeft-tabRight);
                    float textWidth=art.Caption.NaturalWidth+4;
                    float scale=Math.Min(1,available/textWidth);
                    art.Caption.Position=new Vector2(tabLeft,(RowHeight-RowHeight*scale)/2);
                    art.Caption.Size=new Vector2(available/scale,RowHeight);
                    art.Caption.Scale=new Vector2(scale,scale);
                    art.Caption.QueueRedraw();
                }
                else CenterToolCaption(art);
                art.Selected=label switch {
                    "Scene"=>!_showChoices && _group is "scene" or "cast",
                    "Dialogue"=>!_showChoices && _group is "reader" or "dialogue",
                    "Choices"=>_showChoices,"Dock"=>!_showChoices && _group=="dock",
                    "Snap"=>_snap,"Size"=>_resize,"Move"=>!_resize,"Toolbar"=>_toolsBelow,_=>false};
                art.QueueRedraw();
            }
        }

        if(_preview)
        {
            var edit=_controls["Edit"];
            edit.Position=new Vector2(_safe.End.X-86,_toolsBelow?_safe.End.Y-44:_safe.Position.Y);
            edit.Size=new Vector2(82,44);edit.Show();shown.Add(edit);
            CenterToolCaption(edit.GetChild<Wa2MobileSettingsButtonArt>(0));
        }
        else
        {
            Row(ElementTabs,top);
            Row(new[]{"Move","Size","Snap","Restore","Preview"},top+RowHeight);
            Row(new[]{"Reset","Cancel","Apply"},top+2*RowHeight);
            UpdateApply();
        }
        foreach(var button in _controls.Values)
            if(!shown.Contains(button))button.Hide();
        UpdateContextHint();
        QueueRedraw();
    }
    private Rect2 TargetRect(string group) => group switch {
        "dock"=>_bridge.SharedDock.InputRect,
        "reader" or "dialogue"=>_bridge.SharedReader.InputRect,
        "cast"=>_bridge.CastPlacementBand,
        _=>_bridge.LayoutSample?.SceneFrame??new Rect2(_game.Position,_game.Size*_game.Scale)
    };
    private bool GroupVisible()=>!_showChoices && (_group switch {"scene" or "cast"=>SceneAvailable(),"dock"=>_availability?.Dock==true,_=>_availability?.Reader==true});
    public override void _Draw()
    {
        if(_game==null || _preview || _pending!=Confirmation.None || !GroupVisible())return;
        Rect2 frame=TargetRect(_group).Intersection(_safe).Grow(-2);
        var guideColor=new Color(.65f,.96f,.99f,.75f);
        if(_guideX is float x)DrawLine(new Vector2(x,_safe.Position.Y),new Vector2(x,_safe.End.Y),guideColor);
        if(_guideY is float y)DrawLine(new Vector2(_safe.Position.X,y),new Vector2(_safe.End.X,y),guideColor);
        if(frame.HasArea())DrawRect(frame,new Color(.46f,.89f,.94f,.85f),false,2);
        if(_group=="reader"){
            var bounds=TargetRect(_group);
            foreach(int axis in new[]{0,1}){
                foreach(float side in new[]{bounds.Position[axis],bounds.End[axis]}){
                    var center=bounds.GetCenter();center[axis]=side;
                    var tick=axis==0?new Vector2(0,8):new Vector2(8,0);
                    if(_safe.HasPoint(center))DrawLine(center-tick,center+tick,guideColor,4);
                }
            }
        }
    }
    private void EndDrag()
    {
        _pointer=_second=_toolFinger=null;_edges=Vector2I.Zero;_guideX=_guideY=null;QueueRedraw();
        if(_chrome!=null)_chrome.Modulate=_pending!=Confirmation.None?Colors.White:IdleControls;
    }
    public override void _Notification(int what)
    {
        if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused){_captured.Clear();EndControllerAdjustment(cancel:true);EndDrag();}
    }
    // All distances are in viewport points. Always measure from the original
    // press so a slow drag can leave a magnet without accumulating error.
    private float SnapAxis(int axis,float start,float length,bool resize,out float? guide,bool leading=false)
    {
        float nearest=7,correction=0;
        float? line=null;
        void Match(float edge,float target) {
            float delta=target-edge;
            if(Math.Abs(delta)>=nearest)return;
            nearest=Math.Abs(delta);correction=delta;line=target;
        }
        void Compare(Rect2 rect,bool neighbor) {
            float lo=rect.Position[axis],hi=rect.End[axis],mid=(lo+hi)/2;
            if(leading){
                Match(start,lo);Match(start,mid);
                if(neighbor)Match(start,hi+6);
                return;
            }
            Match(start+length,hi);
            if(resize)Match(start+length,mid);
            else {Match(start,lo);Match(start+length/2,mid);}
            if(neighbor){Match(start+length,lo-6);if(!resize)Match(start,hi+6);}
        }
        Compare(_safe,false);
        foreach(string other in new[]{_experimental?"cast":"scene",FullPage?"reader":"dialogue","dock"}){
            if(other==_group || (other is "cast" or "scene") && !SceneAvailable())continue;
            var rect=TargetRect(other);
            if(rect.HasArea())Compare(rect,true);
        }
        guide=line;return correction;
    }
    private void ReadPlacement()
    {
        _start=_game.Prefs.Placement.Offset(Size,_group);
        _factor=_game.Prefs.Placement.Factor(Size,_group);
        _initialRect=TargetRect(_group);
    }
    private void StartDrag(int id,Vector2 at)
    {
        ReadPlacement();
        _pointer=id;_firstPoint=_origin=at;
        _edges=Vector2I.Zero;
        if(_group=="reader" && _initialRect.Grow(18).HasPoint(at)){
            for(int axis=0;axis<2;axis++){
                float near=Math.Abs(at[axis]-_initialRect.Position[axis]);
                float far=Math.Abs(at[axis]-_initialRect.End[axis]);
                if(Math.Min(near,far)<=18)_edges[axis]=near<far?-1:1;
            }
        }
    }
    private void BeginPinch(int id,Vector2 at)
    {
        ReadPlacement();
        _edges=Vector2I.Zero;_second=id;_secondPoint=at;
        _pinchCenter=(_firstPoint+at)/2;
        _pinchDistance=_firstPoint.DistanceTo(at);
        _pinchAnchor=((_pinchCenter-_initialRect.Position)/_initialRect.Size).Clamp(Vector2.Zero,Vector2.One);
        _guideX=_guideY=null;
        _chrome.Modulate=DragControls;
        QueueRedraw();
    }
    private void Pinch()
    {
        float distance=_firstPoint.DistanceTo(_secondPoint);
        if(_pinchDistance<4) {
            if(distance>=4)BeginPinch(_second.Value,_secondPoint);
            return;
        }
        var placement=_game.Prefs.Placement;
        // Clamp the ratio once to preserve a previously customized aspect ratio.
        float ratio=ResizeProportionally(_factor,distance/_pinchDistance);
        var center=(_firstPoint+_secondPoint)/2;
        placement.Move(Size,_group,_start+center-_pinchCenter+_initialRect.Size*(1-ratio)*_pinchAnchor);
        UpdateApply();
        QueueRedraw();
    }
    private Wa2Button ToolAt(Vector2 point)
    {
        foreach(var button in _controls.Values)
            if(button.Visible && button.GetGlobalRect().HasPoint(point))return button;
        return null;
    }
    public override void _Input(InputEvent input)
    {
        if(_game==null || !IsVisibleInTree() || _preview || _pending!=Confirmation.None)return;
        if(input is InputEventScreenTouch touch){
            if(touch.Pressed && !touch.Canceled){
                if(_captured.Count==0){
                    EndControllerAdjustment(cancel:true);
                    if(!GroupVisible())return;
                    if(_toolFinger is int first && first!=touch.Index){
                        _pressedTool.CancelHeldPhonePress();
                        StartDrag(first,_toolPoint);
                        _captured.Add(first);
                        _toolFinger=null;
                        BeginPinch(touch.Index,touch.Position);
                    }else if(ToolAt(touch.Position) is Wa2Button tool){
                        _toolFinger=touch.Index;_toolPoint=touch.Position;_pressedTool=tool;
                        return;
                    }else StartDrag(touch.Index,touch.Position);
                }else if(_pointer.HasValue && !_second.HasValue && touch.Index!=_pointer)
                    BeginPinch(touch.Index,touch.Position);
                _captured.Add(touch.Index);
            }else{
                if(touch.Index==_toolFinger)_toolFinger=null;
                if(!_captured.Remove(touch.Index))return;
                if(touch.Index==_pointer || touch.Index==_second)EndDrag();
            }
        }else if(input is InputEventScreenDrag toolDrag && toolDrag.Index==_toolFinger){
            _toolPoint=toolDrag.Position;
            return;
        }else if(input is InputEventScreenDrag drag && _captured.Contains(drag.Index)){
            if(drag.Index==_pointer)_firstPoint=drag.Position;
            else if(drag.Index==_second)_secondPoint=drag.Position;
            if(_second.HasValue && (drag.Index==_pointer || drag.Index==_second))Pinch();
            else if(drag.Index==_pointer)Drag(drag.Index,drag.Position);
        }else return;
        // Claim subsequent contacts before buttons see them, even when the
        // second finger lands on Apply or crosses a toolbar during a pinch.
        GetViewport().SetInputAsHandled();
    }
    private void ResizeEdges(Vector2 delta)
    {
        var original=_bridge.SharedReader.DefaultFrame;
        var position=_initialRect.Position;
        var extent=_initialRect.Size;
        _guideX=_guideY=null;
        int driver=_edges.X==0?1:_edges.Y==0?0:
            Math.Abs(delta.X/extent.X)>=Math.Abs(delta.Y/extent.Y)?0:1;
        int side=_edges[driver];
        bool leading=side<0;
        float edge=(leading?_initialRect.Position[driver]:_initialRect.End[driver])+delta[driver];
        float anchor=leading?_initialRect.End[driver]:_initialRect.Position[driver];
        float? guide=null;
        if(_snap)edge+=SnapAxis(driver,edge,0,true,out guide,leading);
        extent*=ResizeProportionally(_factor,(edge-anchor)*side/extent[driver]);
        for(int axis=0;axis<2;axis++)
            if(_edges[axis]<0)position[axis]=_initialRect.End[axis]-extent[axis];
        if(Mathf.IsEqualApprox(edge,anchor+side*extent[driver]))
        {
            if(driver==0)_guideX=guide;else _guideY=guide;
        }
        _game.Prefs.Placement.Move(Size,_group,position-original.Position);
        UpdateApply();
        QueueRedraw();
    }
    private void Drag(int id,Vector2 point){
        if(_pointer!=id)return;
        if(_chrome.Modulate!=DragControls)_chrome.Modulate=DragControls;
        ApplyDrag(point-_origin);
    }
    private void ApplyDrag(Vector2 delta)
    {
        if(_edges!=Vector2I.Zero){ResizeEdges(delta);return;}
        var rect=_initialRect;
        if(_resize)rect.Size=(rect.Size+delta).Max(new Vector2(1,1));
        else rect.Position+=delta;
        var correction=Vector2.Zero;
        _guideX=_guideY=null;
        if(_snap){
            correction.X=SnapAxis(0,rect.Position.X,rect.Size.X,_resize,out _guideX);
            correction.Y=SnapAxis(1,rect.Position.Y,rect.Size.Y,_resize,out _guideY);
        }
        if(_resize){
            bool horizontal=Math.Abs(delta.X/_initialRect.Size.X)>=Math.Abs(delta.Y/_initialRect.Size.Y);
            int axis=horizontal?0:1;
            ResizeProportionally(_factor,(rect.Size[axis]+correction[axis])/_initialRect.Size[axis]);
            if(horizontal)_guideY=null;else _guideX=null;
        }else _game.Prefs.Placement.Move(Size,_group,_start+delta+correction);
        UpdateApply();
        QueueRedraw();
    }

    public override void _GuiInput(InputEvent e)
    {
        if(_game==null)return;
        if(_pending!=Confirmation.None){AcceptEvent();return;}
        if(_preview){
            if(e is InputEventScreenTouch {Pressed:false,Canceled:false} touch)_bridge.SharedDock.TogglePreviewDrawer(touch.Position);
            else if(e is InputEventMouseButton {Pressed:false,ButtonIndex:MouseButton.Left} mouse && mouse.Device!=-1)
                _bridge.SharedDock.TogglePreviewDrawer(mouse.Position);
            AcceptEvent();return;
        }
        switch(e){
            case InputEventMouseButton m when m.Device!=-1 && m.ButtonIndex==MouseButton.Left:
                if(m.Pressed && _pointer==null && GroupVisible())StartDrag(-1,m.Position);
                else if(!m.Pressed && _pointer==-1)EndDrag();
                break;
            case InputEventMouseMotion m when m.Device!=-1 && (m.ButtonMask&MouseButtonMask.Left)!=0:Drag(-1,m.Position);break;
            default:return;
        }
        AcceptEvent();
    }
}

// The title preview owns its textures and geometry. It never opens a script or writes to the live scene.
internal partial class Wa2LayoutSample : Control
{
    internal bool? PreviewPortraits {get;set;}
    internal Rect2 SceneFrame {get;private set;}
    internal Rect2 CastBand {get;private set;}
    private Texture2D _background;
    private readonly Texture2D[] _portraits=new Texture2D[2];
    private bool _composed,_showCast;
    private float _shade;
    public override void _Ready()
    {
        _background=Wa2Resource.GetTgaImage("b102210.tga");
        _portraits[0]=Wa2Resource.GetTgaImage("kaz001101.tga");
        _portraits[1]=Wa2Resource.GetTgaImage("set001102.tga");
    }
    internal void Arrange(Wa2EngineMain game,Vector2 size,Rect2 safe,Rect2 art,bool composed)
    {
        var prefs=game.Prefs;
        bool portrait=size.Y>size.X;
        art.Position+=new Vector2(0,Wa2PhoneOptions.PortraitOffset(prefs,"portrait_scene_y",portrait,44));
        var scene=composed?new Rect2(Vector2.Zero,size):prefs.Placement.Transform(art,safe,size,"scene");
        float top=Math.Max(safe.Position.Y+12,size.Y*.15f);
        float offset=Wa2PhoneOptions.PortraitOffset(prefs,"portrait_scene_y",portrait,44,"cast");
        var band=composed?prefs.Placement.Transform(new Rect2(0,top+offset,size.X,Math.Max(1,size.Y*.68f-top)),safe,size,"cast"):scene;
        bool show=prefs.GetConfig("hide_character_portraits")==0;
        float shade=game.Prefs.SceneDimming;
        if(Size==size && scene==SceneFrame && band==CastBand && _composed==composed && _showCast==show && _shade==shade)return;
        Size=size;SceneFrame=scene;CastBand=band;_composed=composed;_showCast=show;_shade=shade;QueueRedraw();
    }
    public override void _Draw()
    {
        DrawRect(new Rect2(Vector2.Zero,Size),new Color(.07f,.1f,.13f));
        if(_background!=null && SceneFrame.HasArea()){
            var tex=_background.GetSize();
            float zoom=Math.Max(SceneFrame.Size.X/tex.X,SceneFrame.Size.Y/tex.Y);
            var region=SceneFrame.Size/zoom;
            DrawTextureRectRegion(_background,SceneFrame,new Rect2((tex-region)/2,region));
        }
        for(int i=0;_showCast && i<_portraits.Length;i++){
            var pose=_portraits[i];
            if(pose==null || !CastBand.HasArea())continue;
            var ink=pose.GetMeta("wa2_ink",new Rect2(Vector2.Zero,pose.GetSize())).AsRect2();
            if(!ink.HasArea())continue;
            float zoom=Math.Min(CastBand.Size.Y/ink.Size.Y,CastBand.Size.X*(_composed?.68f:.50f)/ink.Size.X);
            var extent=ink.Size*zoom;
            float center=CastBand.Position.X+CastBand.Size.X*(i==0?.33f:.67f);
            var bounds=new Rect2(center-extent.X/2,CastBand.End.Y-extent.Y,extent.X,extent.Y);
            if(!_composed){DrawTextureRectRegion(pose,bounds,ink);continue;}
            // Match the soft ends of the gameplay portrait band.
            float upper=Math.Min(extent.Y*.25f,Math.Clamp(Size.Y*.023f,10,24));
            float lower=Math.Min(extent.Y*.35f,Math.Clamp(Size.Y*.065f,26,58));
            float[] heights={0,upper,extent.Y-lower,extent.Y};
            for(int strip=0;strip<3;strip++){
                float y0=heights[strip],y1=heights[strip+1];
                var a=bounds.Position+new Vector2(0,y0);var b=bounds.Position+new Vector2(extent.X,y1);
                var uv0=(ink.Position+new Vector2(0,y0/zoom))/pose.GetSize();
                var uv1=(ink.Position+new Vector2(ink.Size.X,y1/zoom))/pose.GetSize();
                var c0=new Color(1,1,1,strip==0?0:1);var c1=new Color(1,1,1,strip==2?0:1);
                DrawPolygon(new[]{a,new Vector2(b.X,a.Y),b,new Vector2(a.X,b.Y)},new[]{c0,c0,c1,c1},
                    new[]{uv0,new Vector2(uv1.X,uv0.Y),uv1,new Vector2(uv0.X,uv1.Y)},pose);
            }
        }
        if(_shade>0)DrawRect(SceneFrame,new Color(0,0,0,_shade));
    }
}
