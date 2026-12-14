// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

// Presentation of SubtitleMgr's current cue only. The audio clock, seek/pause
// behavior and story cutoff remain owned by the existing subtitle provider.
public partial class Wa2MobileCaption : Control
{
    private Wa2EngineMain _engine;
    private ColorRect _shade;
    private Wa2Label _text;
    private (string Cue, int Width, int Height) _layoutKey;
    private string _fittedCue;
    private int _fittedSize;
    public Wa2Label Text => _text;
    public Rect2 CaptionRect => GetGlobalRect();
    public bool OccupiesChoiceBand { get; private set; }

    public void Initialize(Wa2EngineMain engine)
    {
        _engine=engine;TopLevel=true;MouseFilter=MouseFilterEnum.Ignore;ClipContents=true;
        _shade=new ColorRect {Color=new Color(0,0,0,.65f),MouseFilter=MouseFilterEnum.Ignore};AddChild(_shade);
        _text=new Wa2Label {PlainText=true,MaxLines=1000};AddChild(_text);
    }

    internal static Rect2 ChoiceBand(Vector2 viewport,Rect2 safe,Rect2 art,float dockTop)
    {
        var display=safe.Intersection(art);
        if(!display.HasArea())return default;
        bool portrait=viewport.Y>viewport.X;
        float top=(portrait?safe.Position.Y:display.Position.Y)+8;
        float room=Math.Min(dockTop,portrait?safe.End.Y:display.End.Y)-top;
        // A narrow subtitle band still leaves a touch-sized row and padding
        // for the choice list, which scrolls when the whole prompt won't fit.
        float height=Math.Min(96,Math.Min(Mathf.Floor(room*.29f),room-64));
        return height>=35 ? new Rect2(display.Position.X,top,display.Size.X,height) : default;
    }

    public void Configure(Rect2 safe,Rect2 art,float dockTop,Wa2MobileReader reader,
        bool fullPage,bool hidden=false,Rect2? choiceBand=null)
    {
        OccupiesChoiceBand=false;
        string caption=_engine.SubtitleMgr.TextLabel.Text??"";
        bool menu=_engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()!=_engine.AdvMain;
        Visible=!hidden && !menu && !_engine.UiMgr.Transition.Busy &&
            _engine.State==Wa2EngineMain.GameState.GAME && !string.IsNullOrWhiteSpace(caption);
        if(!Visible)return;
        var column=safe.Intersection(art);
        float topLimit=safe.Position.Y+8;
        // Full-page text reserves this band even while no cue is active.
        // A background voice may change captions several times on one page.
        float pageTop=reader?.Visible==true?reader.InputRect.Position.Y:safe.Position.Y+Wa2MobileReader.FullPageCaptionClearance;
        float bottom=Math.Min(fullPage ? pageTop-8 : art.End.Y-12,safe.End.Y-12);
        if(reader?.Visible==true && !fullPage)bottom=Math.Min(bottom,reader.InputRect.Position.Y-8);
        if(choiceBand is Rect2 band)
        {
            column=band;
            topLimit=band.Position.Y;
            bottom=band.End.Y;
        }
        int width=(int)Math.Floor(Math.Min(900,column.Size.X-32));
        int inkHeight=(int)Math.Floor(bottom-topLimit)-16;
        if(width<48 || inkHeight<19){Hide();return;}
        // Use the imported dialogue atlas, including the active English font,
        // without parsing subtitle punctuation as VM formatting commands.
        _text.CopyPresentationStyle(_engine.AdvMain.TextLabel);
        var key=(caption,width-24,inkHeight);
        if(_layoutKey!=key)
        {
            _layoutKey=key;
            FitCue(caption,width-24,inkHeight);
        }
        LayoutCue(_fittedCue,_fittedSize,width-24);
        float height=_text.TextBounds.Size.Y+16;
        Size=new Vector2(Math.Min(width,_text.TextBounds.Size.X+24),height);
        float center=column.GetCenter().X;
        Position=new Vector2(center-Size.X/2,fullPage?topLimit:bottom-height);
        _shade.Size=Size;
        _text.Position=new Vector2((Size.X-_text.TextBounds.Size.X)/2,8)-_text.TextBounds.Position;
        OccupiesChoiceBand=choiceBand.HasValue;
    }

    private void LayoutCue(string cue,int size,int width)
    {
        _text.FontSize=size;_text.ParagraphSpacing=5;
        _text.PixelWidth=width;_text.MaxChars=Math.Max(1,width/size);
        _text.SetText(cue);
    }

    private void FitCue(string cue,int width,int height)
    {
        _fittedCue=cue;_fittedSize=17;
        LayoutCue(cue,_fittedSize,width);
        if(_text.TextBounds.Size.Y<=height)return;
        _fittedSize=15;
        LayoutCue(cue,_fittedSize,width);
        if(_text.TextBounds.Size.Y<=height)return;

        // Simultaneous tracks or long external cues may exceed the space at
        // the smallest readable size. Keep complete rows and signal overflow.
        _fittedCue="…";
        int low=1,high=cue.Length-1;
        while(low<=high)
        {
            int middle=low+(high-low)/2;
            int end=char.IsHighSurrogate(cue[middle-1])?middle-1:middle;
            string candidate=cue[..end].TrimEnd()+"…";
            LayoutCue(candidate,_fittedSize,width);
            if(_text.TextBounds.Size.Y<=height)
            {
                _fittedCue=candidate;
                low=middle+1;
            }
            else high=middle-1;
        }
    }
}
