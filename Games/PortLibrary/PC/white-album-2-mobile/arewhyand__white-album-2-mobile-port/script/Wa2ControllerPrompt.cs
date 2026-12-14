// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.Runtime.CompilerServices;
using Godot;

// Keep the imported footer lettering, frame and state artwork. Only replace
// the mark inside the original box while a controller owns navigation.
public partial class Wa2ControllerPrompt : Control
{
    private sealed record FooterArtwork(Texture2D Caption,Texture2D Box,Color Ink,Vector2 GlyphCenter);
    private static readonly ConditionalWeakTable<Texture2D,FooterArtwork> Artwork=new();
    internal const float BoxWidth=25;
    internal const float ArtworkHeight=24;
    internal const float BoxGap=4;
    internal const float FooterGap=8;
    internal const float DefaultCaptionWidth=64;
    internal const float DefaultPromptWidth=DefaultCaptionWidth+BoxGap+BoxWidth;
    private static readonly ConditionalWeakTable<Texture2D,Texture2D> DefaultCaptions=new();
    private static readonly ConditionalWeakTable<Texture2D,Texture2D> BackCaptions=new();
    private static readonly ConditionalWeakTable<Texture2D,Texture2D> JapaneseBackCaptions=new();
    private static readonly Dictionary<char,Texture2D> FooterLetters=new();
    private Wa2Button _button,_boxReference;
    private Wa2ControllerAction _action;
    internal Func<JoyButton> Shortcut;
    private Texture2D _source;
    private string _symbol;
    private Color _originalTint;
    private bool _replacing;
    private bool _held;
    private bool _backCaption;
    private Func<bool> _enabled;

    internal static void Attach(Wa2Button button,Wa2ControllerAction action,bool backCaption=false,Func<bool> enabled=null)
    {
        // TITLE is cloned from EXIT, so it can already contain the prompt node.
        if(button.GetNodeOrNull<Wa2ControllerPrompt>("ControllerPrompt") is { } cloned)
        {
            cloned._button=button;cloned._action=action;cloned._backCaption=backCaption;cloned._enabled=enabled;
            return;
        }
        var prompt=new Wa2ControllerPrompt {Name="ControllerPrompt",_button=button,_action=action,_backCaption=backCaption,_enabled=enabled,
            MouseFilter=MouseFilterEnum.Ignore};
        button.AddChild(prompt);
        prompt.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
    }

    internal static void AttachRestore(Wa2Button restore,Wa2Button exit)
    {
        if(restore.GetNodeOrNull<Wa2ControllerPrompt>("ControllerPrompt")!=null)return;
        Attach(restore,Wa2ControllerAction.Dock);
        var prompt=restore.GetNode<Wa2ControllerPrompt>("ControllerPrompt");
        prompt._boxReference=exit;
        prompt.Shortcut=()=>Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Dock);
    }

    public override void _Ready()
    {
        Resized+=QueueRedraw;
        if(GetParent() is Wa2Button button)
        {
            button.ButtonDown+=()=>_held=true;
            button.ButtonUp+=()=>_held=false;
        }
    }

    public override void _Process(double delta)
    {
        var normal=_button.TextureNormal;
        var shortcut=Shortcut?.Invoke()??Wa2ControllerSettings.Button(_action);
        bool controller=_boxReference==null?Wa2ControllerSettings.ControllerPresent:Wa2ControllerSettings.ControllerFooter;
        bool show=shortcut!=Wa2ControllerSettings.Unassigned && controller && _button.IsVisibleInTree() &&
            _enabled?.Invoke()!=false && normal!=null && (_boxReference!=null || normal.GetHeight()==24 && normal.GetWidth()>=56);
        if(show!=_replacing)
        {
            if(show)
            {
                _originalTint=_button.SelfModulate;
                _button.SelfModulate=new Color(_originalTint,0);
            }
            else _button.SelfModulate=_originalTint;
            _replacing=show;
            QueueRedraw();
        }
        if(!show)return;
        var source=_held && !_button.Disabled?_button.TexturePressed:_button.GetDrawMode() switch {
            BaseButton.DrawMode.Pressed or BaseButton.DrawMode.HoverPressed=>_button.TexturePressed,
            BaseButton.DrawMode.Disabled=>_button.TextureDisabled,
            BaseButton.DrawMode.Hover=>_button.ActiveControllerHover??_button.HoverArtwork,
            _=>_button.ActiveControllerHover};
        source??=normal;
        if(_boxReference!=null)
        {
            source=(_button.Disabled?_boxReference.TextureDisabled:_held?_boxReference.TexturePressed:_boxReference.TextureNormal)
                ??_boxReference.TextureNormal;
        }
        var symbol=Wa2ControllerSettings.Glyph(Wa2ControllerSettings.Family,shortcut);
        if(_source==source && _symbol==symbol)return;
        _source=source;_symbol=symbol;
        QueueRedraw();
    }

    private static FooterArtwork WithoutArrow(Texture2D source)
    {
        using var image=Wa2FooterTexture.Source(source).GetImage();
        image.Convert(Image.Format.Rgba8);
        int left=image.GetWidth()-22;
        int boxLeft=image.GetWidth()-(int)BoxWidth;
        var low=new Vector2(image.GetWidth(),image.GetHeight());
        var high=new Vector2(boxLeft,0);
        for(int y=0;y<image.GetHeight();y++)
        for(int x=boxLeft;x<image.GetWidth();x++)
        {
            var pixel=image.GetPixel(x,y);
            if(pixel.A<.38f || pixel.V<.30f)continue;
            low=low.Min(new Vector2(x,y));
            high=high.Max(new Vector2(x+1,y+1));
        }
        var center=low.X<high.X?(low+high)/2:new Vector2(image.GetWidth()-13.5f,12.5f);
        Color ink=Colors.Transparent;
        for(int y=4;y<21;y++)
        for(int x=left;x<left+17;x++)
        {
            var pixel=image.GetPixel(x,y);
            if(pixel.A*pixel.V>ink.A*ink.V)ink=pixel;
            image.SetPixel(x,y,new Color(pixel,0));
        }
        image.FixAlphaEdges();
        using var caption=image.GetRegion(new Rect2I(0,0,boxLeft,image.GetHeight()));
        using var box=image.GetRegion(new Rect2I(boxLeft,0,(int)BoxWidth,image.GetHeight()));
        return new FooterArtwork(Wa2FooterTexture.Upscale(ImageTexture.CreateFromImage(caption)),
            Wa2FooterTexture.Upscale(ImageTexture.CreateFromImage(box)),ink,center-new Vector2(boxLeft,0));
    }

    public override void _Draw()
    {
        if(!_replacing || _source==null)return;
        if(_boxReference!=null){DrawRestorePrompt();return;}
        var artwork=_backCaption?BackArtwork(_source):_source;
        DrawFooterPrompt(this,artwork,new Rect2(Vector2.Zero,Size),_symbol,_originalTint);
    }

    private static Texture2D BackArtwork(Texture2D exit)=>Wa2MenuText.Japanese
        ? JapaneseBackCaptions.GetValue(exit,source=>DeriveFooterPrompt(source,"戻る"))
        : BackCaptions.GetValue(exit,source=>DeriveFooterPrompt(source,"BACK"));
    internal static Vector2 BackPromptSize(Texture2D exit)=>BackArtwork(exit).GetSize();

    internal static float FooterScale(Wa2Button exit)
    {
        var art=BackPromptSize(exit.TextureNormal);
        return Math.Min(exit.Size.X/art.X,exit.Size.Y/art.Y);
    }

    internal static Vector2 BoxSize(float scale)=>new(BoxWidth*scale,ArtworkHeight*scale);

    internal static Rect2 AdjacentFooterPrompt(Rect2 anchor,float width,bool stacked)
    {
        float right=stacked?anchor.End.X:anchor.Position.X-FooterGap;
        float top=anchor.Position.Y-(stacked?anchor.Size.Y:0);
        return new Rect2(right-width,top,width,anchor.Size.Y);
    }

    internal static void DrawFooterPrompt(CanvasItem canvas,Texture2D source,Rect2 bounds,string glyph,Color tint)
    {
        var art=Artwork.GetValue(source,WithoutArrow);
        var size=new Vector2(art.Caption.GetWidth()+art.Box.GetWidth(),art.Box.GetHeight());
        float scale=Math.Min(bounds.Size.X/size.X,bounds.Size.Y/size.Y);
        var origin=bounds.GetCenter()-size*scale/2;
        canvas.DrawTextureRect(art.Caption,new Rect2(origin,art.Caption.GetSize()*scale),false,tint);
        DrawFrame(canvas,art,origin+new Vector2(art.Caption.GetWidth()*scale,0),scale,glyph,tint);
    }

    internal static Texture2D DeriveFooterPrompt(Texture2D exit,string label,bool pointingLeft=false)
    {
        using var source=Wa2FooterTexture.ReadArtwork(Wa2FooterTexture.Source(exit));
        using var exitInk=source.GetRegion(new Rect2I(0,0,29,source.GetHeight()));
        var cap=exitInk.GetUsedRect();
        // Set the missing letters by EXIT's cap height, baseline, and original
        // row-by-row ink. I reuses the actual raster stroke without borrowing
        // adjacent pixels from a different caption.
        const int capHeight=9,capTop=13;
        using var letters=Image.CreateEmpty(label.Length*14,source.GetHeight(),false,Image.Format.Rgba8);
        int x=cap.Position.X;
        foreach(char c in label)
        {
            Image authored=c switch {
                'I'=>exitInk.GetRegion(new Rect2I(17,12,3,11)),
                _=>null
            };
            using var letter=authored??Wa2MenuTypography.RasterizeCapitals(c.ToString(),embolden:.46f);
            letter.Convert(Image.Format.Rgba8);
            if(authored!=null)
                letters.BlitRect(letter,new Rect2I(Vector2I.Zero,letter.GetSize()),new Vector2I(x,12));
            else
            {
                int width=Mathf.RoundToInt((float)capHeight/letter.GetHeight()*letter.GetWidth());
                letter.Resize(Math.Max(1,width),capHeight,Image.Interpolation.Lanczos);
                for(int y=0;y<capHeight;y++)
                {
                    var ink=Colors.Transparent;
                    for(int col=0;col<exitInk.GetWidth();col++)
                    {
                        var pixel=exitInk.GetPixel(col,capTop+y);
                        if(pixel.A*pixel.V>ink.A*ink.V)ink=pixel;
                    }
                    for(int col=0;col<letter.GetWidth();col++)
                        letters.SetPixel(x+col,capTop+y,new Color(ink,ink.A*letter.GetPixel(col,y).A));
                }
            }
            x+=letter.GetWidth()+1;
        }
        int boxStart=x-1+29-cap.End.X;
        using var result=Image.CreateEmpty(boxStart+source.GetWidth()-29,source.GetHeight(),false,Image.Format.Rgba8);
        result.BlitRect(letters,new Rect2I(0,0,x-1,letters.GetHeight()),Vector2I.Zero);
        result.BlitRect(source,new Rect2I(29,0,source.GetWidth()-29,source.GetHeight()),new Vector2I(boxStart,0));
        if(pointingLeft)
        {
            using var arrow=source.GetRegion(new Rect2I(35,4,15,15));
            arrow.Rotate90(ClockDirection.Clockwise);
            result.BlitRect(arrow,new Rect2I(Vector2I.Zero,arrow.GetSize()),new Vector2I(boxStart+6,4));
        }
        result.FixAlphaEdges();
        return ImageTexture.CreateFromImage(result);
    }

    private void DrawRestorePrompt()
    {
        var defaults=Wa2FooterTexture.DefaultSheet(Wa2Resource.GetTgaImage("sys_03030.tga"));
        var caption=DefaultCaptions.GetValue(defaults,source=>{
            using var image=source.GetImage();
            using var word=image.GetRegion(new Rect2I(0,0,(int)DefaultCaptionWidth,24));
            word.FixAlphaEdges();
            return Wa2FooterTexture.Upscale(ImageTexture.CreateFromImage(word));
        });
        float scale=FooterScale(_boxReference);
        var width=DefaultPromptWidth*scale;
        var x=Size.X-width;
        var y=(Size.Y-ArtworkHeight*scale)/2;
        DrawTextureRect(caption,new Rect2(x,y,DefaultCaptionWidth*scale,ArtworkHeight*scale),false,_originalTint);
        DrawBox(this,_source,new Rect2(new Vector2(Size.X-BoxWidth*scale,y),BoxSize(scale)),_symbol,_originalTint);
    }

    internal static void DrawBox(CanvasItem canvas,Texture2D exitArt,Rect2 bounds,string symbol,Color tint)
    {
        var art=Artwork.GetValue(exitArt,WithoutArrow);
        var sourceSize=art.Box.GetSize();
        float scale=Math.Min(bounds.Size.X/sourceSize.X,bounds.Size.Y/sourceSize.Y);
        var origin=bounds.GetCenter()-sourceSize*scale/2;
        DrawFrame(canvas,art,origin,scale,symbol,tint);
    }

    private static void DrawFrame(CanvasItem canvas,FooterArtwork art,Vector2 origin,float scale,string symbol,Color tint)
    {
        canvas.DrawTextureRect(art.Box,new Rect2(origin,art.Box.GetSize()*scale),false,tint);
        DrawGlyph(canvas,origin+art.GlyphCenter*scale,scale*6.2f,symbol,art.Ink*tint);
    }

    internal static void DrawGlyph(CanvasItem canvas,Vector2 center,float radius,string symbol,Color ink)
    {
        if(string.IsNullOrEmpty(symbol))return;
        var r=Vector2.One*radius;
        float line=Math.Max(1,radius*.19f);
        void Segment(Vector2 from,Vector2 to)=>canvas.DrawLine(center+from*radius,center+to*radius,ink,line,true);
        switch(symbol)
        {
            case "×": Segment(new(-.72f,-.72f),new(.72f,.72f));Segment(new(-.72f,.72f),new(.72f,-.72f));return;
            case "○": canvas.DrawArc(center,radius,0,Mathf.Tau,24,ink,line,true);return;
            case "□": canvas.DrawRect(new Rect2(center-r,r*2),ink,false,line,true);return;
            case "△": Segment(new(0,-.90f),new(.94f,.90f));Segment(new(.94f,.90f),new(-.94f,.90f));Segment(new(-.94f,.90f),new(0,-.90f));return;
            case "dpad":
                Segment(new(-.85f,0),new(.85f,0));Segment(new(0,-.85f),new(0,.85f));
                foreach(Vector2 axis in new[]{Vector2.Right,Vector2.Down,Vector2.Left,Vector2.Up})
                {
                    var across=axis.Orthogonal();
                    Segment(axis*.85f,axis*.48f+across*.30f);
                    Segment(axis*.85f,axis*.48f-across*.30f);
                }
                return;
            case "face-down": case "face-right": case "face-left": case "face-up":
                foreach(var (name,offset) in new[]{("face-down",Vector2.Down),("face-right",Vector2.Right),
                    ("face-left",Vector2.Left),("face-up",Vector2.Up)})
                    canvas.DrawCircle(center+offset*radius*.67f,radius*.26f,name==symbol?ink:new Color(ink,ink.A*.32f),antialiased:true);
                return;
            case "≡":
                foreach(var y in new[]{-.49f,0,.49f})Segment(new(-.75f,y),new(.75f,y));return;
            case "▱": canvas.DrawRect(new Rect2(center-new Vector2(radius*.8f,radius*.53f),new Vector2(radius*1.6f,radius*1.06f)),ink,false,line);return;
            case "−": Segment(new(-.76f,0),new(.76f,0));return;
            case "+": Segment(new(-.76f,0),new(.76f,0));Segment(new(0,-.76f),new(0,.76f));return;
        }
        DrawFooterLetters(canvas,center,radius,symbol,ink);
    }

    private static Texture2D FooterLetter(char letter)
    {
        if(FooterLetters.TryGetValue(letter,out var texture))return texture;
        // The original footer supplies these caps. Letters that are absent
        // use the same bundled face as the added footer captions.
        var (sheet,crop)=letter switch {
            'X'=>("sys_09100.tga",new Rect2I(9,12,8,11)),
            'A'=>("sys_03030.tga",new Rect2I(29,12,10,11)),
            _=>(null,default(Rect2I))};
        using var source=sheet==null?null:Wa2Resource.GetTgaImage(sheet)?.GetImage();
        float embolden=.42f;
        using var glyph=source?.GetRegion(crop)??Wa2MenuTypography.RasterizeCapitals(letter.ToString(),embolden);
        // Clear the sliver of the preceding F above the left foot of A.
        if(letter=='A' && source!=null)glyph.FillRect(new Rect2I(0,0,1,7),Colors.Transparent);
        using var mask=glyph.GetRegion(glyph.GetUsedRect());
        mask.Convert(Image.Format.Rgba8);
        for(int y=0;y<mask.GetHeight();y++)
        for(int x=0;x<mask.GetWidth();x++)
            mask.SetPixel(x,y,new Color(Colors.White,mask.GetPixel(x,y).A));
        return FooterLetters[letter]=ImageTexture.CreateFromImage(mask);
    }

    private static void DrawFooterLetters(CanvasItem canvas,Vector2 center,float radius,string symbol,Color ink)
    {
        float height=radius*(symbol.Length==1?1.54f:1.25f);
        float gap=radius*.20f;
        float width=gap*(symbol.Length-1);
        foreach(char letter in symbol)
        {
            var texture=FooterLetter(letter);
            width+=height*texture.GetWidth()/texture.GetHeight();
        }
        float scale=Math.Min(1,radius*2.1f/width);
        float x=center.X-width*scale/2;
        height*=scale;
        gap*=scale;
        foreach(char letter in symbol)
        {
            var texture=FooterLetter(letter);
            float glyphWidth=height*texture.GetWidth()/texture.GetHeight();
            canvas.DrawTextureRect(texture,new Rect2(x,center.Y-height/2,glyphWidth,height),false,ink);
            x+=glyphWidth+gap*scale;
        }
    }
}

public partial class Wa2ControllerBadge : Control
{
    internal string Symbol;
    internal JoyButton? LiveButton;
    internal bool PreviewDetectedFamily,UpdateAccessibleName;
    internal bool Boxed=true,HighContrast;
    private Wa2ControllerFamily? _renderedFamily;
    private bool _pressed;

    public override void _Ready()
    {
        SetProcess(LiveButton.HasValue);
        if(LiveButton.HasValue)RefreshGlyph();
    }

    public override void _Process(double delta)
    {
        if(IsVisibleInTree())RefreshGlyph();
    }

    private void RefreshGlyph()
    {
        if(LiveButton is not { } button)return;
        var family=PreviewDetectedFamily?Wa2ControllerSettings.DetectedFamily:Wa2ControllerSettings.Family;
        if(_renderedFamily==family)return;
        _renderedFamily=family;
        Symbol=Wa2ControllerSettings.Glyph(family,button);
        if(UpdateAccessibleName && GetParent() is Wa2Button control)
            control.AccessibilityName=Wa2ControllerSettings.ButtonName(family,button);
        QueueRedraw();
    }
    internal void SetPressed(bool pressed)
    {
        _pressed=pressed;
        QueueRedraw();
    }
    public override void _Draw()
    {
        var ink=_pressed?Color.Color8(255,230,97):new Color(.66f,.88f,.91f);
        var edge=_pressed?ink:new Color(.35f,.63f,.70f);
        float scale=Math.Min(Size.X/Wa2ControllerPrompt.BoxWidth,Size.Y/Wa2ControllerPrompt.ArtworkHeight);
        var box=Wa2ControllerPrompt.BoxSize(scale);
        if(Boxed)DrawRect(new Rect2((Size-box)/2+Vector2.One,box-2*Vector2.One),edge,false,1);
        float radius=scale*6.2f;
        if(HighContrast)
        {
            var outline=Color.Color8(8,43,51);
            foreach(var offset in new[]{Vector2.Left,Vector2.Right,Vector2.Up,Vector2.Down})
                Wa2ControllerPrompt.DrawGlyph(this,Size/2+offset,radius,Symbol,outline);
            if(!_pressed)ink=Color.Color8(223,251,252);
        }
        Wa2ControllerPrompt.DrawGlyph(this,Size/2,radius,Symbol,ink);
    }
}

internal partial class Wa2ControllerIconSet : Control
{
    internal Wa2ControllerFamily Family;
    internal Texture2D Frame;
    private Wa2ControllerFamily _detected;

    public override void _Ready()
    {
        Resized+=QueueRedraw;
        SetProcess(Family==Wa2ControllerFamily.Automatic);
        _detected=Wa2ControllerSettings.DetectedFamily;
    }

    public override void _Process(double delta)
    {
        if(_detected==Wa2ControllerSettings.DetectedFamily)return;
        _detected=Wa2ControllerSettings.DetectedFamily;
        QueueRedraw();
    }

    public override void _Draw()
    {
        if(Frame==null || Size.X<24)return;
        var family=Family==Wa2ControllerFamily.Automatic?_detected:Family;
        JoyButton[] order=family==Wa2ControllerFamily.PlayStation?
            [JoyButton.Y,JoyButton.B,JoyButton.A,JoyButton.X]:
            [JoyButton.X,JoyButton.A,JoyButton.B,JoyButton.Y];
        const float gap=3;
        float side=Math.Min(22,(Size.X-12-gap*3)/4);
        float x=(Size.X-4*side-3*gap)/2;
        var tint=new Color(.85f,.96f,.98f,.92f);
        foreach(var button in order)
        {
            Wa2ControllerPrompt.DrawBox(this,Frame,new Rect2(x,(Size.Y-side)/2,side,side),
                Wa2ControllerSettings.Glyph(family,button),tint);
            x+=side+gap;
        }
    }
}
