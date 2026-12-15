// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using System.Text;

// Original quick-data plate with a validated preview, not a second save format.
public partial class Wa2QuickSaveCard : Wa2Button
{
    // Trim of the occupied 312 × 48 plate cell in sys_00011. The shadow is
    // outside this contour. Start on the straight top edge for a clean join.
    private static readonly Vector2[] PlateTrim=[
        new(156,2.2f),new(308.5f,2.2f),new(311.6f,5.2f),new(311.6f,40.3f),
        new(304,47),new(6.2f,47),new(3,43.8f),new(3,10.4f),new(11.2f,2.2f),new(156,2.2f)
    ];
    private TextureRect _plate,_preview;
    private Control _art,_outline;
    private Wa2SaveDigits _date;
    private Wa2Label _sentence;
    private TextureRect _caption;
    private bool _selected;
    private string _timestamp="";
    private string _excerpt="";
    private Wa2ChapterPercentage? _percentage;
    private Wa2SaveProgressInk _progress;
    internal bool DockPreview {get;init;}
    public string ReadablePath {get;private set;}
    public override void _Ready()
    {
        base._Ready();IgnoreTextureSize=true;FocusMode=FocusModeEnum.None;
        if(!DockPreview)ClickStream=Wa2Resource.GetSeStream(9212);
        _art=new Control {MouseFilter=MouseFilterEnum.Ignore};AddChild(_art);
        _plate=new TextureRect {ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};_art.AddChild(_plate);
        _preview=new TextureRect {ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};_art.AddChild(_preview);
        _preview.TextureFilter=TextureFilterEnum.LinearWithMipmaps;
        _date=new Wa2SaveDigits();_art.AddChild(_date);
        // At the narrow landscape card scale this remains about nine points;
        // show a shorter excerpt instead of shrinking it to desktop microtype.
        _sentence=new Wa2Label {FontSize=16,MaxLines=1,MaxChars=64,PlainText=true};_art.AddChild(_sentence);
        // The caption belongs to the 312-pixel source card, not the viewport.
        // Scaling it independently made it dominate the compact landscape card.
        _caption=new TextureRect {Texture=Wa2Resource.GetTgaImage("sys_02031.tga"),MouseFilter=MouseFilterEnum.Ignore,
            Visible=!DockPreview,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered};_art.AddChild(_caption);
        _progress = new Wa2SaveProgressInk { Name = "QuickChapterProgress", Visible = false };
        _art.AddChild(_progress);
        _outline=new Control {Name="QuickSaveSelection",Visible=false,MouseFilter=MouseFilterEnum.Ignore};
        _art.AddChild(_outline);
        _outline.Draw+=()=>_outline.DrawPolyline(PlateTrim,Color.Color8(34,219,239,238),1.55f,antialiased:true);
        Resized+=Layout;
        AuthoredHoverChanged+=_=>HighlightPlate();
    }

    internal void SetSelected(bool selected)
    {
        _selected=selected;
        HighlightPlate();
    }

    private void HighlightPlate()
    {
        _plate.Modulate=!Disabled && _selected ? new Color(1.25f,1.25f,1.25f,1) :
            Colors.White;
        _outline.Visible=!Disabled && AuthoredHover && !DockPreview;
    }

    public void Refresh(Wa2EngineMain game,bool saving=false)
    {
        ReadablePath=game.GameSav.GetReadableQuickSavePath();
        _preview.Texture=null;
        _sentence.SetText("");
        _excerpt="";
        _timestamp="";
        if(ReadablePath!=null)
        {
            try
            {
                using var stream=File.OpenRead(ReadablePath);using var reader=new BinaryReader(stream);
                int year=reader.ReadInt32(),month=reader.ReadInt32();reader.ReadInt32();
                int day=reader.ReadInt32(),hour=reader.ReadInt32(),minute=reader.ReadInt32();
                reader.ReadInt32();reader.ReadInt32();
                _timestamp=$"{year:D4} {month:D2}/{day:D2} {hour:D2}:{minute:D2}";
                ReadPreview(reader);
            }
            catch(Exception ex) when(ex is IOException or UnauthorizedAccessException)
            {
                // Files can remove or replace a save after validation. Never
                // leave a stale card or abort the rest of the load screen.
                ReadablePath=null;
                _timestamp="";
                _preview.Texture=null;
            }
        }
        Disabled=ReadablePath==null;
        _percentage=Disabled || DockPreview ? null : Wa2ChapterProgress.DescribeSave(game,ReadablePath);
        if(Disabled)_selected=false;
        var quickArt=Wa2Resource.GetTgaImage("sys_00011.tga");
        HighlightPlate();
        _plate.Texture=new AtlasTexture {Atlas=quickArt,Region=new Rect2(0,Disabled?176:232,312,48)};
        _preview.Visible=!Disabled;
        _date.Visible=!Disabled;
        AccessibilityName=Disabled?"Quick save unavailable":$"{(saving?"Overwrite":"Load")} quick save, {_timestamp}";
        if(_percentage is {} percentage)AccessibilityName+=", "+percentage.Label;
        Layout();
    }
    private void ReadPreview(BinaryReader reader)
    {
        // Same validated legacy header as DataSlot: script id (8), date
        // variables (16), then the 1024-byte UTF-16 first-sentence field.
        var pixels=reader.ReadBytes(256*144*3);
        var script=reader.ReadBytes(24);
        var excerpt=reader.ReadBytes(1024);
        if(pixels.Length!=256*144*3 || script.Length!=24 || excerpt.Length!=1024)throw new EndOfStreamException();
        _preview.Texture=Wa2GameSav.DecodePreview(pixels);
        _excerpt=Wa2PhoneUi.Clean(Encoding.Unicode.GetString(excerpt).TrimEnd('\0'));
    }
    private void Layout()
    {
        if(_plate==null || Size.X<=0)return;
        float height=DockPreview?Size.Y:33;
        float scale=Math.Min(Size.X/312,height/48),left=(Size.X-312*scale)/2;
        float top=(DockPreview?0:11)+(height-48*scale)/2;
        _art.Position=new Vector2(left,top);_art.Scale=Vector2.One*scale;
        _plate.Position=Vector2.Zero;_plate.Size=new Vector2(312,48);
        _outline.Size=_plate.Size;
        _preview.Position=new Vector2(24,6);_preview.Size=new Vector2(64,36);
        const float textX=96;
        float dateWidth=312-textX-14,inkScale=Math.Max(scale,.68f);
        const float progressWidth = 49;
        string date=_timestamp;
        if(date.Length>5 && date.Length*12*inkScale>dateWidth*scale)date=date[5..];
        float dateScale=date.Length==0?1:Math.Min(inkScale/scale,dateWidth/(date.Length*12));
        _date.Scale=Vector2.One*dateScale;
        _date.Text=date;
        // The compact landscape card retains the original dated thumbnail.
        // Give the timestamp one readable row when a second row will not fit.
        float excerptY=Math.Max(22,7+16*dateScale-1);
        FitExcerpt(208);
        bool showExcerpt=scale>=.53f && excerptY+_sentence.TextBounds.End.Y<=46;
        float right=312-14;
        if(_percentage!=null)
        {
            if(showExcerpt) FitExcerpt(right-progressWidth-textX-4);
            else
            {
                float room=dateWidth-progressWidth-4;
                if(_timestamp.Length>5 && date.Length==_timestamp.Length && date.Length*12*dateScale>room)
                    date=date[5..];
                if(date.Length>0)dateScale=Math.Min(dateScale,room/(date.Length*12));
                _date.Text=date;
                _date.Scale=Vector2.One*dateScale;
            }
        }
        _date.Position=new Vector2(textX,showExcerpt?7:(48-16*dateScale)/2);
        _date.Size=new Vector2(date.Length*12,16);
        const int progressFont=16;
        float progressHeight=Wa2SaveProgressInk.RequiredHeight(progressFont,false);
        float progressY=Math.Min(46-progressHeight,showExcerpt?excerptY+1:_date.Position.Y+4);
        _progress.Place(_percentage,new Rect2(right-progressWidth,progressY,progressWidth,progressHeight),progressFont,false);
        _sentence.Visible=!Disabled && showExcerpt;
        _sentence.Position=new Vector2(textX,excerptY);
        _caption.Position=new Vector2((312-112)/2f,-16);_caption.Size=new Vector2(112,16);
    }
    private void FitExcerpt(float width)
    {
        string text=_excerpt;
        _sentence.SetText(text,-1);
        // Use bitmap ink widths. The original plate and thumbnail do not move.
        while(text.Length>0 && _sentence.TextBounds.Size.X>width)
        {text=text[..^1];_sentence.SetText(text+"…",-1);}
    }
#if DEBUG
    public bool InspectPreviewSampling()
    {
        using var image=_preview.Texture?.GetImage();
        return image?.GetSize()==new Vector2I(256,144) && image.HasMipmaps() &&
            _preview.TextureFilter==TextureFilterEnum.LinearWithMipmaps;
    }
    public bool InspectArtworkVisible() => _preview.Visible && _preview.Texture!=null;
    public bool InspectTimestampFits() => _plate.GetGlobalRect().Encloses(_date.GetGlobalRect()) &&
        (!_sentence.Visible || _sentence.Position.Y>=_date.Position.Y+16*_date.Scale.Y-1);
    public float InspectTimestampHeight()=>_date.GetGlobalRect().Size.Y;
    public bool InspectCompactTimestamp()=>!_sentence.Visible && _date.Text.Length==11 && AccessibilityName.EndsWith(_timestamp,StringComparison.Ordinal);
    public bool InspectExcerptVisible()=>_sentence.IsVisibleInTree() && _sentence.VisiblePlainText.Length>0;
#endif
}
