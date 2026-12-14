// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Text;

// New captions use the original Options vocabulary: larger word initials,
// small capitals, a restrained dark edge and no added letter spacing. Existing
// baked labels remain untouched. The platform face is resolved, never bundled.
public partial class Wa2MenuSmallCaps : Control
{
    public Font Typeface { get; set; }
    private Font Face=>Typeface??Wa2MenuTypography.ForText(Wa2MenuTypography.Heading,DisplayText,Wa2MenuText.Japanese);
    internal string DisplayText=>Wa2MenuText.Display(Text);
    internal float NaturalWidth=>WidthAt(FontSize);
    internal float WidthAt(int fontSize)
    {
        if(Typeface!=null || Face!=Wa2MenuTypography.Heading)return Face.GetStringSize(DisplayText,fontSize:fontSize).X;
        float width=0;
        foreach(var run in BuildRuns(fontSize))width+=Face.GetStringSize(run.text,fontSize:run.size).X;
        return width;
    }
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,ImageTexture> SourceInks=new();
    private ShaderMaterial _ink;
    private string _text="";
    public string Text {get=>_text;set{if(_text!=value){_text=value;QueueRedraw();}}}
    public int FontSize=17;
    public bool Centered;
    public bool UseCaptionInk=true;
    private float _inkLift;
    public float InkLift
    {
        get=>_inkLift;
        set
        {
            _inkLift=value;
            _ink?.SetShaderParameter("ink_lift",value);
        }
    }
    private Color _tint=Colors.White;
    public Color Tint {get=>_tint;set{_tint=value;QueueRedraw();}}
    public override void _Ready(){
        MouseFilter=MouseFilterEnum.Ignore;Resized+=QueueRedraw;
        if(!UseCaptionInk)return;
        _ink=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/menu_caption_ink.gdshader")};
        var atlas=Wa2Resource.GetTgaImage("sys_03100.tga");
        _ink.SetShaderParameter("ink_strip",SourceInks.GetValue(atlas,MakeInkStrip));Material=_ink;
        _ink.SetShaderParameter("ink_lift",InkLift);
    }
    private static ImageTexture MakeInkStrip(Texture2D atlas)
    {
        // Carry the archived light-to-cyan lettering without applying the
        // dark rows above or below its ink to newly shaped characters.
        using var source=atlas.GetImage();
        using var strip=Image.CreateEmpty(1,20,false,Image.Format.Rgba8);
        for(int y=0;y<20;y++)
        {
            Color best=Colors.Black;
            for(int x=58;x<210;x++)
            {
                var pixel=source.GetPixel(x,26+y);
                if(pixel.R>best.R)best=pixel;
            }
            strip.SetPixel(0,y,new Color(best.R,best.G,best.B,1));
        }
        int first=0,last=19;
        while(first<last && strip.GetPixel(0,first).R<.68f)first++;
        while(last>first && strip.GetPixel(0,last).R<.48f)last--;
        for(int y=0;y<first;y++)strip.SetPixel(0,y,strip.GetPixel(0,first));
        for(int y=last+1;y<20;y++)strip.SetPixel(0,y,strip.GetPixel(0,last));
        return ImageTexture.CreateFromImage(strip);
    }
    private (int Size,float Width) FitCaption()
    {
        int size=FontSize;
        float width=WidthAt(size);
        while(width>Size.X-2 && size>10)width=WidthAt(--size);
        return (size,width);
    }
    private float Baseline(int size)=>(Size.Y-Face.GetHeight(size))/2+Face.GetAscent(size);
    private float CapHeight(int size)=>Math.Max(1,Face.GetAscent(size)*.90f);
    internal float InkCenterY()
    {
        var (size,_)=FitCaption();
        return Baseline(size)-CapHeight(size)/2;
    }
    public override void _Draw()
    {
        var (large,width)=FitCaption();
        List<(string text,int size)> runs=Typeface!=null || Face!=Wa2MenuTypography.Heading?[(DisplayText,large)]:BuildRuns(large);
        float x=Centered?(Size.X-width)/2:0,baseline=Baseline(large);
        float capHeight=CapHeight(large);
        _ink?.SetShaderParameter("ink_top",baseline-capHeight);
        _ink?.SetShaderParameter("ink_height",capHeight);
        foreach(var run in runs){
            // Shape complete same-size runs. Drawing individual letters loses
            // the original serif face's kerning (notably AV, VA and AT pairs).
            DrawStringOutline(Face,new Vector2(x,baseline+1),run.text,fontSize:run.size,size:1,modulate:new Color(.01f,.06f,.08f,.85f));
            DrawString(Face,new Vector2(x,baseline),run.text,fontSize:run.size,modulate:_tint);
            x+=Face.GetStringSize(run.text,fontSize:run.size).X;
        }
    }
    private List<(string text,int size)> BuildRuns(int large)
    {
        int small=Math.Max(9,(int)Math.Round(large*.75)),previous=-1;
        var runs=new List<(string,int)>();var text=new StringBuilder();
        foreach(char c in DisplayText){
            int size=char.IsLower(c)?small:large;
            if(size!=previous && text.Length>0){runs.Add((text.ToString(),previous));text.Clear();}
            text.Append(char.ToUpperInvariant(c));previous=size;
        }
        if(text.Length>0)runs.Add((text.ToString(),previous));return runs;
    }
}
