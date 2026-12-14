// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class NovelBackLogMenu
{
    private Control _pageClip;
    private VScrollBar _contentBar;
    private Wa2MobileBacklogTrack _contentTrack;
    private Wa2MobileTouchList _pageInput;
    private Wa2Label _pageCaption;
    private Wa2Button _previous,_next,_pageReplay;
    private Vector2 _mobileSize;
    private Rect2 _mobileSafe;
    private int _mobileFont, _mobileSpacing;
    private float? _keyboardTop;
    private float _pageAvailableHeight;
    private Wa2HistorySearchBar _search;
    private bool _filtering;
    private int _unfilteredPage;
    private Wa2Label.ScrollAnchor _unfilteredPageScroll;
    private Wa2Label.ScrollAnchor? _layoutAnchor;
    private double _layoutScrollValue;
    private int DisplayedPageCount=>_search?.Matches?.Count??_engine.Backlogs.Count;
    public Wa2Button PreviousPage=>_previous;
    public Wa2Button NextPage=>_next;
    public Rect2 PageReadingRect=>_pageClip.GetGlobalRect();
    public double PageScrollPosition=>_contentBar.Value;
    internal Wa2Button ControllerVoice=>_pageReplay;
    private double _controllerPageRemainder;

    internal void ScrollWithController(double pages)
    {
        _contentTrack.FlashScrollIndicator();
        var previous=_contentBar.Value;
        _contentBar.Value+=pages*_contentBar.Page;
        if(Math.Abs(previous-_contentBar.Value)>.01){_controllerPageRemainder=0;return;}
        if(Math.Sign(_controllerPageRemainder)!=Math.Sign(pages))_controllerPageRemainder=0;
        _controllerPageRemainder+=pages;
        if(Math.Abs(_controllerPageRemainder)<.45)return;
        StepControllerPage(Math.Sign(pages));
    }

    internal void StepControllerPage(int direction)
    {
        _controllerPageRemainder=0;
        var page=ScrollBar.Value;
        ScrollBar.Value+=direction;
        if(direction<0 && page!=ScrollBar.Value)_contentBar.Value=_contentBar.MaxValue-_contentBar.Page;
    }

    internal bool StepControllerVoice(int direction,bool includeCurrent)
    {
        _controllerPageRemainder=0;
        for(int page=(int)ScrollBar.Value+(includeCurrent?0:direction);page>=0 && page<DisplayedPageCount;page+=direction)
        {
            if(!_engine.UiMgr.BackLogMenu.CanReplay(EntryAt(page)?.VoiceInfos))continue;
            ScrollBar.Value=page;
            return _pageReplay.IsVisibleInTree() && !_pageReplay.Disabled;
        }
        return false;
    }
    public override void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        int font=_engine.UiMgr.MobileReaderFontSize, spacing=_engine.UiMgr.MobileHistoryLineSpacing;
        float? keyboardTop=_engine.UiMgr.MobileKeyboardTop;
        if(_pageClip!=null && viewport==_mobileSize && safe==_mobileSafe && FooterMatchesInput &&
            _mobileFont==font && _mobileSpacing==spacing && _keyboardTop==keyboardTop)return;
        var survivingPage=_contentBar==null
            ? (Wa2Label.ScrollAnchor?)null:CapturePageScroll();
        _mobileSize=viewport;_mobileSafe=safe;
        _mobileFont=font;_mobileSpacing=spacing;
        _keyboardTop=keyboardTop;
        base.ConfigureMobileViewport(viewport,safe);
        var backing=GetNode<TextureRect>("NinePatchRect");
        if(_pageClip==null)
        {
            _pageClip=new Control {ClipContents=true,MouseFilter=MouseFilterEnum.Ignore};AddChild(_pageClip);
            TextLabel.Reparent(_pageClip,false);TextLabel.MaxLines=1000;
            _contentBar=new VScrollBar {Visible=false,Step=1};AddChild(_contentBar);
            _contentTrack=new Wa2MobileBacklogTrack {Bar=_contentBar,Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};AddChild(_contentTrack);
            _contentBar.ValueChanged+=_=>{TextLabel.Position=new Vector2(0,-(float)_contentBar.Value);_contentTrack.QueueRedraw();};
            _contentBar.Changed+=_contentTrack.QueueRedraw;
            var atlas=Wa2Resource.GetTgaImage("sys_03020.tga");
            Wa2Button Arrow(int n)
            {
                var normal=new AtlasTexture {Atlas=atlas,Region=new Rect2(0,n*64,48,64)};
                var button=new Wa2Button {TextureNormal=normal,HoverArtwork=normal,
                    TexturePressed=new AtlasTexture {Atlas=atlas,Region=new Rect2(96,n*64,48,64)},
                    IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,
                    Size=new Vector2(44,44),FocusMode=FocusModeEnum.None,ClickStream=Wa2Resource.GetSeStream(9212)};
                AddChild(button);button.Pressed+=()=>{
                    if(!AnimationPlayer.IsPlaying() && _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this)ScrollBar.Value+=n==0?-1:1;
                };return button;
            }
            _previous=Arrow(0);_next=Arrow(1);_pageCaption=new Wa2Label {FontSize=16,MaxChars=20};AddChild(_pageCaption);
            // Use the same touch ownership as the other original menus. A
            // finger that started on the frame must not become a page scroll
            // merely because it moves across the reading column.
            bool Active()=>IsVisibleInTree() && !AnimationPlayer.IsPlaying() && !_engine.UiMgr.Transition.Busy &&
                _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
            var voiceAtlas=Wa2Resource.GetTgaImage("sys_00031.tga");
            AtlasTexture VoiceArt(int y)=>new() {Atlas=voiceAtlas,Region=new Rect2(0,y,28,28)};
            _pageReplay=new Wa2Button {
                Name="ReplayPageVoice", AccessibilityName="Replay voice", Size=new Vector2(44,44),
                IgnoreTextureSize=true, StretchMode=TextureButton.StretchModeEnum.KeepCentered,
                TextureNormal=BackLogItem.CompactVoiceIcon(VoiceArt(28)), TexturePressed=BackLogItem.CompactVoiceIcon(VoiceArt(56)),
                TextureDisabled=BackLogItem.CompactVoiceIcon(VoiceArt(0)),
                ActionMode=BaseButton.ActionModeEnum.Release
            };
            AddChild(_pageReplay);
            _pageReplay.Pressed+=()=>{
                if(Active() && _pageReplay.Visible && !_pageReplay.Disabled)
                    _engine.UiMgr.BackLogMenu.ToggleReplay(EntryAt(ScrollBar.Value)?.VoiceInfos,this,_pageReplay);
            };
            if(Wa2UiInspection.HistorySearchProbe)
            {
                _search=new Wa2HistorySearchBar { Name="HistorySearch" };
                AddChild(_search);
                _search.Initialize(Active);
                _search.Reset(_engine.Backlogs,0,Wa2HistorySearchBar.LiveEntryInProgress(_engine.AdvMain));
                _search.SetInteractive(false);
                _search.FilterChanged+=ApplyHistoryFilter;
            }
            _contentTrack.Active=Active;
            _pageInput=new Wa2MobileTouchList {TouchSurface=_pageClip,
                ScrollRange=_contentBar,
                Buttons=()=>new[]{_previous,_next,_pageReplay},
                Active=Active,ScrollGestureChanged=_contentTrack.SetScrollInteraction,ScrollAttempt=_contentTrack.FlashScrollIndicator};
            AddChild(_pageInput);
            _contentTrack.UserInteraction=_pageInput.StopMomentum;
            ScrollBar.Hide();
        }
        var content=MobileFrame.ContentArea;
        var panel=FitBacklogPanel(viewport,900);
        float left=panel.Position.X,width=panel.Size.X,top=MobileFrame.BodyTop;
        float bottom=panel.End.Y-48;
        _search?.Layout(new Rect2(left+12,top+4,width-24,Wa2HistorySearchBar.Height),keyboardTop.HasValue);
        float readingTop=top+(_search==null?0:Wa2HistorySearchBar.Height)+10;
        float availableBottom=keyboardTop.HasValue?Math.Min(bottom+48,keyboardTop.Value-6):bottom+48;
        bool showPageNavigation=!keyboardTop.HasValue || availableBottom-readingTop>=104;
        float pageBottom=availableBottom-(showPageNavigation?48:0);
        backing.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        backing.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;backing.Position=panel.Position;backing.Size=panel.Size;
        var column=Wa2MenuColumn.Fit(panel,width-62);
        _pageClip.Position=new Vector2(column.Left,readingTop);
        _pageClip.Size=new Vector2(column.Width,Math.Max(0,pageBottom-readingTop-10));
        _pageAvailableHeight=_pageClip.Size.Y;
        column.PlaceTrack(_contentTrack,readingTop,_pageClip.Size.Y);
        TextLabel.FontSize=_mobileFont;
        TextLabel.PixelWidth=Math.Max(1,(int)_pageClip.Size.X);
        TextLabel.MaxChars=Math.Max(1,TextLabel.PixelWidth/_mobileFont);
        _previous.Visible=_next.Visible=_pageCaption.Visible=showPageNavigation;
        var nav=CenterPageControls(content,content.GetCenter().X,pageBottom,width-24);
        _previous.Position=nav.Position;_next.Position=new Vector2(nav.End.X-44,pageBottom);
        RefreshMobilePage(false,EntryAt(ScrollBar.Value));
        if(survivingPage is Wa2Label.ScrollAnchor anchor)RestorePageScroll(anchor);
    }

    private Wa2Label.ScrollAnchor CapturePageScroll() =>
        _layoutAnchor is Wa2Label.ScrollAnchor existing && _layoutScrollValue==_contentBar.Value
            ? existing : TextLabel.CaptureScrollAnchor((float)_contentBar.Value);
    private void RestorePageScroll(Wa2Label.ScrollAnchor anchor)
    {
        _contentBar.Value=TextLabel.ResolveScrollAnchor(anchor);
        _layoutAnchor=anchor;
        _layoutScrollValue=_contentBar.Value;
    }

    private void ApplyHistoryFilter()
    {
        bool hasFilter=_search?.Matches!=null;
        if(hasFilter && !_filtering)
        {
            _unfilteredPage=(int)ScrollBar.Value;
            _unfilteredPageScroll=CapturePageScroll();
        }
        bool restore=_filtering && !hasFilter;
        _filtering=hasFilter;
        ScrollBar.MaxValue=Math.Max(0,DisplayedPageCount-1);
        ScrollBar.Value=restore?_unfilteredPage:ScrollBar.MaxValue;
        OnScrollBarValChanged(ScrollBar.Value);
        if(restore)RestorePageScroll(_unfilteredPageScroll);
    }
    private void RefreshMobilePage(bool reset, BacklogEntry entry)
    {
        if(_pageClip==null)return;
        _contentTrack.ReleaseGrip();
        _previous.CancelHeldPhonePress();
        _next.CancelHeldPhonePress();
        _pageReplay.CancelHeldPhonePress();
        _mobileSpacing=_engine.UiMgr.MobileHistoryLineSpacing;
        TextLabel.ParagraphSpacing=_mobileSpacing;TextLabel.Update(-1);
        // The first view of an authored page ends on a whole glyph row, not
        // a sliver of the next line above the navigation controls.
        float glyphHeight=TextLabel.FontSize+(TextLabel.EnglishLayout?4:0),pitch=TextLabel.FontSize+TextLabel.ParagraphSpacing;
        int lines=Math.Max(1,1+(int)((_pageAvailableHeight-glyphHeight-2)/pitch));
        _pageClip.Size=new Vector2(_pageClip.Size.X,Math.Min(_pageAvailableHeight,glyphHeight+(lines-1)*pitch+2));
        _contentTrack.Size=new Vector2(44,_pageClip.Size.Y);_contentTrack.QueueRedraw();
        _contentBar.MaxValue=Math.Max(_pageClip.Size.Y,TextLabel.TextBounds.End.Y+2);_contentBar.Page=_pageClip.Size.Y;
        if(reset){_layoutAnchor=null;_contentBar.Value=0;}
        TextLabel.Position=new Vector2(0,-(float)_contentBar.Value);
        _contentTrack.Visible=(!_keyboardTop.HasValue || _pageClip.Size.Y>=96) && _contentBar.MaxValue>_contentBar.Page+1;
        int pages=DisplayedPageCount;
        _previous.Disabled=pages==0 || ScrollBar.Value<=0;
        _next.Disabled=pages==0 || ScrollBar.Value>=pages-1;
        _previous.Modulate=new Color(1,1,1,_previous.Disabled ? .55f : 1);
        _next.Modulate=new Color(1,1,1,_next.Disabled ? .55f : 1);
        _pageCaption.SetText($"{(pages==0?0:(int)ScrollBar.Value+1)} / {pages}");
        _pageReplay.Visible=_previous.Visible && entry?.VoiceInfos?.Count>0;
        _pageReplay.Disabled=!_engine.UiMgr.BackLogMenu.CanReplay(entry?.VoiceInfos);
        float captionWidth=_pageCaption.TextBounds.Size.X;
        float navigationCenter=(_previous.Position.X+_next.Position.X+_next.Size.X)/2;
        float captionLeft=navigationCenter-(captionWidth+(_pageReplay.Visible?_pageReplay.Size.X+8:0))/2;
        _pageCaption.Position=new Vector2(captionLeft-_pageCaption.TextBounds.Position.X,_previous.Position.Y+12);
        _pageReplay.Position=new Vector2(captionLeft+captionWidth+8,_previous.Position.Y);
        _pageInput.ResetForReplacedContent();
    }
}
