// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

// Reparent the real choice controls: the engine retains ownership of eligibility,
// selected index and route/read flags. This class changes only layout and input.
public partial class Wa2MobileChoices : Control
{
    private Wa2EngineMain _engine;
    private VBoxContainer _items;
    private ScrollContainer _scroll;
    private Wa2MobileBacklogTrack _track;
    private Wa2MobileTouchList _touchList;
    private int _choiceRevision=-1;
    private bool _captionReserved,_preview;
    private (Vector2 Viewport,Rect2 Safe,float DockTop,Rect2 Art,int Font,int Spacing,float CaptionBottom) _layout;
    public Rect2 InputRect=>GetGlobalRect();
    public SelectMessage[] Buttons=>_items.GetChildren().OfType<SelectMessage>().ToArray();
    public void Initialize(Wa2EngineMain engine) => Initialize(engine,null);

    internal void InitializePreview(Wa2EngineMain engine)
    {
        string[] text=Wa2MenuText.Japanese
            ? ["もう少し練習する","曲を変えてみる","今日はここまでにする"]
            : ["Practice a little longer","Try a different song","Call it a day"];
        Initialize(engine,text);
    }

    private void Initialize(Wa2EngineMain engine,string[] previewText)
    {
        _engine=engine;_preview=previewText!=null;TopLevel=true;
        MouseFilter=_preview?MouseFilterEnum.Ignore:MouseFilterEnum.Stop;
        _scroll=new ScrollContainer {HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
            VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,MouseFilter=MouseFilter};AddChild(_scroll);
        if(_preview)
        {
            _items=new VBoxContainer();
            _scroll.AddChild(_items);
            var scene=GD.Load<PackedScene>("res://scene/select_message.tscn");
            foreach(string text in previewText)
            {
                var button=scene.Instantiate<SelectMessage>();
                _items.AddChild(button);
                button.TextLabel.SetText(text);
                button.ReadLabel.Hide();
                button.Show();
            }
        }
        else
        {
            _items=engine.AdvMain.SelectMessageContainer;
            _items.Reparent(_scroll,false);
        }
        _items.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);_items.CustomMinimumSize=Vector2.Zero;
        _items.SizeFlagsHorizontal=SizeFlags.ExpandFill;_items.AddThemeConstantOverride("separation",8);
        _items.SelfModulate=Colors.White;_items.MouseFilter=_preview?MouseFilterEnum.Ignore:MouseFilterEnum.Pass;
        if(_preview)return;
        _track=new Wa2MobileBacklogTrack {Bar=_scroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};AddChild(_track);
        _scroll.GetVScrollBar().Changed+=_track.QueueRedraw;_scroll.GetVScrollBar().ValueChanged+=_=>_track.QueueRedraw();
        _track.Active=CanInteract;
        _touchList=new Wa2MobileTouchList {Scroll=_scroll,Buttons=()=>Buttons.Cast<Wa2Button>().ToArray(),Active=CanInteract,
            ScrollGestureChanged=_track.SetScrollInteraction,ScrollAttempt=_track.FlashScrollIndicator};
        AddChild(_touchList);
        _track.UserInteraction=_touchList.CancelLayoutRestore;
    }
    private bool CanInteract() => IsVisibleInTree() && !_engine.UiMgr.Transition.Busy &&
        _engine.UiMgr.UiQueue.TryPeek(out var top) && top==_engine.AdvMain;
    public void Configure(Vector2 viewport,Rect2 safe,float dockTop,bool hidden=false,Rect2 art=default,float requestedFont=19,
        Rect2 captionBand=default,bool showingCaption=false)
    {
        var adv=_engine.AdvMain;
        bool show=!hidden && _items.Visible && adv.Visible && _engine.State==Wa2EngineMain.GameState.GAME &&
            !_engine.IsMovieActive && !_engine.UiMgr.Transition.Busy && _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==adv;
        bool newPrompt=_choiceRevision!=_engine.ChoiceRevision;
        if(!show && Visible)
        {
            CancelHeldControls();
            if(newPrompt)_touchList.ResetForReplacedContent();
            else _touchList.CancelGesture();
        }
        Visible=show;
        if(!Visible)return;
        // Cue boundaries within a single prompt must not move the targets.
        if(newPrompt)_captionReserved=false;
        _captionReserved|=showingCaption;
        float captionBottom=_captionReserved && captionBand.HasArea()?captionBand.End.Y:safe.Position.Y;
        Modulate=adv.Modulate;
        Arrange(viewport,safe,dockTop,art,requestedFont,captionBottom,newPrompt);
    }

    internal void ArrangePreview(Vector2 viewport,Rect2 safe,float dockTop,Rect2 art,float font)
    {
        Arrange(viewport,safe,dockTop,art,font,safe.Position.Y,false);
    }

    private void Arrange(Vector2 viewport,Rect2 safe,float dockTop,Rect2 art,float requestedFont,float captionBottom,bool newPrompt)
    {
        int font=Mathf.RoundToInt(Mathf.Clamp(requestedFont,16,36));
        int spacing=_engine.Prefs.ReaderLineSpacing(font,Mathf.RoundToInt(font*.35f));
        var layout=(viewport,safe,dockTop,art,font,spacing,captionBottom);
        if(!newPrompt && _layout==layout)return;
        CancelHeldControls();
        if(newPrompt)
        {
            _choiceRevision=_engine.ChoiceRevision;
            _touchList.ResetForReplacedContent();
            _scroll.ScrollVertical=0;
        }
        else _touchList?.PreserveVerticalPosition(_items);
        _layout=layout;
        float left=Math.Max(safe.Position.X,art.Size.X>0?art.Position.X:safe.Position.X),right=Math.Min(safe.End.X,art.Size.X>0?art.End.X:safe.End.X);
        float areaTop=Math.Max(safe.Position.Y,art.Size.Y>0?art.Position.Y:safe.Position.Y),areaBottom=Math.Min(dockTop,art.Size.Y>0?art.End.Y:dockTop);
        if(_preview && right-left<80){left=safe.Position.X;right=safe.End.X;}
        var column=Wa2MenuColumn.Fit(new Rect2(left,0,right-left,0),Math.Min(600,right-left-16));
        float width=_preview?Math.Min(600,right-left-16):column.Width;
        var visible=Buttons.Where(b=>b.Visible).ToArray();
        float MeasureRows(float rowWidth)
        {
            float height=-8;
            foreach(var button in visible)
            {
                button.ConfigureMobile(rowWidth,font,spacing);
                if(_preview)button.MouseFilter=MouseFilterEnum.Ignore;
                height+=button.CustomMinimumSize.Y+8;
            }
            return height;
        }
        float total=MeasureRows(width);
        float frameCenter=(areaTop+areaBottom)/2;
        if((_preview || viewport.Y>viewport.X) && total>areaBottom-Math.Max(areaTop,captionBottom)-16)
        {
            // A fitted landscape scene leaves vertical room on a phone.
            // Borrow only the space needed for the choices, with the artwork
            // still centered at its original scale behind them.
            areaTop=safe.Position.Y;
            areaBottom=Math.Min(dockTop,safe.End.Y);
        }
        areaTop=Math.Max(areaTop,captionBottom);
        float available=Math.Max(48,areaBottom-areaTop-16);
        if(_preview)
        {
            // Keep all three rows visible on short screens by scaling the
            // sample uniformly when there is too little room between tools.
            float scale=Math.Min(1,available/total);
            float displayedHeight=total*scale;
            float previewTop=Math.Clamp(frameCenter-displayedHeight/2,areaTop+8,areaTop+8+available-displayedHeight);
            Position=new Vector2((left+right-width*scale)/2,previewTop);
            Size=_scroll.Size=new Vector2(width,total);
            _items.CustomMinimumSize=new Vector2(width,0);
            Scale=new Vector2(scale,scale);
            return;
        }
        bool scrolling=total>available+1;
        float height=Math.Min(available,Math.Max(48,total));
        float top=Math.Clamp(frameCenter-height/2,areaTop+8,areaTop+8+available-height);
        Position=new Vector2(column.Left,top);Size=new Vector2(width,height);
        _track.Visible=scrolling;
        _items.CustomMinimumSize=new Vector2(width,0);
        _scroll.Size=new Vector2(width,height);
        new Wa2MenuColumn(0,width,column.TrackWidth).PlaceTrack(_track,0,height);
    }
    private void CancelHeldControls()
    {
        foreach(var button in Buttons)button.CancelHeldPhonePress();
        _track?.ReleaseGrip();
    }
}
