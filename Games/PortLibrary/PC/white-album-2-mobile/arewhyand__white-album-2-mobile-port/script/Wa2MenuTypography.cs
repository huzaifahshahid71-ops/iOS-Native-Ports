// SPDX-License-Identifier: Apache-2.0
using Godot;
using System.Linq;
using System.Runtime.CompilerServices;

// Runtime platform faces for text that has no authored bitmap caption. Imported
// captions are preferred; none of these fonts is copied into the application.
public static class Wa2MenuTypography
{
    // Compare new Options prose with the imported Display Mode/Text Speed
    // captions. Their compact serif forms are closer to Times than Palatino's
    // wider, calligraphic shapes. This remains a platform fallback, not a claim
    // that the unidentified original design font has been recovered.
    private static readonly string[] TextFamilies={"Times New Roman","Times","serif"};
    private static readonly string[] TabFamilies={"Palatino Linotype","Palatino","Book Antiqua","serif"};
    public static readonly Font Heading=MenuFace(TextFamilies,700,false);
    public static readonly Font Body=MenuFace(TextFamilies,400,false);
    public static readonly Font Context=MenuFace(TabFamilies,700,false);
    public static readonly Font Tab=MenuFace(TabFamilies,700,true);
    private static readonly ConditionalWeakTable<FontFile,FontVariation> JapaneseMenuFonts=new();
    private static readonly Font JapaneseFallback=new SystemFont {
        FontNames=["Noto Serif CJK JP","Yu Mincho","MS Mincho","serif"]};

    internal static Font ForText(Font fallback,string text,bool japanese=true)
    {
        if(!japanese || string.IsNullOrEmpty(text) || !text.Any(c=>c is >= '\u3040' and <= '\u30ff' or >= '\u4e00' and <= '\u9fff'))
            return fallback;
        if(!Wa2MenuText.Japanese || !Wa2Resource.FileDic.ContainsKey("本体80.tga"))return JapaneseFallback;
        return JapaneseMenuFonts.GetValue(Wa2EditionTypeface.Current,font=>new FontVariation {
            BaseFont=font,Fallbacks=[JapaneseFallback]});
    }

    private static Font MenuFace(string[] names,int weight,bool italic)
    {
        if(OS.GetName()=="Android")
        {
            // Resolve the Android serif directly so unavailable family names
            // do not send these captions through the default sans-serif face.
            string style=weight==700?(italic?"BoldItalic":"Bold"):(italic?"Italic":"Regular");
            using var data=FileAccess.Open("/system/fonts/NotoSerif-"+style+".ttf",FileAccess.ModeFlags.Read);
            if(data!=null)return new FontFile {Data=data.GetBuffer((long)data.GetLength()),AllowSystemFallback=true};
        }
        return new SystemFont {FontNames=names,FontWeight=weight,FontItalic=italic};
    }

    internal static Image RasterizeCapitals(string caption,float embolden=0)
    {
        const int fontSize=48,spacing=4;
        var face=GD.Load<Font>("res://assets/ui_fonts/NotoSansCJKsc-Regular.otf");
        using var variation=embolden==0?null:new FontVariation {BaseFont=face,VariationEmbolden=embolden};
        var font=((Font)variation??face).GetRids()[0];
        var text=TextServerManager.GetPrimaryInterface();
        var size=new Vector2I(fontSize,0);
        using var line=Image.CreateEmpty(caption.Length*fontSize*2,fontSize*2,false,Image.Format.Rgba8);
        int x=0;
        foreach(char letter in caption)
        {
            if(char.IsWhiteSpace(letter)){x+=fontSize/3;continue;}
            long glyph=text.FontGetGlyphIndex(font,fontSize,letter,0);
            text.FontRenderGlyph(font,size,glyph);
            int textureIndex=(int)text.FontGetGlyphTextureIdx(font,size,glyph);
            using var texture=text.FontGetTextureImage(font,size,textureIndex);
            var uv=text.FontGetGlyphUVRect(font,size,glyph);
            using var glyphImage=texture.GetRegion(new Rect2I((Vector2I)uv.Position,(Vector2I)uv.Size));
            glyphImage.Convert(Image.Format.Rgba8);
            var bounds=glyphImage.GetUsedRect();
            // All captions use flat uppercase glyphs that share a baseline.
            line.BlitRect(glyphImage,bounds,new Vector2I(x,line.GetHeight()-bounds.Size.Y));
            x+=bounds.Size.X+spacing;
        }
        return line.GetRegion(line.GetUsedRect());
    }

    public static void StyleTextField(LineEdit field,int fontSize)
    {
        field.AddThemeFontOverride("font",Body);
        field.AddThemeFontSizeOverride("font_size",fontSize);
        field.AddThemeColorOverride("font_color",new Color(.9f,.98f,.98f));
        field.AddThemeColorOverride("font_placeholder_color",new Color(.67f,.82f,.84f));
        field.AddThemeColorOverride("caret_color",Colors.White);
        field.AddThemeStyleboxOverride("normal",new StyleBoxFlat {
            BgColor=new Color(.015f,.08f,.12f,.82f),BorderColor=new Color(.37f,.73f,.79f),
            BorderWidthBottom=1,ContentMarginLeft=12,ContentMarginRight=12
        });
        field.AddThemeStyleboxOverride("focus",new StyleBoxFlat {
            DrawCenter=false,BorderColor=new Color(.68f,.94f,.97f),BorderWidthBottom=2
        });
    }
}
