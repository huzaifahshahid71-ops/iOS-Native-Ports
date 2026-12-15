// SPDX-License-Identifier: Apache-2.0
using Godot;
using System.Collections.Generic;
using System.Runtime.CompilerServices;

public partial class Wa2OptionHoverFrame : Control
{
    private static readonly ConditionalWeakTable<Texture2D,Dictionary<Rect2I,ImageTexture>> Outlines=new();
    private Wa2Button _button;
    private Texture2D _outline;
    private bool _fitPlate;

    internal static void Attach(Wa2Button button,Texture2D hoverAtlas,AtlasTexture original)
    {
        button.AddChild(new Wa2OptionHoverFrame { _button=button, _outline=Outline(hoverAtlas,(Rect2I)original.Region),
            MouseFilter=MouseFilterEnum.Ignore });
    }

    internal static void AttachPlate(Wa2Button button)
    {
        button.AddChild(new Wa2OptionHoverFrame { _button=button,_outline=PlateOutline(),_fitPlate=true,
            MouseFilter=MouseFilterEnum.Ignore });
    }

    public override void _Ready()
    {
        _button.AuthoredHoverChanged+=_=>QueueRedraw();
        _button.Resized+=QueueRedraw;
    }

    public override void _Draw()
    {
        if(!_button.AuthoredHover || _button.Disabled)return;
        var textureSize=(_fitPlate?_button.TextureNormal:_outline).GetSize();
        float scale=Mathf.Min(_button.Size.X/textureSize.X,_button.Size.Y/textureSize.Y);
        var size=textureSize*scale;
        if(_fitPlate)size-=new Vector2(3,3)*scale;
        DrawTextureRect(_outline,new Rect2((_button.Size-size)/2,size),false);
    }

    internal static Texture2D PlateOutline() =>
        Outline(Wa2Resource.GetTgaImage("sys_03200.tga"),new Rect2I(458,14,252,36));

    // Crop the authored hover cell in the same coordinates as the base plate.
    // Only its gold edge is retained so the localized caption stays in place.
    internal static Texture2D Outline(Texture2D atlas,Rect2I region)
    {
        var cache=Outlines.GetOrCreateValue(atlas);
        if(cache.TryGetValue(region,out var existing))return existing;
        using var sheet=atlas.GetImage();
        using var edge=sheet.GetRegion(region);
        edge.Convert(Image.Format.Rgba8);
        for(int y=0;y<edge.GetHeight();y++)
        for(int x=0;x<edge.GetWidth();x++)
        {
            var pixel=edge.GetPixel(x,y);
            float gold=Mathf.SmoothStep(.045f,.32f,Mathf.Min(pixel.R,pixel.G)-pixel.B);
            edge.SetPixel(x,y,new Color(pixel,pixel.A*gold));
        }
        edge.FixAlphaEdges();
        return cache[region]=ImageTexture.CreateFromImage(edge);
    }
}
