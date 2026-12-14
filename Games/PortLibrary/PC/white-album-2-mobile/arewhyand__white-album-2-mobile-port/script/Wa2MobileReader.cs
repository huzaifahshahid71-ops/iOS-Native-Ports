// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;

// Presentation only: the original label owns reveal/segment state. Authored
// novel pages take precedence over the optional paged reading mode.
internal enum Wa2ReaderLayout { Dialogue, Book, Scripted }

public partial class Wa2MobileReader : Control
{
    private Wa2EngineMain _engine;
    private Action _advance,_openBacklog;
    private TextureRect _panel,_oval,_marker,_readingShade;
    private ShaderMaterial _portraitFrame,_portraitPanel;
    private ColorRect _novelMask;
    private Panel _bookPanel;
    private StyleBoxFlat _bookShade;
    private Control _clip;
    private Wa2Label _body,_name,_measure;
    private Node2D _history;
    private Wa2Label _bookSpeaker,_sampleBody,_sampleName;
    private const string SampleEn="I heard three quiet notes from the practice room. Someone had left the door open a little.\\n\\nThe pianist tried the phrase again. This time the last note hung in the air until the radiator clicked. I set my bag down and listened.\\n\\nOutside, the lamps along the path had just come on. A few flakes passed through the light. From the far end of the corridor came the squeak of a shoe, then silence.\\n\\nI picked up my guitar. There was still time to play the song once more before the last train.";
    private const string SampleJa="練習室から、静かな音が三つ聞こえた。扉が少しだけ開いている。\\n\\nピアノがもう一度、同じ旋律を弾いた。最後の音が消えるまで、僕は鞄を下ろして耳を澄ませた。\\n\\n窓の外では、通学路の街灯に明かりがともっていた。光の中を雪がゆっくりと横切っていく。廊下の向こうで足音がして、また静かになった。\\n\\n僕はギターを手に取った。終電までは、もう一度だけ合わせる時間がある。";
    private readonly List<(Wa2Label name,Wa2Label text)> _paragraphs=new();
    private float _bodyTop;
    private bool _fullPage,_book;
    private Wa2ReaderLayout _liveLayoutMode;
    internal Wa2ReaderLayout ReaderLayout {get;private set;}
    private BacklogEntry _historyAnchor,_bookPageStart;
    public string BookPrefix {get;private set;}="";
    private string _bookLocation="";
    private bool _bookFadedBetweenLocations,_bookNewScene;
    internal string BookSpeaker=>_bookSpeaker.Visible?_bookSpeaker.VisiblePlainText:"";
    private static readonly Color BookSpeakerTint=Color.Color8(156,221,234);
    private int _historyCount,_bookStartSegment;
    private VScrollBar _bar;
    private readonly Wa2ScrollMomentum _momentum=new();
    private Wa2MobileBacklogTrack _track;
    private (Wa2Label Label, Wa2Label.ScrollAnchor Text)? _layoutAnchor;
    private double _layoutAnchorValue;
    private const float TrackWidth=44;
    private string _passage,_speaker;
    private int _passageSegment=-1;
    private Tween _speakerTween,_pageFade;
    private Vector2 _down;
    private Vector2 _markerEnd;
    private float _shadeExtension=float.NaN;
    private float _portraitFrameWidth;
    private Vector3 _portraitFrameGeometry=Vector3.Inf;
    private enum TouchGesture { None, Pending, Scroll, Horizontal, Held, Canceled }
    private TouchGesture _touchGesture;
    private Timer _holdTimer;
    private Action<Node> _startHoldAction;
    private Rect2 _touchOrigin;
    private bool _mousePressed,_mouseDragged;
    private bool _autoFollowing;
    private double _autoScrollStart,_autoProgressStart;
    private ulong _lastTouch;
    private Vector2 _viewportSize;
    private bool _outsidePress;
    private ulong _outsidePressTime;
    private const ulong OutsideTapLimitMs=550;
    internal Rect2 DefaultFrame {get;private set;}
    public Rect2 InputRect=>GetGlobalRect();
    private bool TapAnywhere=>_engine!=null && !_engine.Prefs.Placement.Editing && _engine.Prefs.GetConfig("reader_tap_anywhere")==1;
    public Rect2 TouchRect=>TapAnywhere?new Rect2(Vector2.Zero,_viewportSize):InputRect;
    public override bool _HasPoint(Vector2 point) =>
        new Rect2(Vector2.Zero,Size).HasPoint(point) ||
        TapAnywhere && OwnsReaderInput() && TouchRect.HasPoint(GetGlobalTransformWithCanvas()*point);
    public bool AcceptsInput=>OwnsReaderInput();
    public Rect2 ReadingRect=>_clip.GetGlobalRect();
    public Wa2Label Body=>_body;
    public Wa2Label Speaker=>_name;
    public bool MarkerVisible=>_marker.Visible;
    public bool WindowDecorationVisible=>_panel.Visible || _oval.Visible;
    public double Overflow=>Math.Max(0,_bar.MaxValue-_bar.Page);
    public double ScrollPosition=>_bar.Value;
    public bool FullPage=>_fullPage;
    public int HistoryParagraphs {get;private set;}
    public float TextOpacity=>_body.Modulate.A;
    public float PageShade=>_novelMask.Color.A;
    public Rect2 PanelRect=>new Rect2(_panel.Position,_panel.Size);
    public Rect2 OrnamentRect=>new Rect2(_oval.Position,_oval.Size);
    public bool ReflowedWindow=>_oval.Material==_portraitFrame;
    public void Initialize(Wa2EngineMain engine,Action advance,Action openBacklog,Action<Node> startHoldAction)
    {
        _engine=engine;_advance=advance;_openBacklog=openBacklog;_startHoldAction=startHoldAction;TopLevel=true;MouseFilter=MouseFilterEnum.Stop;
        SetProcess(false);
        engine.AdvMain.FitsReadingPage=ContinuationFitsPage;
        VisibilityChanged+=()=>{if(!IsVisibleInTree())CancelPointers();};
        _holdTimer = new Timer { OneShot = true, WaitTime = .6, IgnoreTimeScale = true };
        _holdTimer.Timeout += StartHeldAction;
        AddChild(_holdTimer);
        _novelMask=new ColorRect {Color=Colors.Black,MouseFilter=MouseFilterEnum.Ignore};AddChild(_novelMask);
        _bookPanel=new Panel {MouseFilter=MouseFilterEnum.Ignore};AddChild(_bookPanel);
        _bookShade=new StyleBoxFlat {AntiAliasing=true};
        _bookShade.SetCornerRadiusAll(8);
        _bookPanel.AddThemeStyleboxOverride("panel",_bookShade);
        _readingShade=new TextureRect {Texture=engine.AdvMain.Window.Texture,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore,
            Material=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/phone_dialogue.gdshader")}};
        AddChild(_readingShade);
        _panel=new TextureRect {Texture=engine.AdvMain.Window.Texture,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore,
            StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered};
        AddChild(_panel);
        _oval=new TextureRect {Texture=Wa2Resource.GetTgaImage("sys_00000.tga"),ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,
            StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};AddChild(_oval);
        _clip=new Control {ClipContents=true,MouseFilter=MouseFilterEnum.Ignore};AddChild(_clip);
        _portraitFrame=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/phone_dialogue_frame.gdshader")};
        _portraitPanel=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/phone_dialogue_panel.gdshader")};
        _history=new Node2D();_clip.AddChild(_history);
        _bookSpeaker=new Wa2Label();_history.AddChild(_bookSpeaker);
        _body=new Wa2Label {MaxLines=1000};_clip.AddChild(_body);
        _measure=new Wa2Label {MaxLines=1000,Visible=false};AddChild(_measure);
        _name=new Wa2Label();AddChild(_name);
        _sampleBody=new Wa2Label {MaxLines=1000,Visible=false};_clip.AddChild(_sampleBody);
        _sampleName=new Wa2Label {Visible=false};AddChild(_sampleName);
        _marker=new TextureRect {ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};_clip.AddChild(_marker);
        _bar=new VScrollBar {Visible=false,Step=1};AddChild(_bar);
        Wa2ScrollEdges.Attach(_clip,_bar);
        _track=new Wa2MobileBacklogTrack {Bar=_bar,Atlas=Wa2Resource.GetTgaImage("sys_00030.tga"),
            UserInteraction=()=>{StopMomentum();StopAutoForReading();}};AddChild(_track);
        _track.Active=OwnsReaderInput;
        _bar.ValueChanged+=_=>{ApplyScroll();_track.QueueRedraw();};
        _bar.Changed+=_track.QueueRedraw;
    }
    private void LayoutFrame(bool portrait,float font,float inkHeight)
    {
        var adv=_engine.AdvMain;
        float centerY=_clip.Position.Y+inkHeight/2;
        _oval.Position=new Vector2(0,centerY-Size.X/12);
        // Keep the original glow, watermark and oval in the same coordinate
        // system. An expanded opacity envelope must not pull their glow apart.
        _panel.Size=_oval.Size;_panel.Position=_oval.Position;
        float panelHeight=Math.Max(Size.X/6,inkHeight+font*2);
        // Extra contrast must not bleed into the dock when a long passage
        // fills the scrollable reading area. Keep its feather within this HUD.
        panelHeight=Math.Min(panelHeight,Math.Max(1,2*Math.Min(centerY,Size.Y-centerY)));
        _readingShade.Size=new Vector2(Size.X,panelHeight);
        _readingShade.Position=new Vector2(0,centerY-panelHeight/2);
        _readingShade.Modulate=adv.Window.Modulate;
        float extension=Mathf.Clamp(panelHeight/(Size.X/6)-1,0,1);
        if(_shadeExtension!=extension)
        {
            _shadeExtension=extension;
            ((ShaderMaterial)_readingShade.Material).SetShaderParameter("extension",extension);
        }
        bool portraitFrame=portrait && !_fullPage && inkHeight>Size.X/6*.65f;
        _panel.Material=portraitFrame?_portraitPanel:null;
        _oval.Material=portraitFrame?_portraitFrame:null;
        _panel.StretchMode=_oval.StretchMode=portraitFrame?TextureRect.StretchModeEnum.Scale:TextureRect.StretchModeEnum.KeepAspectCentered;
        if(portraitFrame){
            // The feather is bounded by the HUD in the shader. Shaping the
            // rim to that bound instead would pull it across the first and
            // last ink rows when a passage fills the viewport.
            float frameHeight=Math.Max(Size.X/6,inkHeight*1.65f+font);
            _panel.Size=_oval.Size=new Vector2(Size.X,frameHeight);
            _panel.Position=_oval.Position=new Vector2(0,centerY-frameHeight/2);
            var frameGeometry=new Vector3(frameHeight,centerY,Size.Y);
            if(_portraitFrameGeometry!=frameGeometry || _portraitFrameWidth!=Size.X)
            {
                _portraitFrameGeometry=frameGeometry;
                _portraitFrameWidth=Size.X;
                ConfigurePortraitMaterial(_portraitFrame,frameHeight,centerY);
                ConfigurePortraitMaterial(_portraitPanel,frameHeight,centerY);
            }
            _readingShade.Hide();
        }
    }
    internal const float FullPageCaptionClearance=74;
    internal const float LandscapeCaptionClearance=58;
    internal void Configure(Vector2 viewport,Rect2 safe,Rect2 art,float dockTop,Wa2ReaderLayout layoutMode,float requestedFont=19,
        bool hidden=false,float? dockAnchorTop=null,float? dialogueDockTop=null)
    {
        _viewportSize=viewport;
        var adv=_engine.AdvMain;
        var ui=_engine.UiMgr;
        ui.UiQueue.TryPeek(out var current);
        bool interactive=current==adv;
        bool belowMenu=current is OptionsMenu or LoadSaveMenu or Wa2MobileExtrasMenu ||
            current==ui.UIConfirm && !ui.UiQueue.Contains(ui.BackLogMenu) && !ui.UiQueue.Contains(ui.NovelBackLogMenu);
        bool inScene=_engine.State==Wa2EngineMain.GameState.GAME && !_engine.IsMovieActive &&
            !adv.WaitingForChoicePassage && !adv.SelectMessageContainer.Visible && adv.Visible && !ui.Transition.Busy &&
            (interactive || belowMenu && ui.UiQueue.Contains(adv));
        bool editing=_engine.Prefs.Placement.Editing;
        if(editing)inScene=true;
        Visible=inScene && (!hidden || editing);
        MouseFilter=Visible && interactive && !_engine.DemoMode?MouseFilterEnum.Stop:MouseFilterEnum.Ignore;
        if(!Visible || !interactive || _engine.DemoMode)CancelPointers();
        // The accessible UIKit reader can use the same page prefix while the
        // shared visual reader is hidden.
        if(!inScene || hidden && layoutMode!=Wa2ReaderLayout.Book && !editing)
        {
            if(_book && layoutMode==Wa2ReaderLayout.Book && _engine.State==Wa2EngineMain.GameState.GAME)
                TrackBookLocation(_engine.BgTexture.GetCurTexture()?.ResourceName);
            return;
        }
        var previousBounds=new Rect2(Position,Size);
        ReaderLayout=layoutMode;
        _fullPage=layoutMode!=Wa2ReaderLayout.Dialogue;
        bool novel=layoutMode==Wa2ReaderLayout.Scripted;
        _book=layoutMode==Wa2ReaderLayout.Book;
        bool modeChanged=_liveLayoutMode!=layoutMode;
        bool portrait=viewport.Y>viewport.X;
        float font=(int)Math.Round(Mathf.Clamp(requestedFont,16,36)),left=Math.Max(art.Position.X,safe.Position.X),right=Math.Min(art.End.X,safe.End.X);
        if(portrait){left=safe.Position.X;right=safe.End.X;}
        float height=portrait ? Math.Min(viewport.Y*.31f,font*1.35f*6+font*1.35f+38) : Math.Min(viewport.Y*.36f,font*1.35f*3+font*1.35f+22);
        float top=Math.Max(safe.Position.Y+12,(dialogueDockTop??dockTop)-height-6);
        Position=new Vector2(left+8,top);Size=new Vector2(Math.Max(80,right-left-16),Math.Max(40,dockTop-top-6));
        if(_fullPage)
        {
            float anchorTop=dockAnchorTop??dockTop;
            float topLimit=safe.Position.Y+FullPageCaptionClearance;
            float pageTop=topLimit;
            float pageBottom=dockTop-6;
            float pageLeft=safe.Position.X+8, pageRight=safe.End.X-8;
            if(_book)
            {
                if(portrait)
                {
                    // Balance the frame within the safe height. Size it against
                    // the compact dock so showing controls only affects its base.
                    float inset=Math.Max(FullPageCaptionClearance,safe.Size.Y*.13f);
                    float balancedBottom=Math.Min(safe.End.Y-inset,anchorTop-12);
                    pageTop=Math.Max(topLimit,2*safe.GetCenter().Y-balancedBottom);
                    pageBottom=Math.Min(balancedBottom,dockTop-10);
                }
                else
                {
                    var scene=safe.Intersection(art);
                    float gutter=Math.Max(16,scene.Size.X*.035f);
                    pageLeft=scene.Position.X+gutter;
                    pageRight=scene.End.X-gutter;
                    // Give a short display more reading rows from the top
                    // while keeping a stable band for background captions.
                    pageTop=Math.Max(scene.Position.Y+14,safe.Position.Y+LandscapeCaptionClearance);
                    pageBottom=Math.Min(scene.End.Y-12,dockTop-10);
                }
                float widthLimit=portrait?760:720;
                float excess=Math.Max(0,pageRight-pageLeft-widthLimit)/2;
                pageLeft+=excess;
                pageRight-=excess;
            }
            Position=new Vector2(pageLeft,pageTop);
            Size=new Vector2(Math.Max(80,pageRight-pageLeft),Math.Max(40,pageBottom-pageTop));
        }
        float portraitOffset=Wa2PhoneOptions.PortraitOffset(_engine.Prefs,"portrait_reader_y",portrait,36,_fullPage?"reader":"dialogue");
        if(portraitOffset!=0)
        {
            float minTop=safe.Position.Y+(_fullPage?48:12);
            float maxBottom=dockTop-10;
            float adjustedTop=Mathf.Clamp(Position.Y+portraitOffset,minTop,Math.Max(minTop,maxBottom-64));
            Position=new Vector2(Position.X,adjustedTop);
            Size=new Vector2(Size.X,Math.Max(40,Math.Min(Size.Y,maxBottom-adjustedTop)));
        }
        DefaultFrame=new Rect2(Position,Size);
        var placed=_engine.Prefs.Placement.Transform(DefaultFrame,safe,viewport,_fullPage?"reader":"dialogue");
        Position=placed.Position;Size=placed.Size;
        Modulate=editing?Colors.White:adv.Modulate;
        _novelMask.Visible=novel;_novelMask.Position=-Position;_novelMask.Size=viewport;
        _novelMask.Color=new Color(0,0,0,_book?_engine.Prefs.FullPageTint:
            _engine.Prefs.GetConfig("win_alpha_novel")/256f*(_engine.NovelMode?adv.Mask.Modulate.A:1));
        _bookPanel.Visible=_book;_bookPanel.Size=Size;
        if(_book && _bookShade.BgColor!=_novelMask.Color)_bookShade.BgColor=_novelMask.Color;
        _readingShade.Visible=_panel.Visible=_oval.Visible=!_fullPage && _engine.Prefs.GetConfig("win_disp")!=0;
        _name.Visible=!_fullPage;
        _history.Visible=_book;
        _panel.Modulate=adv.Window.Modulate;
        var previousClipSize=_clip.Size;
        // Keep a fixed speaker band, even during narration. Both ornaments
        // and text retain their gutters; only the portrait frame reflows.
        float nameBand=font*1.35f+4;
        // Source snowflakes occupy the original left/right ornament gutters.
        _clip.Position=new Vector2(Math.Max(18,Size.X*.16f),nameBand+8);
        float rightInset=Math.Max(30,Size.X*.08f);
        float clipHeight=Math.Max(24,Size.Y-nameBand-16);
        if(_fullPage)
        {
            float inset=_book?(portrait?16:Math.Max(24,Size.X*.06f)):Math.Max(30,Size.X*.06f);
            _clip.Position=new Vector2(inset,8);
            rightInset=inset;
            clipHeight=Math.Max(24,Size.Y-16);
        }
        _oval.Size=new Vector2(Size.X,Size.X/6);_oval.Modulate=adv.GetNode<TextureRect>("MessageBox/MessageBox").Modulate;
        int spacing=_engine.Prefs.ReaderLineSpacing((int)font,(int)Math.Round(font*.35f));
        if(!_fullPage)
        {
            // Keep only complete glyph rows at the initial scroll position.
            float glyphHeight=font+(adv.TextLabel.EnglishLayout?4:0),pitch=font+spacing;
            int lines=Math.Max(1,1+(int)((clipHeight-glyphHeight-2)/pitch));
            clipHeight=Math.Min(clipHeight,glyphHeight+(lines-1)*pitch+2);
        }
        float width=Math.Max(40,Size.X-_clip.Position.X-rightInset);
        int pixelWidth=Math.Max(1,(int)(width-font-4));
        _sampleBody.Visible=_sampleName.Visible=editing;
        _body.Visible=!editing;
        if(editing) {
            _history.Hide();_name.Hide();_marker.Hide();_track.Hide();
            _clip.Size=new Vector2(width,clipHeight);
            _clip.Modulate=Colors.White;
            bool english=adv.TextLabel.EnglishLayout;
            string sample=_fullPage?(english?SampleEn:SampleJa):(english?"Can you hear the piano from here? Let's try that last phrase together before we head home.":"ここからピアノの音が聞こえる？　帰る前に、最後のところをもう一度合わせよう。");
            _sampleBody.CopyPresentationStyle(adv.TextLabel);
            _sampleBody.FontSize=(int)font;
            _sampleBody.ParagraphSpacing=spacing;
            _sampleBody.PixelWidth=pixelWidth;
            _sampleBody.MaxChars=Math.Max(1,pixelWidth/(int)font);
            _sampleBody.Position=new Vector2(0,_fullPage?nameBand:0);
            var sampleEnd=_sampleBody.SetText(sample).EndPosition+_sampleBody.Position;
            _marker.Texture=adv.WaitSprite.SpriteFrames.GetFrameTexture("page1",0);
            _marker.Size=Vector2.One*font;
            _marker.Position=new Vector2(Math.Min(sampleEnd.X,width-font),sampleEnd.Y);
            _marker.Modulate=Colors.White;
            _marker.Visible=_marker.Position.Y+font<=clipHeight;
            _sampleName.CopyPresentationStyle(adv.NameLabel);
            _sampleName.FontSize=(int)(_fullPage?font*.85f:font);
            _sampleName.Position=new Vector2(_clip.Position.X,_fullPage?8:4);
            _sampleName.Modulate=_fullPage?BookSpeakerTint:Colors.White;
            _sampleName.SetText(english?"Haruki":"春希");
            LayoutFrame(portrait,font,Math.Min(clipHeight,Math.Max(font*3,_sampleBody.TextBounds.End.Y)));
            return;
        }
        _liveLayoutMode=layoutMode;
        string passage=adv.TextLabel.Text;
        var latestEntry=_engine.Backlogs.Count>0?_engine.Backlogs[^1]:null;
        // NameLabel can be cleared or primed for the next line while the
        // previous passage is still visible. Keep that passage's speaker.
        string bookName=latestEntry!=null && latestEntry.Text==passage
            ? latestEntry.Name??"" : adv.NameLabel.Text??"";
        int segment=adv.TextLabel.PresentationSegment;
        // At a wait the VM can already point at its next segment, with zero
        // progress. Measure the segment still on screen until reading resumes.
        if(_book && adv.State==Wa2AdvMain.AdvState.WAIT_CLICK && adv.TextLabel.PresentationProgress==0)
            segment=Math.Max(0,segment-1);
        int firstSegment=_book && _bookPageStart==latestEntry?Math.Min(_bookStartSegment,segment):0;
        // Measure inside the reserved gutters. The scrollbar and glyph
        // reveal never change the passage width.
        _measure.ReflowPageProse=_body.ReflowPageProse=_fullPage;
        var completed=MeasurePassage(_measure,adv.TextLabel,(int)font,spacing,pixelWidth,segment,firstSegment,_book);
        _clip.Size=new Vector2(width,clipHeight);
        bool newPassage=_passage!=passage || _passageSegment!=segment;
        bool bookChanged=_book && (_historyAnchor!=latestEntry || _historyCount!=_engine.Backlogs.Count);
        if(modeChanged || _book && _bookPageStart!=null && !_engine.Backlogs.Contains(_bookPageStart))
        {
            _bookLocation="";
            _bookFadedBetweenLocations=_bookNewScene=false;
        }
        if(_book)TrackBookLocation(_engine.BgTexture.GetCurTexture()?.ResourceName);
        bool scenePage=bookChanged && latestEntry!=null && _bookNewScene;
        bool passageChanged=newPassage || bookChanged;
        bool textReflow=_body.FontSize!=(int)font || _body.ParagraphSpacing!=spacing || _body.PixelWidth!=pixelWidth;
        bool layoutChanged=textReflow || previousClipSize!=_clip.Size || previousBounds!=new Rect2(Position,Size);
        bool bottomOnly=layoutChanged && !textReflow && !passageChanged && !modeChanged &&
            previousBounds.Position==Position && previousClipSize.X==_clip.Size.X;
        (Wa2Label Label, Wa2Label.ScrollAnchor Text)? readingAnchor=null;
        if(!passageChanged && !modeChanged && layoutChanged)
        {
            if(_layoutAnchor.HasValue && _layoutAnchorValue==_bar.Value)readingAnchor=_layoutAnchor;
            else if(_bar.Value>0)readingAnchor=CaptureReadingAnchor();
        }
        _body.FontSize=_name.FontSize=(int)font;
        _body.ParagraphSpacing=spacing;
        _body.PixelWidth=pixelWidth;
        _body.MaxChars=Math.Max(1,_body.PixelWidth/_body.FontSize);
        _body.Modulate=_engine.NovelMode?adv.TextLabel.Modulate:Colors.White;
        // An authored wait can advance to another segment of the same text
        // buffer. That new segment must not inherit the old scroll offset.
        bool turnedWithinPassage=_bar.Value>1;
        if(passageChanged || modeChanged)
        {
            if(modeChanged || _touchGesture!=TouchGesture.Held)CancelPointers();
            _passage=passage;_passageSegment=segment;_bar.Value=0;_autoFollowing=false;
        }
        if(passageChanged || modeChanged)_layoutAnchor=null;
        if(_book)
        {
            if(modeChanged || scenePage || _bookPageStart==null || !_engine.Backlogs.Contains(_bookPageStart))
            {
                _bookPageStart=latestEntry;
                _bookStartSegment=0;
                _bookNewScene=false;
            }
            if(passageChanged || modeChanged || layoutChanged || _bookSpeaker.Text!=bookName)
            {
                _bodyTop=LayoutHistory(bookName);
                completed=MeasurePassage(_measure,adv.TextLabel,(int)font,spacing,pixelWidth,segment,firstSegment,true);
                bool needsPage=_bodyTop+completed.TextBounds.End.Y+2>_clip.Size.Y;
                if((needsPage && !bottomOnly && (HistoryParagraphs>0 || segment>firstSegment)) ||
                    (passageChanged && turnedWithinPassage))
                {
                    _bookPageStart=latestEntry;
                    _bookStartSegment=segment;
                    firstSegment=segment;
                    _bodyTop=LayoutHistory(bookName);
                    completed=MeasurePassage(_measure,adv.TextLabel,(int)font,spacing,pixelWidth,segment,firstSegment,true);
                    _bar.Value=0;
                    if(!modeChanged && passageChanged && ui.MobileMotionEnabled && !_engine.Skipping)
                    {
                        _pageFade?.Kill();
                        _clip.Modulate=new Color(1,1,1,.3f);
                        _pageFade=CreateTween();
                        _pageFade.TweenProperty(_clip,"modulate:a",1,.15*ui.MobileMotionScale);
                    }
                }
            }
        }
        else if(modeChanged)
        {
            _bookPageStart=null;
            _bookStartSegment=0;
            _pageFade?.Kill();_clip.Modulate=Colors.White;
            _bodyTop=LayoutHistory();
        }
        _body.FirstPresentationSegment=_book?firstSegment:0;
        var result=_body.MirrorPresentation(adv.TextLabel);
        // Give ordinary passages the same window geometry. Long passages
        // can still expand to cover their text without moving its baseline.
        float glyphHeightForFrame=font+(adv.TextLabel.EnglishLayout?4:0);
        float fixedHeight=Math.Min(_clip.Size.Y,glyphHeightForFrame+2*(font+spacing));
        float inkHeight=Math.Min(_clip.Size.Y,Math.Max(fixedHeight,completed.TextBounds.End.Y));
        LayoutFrame(portrait,font,inkHeight);
        // Measure the whole speaker caption first. A wrapped name would paint
        // its second line over the passage. Keep the original reading baseline
        // and scale unusually long names as a unit within the reserved band.
        _name.MaxChars=Math.Max(1,(adv.NameLabel.Text?.Length ?? 0)+1);
        _name.PixelWidth=_name.MaxChars*_name.FontSize;
        _name.MirrorPresentation(adv.NameLabel);
        float nameWidth=Math.Max(1,Size.X-_clip.Position.X-12);
        float nameScale=Math.Min(1,Math.Min(nameWidth/Math.Max(1,_name.TextBounds.End.X),
            nameBand/Math.Max(1,_name.TextBounds.End.Y)));
        _name.Scale=Vector2.One*nameScale;
        if(_speaker!=adv.NameLabel.Text)
        {
            _speaker=adv.NameLabel.Text;_speakerTween?.Kill();_name.Position=new Vector2(_clip.Position.X,4);_name.Modulate=Colors.White;
            if(!string.IsNullOrEmpty(_speaker) && _engine.UiMgr.MobileMotionEnabled && !_engine.Skipping)
            {
                _name.Position+=new Vector2(-12,0);_name.Modulate=new Color(1,1,1,0);
                _speakerTween=CreateTween().SetParallel();_speakerTween.TweenProperty(_name,"position:x",_clip.Position.X,.18*_engine.UiMgr.MobileMotionScale);
                _speakerTween.TweenProperty(_name,"modulate:a",1,.18*_engine.UiMgr.MobileMotionScale);
            }
        }
        else if(_speakerTween==null || !_speakerTween.IsRunning())_name.Position=new Vector2(_clip.Position.X,4);
        // Set extent before page: Godot clamps Page to the current MaxValue.
        // Reversing these produces a spurious scrollbar on the first frame.
        _bar.MaxValue=Math.Max(_clip.Size.Y,_bodyTop+(_book?completed:_body).TextBounds.End.Y+2);
        _bar.Page=_clip.Size.Y;
        if(readingAnchor is { } anchor && anchor.Text.Glyph>=0)
        {
            float topOfLabel=anchor.Label==_body?_bodyTop:anchor.Label.Position.Y;
            _bar.Value=Math.Clamp(topOfLabel+anchor.Label.ResolveScrollAnchor(anchor.Text),0,Overflow);
            // Successive reflows keep the original glyph and within-line
            // displacement, including a temporary clamped scroll position.
            _layoutAnchor=anchor;
            _layoutAnchorValue=_bar.Value;
        }
        if(layoutChanged)
        {
            // A held skip can reveal the next passage with a different text
            // width. The actual hit area must still own the same touch.
            if(_touchGesture!=TouchGesture.Held || _touchOrigin!=GetGlobalRect())CancelPointers();
            if(_autoFollowing)
            {
                _autoScrollStart=_bar.Value;
                _autoProgressStart=_engine.AutoTimer.GetProgress();
            }
        }
        _historyAnchor=latestEntry;
        _historyCount=_engine.Backlogs.Count;
        if(interactive)FollowAutoReading();
        _track.Visible=interactive && !_book && Overflow>1;
        float trackWidth=Math.Min(TrackWidth,rightInset);
        var trackColumn=new Wa2MenuColumn(_clip.Position.X,_clip.Size.X,trackWidth);
        trackColumn.PlaceTrack(_track,_clip.Position.Y,_clip.Size.Y);
        _marker.Texture=adv.WaitSprite.SpriteFrames.GetFrameTexture(adv.WaitSprite.Animation,adv.WaitSprite.Frame);
        _marker.Size=Vector2.One*font;_marker.Modulate=adv.WaitSprite.Modulate*(_engine.NovelMode?adv.TextLabel.Modulate:Colors.White);
        _marker.Visible=adv.WaitSprite.Visible && adv.State==Wa2AdvMain.AdvState.WAIT_CLICK;
        _markerEnd=new Vector2(Math.Min(result.EndPosition.X,_clip.Size.X-font),result.EndPosition.Y+_bodyTop);
        ApplyScroll();
    }
    private Wa2Label MeasurePassage(Wa2Label measure,Wa2Label source,int font,int spacing,int width,int segment,
        int firstSegment=0,bool includeShortContinuation=false)
    {
        measure.CopyPresentationStyle(source);
        measure.Segment=segment;
        measure.FirstPresentationSegment=firstSegment;
        measure.FirstLineIndent=_book?_body.FirstLineIndent:0;
        measure.FontSize=font;
        measure.ParagraphSpacing=spacing;
        measure.PixelWidth=width;
        measure.MaxChars=Math.Max(1,width/font);
        var completed=measure.SetText(source.Text,-1);
        if(includeShortContinuation && _engine.AdvMain.ContinuesDesktopWrap(completed))
        {
            // Reserve the continuation before counting page rows so an
            // automatic reveal does not push its last words onto a new page.
            measure.Segment=segment+1;
            measure.SetText(source.Text,-1);
        }
        return measure;
    }
    private bool ContinuationFitsPage(int segment,string adjacent)
    {
        var source=_engine.AdvMain.TextLabel;
        if(!_book || _clip.Size.Y<=0 || _passage!=source.Text || _bookNewScene || _bar.Value>1)return false;

        int first=_bookPageStart==_historyAnchor?_bookStartSegment:0;
        var measure=MeasurePassage(_measure,source,_body.FontSize,_body.ParagraphSpacing,_body.PixelWidth,
            segment,first);
        if(adjacent==null)return _bodyTop+measure.TextBounds.End.Y+2<=_clip.Size.Y;
        if(!measure.TryGetReadingContinuation(out var end))return false;

        // Match LayoutHistory's end-of-line placement before the VM advances.
        // If a continuation requires a turn, the current page stays readable
        // until the player taps. This does not add a command or a script wait.
        measure.FirstPresentationSegment=measure.Segment=0;
        measure.FirstLineIndent=(int)end.X;
        measure.SetText(adjacent,-1);
        return _bodyTop+end.Y+measure.TextBounds.End.Y+2<=_clip.Size.Y;
    }
    private (Wa2Label Label, Wa2Label.ScrollAnchor Text) CaptureReadingAnchor()
    {
        float top=(float)_bar.Value;
        if(_book)
        {
            for(int index=0;index<HistoryParagraphs;index++)
            {
                var label=_paragraphs[index].text;
                if(!label.Visible)continue;
                float localTop=top-label.Position.Y;
                if(localTop<label.TextBounds.End.Y)return (label,label.CaptureScrollAnchor(localTop));
            }
        }
        return (_body,_body.CaptureScrollAnchor(top-_bodyTop));
    }
    private void ConfigurePortraitMaterial(ShaderMaterial material,float height,float center)
    {
        material.SetShaderParameter("height_ratio",height/(Size.X/6));
        material.SetShaderParameter("frame_height",height);
        material.SetShaderParameter("frame_top",center-height/2);
        material.SetShaderParameter("region_height",Size.Y);
    }
    private float LayoutHistory(string currentName="")
    {
        int first=_book && _bookPageStart!=null?_engine.Backlogs.IndexOf(_bookPageStart):-1;
        HistoryParagraphs=first>=0?Math.Max(0,_engine.Backlogs.Count-1-first):0;
        while(_paragraphs.Count<HistoryParagraphs)
        {
            var name=new Wa2Label();var text=new Wa2Label {MaxLines=1000};
            _history.AddChild(name);_history.AddChild(text);_paragraphs.Add((name,text));
        }
        float y=0;
        Vector2? continuation=null;
        string previousSpeaker="";
        var adv=_engine.AdvMain;
        BookPrefix=HistoryParagraphs>0
            ? Wa2PhoneUi.BuildReadingPrefix(_engine.Backlogs,first,_bookStartSegment)
            : "";
        void Style(Wa2Label label,Wa2Label source,int fontSize)
        {
            label.CopyPresentationStyle(source);
            label.FontSize=fontSize;
            label.PixelWidth=_body.PixelWidth;
            label.MaxChars=Math.Max(1,label.PixelWidth/fontSize);
            label.ParagraphSpacing=_body.ParagraphSpacing;
        }
        void PlaceSpeaker(Wa2Label label,string text)
        {
            Style(label,adv.NameLabel,Math.Max(13,Mathf.RoundToInt(_body.FontSize*.82f)));
            label.Modulate=BookSpeakerTint;
            label.Segment=0;
            label.SetText(text??"");
            label.Visible=Wa2PhoneUi.StartsBookSpeakerRun(label.VisiblePlainText,ref previousSpeaker);
            label.Position=new Vector2(0,y);
            if(label.Visible)y+=label.TextBounds.End.Y+3;
        }
        for(int n=0;n<_paragraphs.Count;n++)
        {
            var row=_paragraphs[n];
            if(n>=HistoryParagraphs)
            {
                row.name.Hide();row.text.Hide();
                continue;
            }

            var entry=_engine.Backlogs[first+n];
            Style(row.text,adv.TextLabel,_body.FontSize);
            row.text.ReflowPageProse=true;
            row.text.FirstLineIndent=(int)(continuation?.X??0);
            row.text.Segment=entry.Segment;
            row.text.FirstPresentationSegment=n==0?_bookStartSegment:0;
            row.text.SetText(entry.Text??"");
            row.text.Visible=row.text.VisiblePlainText.Length>0;
            if(!row.text.Visible)
            {
                row.name.Hide();
                continue;
            }

            PlaceSpeaker(row.name,entry.Name);
            if(continuation.HasValue)y=continuation.Value.Y;
            row.text.Position=new Vector2(0,y);
            continuation=entry.JoinsNextInBook && row.text.TryGetReadingContinuation(out var end)
                ? new Vector2(end.X,y+end.Y) : null;
            y+=row.text.TextBounds.End.Y+Math.Max(5,_body.ParagraphSpacing);
        }
        _body.FirstLineIndent=(int)(continuation?.X??0);
        if(continuation.HasValue)y=continuation.Value.Y;
        if(_book)PlaceSpeaker(_bookSpeaker,currentName);
        return y;
    }

    private void TrackBookLocation(string texture)
    {
        // Time-of-day variants, illustration inserts and changes in cast
        // stay on the same page. A fade through a plain scene followed by
        // a different location starts a new page at the next spoken line.
        if(texture?.Length!=11 || texture[0] is not ('b' or 'B'))return;
        string location=texture.Substring(1,4);
        if(location=="0000")
        {
            _bookFadedBetweenLocations|=_bookLocation.Length>0;
            return;
        }
        if(_bookFadedBetweenLocations && _bookLocation!=location)_bookNewScene=true;
        _bookFadedBetweenLocations=false;
        _bookLocation=location;
    }
    private void ApplyScroll()
    {
        _body.Position=new Vector2(0,_bodyTop-(float)_bar.Value);
        _history.Position=new Vector2(0,-(float)_bar.Value);
        // Marker shares the same scrolling coordinates as its completed line.
        _marker.Position=_markerEnd-new Vector2(0,(float)_bar.Value);
    }
    public bool PageForward()
    {
        // Leave the first tap during reveal to the engine. The revealed ink
        // may already overflow, even though the passage has more to show.
        if(!OwnsReaderInput() || _engine.AdvMain.State!=Wa2AdvMain.AdvState.WAIT_CLICK ||
            _bar.Value>=Overflow-1)return false;
        StopAutoForReading();
        double current=_bar.Value;
        // A long single passage gets additional forward-only pages.
        current=Math.Floor(current/ReadingLinePitch)*ReadingLinePitch;
        double next=Math.Max(_bar.Value+1,current+ReadingPageStep);
        _bar.Value=Math.Min(Overflow,next);
        return true;
    }
    private double ReadingLinePitch=>Math.Max(1,_body.FontSize+_body.ParagraphSpacing);
    private double ReadingPageStep=>Math.Max(ReadingLinePitch,Math.Floor(_clip.Size.Y*.8/ReadingLinePitch)*ReadingLinePitch);
    private void StopAutoForReading()
    {
        _track.FlashScrollIndicator();
        // A reader adjusting the scroll must not be raced by automatic paging
        // or the engine's next-line timer. The Auto button can resume it.
        if(_engine.AutoMode)_engine.StopAutoMode();
        _layoutAnchor=null;
        _autoFollowing=false;
    }
    private void FollowAutoReading()
    {
        if(!_engine.AutoMode || !_engine.AutoTimer.IsActive() || _engine.AdvMain.State!=Wa2AdvMain.AdvState.WAIT_CLICK)
        {_autoFollowing=false;return;}
        if(!_autoFollowing){_autoFollowing=true;_autoScrollStart=_bar.Value;_autoProgressStart=0;}
        double distance=Overflow-_autoScrollStart;
        if(distance<=1)return;
        // Reflow may create more phone lines than the original scene. Show
        // each screenful during its existing voice-aware wait, retaining a
        // line of context. Never advance the VM or change its timer here.
        double step=ReadingPageStep;
        int pages=1+(int)Math.Ceiling(distance/step);
        double progress=(_engine.AutoTimer.GetProgress()-_autoProgressStart)/Math.Max(.001,1-_autoProgressStart);
        int page=Math.Min(pages-1,(int)(Math.Clamp(progress,0,1)*pages));
        _bar.Value=Math.Min(Overflow,_autoScrollStart+page*step);
    }
    private void Tap(){if(_engine.SkipMode || _engine.Skipping || !PageForward())_advance();}
    private bool OwnsReaderInput() =>
        IsVisibleInTree() && _engine.State==Wa2EngineMain.GameState.GAME && !_engine.IsMovieActive && !_engine.DemoMode &&
        !_engine.UiMgr.Transition.Busy && !_engine.AdvMain.SelectMessageContainer.Visible &&
        _engine.UiMgr.UiQueue.TryPeek(out var top) && top==_engine.AdvMain;

    private void CancelPointers()
    {
        StopMomentum();
        if (_touchGesture != TouchGesture.None) StopHeldAction();
        _touchGesture=TouchGesture.None;
        _mousePressed=false;
        _track?.ReleaseGrip();
    }

    private void StopMomentum()
    {
        _momentum.Stop();
        SetProcess(false);
    }

    public override void _Process(double delta)
    {
        if(!OwnsReaderInput() || _book || Wa2ControllerSettings.ActiveDevice.HasValue ||
            !_momentum.Owns(_bar) || !_momentum.Advance(_bar))StopMomentum();
    }

    private void StartHeldAction()
    {
        if (_touchGesture != TouchGesture.Pending || !OwnsReaderInput() || GetGlobalRect() != _touchOrigin) return;
        // A deliberate hold on unread text is consumed even when read-only
        // policy prevents skipping. Its release must not count as a tap.
        _touchGesture = TouchGesture.Held;
        _startHoldAction(this);
    }

    private void StopHeldAction()
    {
        _holdTimer?.Stop();
        if (_touchGesture == TouchGesture.Held && IsInstanceValid(_engine)) _engine.EndPhoneHoldSkip(this);
    }

    public override void _Notification(int what)
    {
        if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused)
            CancelPointers();
    }

    private void CompleteTouch(InputEventScreenTouch touch, Vector2 offset)
    {
        TouchGesture gesture=_touchGesture;
        StopHeldAction();
        _touchGesture=TouchGesture.None;
        if(touch.Canceled)return;
        if(gesture==TouchGesture.Scroll && !_book && _momentum.Release(_bar))SetProcess(true);
        if(gesture==TouchGesture.Pending && offset.Length()<8)
        {
            if(!_outsidePress || TapAnywhere && Time.GetTicksMsec()-_outsidePressTime<OutsideTapLimitMs)Tap();
            return;
        }
        if(gesture!=TouchGesture.Horizontal || Math.Abs(offset.X)<40 || Math.Abs(offset.X)<Math.Abs(offset.Y)*1.5f)return;
        int direction=(int)(offset.X<0?Wa2SwipeDirection.Left:Wa2SwipeDirection.Right);
        bool next=_engine.Prefs.GetConfig("reader_next_swipe")==direction;
        bool backlog=_engine.Prefs.GetConfig("reader_backlog_swipe")==direction;
        // Older or manually edited settings can bypass the editor. An
        // ambiguous binding must not advance a passage or open an overlay.
        if(next==backlog)return;
        if(next)Tap();else _openBacklog();
    }

    public override void _Input(InputEvent input)
    {
        Vector2? pointer=input switch
        {
            InputEventScreenTouch {Pressed:true} finger=>finger.Position,
            InputEventMouseButton {Pressed:true,ButtonIndex:MouseButton.Left} mouse=>mouse.Position,
            _=>null
        };
        if(pointer is { } point ? !_HasPoint(GetGlobalTransformWithCanvas().AffineInverse()*point) :
            Wa2ScrollMomentum.Interrupts(input))Wa2ScrollMomentum.Interrupt(_bar);
        if(_touchGesture==TouchGesture.None || input is not (InputEventScreenTouch or InputEventScreenDrag))return;
        if(!OwnsReaderInput() || GetGlobalRect()!=_touchOrigin)
        {
            CancelPointers();
            return;
        }

        // After a press in the reader, route subsequent events to the same
        // gesture even if the finger leaves the reader before release.
        GetViewport().SetInputAsHandled();
        _lastTouch=Time.GetTicksMsec();
        var toLocal=GetGlobalTransformWithCanvas().AffineInverse();
        if(input is InputEventScreenTouch touch)
        {
            if(touch.Index!=0 || touch.Pressed)
            {
                StopHeldAction();
                _touchGesture=TouchGesture.Canceled;
            }
            else
                CompleteTouch(touch,toLocal*touch.Position-_down);
        }
        else if(input is InputEventScreenDrag drag)
        {
            if(drag.Index!=0)
            {
                StopHeldAction();
                _touchGesture=TouchGesture.Canceled;
                return;
            }
            Vector2 offset=toLocal*drag.Position-_down;
            if(_outsidePress && offset.Length()>=8)
            {
                _touchGesture=TouchGesture.Canceled;
                return;
            }
            if(_touchGesture==TouchGesture.Held && offset.Length()>=8)
            {
                StopHeldAction();
                _touchGesture=TouchGesture.Canceled;
            }
            if(_touchGesture==TouchGesture.Pending && offset.Length()>=8)
            {
                _holdTimer.Stop();
                // Lock the axis to the first decisive move. A vertical
                // scroll must never become Next by turning sideways later.
                if(Math.Abs(offset.X)>=Math.Abs(offset.Y)*1.5f)_touchGesture=TouchGesture.Horizontal;
                else _touchGesture=TouchGesture.Scroll;
            }
            if(_touchGesture==TouchGesture.Scroll && !_book)
            {
                StopAutoForReading();
                float amount=-toLocal.BasisXform(drag.Relative).Y;
                _bar.Value+=amount;
                _momentum.Sample(amount);
            }
        }
    }

    public override void _GuiInput(InputEvent input)
    {
        if(!OwnsReaderInput()){CancelPointers();return;}
        if(input is InputEventScreenTouch touch)
        {
            _lastTouch=Time.GetTicksMsec();
            _mousePressed=false;
            if(touch is {Index:0,Pressed:true,Canceled:false})
            {
                bool interrupting=Wa2ScrollMomentum.Interrupt(_bar) | Wa2ScrollEdges.Interrupt(_bar);
                StopMomentum();
                _momentum.Begin();
                _down=touch.Position;
                _outsidePress=!new Rect2(Vector2.Zero,Size).HasPoint(_down);
                _outsidePressTime=Time.GetTicksMsec();
                _touchOrigin=GetGlobalRect();
                _touchGesture=interrupting?TouchGesture.Scroll:TouchGesture.Pending;
                if(!interrupting && !_outsidePress && !_engine.Prefs.Placement.Editing)_holdTimer.Start();
            }
            AcceptEvent();
        }
        else if(input is InputEventMouseButton mouse)
        {
            if(mouse.ButtonIndex==MouseButton.Left && Time.GetTicksMsec()>_lastTouch+500)
            {
                if(mouse.Pressed)
                {
                    _down=mouse.Position;_mousePressed=true;
                    _mouseDragged=Wa2ScrollMomentum.Interrupt(_bar) | Wa2ScrollEdges.Interrupt(_bar);
                    _outsidePress=!new Rect2(Vector2.Zero,Size).HasPoint(_down);
                    _outsidePressTime=Time.GetTicksMsec();
                }
                else
                {
                    bool tap=_mousePressed && !_mouseDragged && mouse.Position.DistanceTo(_down)<8;
                    _mousePressed=false;
                    if(tap && (!_outsidePress || TapAnywhere && Time.GetTicksMsec()-_outsidePressTime<OutsideTapLimitMs))Tap();
                }
            }
            if(!_book && mouse.Pressed && mouse.ButtonIndex is MouseButton.WheelDown or MouseButton.WheelUp){StopAutoForReading();_bar.Value+=mouse.ButtonIndex==MouseButton.WheelDown?48:-48;}
            AcceptEvent();
        }
        else if(input is InputEventMouseMotion motion && _mousePressed && Time.GetTicksMsec()>_lastTouch+500)
        {
            // Track the whole drag, not only where it ends: moving away and
            // returning to the press point must never turn a scroll into Next.
            if(motion.Position.DistanceTo(_down)>8)_mouseDragged=true;
            if(_mouseDragged && !_book && !_outsidePress){StopAutoForReading();_bar.Value-=motion.Relative.Y;}
            AcceptEvent();
        }
    }
}
