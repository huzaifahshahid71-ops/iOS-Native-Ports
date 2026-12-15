// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class OptionsMenu
{
    private NinePatchRect _optionDetails;
    private Label _optionDetailText;
    private float _optionGuideDockY;
    private static Texture2D _detailsInk;

    private static Texture2D DetailsInk()
    {
        if(_detailsInk!=null)return _detailsInk;
        using var ramp=Image.CreateEmpty(1,8,false,Image.Format.Rgba8);
        var white=Color.Color8(235,252,253);
        var cyan=Color.Color8(150,232,240);
        for(int y=0;y<8;y++)ramp.SetPixel(0,y,white.Lerp(cyan,y/7f));
        return _detailsInk=ImageTexture.CreateFromImage(ramp);
    }

    private static string Guide(string english,string japanese,string simplified,string traditional) =>
        Wa2GameData.Current?.Language switch {
            "ja"=>japanese,"zh-Hans"=>simplified,"zh-Hant"=>traditional,_=>english};

    private void MakeMobileDetails()
    {
        _optionDetails=CreateOptionsGuide(_sectionMatte,"ClassicOptionsDetails","SettingGuide",out _optionDetailText);
        AddChild(_optionDetails);
    }

    internal static NinePatchRect CreateOptionsGuide(Texture2D atlas,string name,string captionName,out Label text)
    {
        var guide=new NinePatchRect {
            Name=name,ClipContents=true,
            MouseFilter=MouseFilterEnum.Ignore,SelfModulate=new Color(1.12f,1.33f,1.37f),
            Texture=new AtlasTexture { Atlas=atlas,Region=new Rect2(0,432,1024,32),FilterClip=true },
            // Keep the complete Japanese/English caption on its own slice.
            // Extra height and width come from the unprinted body of the strip.
            PatchMarginLeft=260,PatchMarginRight=32,PatchMarginTop=27,PatchMarginBottom=3
        };
        text=new Label {Name=captionName,MouseFilter=MouseFilterEnum.Ignore,
            AutowrapMode=TextServer.AutowrapMode.WordSmart,MaxLinesVisible=2,ClipText=true,
            HorizontalAlignment=HorizontalAlignment.Center,VerticalAlignment=VerticalAlignment.Center};
        text.AddThemeFontOverride("font",Wa2MenuTypography.Context);
        text.AddThemeColorOverride("font_color",Colors.White);
        text.AddThemeColorOverride("font_outline_color",Color.Color8(31,61,67));
        text.AddThemeConstantOverride("outline_size",2);
        text.AddThemeConstantOverride("line_spacing",0);
        var ink=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/menu_caption_ink.gdshader")};
        ink.SetShaderParameter("ink_strip",DetailsInk());
        text.Material=ink;
        var caption=text;
        caption.Draw+=()=>{
            var face=caption.GetThemeFont("font");
            int fontSize=caption.GetThemeFontSize("font_size");
            float pitch=face.GetHeight(fontSize);
            float height=Math.Max(1,caption.GetVisibleLineCount())*pitch;
            float baseline=(caption.Size.Y-height)/2+face.GetAscent(fontSize);
            ink.SetShaderParameter("ink_top",baseline-fontSize*.72f);
            ink.SetShaderParameter("ink_height",fontSize*.72f);
            ink.SetShaderParameter("ink_pitch",pitch);
        };
        guide.AddChild(text);
        return guide;
    }

    private void LayoutMobileDetails(Rect2 bounds)
    {
        _optionDetails.Position=bounds.Position;
        _optionGuideDockY=bounds.Position.Y;
        PlaceMobileDetails();
        SizeOptionsGuide(_optionDetails,_optionDetailText,bounds.Size);
    }

    internal static void SizeOptionsGuide(NinePatchRect guide,Label text,Vector2 size)
    {
        // Keep both cap slices intact. Moving the patch boundary into the
        // left cap would stretch the tail of the bilingual guide heading.
        float minimumWidth=guide.PatchMarginLeft+guide.PatchMarginRight+1;
        float scale=Math.Min(1,size.X/minimumWidth);
        guide.Scale=Vector2.One*scale;
        guide.Size=size/scale;
        const float inset=12, captionBottom=23, lowerMargin=4;
        text.Scale=Vector2.One/scale;
        text.Position=new Vector2(inset,captionBottom)/scale;
        text.Size=size-new Vector2(inset*2,captionBottom+lowerMargin);
        SetOptionsGuideText(text,text.Text);
    }

    internal static void SetOptionsGuideText(Label text,string description)
    {
        description=Wa2MenuText.Display(description);
        text.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Context,description,Wa2MenuText.Japanese));
        text.Text=description;
        int size=text.Size.X>=546?15:text.Size.X<276?12:13;
        for(;size>=10;size--)
        {
            text.AddThemeFontSizeOverride("font_size",size);
            int lines=text.GetLineCount();
            if(lines<=2 && lines*text.GetLineHeight()<=text.Size.Y-2)return;
        }
    }

    private void PlaceMobileDetails()
    {
        if(_optionDetails==null || _optionsScroll==null)return;
        // Follow shorter portrait pages. Full scrollable pages keep a fixed
        // guide below the scroll clip, independent of the current offset.
        float y=_optionGuideDockY;
        if(_optionsViewport.Y>_optionsViewport.X)
            y=Math.Min(y,_optionsScroll.Position.Y+PageList.CustomMinimumSize.Y+4);
        _optionDetails.Position=new Vector2(_optionDetails.Position.X,y);
    }

    private void BindOptionDetail(Control target,string help,string action=null)
    {
        void Describe()
        {
            if(!target.IsVisibleInTree() || PageTransitionBusy || AnimationPlayer.IsPlaying() ||
                !_engine.UiMgr.UiQueue.TryPeek(out var top) || top!=this)return;
            SetOptionsGuideText(_optionDetailText,action==null?help:PhoneSettings.ConfigurationDetail(action,help));
        }
        if(target is Wa2Button wa2Button)wa2Button.DescribeHover+=Describe;
        else if(OS.GetName()!="iOS")target.MouseEntered+=Describe;
        target.FocusEntered+=Describe;
        if(target is BaseButton button)button.Pressed+=Describe;
        else target.GuiInput+=input=>{
            if(input is InputEventMouseButton {ButtonIndex:MouseButton.Left,Pressed:true} ||
               input is InputEventScreenTouch {Pressed:true})Describe();
        };
    }
}
