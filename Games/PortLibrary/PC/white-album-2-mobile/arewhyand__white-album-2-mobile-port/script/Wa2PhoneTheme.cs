// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using System.Linq;
using GDict = Godot.Collections.Dictionary;

// The player ships a theme adapter, never the game's artwork. These disposable
// presentation copies are decoded from the mounted user's archives once per run.
public static class Wa2PhoneTheme
{
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,ImageTexture> Snowflakes=new();

    public static Texture2D Snowflake()
    {
        var ornament=Wa2Resource.GetTgaImage("sys_00000.tga");
        return ornament==null?null:Snowflakes.GetValue(ornament,texture=>{
            using var image=texture.GetImage();
            using var flake=FeatherSnowflake(image);
            return ImageTexture.CreateFromImage(flake);
        });
    }

    private static Image FeatherSnowflake(Image source)
    {
        const int size=96;
        var flake=source.GetRegion(new Rect2I(993,25,size,size));
        flake.Convert(Image.Format.Rgba8);
        for(int y=0;y<size;y++)
        for(int x=0;x<size;x++)
        {
            var pixel=flake.GetPixel(x,y);
            float radius=new Vector2(x+.5f-size/2f,y+.5f-size/2f).Length()/(size/2f);
            pixel.A*=1-Mathf.SmoothStep(.68f,1,radius);
            flake.SetPixel(x,y,pixel);
        }
        return flake;
    }

    public static GDict Export(string directory = null,bool tapOnly=false)
    {
        // Paths are also UIKit's cache identity. Do not reuse a previous font
        // image under the same URL after changing the mounted translation.
        directory ??= Path.Combine(OS.GetCacheDir(), "wa2-phone-theme-v3",
            Wa2GameData.Current.Language + "-" + Wa2TextOrigin.ActiveHash());
        Directory.CreateDirectory(directory);
        var result = new GDict();
        if(tapOnly)
        {
            if(Snowflake() is {} flake)
            {
                using var bitmap=flake.GetImage();
                string path=Path.Combine(directory,"tap_snow.png");
                if(bitmap.SavePng(path)==Error.Ok)result["tap_snow"]=path;
            }
            return result;
        }
        string[] files = { "sys_00000", "sys_00001", "sys_00010", "sys_00011", "sys_00031", "sys_00032", "sys_00033", "sys_01010", "sys_03100", "sys_03101", "sys_03102", "sys_03211", "sys_03221", "sys_03010", "sys_03011", "sys_03030", "sys_04010", "sys_05000", "sys_09000", "sys_09100", "page_01", "page_02", "本体80", "袋影80" };
        files = System.Linq.Enumerable.Concat(files, new[] { "t0000", "t0011", "t0020", "t0100", "t0101", "t0201", "sys_00300", "sys_00301", "sys_04101" }).ToArray();
        files = files.Concat(new[] { "sys_01000", "sys_02000", "sys_03000", "sys_00100", "sys_00101", "sys_00110", "sys_00030" }).ToArray();
        foreach (string name in files)
        {
            byte[] bytes = Wa2Resource.LoadFileBuffer(name + ".tga");
            if (bytes == null) continue;
            using Image image = Wa2Resource.DecodeTga(bytes);
            using Image cleaned = name is "sys_03101" or "sys_03102" ? RemoveButtonMatte(image) : null;
            string path = Path.Combine(directory, name + ".png");
            if ((cleaned ?? image).SavePng(path) == Error.Ok) result[name] = path;
            if(name=="sys_00000")
            {
                using var flake=FeatherSnowflake(image);
                string flakePath=Path.Combine(directory,"tap_snow.png");
                if(flake.SavePng(flakePath)==Error.Ok)result["tap_snow"]=flakePath;
            }
        }
        var glyphs = new GDict();
        foreach (var entry in Wa2Def.FontMap) glyphs[entry.Key.ToString()] = entry.Value;
        string mapping = Path.Combine(directory, "glyphs.json");
        System.IO.File.WriteAllText(mapping, Json.Stringify(glyphs));
        result["glyphs"] = mapping;
        return result;
    }

    // Normal-state atlases include a translucent black options-page matte.
    // Isolated phone crops must not carry that rectangular fringe. Recover
    // straight RGB and alpha in disposable copies, keeping antialiased edges.
    public static Image RemoveButtonMatte(Image source)
    {
        if (source.GetWidth() <= 458 || source.GetHeight() <= 14) return null;
        Color corner = source.GetPixel(458, 14);
        int matte = (int)Math.Round(corner.A * 255);
        if (matte != 153 || corner.R > 0.01f || corner.G > 0.01f || corner.B > 0.01f) return null;
        using Image copy = source.Duplicate() as Image;
        copy.Convert(Image.Format.Rgba8);
        byte[] pixels = copy.GetData();
        for (int n = 0; n < pixels.Length; n += 4)
        {
            int alpha = pixels[n + 3];
            int cleanAlpha = Math.Clamp((int)Math.Round((alpha - matte) * 255.0 / (255 - matte)), 0, 255);
            for (int c = 0; c < 3; c++)
                pixels[n + c] = cleanAlpha == 0 ? (byte)0 : (byte)Math.Clamp((int)Math.Round(pixels[n + c] * alpha / (double)cleanAlpha), 0, 255);
            pixels[n + 3] = (byte)cleanAlpha;
        }
        return Image.CreateFromData(copy.GetWidth(), copy.GetHeight(), false, Image.Format.Rgba8, pixels);
    }
}
