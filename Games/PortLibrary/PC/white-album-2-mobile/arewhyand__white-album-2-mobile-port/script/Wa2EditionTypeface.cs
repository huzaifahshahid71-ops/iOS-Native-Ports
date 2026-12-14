// SPDX-License-Identifier: Apache-2.0
using Godot;
using System.Runtime.CompilerServices;

// Expose the mounted edition's story glyphs to Godot's normal text shaping,
// wrapping and accessibility controls. The original catalog titles use art.
internal static class Wa2EditionTypeface
{
    private static readonly ConditionalWeakTable<Wa2GameData,FontFile> Fonts=new();
    internal static FontFile Current=>Fonts.GetValue(Wa2GameData.Current,Create);

    private static FontFile Create(Wa2GameData edition)
    {
        const int cell=40, size=32, ascent=25;
        // The catalog enters the scene tree before the engine parent's Ready.
        Wa2Def.LoadFontMap();
        var cache=new Vector2I(size,0);
        var font=new FontFile {ResourceName="WA2 edition lettering",FixedSize=size,
            FixedSizeScaleMode=TextServer.FixedSizeScaleMode.Enabled,AllowSystemFallback=false};
        using var sheet=Wa2Resource.DecodeTga(Wa2Resource.LoadFileBuffer("本体80.tga"));
        font.SetTextureImage(0,cache,0,sheet);
        font.SetCacheAscent(0,size,ascent);
        font.SetCacheDescent(0,size,size-ascent);
        void Add(char target,char source,int index,float scaleX=1,float offsetY=0)
        {
            int x=index%80*cell,y=index/80*cell;
            if(index<0 || x+cell>sheet.GetWidth() || y+cell>sheet.GetHeight())return;
            font.SetGlyphTextureIdx(0,cache,target,0);
            font.SetGlyphUVRect(0,cache,target,new Rect2(x,y,cell,cell));
            font.SetGlyphSize(0,cache,target,new Vector2(cell*scaleX,cell));
            font.SetGlyphOffset(0,cache,target,new Vector2(-4*scaleX,-ascent-4+offsetY));
            font.SetGlyphAdvance(0,size,target,new Vector2(Wa2EnglishText.Advance(source,size,0)*scaleX,0));
        }
        foreach(var (letter,index) in Wa2Def.FontMap)Add(letter,letter,index);
        // Some editions contain only the ASCII or Japanese form of a mark.
        foreach(var (letter,source) in new[]{('’','\''),('‘','\''),('“','"'),('”','"'),('−','-'),('\u00a0',' ')})
            if(!Wa2Def.FontMap.ContainsKey(letter) && Wa2Def.FontMap.TryGetValue(source,out int index))Add(letter,source,index);
        bool HasInk(char c)
        {
            if(!Wa2Def.FontMap.TryGetValue(c,out int index))return false;
            var rect=new Rect2I(index%80*cell,index/80*cell,cell,cell);
            if(!new Rect2I(Vector2I.Zero,sheet.GetSize()).Encloses(rect))return false;
            using var glyph=sheet.GetRegion(rect);
            return glyph.GetUsedRect().HasArea();
        }
        if(!HasInk('—'))
        {
            if(HasInk('―'))Add('—','―',Wa2Def.FontMap['―']);
            else if(HasInk('-'))Add('—','-',Wa2Def.FontMap['-'],2);
        }
        if(!HasInk('~') && HasInk('～'))Add('~','～',Wa2Def.FontMap['～'],.5f);
        if(!HasInk('·'))
        {
            if(HasInk('・'))Add('·','・',Wa2Def.FontMap['・'],.5f);
            else if(HasInk('.'))Add('·','.',Wa2Def.FontMap['.'],offsetY:-7);
        }
        return font;
    }
}
