// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

// Shared production rendering: this component runs unchanged in the iPhone
// Godot viewport and in the desktop inspection harness. It never reads screenshots.
public partial class Wa2MobileMenuFrame : Control
{
    public Texture2D Header, Footer;
    private sealed record FooterArtwork(Texture2D Wave,Texture2D Lead,Texture2D Tail);
    private sealed record HeaderArtwork(Texture2D Cap,Texture2D Strip);
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,FooterArtwork> Footers=new();
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,HeaderArtwork> Headers=new();
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,HeaderArtwork> CutoutHeaders=new();
    private const int HeaderWidth=1280,CapWidth=64,CapHeight=64;

    private static HeaderArtwork PrepareHeader(Texture2D header,bool cutout)
    {
        using var source=header.GetImage();
        Color edge=new Color(0,0,0,0);
        foreach(int x in new[]{8,350,500,650,800,1270})edge+=source.GetPixel(x,0);
        edge/=6;
        using var cap=cutout?BuildCutoutCap(source,edge):null;
        // The PC header intentionally cuts through the artwork at its upper
        // edge. Blend the first rows into the local color of the extension.
        source.Convert(Image.Format.Rgba8);
        for(int x=0;x<HeaderWidth;x++)
        {
            Color seam=cap?.GetPixel(x*CapWidth/HeaderWidth,CapHeight-1)??edge;
            int depth=x<320?7:12;
            for(int y=0;y<depth;y++)
                source.SetPixel(x,y,seam.Lerp(source.GetPixel(x,y),Mathf.SmoothStep(0,1,Mathf.Pow(y/(float)depth,.8f))));
        }
        return new HeaderArtwork(cap==null?null:ImageTexture.CreateFromImage(cap),ImageTexture.CreateFromImage(source));
    }

    private static Image BuildCutoutCap(Image source,Color edge)
    {
        // Use only the ribbon's palette. The broad glow fades out at the
        // join, where the original strip takes over.
        Color illuminated=source.GetPixel(8,21);
        Color top=edge.Lerp(illuminated,.26f);
        var cap=Image.CreateEmpty(CapWidth,CapHeight,false,Image.Format.Rgba8);
        for(int y=0;y<CapHeight;y++)
        {
            float t=y/(float)(CapHeight-1);
            float ease=t*(2-t);
            float glow=4*t*(1-t);
            Color tone=top.Lerp(edge,ease);
            for(int x=0;x<CapWidth;x++)
            {
                float u=x/(float)(CapWidth-1);
                float falloff=1-Mathf.SmoothStep(0,.58f,Mathf.Abs(u-.5f));
                cap.SetPixel(x,y,tone.Lerp(illuminated,.21f*falloff*glow*glow));
            }
        }
        return cap;
    }

    private static FooterArtwork PrepareFooter(Texture2D footer)
    {
        using var image=footer.GetImage();
        Color tint=Colors.Transparent, bottom=Colors.Transparent;
        for(int x=0;x<HeaderWidth;x+=40)
        {
            tint+=image.GetPixel(x,14);
            bottom+=image.GetPixel(x,55);
        }
        tint/=32;
        bottom/=32;
        // Fade the first few authored rows in from the extension color.
        // Repeating a patterned row makes vertical streaks on tall displays.
        for(int y=14;y<22;y++)
        for(int x=0;x<HeaderWidth;x++)
            image.SetPixel(x,y,tint.Lerp(image.GetPixel(x,y),(y-14)/8f));
        for(int y=38;y<=55;y++)
        {
            float lift=.24f*Mathf.SmoothStep(0,1,(y-38)/17f);
            for(int x=0;x<HeaderWidth;x++)
                image.SetPixel(x,y,image.GetPixel(x,y).Lerp(tint,lift));
        }
        Color EdgeShade(Color color,float x)
        {
            float edge=Mathf.SmoothStep(.48f,1,Math.Abs(x*2-1));
            return color.Lerp(new Color(0,.11f,.16f,color.A),edge*.16f);
        }
        for(int y=14;y<=55;y++)
        for(int x=0;x<HeaderWidth;x++)
            image.SetPixel(x,y,EdgeShade(image.GetPixel(x,y),x/(float)(HeaderWidth-1)));
        using var lead=Image.CreateEmpty(CapWidth,CapHeight,false,Image.Format.Rgba8);
        using var tail=Image.CreateEmpty(CapWidth,CapHeight,false,Image.Format.Rgba8);
        Color horizon=bottom.Lerp(tint,.30f);
        for(int y=0;y<CapHeight;y++)
        {
            float t=Mathf.SmoothStep(0,1,y/(float)(CapHeight-1));
            for(int x=0;x<CapWidth;x++)
            {
                float u=x/(float)(CapWidth-1);
                lead.SetPixel(x,y,EdgeShade(tint.Lerp(bottom,.12f*(1-t)),u));
                var edge=image.GetPixel(x*HeaderWidth/CapWidth,55);
                tail.SetPixel(x,y,edge.Lerp(EdgeShade(horizon,u),t));
            }
        }
        return new FooterArtwork(ImageTexture.CreateFromImage(image),ImageTexture.CreateFromImage(lead),ImageTexture.CreateFromImage(tail));
    }
    public Rect2 SafeArea;
    private bool Portrait => Size.Y>Size.X;
    // Grow the iPhone's content column by half of the extra safe width.
    // The remaining width stays available to the scene and ribbon artwork.
    internal const float PortraitReferenceWidth=440, LandscapeReferenceWidth=828;
    public Rect2 ContentArea
    {
        get
        {
            float reference=Portrait?PortraitReferenceWidth:LandscapeReferenceWidth;
            float spare=SafeArea.Size.X-reference;
            if(spare<=0)return SafeArea;
            float width=reference+Math.Min(180,spare/2);
            return new Rect2(SafeArea.GetCenter().X-width/2,SafeArea.Position.Y,width,SafeArea.Size.Y);
        }
    }
    public float HeaderScale => Math.Min(Portrait?.55f:.75f,ContentArea.Size.X/800f);
    // Only a tall portrait cutout needs the tinted extension. Shallow
    // tablet and bezel insets still constrain interactive content.
    private const float TallPortraitInset=40;
    public float HeaderTop => Portrait && SafeArea.Position.Y>=TallPortraitInset ? SafeArea.Position.Y : 0;
    internal float HeaderRuleBottom => HeaderTop+29*HeaderScale;
    public float BodyTop => Math.Max(SafeArea.Position.Y,HeaderTop+36*HeaderScale);
    internal const float DefaultFooterHeight=52;
    internal const float FooterControlHeight=44;
    private int LogoSourceWidth => Wa2GameData.Current?.IsSpecialContents == true ? 208 : 64;
    internal float LeafWidth => LogoSourceWidth * .75f;
    internal float SafeFooterDepth { get; set; }=FooterControlHeight;
    internal float LeafCenter { get; set; }
    internal float FooterArtworkLift { get; set; }
    internal static bool LeftHandedControls => Wa2EngineMain.Engine?.Prefs.GetConfig("dock_left_handed")==1;
    internal bool LeftHandedFooter { get; set; }
    internal Vector2 FooterPosition(Vector2 position,float width) => LeftHandedFooter
        ? new Vector2(2*ContentArea.GetCenter().X-position.X-width,position.Y) : position;
    public float FooterHeight => Math.Max(DefaultFooterHeight,SafeFooterDepth + Size.Y - SafeArea.End.Y)+FooterArtworkLift+
        (ControllerPromptRow?ControllerPromptHeight:0);
    internal const float ControllerPromptHeight=32;
    internal bool ControllerPromptRow;
    internal float ControllerPromptTop=>SafeArea.End.Y-ControllerPromptHeight;
    internal float ContentFooterHeight=>FooterHeight;

    public override void _Draw()
    {
        if (Header == null || Footer == null || Size.X <= 0) return;
        float s = HeaderScale, w = Size.X, h = Size.Y;
        var content=ContentArea;
        float headerTop=HeaderTop;
        var header=headerTop>0?CutoutHeaders.GetValue(Header,texture=>PrepareHeader(texture,true)):
            !Portrait?Headers.GetValue(Header,texture=>PrepareHeader(texture,false)):null;
        var strip=header?.Strip??Header;
        float[] sx = { 0, 32, 320, 928, 1248, 1280 };
        float[] dx = { 0, content.Position.X + 32*s, content.Position.X + 320*s,
            content.End.X - 352*s, content.End.X - 32*s, w };
        for (int x=0;x<5;x++)
        {
            float width=dx[x+1]-dx[x],sourceWidth=sx[x+1]-sx[x];
            if(header?.Cap is {} cap)
                DrawTextureRectRegion(cap,new Rect2(dx[x],0,width,headerTop+.25f),
                    new Rect2(sx[x]*CapWidth/HeaderWidth,0,sourceWidth*CapWidth/HeaderWidth,CapHeight));
            DrawTextureRectRegion(strip,new Rect2(dx[x],headerTop,width,36*s),new Rect2(sx[x],0,sourceWidth,36));
        }
        s=0.75f;
        // Extend the color above the source wave while leaving its vertical
        // scale alone. A short blend carries the actual opening row into it.
        float[] fx={0,640-LogoSourceWidth/2,640+LogoSourceWidth/2,1280};
        float logoCenter=FooterArtworkLift>0?Size.X/2:FooterPosition(new Vector2(LeafCenter,0),0).X;
        float[] tx={0,logoCenter-LeafWidth/2,logoCenter+LeafWidth/2,w};
        // Align the original embedded Leaf logo with the safe footer controls.
        // Carry the final dark row through the home-indicator inset.
        float top=h-FooterHeight,waveY=SafeArea.End.Y-44.5f-FooterArtworkLift-
            (ControllerPromptRow?ControllerPromptHeight:0),waveEnd=waveY+42*s;
        var artwork=Footers.GetValue(Footer,PrepareFooter);
        DrawTextureRect(artwork.Lead,new Rect2(0,top,w,waveY-top+.5f),false);
        DrawTextureRectRegion(Footer,new Rect2(0,top-1.5f,w,1.5f),new Rect2(0,12,1280,2));
        for(int x=0;x<3;x++)
        {
            float width=tx[x+1]-tx[x],sourceWidth=fx[x+1]-fx[x];
            DrawTextureRectRegion(artwork.Wave,new Rect2(tx[x],waveY,width,waveEnd-waveY),
                new Rect2(fx[x],14,sourceWidth,42));
            DrawTextureRectRegion(artwork.Tail,new Rect2(tx[x],waveEnd,width,h-waveEnd),
                new Rect2(fx[x]*CapWidth/HeaderWidth,0,sourceWidth*CapWidth/HeaderWidth,CapHeight));
        }
    }
}

internal static class Wa2FooterTexture
{
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,Texture2D> Enhanced=new();
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,Texture2D> Original=new();
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,Texture2D> JapaneseDefaults=new();

    internal static Texture2D Source(Texture2D texture) =>
        texture!=null && Original.TryGetValue(texture,out var source)?source:texture;

    internal static Texture2D DefaultSheet(Texture2D sheet)
    {
        if(!Wa2MenuText.Japanese)return sheet;
        return JapaneseDefaults.GetValue(sheet,source=>{
            using var image=source.GetImage();
            image.Convert(Image.Format.Rgba8);
            using var lettering=Wa2MenuTypography.RasterizeCapitals(Wa2MenuText.Display("DEFAULT"),.46f);
            const int width=64,height=24;
            for(int y=0;y<height*3;y+=height)
            {
                var cell=new Rect2I(0,y,width,height);
                using var original=image.GetRegion(cell);
                var bounds=original.GetUsedRect();
                if(!bounds.HasArea())continue;
                var ink=Colors.Transparent;
                for(int row=bounds.Position.Y;row<bounds.End.Y;row++)
                for(int x=bounds.Position.X;x<bounds.End.X;x++)
                {
                    var sample=original.GetPixel(x,row);
                    if(sample.A*sample.V>ink.A*ink.V)ink=sample;
                }
                using var word=(Image)lettering.Duplicate();
                int inkWidth=Math.Min(bounds.Size.X,Mathf.RoundToInt(bounds.Size.Y*word.GetWidth()/(float)word.GetHeight()));
                word.Resize(Math.Max(1,inkWidth),bounds.Size.Y,Image.Interpolation.Lanczos);
                image.FillRect(cell,Colors.Transparent);
                for(int row=0;row<word.GetHeight();row++)
                for(int x=0;x<word.GetWidth();x++)
                    image.SetPixel(bounds.End.X-word.GetWidth()+x,y+bounds.Position.Y+row,new Color(ink,ink.A*word.GetPixel(x,row).A));
            }
            image.FixAlphaEdges();
            return ImageTexture.CreateFromImage(image);
        });
    }

    internal static Texture2D DefaultButton(Texture2D artwork)
    {
        if(!Wa2MenuText.Japanese || artwork is not AtlasTexture atlas)return artwork;
        return new AtlasTexture {Atlas=DefaultSheet(atlas.Atlas),Region=atlas.Region,Margin=atlas.Margin,FilterClip=atlas.FilterClip};
    }

    internal static Texture2D Upscale(Texture2D texture)
    {
        if(texture==null || Original.TryGetValue(texture,out _))return texture;
        return Enhanced.GetValue(texture,source=>{
            using var image=ReadArtwork(source);
            image.Convert(Image.Format.Rgba8);
            image.FixAlphaEdges();
            image.Resize(image.GetWidth()*3,image.GetHeight()*3,Image.Interpolation.Lanczos);
            var enlarged=ImageTexture.CreateFromImage(image);
            // Keep the original metrics for focus glyphs, alignment and hit targets.
            enlarged.SetSizeOverride((Vector2I)source.GetSize());
            Original.Add(enlarged,source);
            return enlarged;
        });
    }

    internal static Image ReadArtwork(Texture2D source)
    {
        if(source is not AtlasTexture atlas || atlas.Margin==default)return source.GetImage();
        using var sheet=atlas.Atlas.GetImage();
        var bounds=(Rect2I)atlas.Region;
        var size=(Vector2I)atlas.GetSize();
        var padded=Image.CreateEmpty(size.X,size.Y,false,sheet.GetFormat());
        padded.BlitRect(sheet,bounds,(Vector2I)atlas.Margin.Position);
        return padded;
    }
}

public partial class BasePage
{
    protected Wa2MobileMenuFrame MobileFrame;
    private const float FooterExitWidth=68;
    private const float FooterEdgeInset=8;
    protected bool UsesControllerFooter=>_leftControllerFooter!=null && Wa2ControllerSettings.ControllerFooter;

    // Measure the existing footer in one coordinate system. Reflect the
    // touch targets at placement time, keeping their lettering and glyphs upright.
    private Vector2 TouchFooterPosition(Vector2 position,float width) =>
        UsesControllerFooter ? position : MobileFrame.FooterPosition(position,width);
    private Rect2 StandardFooterBounds(Wa2Button button) =>
        new(TouchFooterPosition(button.Position,button.Size.X),button.Size);
    private void PlaceTouchFooter(Wa2Button button,Vector2 position,float width)
    {
        button.Position=TouchFooterPosition(position,width);
        button.Size=new Vector2(width,Wa2MobileMenuFrame.FooterControlHeight);
    }
    private const int ExitCaptionLeft=1, ExitCaptionRight=28;
    private const int ReturnCaptionExtension=12;
    private Wa2Button _returnToTitle;
    protected Wa2Button TouchBackButton {get;private set;}
    private Wa2SettingsControllerFooter _leftControllerFooter;
    internal Wa2Button ControllerTitleButton=>_returnToTitle;
    private sealed record FooterStates(Texture2D Normal,Texture2D Hover,Texture2D Pressed,Texture2D Disabled,Texture2D Focused)
    {
        public void Apply(Wa2Button button)
        {
            button.TextureNormal=Wa2FooterTexture.Upscale(Normal);button.HoverArtwork=Wa2FooterTexture.Upscale(Hover);
            button.TexturePressed=Wa2FooterTexture.Upscale(Pressed);button.TextureDisabled=Wa2FooterTexture.Upscale(Disabled);
            button.TextureFocused=Wa2FooterTexture.Upscale(Focused);
        }
    }
    private FooterStates _titleStates,_replayStates;

    private static Texture2D DeriveReturnArtwork(Texture2D texture,bool replay)
    {
        if(Wa2FooterTexture.Source(texture) is not AtlasTexture state)return texture;
        using var atlas=state.Atlas.GetImage();
        atlas.Convert(Image.Format.Rgba8);
        var cell=(Vector2I)state.Region.Position;
        int height=state.GetHeight();
        using var replayCaption=replay?ReplayCaption(atlas,cell,height):null;
        int frameLeft=replayCaption?.GetWidth()??29+ReturnCaptionExtension;
        int extension=frameLeft-29;
        using var output=Image.CreateEmpty(state.GetWidth()+extension,height,false,Image.Format.Rgba8);
        if(replayCaption!=null)
            output.BlitRect(replayCaption,new Rect2I(Vector2I.Zero,replayCaption.GetSize()),Vector2I.Zero);
        output.BlitRect(atlas,new Rect2I(cell+new Vector2I(29,0),new Vector2I(state.GetWidth()-29,height)),
            new Vector2I(frameLeft,0));

        if(replay)
        {
            // The original pressed state fills the square under the arrow.
            // Rotate the insert intact so that fill and its opacity survive.
            var inset=new Vector2I(35,4);
            using var insert=atlas.GetRegion(new Rect2I(cell+inset,new Vector2I(15,15)));
            insert.Rotate90(ClockDirection.Clockwise);
            output.BlitRect(insert,new Rect2I(Vector2I.Zero,insert.GetSize()),inset+new Vector2I(extension,0));
        }
        else
        {
            // Rotate only the down glyph. The outer pixels of the cell include
            // frame glow in the held state, which must stay on the frame.
            var glyphCell=new Rect2I(cell+new Vector2I(36,6),new Vector2I(13,13));
            using var arrow=atlas.GetRegion(glyphCell);
            arrow.Rotate90(ClockDirection.Clockwise);
            var interior=new Rect2I(34+extension,4,17,17);
            output.FillRect(interior,Colors.Transparent);
            var glyph=arrow.GetUsedRect();
            if(glyph.HasArea())
                output.BlitRect(arrow,glyph,interior.Position+(interior.Size-glyph.Size)/2);
            // EXIT supplies T, I and E. DEFAULT has the matching authored L
            // in the same face and baseline, with a cell for each state.
            using var defaults=Wa2Resource.GetTgaImage("sys_03030.tga").GetImage();
            defaults.Convert(Image.Format.Rgba8);
            const int captionWidth=38, captionTop=12;
            using var caption=Image.CreateEmpty(captionWidth,height,false,Image.Format.Rgba8);
            int x=0;
            void CopyStroke(Image source,Vector2I origin,int sx,int y,int strokeWidth,int strokeHeight,int inset=0,bool overlay=false)
            {
                var stroke=new Rect2I(origin+new Vector2I(sx,y),new Vector2I(strokeWidth,strokeHeight));
                var destination=new Vector2I(x+inset,y);
                if(overlay)caption.BlendRect(source,stroke,destination);
                else caption.BlitRect(source,stroke,destination);
            }
            // Slice around the strokes to exclude glow from neighbouring
            // letters in the baked words. Keep the real cap and antialiasing.
            void CopyT(int inset=0)
            {
                CopyStroke(atlas,cell,20,0,9,15,inset,overlay:inset!=0);
                CopyStroke(atlas,cell,22,15,4,height-15,2+inset);
                x+=9;
            }
            CopyT();
            CopyStroke(atlas,cell,17,0,3,height);x+=3;
            int secondT=x;x+=9;
            var defaultCell=new Vector2I(0,cell.Y);
            CopyStroke(defaults,defaultCell,47,0,4,19);
            CopyStroke(defaults,defaultCell,47,19,8,height-19);x+=8;
            CopyStroke(atlas,cell,0,0,9,height);
            // Place the shifted cap over the edge of L without clipping either glyph.
            x=secondT;
            CopyT(inset:1);
            // Keep the authored strokes at their natural widths and baseline.
            caption.FixAlphaEdges();
            using var tunedCaption=caption.GetRegion(new Rect2I(0,captionTop,captionWidth,height-captionTop));
            var inkBounds=tunedCaption.GetUsedRect();
            output.BlitRect(tunedCaption,inkBounds,
                new Vector2I(ExitCaptionRight+ReturnCaptionExtension-inkBounds.Size.X,captionTop+inkBounds.Position.Y));
        }
        output.FixAlphaEdges();
        return ImageTexture.CreateFromImage(output);
    }

    private static Image ReplayCaption(Image exit,Vector2I exitCell,int height)
    {
        using var defaults=Wa2Resource.GetTgaImage("sys_03030.tga").GetImage();
        defaults.Convert(Image.Format.Rgba8);
        int defaultY=exitCell.Y;
        using var bowl=Image.CreateEmpty(9,height,false,Image.Format.Rgba8);
        // The upper half of the original D supplies the round bowl and stem
        // for P. Reflect the bowl to close it without resizing the artwork.
        bowl.BlitRect(defaults,new Rect2I(4,defaultY+12,9,4),new Vector2I(0,12));
        for(int row=0;row<3;row++)
            bowl.BlitRect(defaults,new Rect2I(4,defaultY+15-row,9,1),new Vector2I(0,16+row));
        bowl.BlitRect(exit,new Rect2I(exitCell+new Vector2I(17,15),new Vector2I(3,8)),new Vector2I(0,15));

        // Keep the native advances and baseline. These are atlas coordinates,
        // and the completed word grows to its bitmap width before the frame.
        const int r=0,e=9,p=17,l=26,a=35,y=44;
        var caption=Image.CreateEmpty(y+10,height,false,Image.Format.Rgba8);
        var bowlBounds=new Rect2I(Vector2I.Zero,bowl.GetSize());
        caption.BlitRect(bowl,bowlBounds,new Vector2I(r,0));
        caption.BlendRect(exit,new Rect2I(exitCell+new Vector2I(12,17),new Vector2I(5,6)),new Vector2I(r+4,17));
        caption.BlitRect(exit,new Rect2I(exitCell,new Vector2I(8,height)),new Vector2I(e,0));
        caption.BlitRect(bowl,bowlBounds,new Vector2I(p,0));
        caption.BlitRect(defaults,new Rect2I(47,defaultY+12,4,7),new Vector2I(l,12));
        caption.BlitRect(defaults,new Rect2I(47,defaultY+19,8,4),new Vector2I(l,19));
        // Exclude the adjoining F at the tip of A and the adjoining T above L.
        caption.BlitRect(defaults,new Rect2I(30,defaultY+12,9,7),new Vector2I(a+1,12));
        caption.BlitRect(defaults,new Rect2I(29,defaultY+19,10,4),new Vector2I(a,19));
        caption.BlendRect(exit,new Rect2I(exitCell+new Vector2I(8,12),new Vector2I(9,6)),new Vector2I(y,12));
        caption.BlitRect(exit,new Rect2I(exitCell+new Vector2I(17,18),new Vector2I(3,5)),new Vector2I(y+3,18));
        return caption;
    }

    protected bool UsesCompactRestoreFooter =>
        MobileFrame.Size.Y>MobileFrame.Size.X && MobileFrame.ContentArea.Size.X<390;

    protected void ConfigureTitleShortcut(Rect2 safe,Action request,bool compactFooter=false,bool reserveRestore=true)
    {
        if(_returnToTitle==null)
        {
            FooterStates MatchExit(bool replay)=>new(
                DeriveReturnArtwork(ExitBtn.TextureNormal,replay),DeriveReturnArtwork(ExitBtn.HoverArtwork,replay),
                DeriveReturnArtwork(ExitBtn.TexturePressed,replay),DeriveReturnArtwork(ExitBtn.TextureDisabled,replay),
                DeriveReturnArtwork(ExitBtn.TextureFocused,replay));
            _titleStates=MatchExit(false);_replayStates=MatchExit(true);
            _returnToTitle=(Wa2Button)ExitBtn.Duplicate((int)DuplicateFlags.Scripts);
            _returnToTitle.Name="ReturnToTitle";
            _returnToTitle.SelfModulate=Colors.White;
            AddChild(_returnToTitle);
            Wa2ControllerPrompt.Attach(_returnToTitle,Wa2ControllerAction.Title);
            _returnToTitle.Pressed+=()=>{
                if(AnimationPlayer.IsPlaying() || _engine.UiMgr.Transition.Busy ||
                    !_engine.UiMgr.UiQueue.TryPeek(out var top) || top!=this)return;
                request();
            };
        }
        _returnToTitle.Visible=_engine.State==Wa2EngineMain.GameState.GAME;
        bool replay=_engine.ReplayMode>0;
        var states=replay?_replayStates:_titleStates;
        if(Wa2FooterTexture.Source(_returnToTitle.TextureNormal)!=Wa2FooterTexture.Source(states.Normal))states.Apply(_returnToTitle);
        _returnToTitle.Disabled=ExitBtn.Disabled;
        _returnToTitle.AccessibilityName=replay?"Return to Scene Replay":"Return to title";
        float exitSourceWidth=ExitBtn.TextureNormal.GetWidth(),titleSourceWidth=_returnToTitle.TextureNormal.GetWidth();
        float defaultScale=FooterExitWidth/ExitBtn.TextureNormal.GetWidth();
        float exitWidth=defaultScale*exitSourceWidth;
        if(compactFooter && _returnToTitle.Visible && !UsesControllerFooter)
        {
            float leafRight=MobileFrame.Size.X/2+MobileFrame.LeafWidth/2+8;
            float room=safe.End.X-FooterEdgeInset-leafRight-FooterEdgeInset;
            exitWidth=Math.Clamp(room*exitSourceWidth/(exitSourceWidth+titleSourceWidth-ExitCaptionLeft),44,exitWidth);
        }
        var exitPosition=new Vector2(safe.End.X-FooterEdgeInset-exitWidth,ExitBtn.Position.Y);
        PlaceTouchFooter(ExitBtn,exitPosition,exitWidth);
        var exitPrompt=ExitBtn.GetNode<Wa2ControllerPrompt>("ControllerPrompt");
        var titlePrompt=_returnToTitle.GetNode<Wa2ControllerPrompt>("ControllerPrompt");
        exitPrompt.Shortcut=()=>SettingsShortcut(Wa2ControllerAction.Back);
        titlePrompt.Shortcut=()=>SettingsShortcut(Wa2ControllerAction.Title);
        float scale=exitWidth/exitSourceWidth;
        float width=scale*titleSourceWidth;
        // Let the transparent first column of EXIT count toward the gap.
        // TITLE's visible right edge then has the same clearance as EXIT's.
        float gap=FooterEdgeInset-ExitCaptionLeft*scale;
        PlaceTouchFooter(_returnToTitle,exitPosition-new Vector2(gap+width,0),width);
        float leafCenter=UsesControllerFooter?MobileFrame.Size.X/2:PreferredFooterLeafCenter();
        if(!UsesControllerFooter && reserveRestore && this is not Wa2MobileExtrasMenu { IsControllerBindings:true })
        {
            var (restore,trim)=RestoreDefaultsLayout(safe,_engine.UiMgr.OptionsMenu.RestoreDefaultsArtwork,legacy:true);
            if(trim.HasValue)
                leafCenter=Math.Min(leafCenter,restore.Position.X-MobileFrame.LeafWidth/2-RestoreGap);
        }
        if(MobileFrame.LeafCenter!=leafCenter)
        {
            MobileFrame.LeafCenter=leafCenter;
            MobileFrame.QueueRedraw();
        }

    }
    private const float RestorePreferredWidth=222,RestoreMinimumInlineWidth=154,RestoreGap=Wa2ControllerPrompt.FooterGap,RestoreShortcutSpace=32;
    private sealed record FooterInk(Rect2I Bounds);
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,FooterInk> FooterInkBounds=new();

    private static Rect2I GetFooterInk(Texture2D texture) => FooterInkBounds.GetValue(Wa2FooterTexture.Source(texture), source =>
    {
        using var image=Wa2FooterTexture.ReadArtwork(source);
        return new FooterInk(image.GetUsedRect());
    }).Bounds;

    private Rect2 PlacedFooterInk(Wa2Button button) =>
        FooterInkInBounds(button.TextureNormal,StandardFooterBounds(button));

    private static Rect2 FooterInkInBounds(Texture2D texture,Rect2 bounds)
    {
        var nativeSize=texture.GetSize();
        float scale=Math.Min(bounds.Size.X/nativeSize.X,bounds.Size.Y/nativeSize.Y);
        var ink=GetFooterInk(texture);
        var origin=bounds.GetCenter()-nativeSize*scale/2;
        return new Rect2(origin+(Vector2)ink.Position*scale,(Vector2)ink.Size*scale);
    }

    internal bool UsesExtrasController => MobileFrame!=null && this is (CGModeMenu or SceneReplayMenu or BgmModeMenu or VoiceMessageMenu);
    private bool _controllerFooterMode;
    protected bool FooterMatchesInput=>_controllerFooterMode==UsesControllerFooter &&
        MobileFrame?.LeftHandedFooter==Wa2MobileMenuFrame.LeftHandedControls;
    private JoyButton SettingsShortcut(Wa2ControllerAction action) =>
        (UsesExtrasController || this is (OptionsMenu or LoadSaveMenu or BackLogMenu or NovelBackLogMenu or Wa2MobileExtrasMenu { IsControllerBindings:true }))?
            Wa2ControllerSettings.OptionsButton(action):Wa2ControllerSettings.Button(action);

    private float PreferredFooterLeafCenter() => _returnToTitle.Visible
        ? Math.Min(MobileFrame.Size.X/2,StandardFooterBounds(_returnToTitle).Position.X-MobileFrame.LeafWidth/2-RestoreGap)
        : MobileFrame.Size.X/2;

    protected void PlaceSecondaryBack(bool visible,Action back)
    {
        visible &= !Wa2ControllerSettings.ControllerPresent;
        if(TouchBackButton==null && visible)
        {
            Texture2D Artwork(Texture2D state)=>state==null?null:Wa2ControllerPrompt.DeriveFooterPrompt(state,
                Wa2MenuText.Japanese?"戻る":"BACK",pointingLeft:true);
            TouchBackButton=new Wa2Button {Name="BackToParentPage",IgnoreTextureSize=true,ZIndex=ExitBtn.ZIndex,
                StretchMode=ExitBtn.StretchMode,ClickStream=Wa2Resource.GetSeStream(9213),AccessibilityName=Wa2MenuText.Display("Back")};
            new FooterStates(Artwork(ExitBtn.TextureNormal),Artwork(ExitBtn.HoverArtwork),Artwork(ExitBtn.TexturePressed),
                Artwork(ExitBtn.TextureDisabled),Artwork(ExitBtn.TextureFocused)).Apply(TouchBackButton);
            AddChild(TouchBackButton);
            TouchBackButton.Pressed+=back;
        }
        if(TouchBackButton==null)return;
        if(!visible && TouchBackButton.Visible)TouchBackButton.CancelHeldPhonePress();
        TouchBackButton.Visible=visible;
        if(!visible)return;
        float scale=ExitBtn.Size.X/ExitBtn.TextureNormal.GetWidth();
        var exit=StandardFooterBounds(ExitBtn);
        float backWidth=TouchBackButton.TextureNormal.GetWidth()*scale;
        var backPosition=exit.Position-new Vector2(FooterEdgeInset+backWidth,0);
        PlaceTouchFooter(TouchBackButton,backPosition,backWidth);
        if(_returnToTitle is {Visible:true})
            PlaceTouchFooter(_returnToTitle,backPosition-new Vector2(FooterEdgeInset+_returnToTitle.Size.X,0),_returnToTitle.Size.X);
        float leftmost=_returnToTitle is {Visible:true}?StandardFooterBounds(_returnToTitle).Position.X:backPosition.X;
        MobileFrame.LeafCenter=Math.Min(MobileFrame.LeafCenter,leftmost-MobileFrame.LeafWidth/2-RestoreGap);
        PlaceFooterMusic(MobileFrame.ContentArea,MobileFrame.ControllerPromptRow?Wa2MobileMenuFrame.ControllerPromptHeight:0);
        MobileFrame.QueueRedraw();
    }

    private (Rect2 Bounds, int? GroupTrim) RestoreDefaultsLayout(Rect2 content,Texture2D original,bool legacy=false)
    {
        const float height=Wa2MobileMenuFrame.FooterControlHeight;
        if(UsesControllerFooter && !legacy)return (_leftControllerFooter.RestoreBounds,null);
        var exit=StandardFooterBounds(ExitBtn);
        if(MobileFrame.Size.Y>MobileFrame.Size.X)
        {
            // Restore sits entirely within the ribbon above the action row.
            float width=Math.Min(UsesCompactRestoreFooter?140:206,content.Size.X-24);
            return (new Rect2(exit.End.X-width-RestoreShortcutSpace,exit.Position.Y-height+6,width,height),null);
        }
        var preceding=_returnToTitle.Visible?_returnToTitle:TouchBackButton is {Visible:true}?TouchBackButton:ExitBtn;
        float right=StandardFooterBounds(preceding).Position.X-RestoreGap-RestoreShortcutSpace;
        float leafCenter=PreferredFooterLeafCenter();
        float left=leafCenter+MobileFrame.LeafWidth/2+RestoreGap;
        if(_returnToTitle.Visible && TouchBackButton is not {Visible:true} && original is AtlasTexture)
        {
            var title=PlacedFooterInk(_returnToTitle);
            float gap=PlacedFooterInk(ExitBtn).Position.X-title.End.X;
            float groupEnd=Math.Min(StandardFooterBounds(_returnToTitle).Position.X,title.Position.X-gap)-RestoreShortcutSpace;
            int sourceWidth=original.GetWidth(), inkWidth=GetFooterInk(original).End.X;
            float retained=inkWidth/(float)sourceWidth;
            float minWidth=RestoreMinimumInlineWidth*retained;
            float previousWidth=Math.Clamp(right-left,RestoreMinimumInlineWidth,RestorePreferredWidth);
            float width=Math.Min(previousWidth*retained,groupEnd-left);
            // Give narrow landscape a compact button in the same group if
            // there is still room for the music label and the Leaf mark.
            float musicAndLeaf=content.Position.X+112+MobileFrame.LeafWidth+2*RestoreGap;
            if(width<minWidth && groupEnd-musicAndLeaf>=minWidth)width=minWidth;
            // Omit the invisible columns after Restore so the painted gap
            // matches Title/Exit without overlapping either touch target.
            if(width>=minWidth && retained>0)
                return (new Rect2(groupEnd-width,ExitBtn.Position.Y,width,height),sourceWidth-inkWidth);
        }
        float available=right-left;
        if(available>=RestoreMinimumInlineWidth)
        {
            float width=Math.Min(RestorePreferredWidth,available);
            return (new Rect2(right-width,ExitBtn.Position.Y,width,height),null);
        }
        if(MobileFrame.Size.Y<=360)
        {
            // At compact landscape height, use the space beside the music
            // on the same ribbon row so the scrolling page retains its height.
            float end=leafCenter-MobileFrame.LeafWidth/2-RestoreGap;
            float space=end-content.Position.X-112;
            if(space>=120+RestoreShortcutSpace)
            {
                float width=Math.Min(156,space-RestoreShortcutSpace);
                return (new Rect2(end-width-RestoreShortcutSpace,ExitBtn.Position.Y,width,height),null);
            }
        }
        // The compact row has a 44-point target, with its visible ink above
        // the Leaf mark and its full width clear of the footer actions.
        float stackedWidth=Math.Min(184,right-content.Position.X-RestoreGap);
        return (new Rect2(right-stackedWidth,ExitBtn.Position.Y-34,stackedWidth,height),null);
    }
    protected void FitSettingsFooter(Rect2 content,bool restore)
    {
        var frame=MobileFrame;
        frame.ControllerPromptRow=UsesControllerFooter;
        float musicOffset=0;
        float depth=Wa2MobileMenuFrame.FooterControlHeight;
        if(UsesControllerFooter)
        {
            frame.LeafCenter=frame.Size.X/2;
            _leftControllerFooter.Arrange(_returnToTitle,restore);
            musicOffset=Wa2MobileMenuFrame.ControllerPromptHeight;
        }
        else if(restore)
        {
            float top=RestoreDefaultsLayout(content,_engine.UiMgr.OptionsMenu.RestoreDefaultsArtwork).Bounds.Position.Y;
            depth=content.End.Y-top+4;
        }
        else if(this is OptionsMenu or Wa2MobileExtrasMenu)
            depth=content.End.Y-ExitBtn.Position.Y+4;
        frame.SafeFooterDepth=depth;
        PlaceFooterMusic(content,musicOffset);
        frame.QueueRedraw();
    }

    protected void PlaceRestoreDefaults(Wa2Button button,Rect2 content,Texture2D original)
    {
        var (target,groupTrim)=RestoreDefaultsLayout(content,original);
        int rightTrim=groupTrim.GetValueOrDefault();
        var position=target.Position;
        if(!Wa2ControllerSettings.ControllerFooter)position.X+=RestoreShortcutSpace;
        if(MobileFrame.Size.Y>MobileFrame.Size.X)position.Y-=MobileFrame.FooterArtworkLift;
        button.Position=TouchFooterPosition(position,target.Size.X);
        button.Size=target.Size;
        Texture2D artwork=original;
        bool inline=target.Position.Y==ExitBtn.Position.Y;
        bool portrait=MobileFrame.Size.Y>MobileFrame.Size.X;
        if(!UsesControllerFooter && (inline || portrait) && original is AtlasTexture atlas)
        {
            var exitArt=ExitBtn.TextureNormal;
            var exitInk=GetFooterInk(exitArt).End;
            var restoreInk=GetFooterInk(original).End;
            float exitScale=ExitBtn.Size.X/exitArt.GetWidth();
            float restoreScale=target.Size.X/(original.GetWidth()-rightTrim);
            int trim=rightTrim,pad;
            if(inline)
            {
                float exitBottom=(exitInk.Y-exitArt.GetHeight()/2f)*exitScale;
                float restoreBottom=(restoreInk.Y-original.GetHeight()/2f)*restoreScale;
                pad=Mathf.RoundToInt(2*(exitBottom-restoreBottom)/restoreScale);
            }
            else
            {
                // Shift only transparent padding so the painted ends align.
                int trailing=original.GetWidth()-restoreInk.X;
                float exitTrailing=(exitArt.GetWidth()-exitInk.X)*exitScale;
                trim=Math.Clamp(Mathf.RoundToInt(trailing-exitTrailing/restoreScale),0,trailing);
                pad=Mathf.RoundToInt(12/restoreScale);
            }
            if(trim!=0 || pad!=0)
            {
                var region=new Rect2(atlas.Region.Position,atlas.Region.Size-new Vector2(trim,0));
                int preserveWidth=inline?0:trim;
                var margin=new Rect2(MobileFrame.LeftHandedFooter?0:preserveWidth,Math.Max(0,pad),preserveWidth,Math.Abs(pad));
                artwork=Wa2FooterTexture.Source(button.TextureNormal) is AtlasTexture current && current.Atlas==atlas.Atlas && current.Region==region && current.Margin==margin
                    ? current
                    : new AtlasTexture {Atlas=atlas.Atlas,Region=region,Margin=margin,FilterClip=atlas.FilterClip};
            }
        }
        button.ActionMode=BaseButton.ActionModeEnum.Release;
        var enhanced=Wa2FooterTexture.Upscale(artwork);
        if(button.TextureNormal!=enhanced)button.TextureNormal=enhanced;
        if(button.HoverArtwork!=enhanced)button.HoverArtwork=enhanced;
        if(button.TextureDisabled!=enhanced)button.TextureDisabled=enhanced;
        if(MobileFrame.LeftHandedFooter && !UsesControllerFooter && !inline)
        {
            float exitLeft=FooterInkInBounds(ExitBtn.TextureNormal,ExitBtn.GetRect()).Position.X;
            float defaultLeft=FooterInkInBounds(enhanced,button.GetRect()).Position.X;
            button.Position=new Vector2(Math.Max(content.Position.X,button.Position.X+exitLeft-defaultLeft),button.Position.Y);
        }
        button.TextureFocused=null;
        Wa2ControllerPrompt.AttachRestore(button,ExitBtn);
        if(original is AtlasTexture source && artwork is AtlasTexture fitted && source.Atlas.GetHeight()>=72 &&
            (Wa2FooterTexture.Source(button.TexturePressed) is not AtlasTexture press || press.Region.Position!=fitted.Region.Position+new Vector2(0,48) ||
             press.Region.Size!=fitted.Region.Size || press.Margin!=fitted.Margin)) {
            button.TexturePressed=Wa2FooterTexture.Upscale(new AtlasTexture {Atlas=source.Atlas,Region=new Rect2(fitted.Region.Position+new Vector2(0,48),fitted.Region.Size),
                Margin=fitted.Margin,FilterClip=fitted.FilterClip});
        }
    }
    public bool UsesSharedMobileLayout => MobileFrame != null;
    protected Rect2 FitBacklogPanel(Vector2 viewport,float landscapeWidth)
    {
        var content=MobileFrame.ContentArea;
        bool portrait=viewport.Y>viewport.X;
        float width=portrait?content.Size.X:Math.Min(landscapeWidth,content.Size.X);
        float center=content.GetCenter().X;
        float top=portrait?MobileFrame.BodyTop:MobileFrame.HeaderRuleBottom;
        return new Rect2(center-width/2,top,width,viewport.Y-MobileFrame.ContentFooterHeight-top);
    }
    protected static Rect2 CenterPageControls(Rect2 content,float viewportCenter,float y,float preferredWidth)
    {
        float width=Math.Min(preferredWidth,content.Size.X);
        return new Rect2(Mathf.Clamp(viewportCenter-width/2,content.Position.X,content.End.X-width),y,width,44);
    }
    protected static float OptionsGuideHeight(Vector2 viewport) => viewport.X >= viewport.Y && viewport.Y <= 360 ? 42 : 56;
    public virtual void ConfigureMobileViewport(Vector2 viewport, Rect2 safeArea)=>ConfigureFrame(viewport,safeArea);
    protected void ConfigureFrame(Vector2 viewport,Rect2 safeArea)
    {
        // Leave the game image's 1280x720 transform unchanged. Only the menu
        // becomes a top-level canvas item, while retaining the existing UI stack.
        TopLevel=true; SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        CustomMinimumSize=Vector2.Zero;
        Position=Vector2.Zero; Size=viewport; PivotOffset=viewport/2;
        // The original page animation owns scale while it plays. Refreshing
        // safe areas must not snap it to full size for one frame.
        if(!AnimationPlayer.IsPlaying())Scale=Vector2.One;
        if (MobileFrame == null)
        {
            MobileFrame=new Wa2MobileMenuFrame { MouseFilter=MouseFilterEnum.Ignore, ZIndex=5,
                TextureFilter=TextureFilterEnum.Linear,Header=GetNode<TextureRect>("PageTop").Texture, Footer=GetNode<TextureRect>("PageBottom").Texture };
            AddChild(MobileFrame);
            GetNode<TextureRect>("PageTop").Hide(); GetNode<TextureRect>("PageBottom").Hide();
            if(ExitBtn.HoverArtwork==null && ExitBtn.TextureNormal is AtlasTexture exit && exit.Atlas.GetHeight()>=72)
                ExitBtn.HoverArtwork=new AtlasTexture {Atlas=exit.Atlas,Region=new Rect2(exit.Region.Position+new Vector2(0,24),exit.Region.Size)};
            new FooterStates(ExitBtn.TextureNormal,ExitBtn.HoverArtwork,ExitBtn.TexturePressed,
                ExitBtn.TextureDisabled,ExitBtn.TextureFocused).Apply(ExitBtn);
            Wa2ControllerPrompt.Attach(ExitBtn,Wa2ControllerAction.Back,backCaption:true);
            if(this is (LoadSaveMenu or BackLogMenu or NovelBackLogMenu) || UsesExtrasController)
                ExitBtn.GetNode<Wa2ControllerPrompt>("ControllerPrompt").Shortcut=()=>SettingsShortcut(Wa2ControllerAction.Back);
        }
        if(_leftControllerFooter==null)
        {
            _leftControllerFooter=new Wa2SettingsControllerFooter {Frame=MobileFrame,Exit=ExitBtn,Shortcut=SettingsShortcut};
            AddChild(_leftControllerFooter);
        }
        MobileFrame.Size=viewport; MobileFrame.SafeArea=safeArea;MobileFrame.LeafCenter=viewport.X/2;
        MobileFrame.LeftHandedFooter=Wa2MobileMenuFrame.LeftHandedControls;
        MobileFrame.QueueRedraw();
        var content=MobileFrame.ContentArea;
        ExitBtn.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        PlaceTouchFooter(ExitBtn,new Vector2(content.End.X-FooterExitWidth-FooterEdgeInset,safeArea.End.Y-50),FooterExitWidth);
        ExitBtn.IgnoreTextureSize=true;
        ExitBtn.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered; ExitBtn.ZIndex=6;
        BgmPlayer.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        BgmPlayer.ZIndex=6;
        _controllerFooterMode=UsesControllerFooter;
        FitSettingsFooter(content,false);
        ApplyMobilePageMotion();
    }

    private void PlaceFooterMusic(Rect2 content,float verticalOffset)
    {
        var frame=MobileFrame;
        float left=content.Position.X+12;
        float width=Math.Min(content.Size.X-112,frame.LeafCenter-frame.LeafWidth/2-left-6);
        frame.FooterArtworkLift=0;
        if(frame.LeftHandedFooter && !frame.ControllerPromptRow && frame.Size.Y>frame.Size.X && width<90 &&
            (_returnToTitle is {Visible:true} || TouchBackButton is {Visible:true}))
        {
            // In narrow portrait, lift the artwork rather than squeezing the
            // music ticker between the logo and the three navigation buttons.
            frame.FooterArtworkLift=30;
            var innermost=_returnToTitle is {Visible:true}?_returnToTitle:
                TouchBackButton is {Visible:true}?TouchBackButton:ExitBtn;
            width=Math.Min(StandardFooterBounds(innermost).Position.X,content.GetCenter().X)-left-8;
        }
        float scale=Math.Min(.75f,Math.Max(1,width)/BgmPlayer.FooterWidth);
        BgmPlayer.Size=new Vector2(BgmPlayer.FooterWidth,28);
        BgmPlayer.Scale=Vector2.One*scale;
        var position=new Vector2(left,Math.Min(content.End.Y-34,frame.Size.Y-48)-verticalOffset);
        BgmPlayer.Position=frame.FooterPosition(position,BgmPlayer.FooterWidth*scale);
        BgmPlayer.SetFooterAlignment(frame.LeftHandedFooter);
    }
}
