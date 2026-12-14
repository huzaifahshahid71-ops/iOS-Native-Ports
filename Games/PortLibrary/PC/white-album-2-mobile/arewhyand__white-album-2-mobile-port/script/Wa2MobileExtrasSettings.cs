// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using GDict=Godot.Collections.Dictionary;
using GArray=Godot.Collections.Array;

public partial class Wa2MobileExtrasMenu
{
    private Control _settingsChrome;
    private readonly System.Collections.Generic.List<BaseButton> _controllerRows=new();
    internal System.Collections.Generic.IEnumerable<BaseButton> ControllerRows=>_controllerRows;
    internal bool ControllerSettingsBusy=>PageTransitionBusy || AnimationPlayer.IsPlaying();
    internal Wa2Button ControllerRestoreDefaults { get; private set; }
    private bool HasRestoreFooter=>IsControllerBindings;
    private static readonly Color SupportingInk=Color.Color8(166,204,211);
    private static readonly Color CurrentInk=Color.Color8(255,230,97);

    private static Label MenuText(string text,Font face,int size,Color ink)
    {
        text=Wa2MenuText.Message(text,Wa2MenuText.Japanese);
        var label=new Label {ClipText=true,Text=text,MouseFilter=MouseFilterEnum.Ignore,VerticalAlignment=VerticalAlignment.Center};
        label.AddThemeFontOverride("font",Wa2MenuTypography.ForText(face,text,Wa2MenuText.Japanese));
        label.AddThemeFontSizeOverride("font_size",size);
        label.AddThemeColorOverride("font_color",ink);
        label.AddThemeColorOverride("font_outline_color",Color.Color8(15,41,49,216));
        label.AddThemeConstantOverride("outline_size",1);
        return label;
    }

    private float PlaceMenuCaption(string text,Vector2 position,float width,int size,Color ink,out float centerY)
    {
        const int height=28;
        var caption=new Wa2MenuSmallCaps {Text=text,FontSize=size,Position=position,Size=new Vector2(width,height),
            Tint=ink,InkLift=ink==CurrentInk?OptionsMenu.OptionHeadingInkLift:0};
        if(caption.NaturalWidth<=width-2)
        {
            _content.AddChild(caption);
            centerY=position.Y+caption.InkCenterY();
            return height;
        }
        // Keep long profile and file names at their reading size. A wrapped
        // caption can grow without crowding the button or truncating a name.
        caption.Free();
        centerY=position.Y+Wa2MenuTypography.Heading.GetAscent(size)*.55f;
        return PlaceWrappedText(MenuText(text,Wa2MenuTypography.Heading,size,ink),position,width);
    }
    private Wa2Button SettingsButton(Control parent,string text,string action,Rect2 rect,bool selected,GDict command)
    {
        var button=new Wa2Button {Position=rect.Position,Size=rect.Size,IgnoreTextureSize=true,FocusMode=FocusModeEnum.None,AccessibilityName=text,
            ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)};
        parent.AddChild(button);button.SetMeta("action",action);_buttons.Add(button);
        var art=new Wa2MobileSettingsButtonArt {Button=button,Selected=selected,PlateHeight=30,MouseFilter=MouseFilterEnum.Ignore,
            Base=Wa2Resource.GetTgaImage("sys_03100.tga"),Active=Wa2Resource.GetTgaImage("sys_03201.tga")};button.AddChild(art);
        string icon=command!=null && command.TryGetValue("controllerGlyph",out var glyph)?glyph.AsString():"";
        bool unassigned=command!=null && command.TryGetValue("unassigned",out var unset) && unset.AsBool();
        bool glyphOnly=icon.Length>0 && command.TryGetValue("glyphOnly",out var glyphOnlyValue) && glyphOnlyValue.AsBool();
        bool iconSet=command!=null && command.ContainsKey("iconFamily");
        if(unassigned)text="Unassigned";
        if(iconSet)
        {
            var family=(Wa2ControllerFamily)command["iconFamily"].AsInt32();
            var preview=new Wa2ControllerIconSet {Name="ControllerIconSet",Family=family,Frame=ExitBtn.TextureNormal,
                MouseFilter=MouseFilterEnum.Ignore};
            button.AddChild(preview);
            preview.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        }
        else if(!glyphOnly)
        {
            float gutter=icon.Length>0?25:0;
            var normal=selected?Colors.White:new Color(.48f,.67f,.69f);
            var label=new Wa2MenuSmallCaps {Text=text,FontSize=16,
                Centered=true,Tint=normal,Position=new Vector2(8,0),Size=new Vector2(rect.Size.X-16-gutter,rect.Size.Y)};
            button.AddChild(label);
            button.ButtonDown+=()=>label.Tint=CurrentInk;
            button.ButtonUp+=()=>label.Tint=normal;
        }
        if(icon.Length>0)
        {
            float size=glyphOnly?24:20;
            var badge=new Wa2ControllerBadge {Name="ControllerButtonIcon",Symbol=icon,Boxed=false,HighContrast=glyphOnly,
                Position=new Vector2(glyphOnly?(rect.Size.X-size)/2:rect.Size.X-28,(rect.Size.Y-size)/2),
                Size=new Vector2(size,size),MouseFilter=MouseFilterEnum.Ignore};
            if(command.TryGetValue("liveControllerButton",out var key))badge.LiveButton=(JoyButton)key.AsInt32();
            badge.PreviewDetectedFamily=command.TryGetValue("previewDetectedFamily",out var automatic) && automatic.AsBool();
            badge.UpdateAccessibleName=glyphOnly;
            button.AddChild(badge);
            if(glyphOnly)
            {
                button.ButtonDown+=()=>badge.SetPressed(true);
                button.ButtonUp+=()=>badge.SetPressed(false);
            }
        }
        button.Pressed+=()=>
        {
            if(button.Disabled || !_engine.UiMgr.UiQueue.TryPeek(out var top) || top!=this)return;
            _activatingRow=action;
            try{_activate?.Invoke(command);}
            finally{_activatingRow=null;}
        };
        return button;
    }
    private void ConfigureSettingsChrome()
    {
        var content=MobileFrame.ContentArea;
        ConfigureMobileSettingsTitle(content);
        FitSettingsFooter(content,HasRestoreFooter);
        if(_settingsChrome!=null){RemoveChild(_settingsChrome);_settingsChrome.QueueFree();_settingsChrome=null;}
        ControllerRestoreDefaults=null;
        if(HasRestoreFooter)
        {
            _settingsChrome=new Control {Name="MobileSettingsChrome",MouseFilter=MouseFilterEnum.Ignore};
            AddChild(_settingsChrome);
            CreateSettingsRestore(content,"controller:reset");
        }
        float top=MobileFrame.BodyTop+(_viewport.Y>_viewport.X?112:78);
        _scroll.Position=new Vector2(_scroll.Position.X,top);
        _scroll.Size=new Vector2(_scroll.Size.X,Math.Max(44,_viewport.Y-MobileFrame.ContentFooterHeight-top-10));
        Wa2MenuColumn.Fit(content,_scroll.Size.X).PlaceTrack(_track,top,_scroll.Size.Y);
    }
    private void CreateSettingsRestore(Rect2 content,string action)
    {
        var options=_engine.UiMgr.OptionsMenu;
        var button=new Wa2Button {Name="MobileRestoreDefaults",AccessibilityName="Restore default settings",
            IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,ZIndex=6,
            ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=options.DefaultBtn.ClickStream};
        button.SetMeta("action",action);
        button.Pressed+=()=>_activate(new GDict {["action"]=action});
        _settingsChrome.AddChild(button);_buttons.Add(button);
        ControllerRestoreDefaults=button;
        PlaceRestoreDefaults(button,content,options.RestoreDefaultsArtwork);
    }
    private void AddSettingRule(float y,float width)
    {
        var rule=new Wa2MobileSettingsRule {Atlas=_sectionInk,Position=new Vector2(8,y+4),Size=new Vector2(width-16,20),MouseFilter=MouseFilterEnum.Ignore};
        _content.AddChild(rule);
    }
    private void AddSettingHeading(string group,float y,float width)
    {
        // Match the size and baseline of the imported Character Setting caption.
        AddSettingRule(y,width);
        var heading=new Wa2MenuSmallCaps {
            Text=System.Globalization.CultureInfo.InvariantCulture.TextInfo.ToTitleCase(group.ToLowerInvariant()),
            FontSize=14,UseCaptionInk=false,Position=new Vector2(14,y+4),Size=new Vector2(width-28,18),
            Tint=Color.Color8(54,114,166)*OptionsMenu.OptionHeadingTint
        };
        _content.AddChild(heading);
    }
    private void RebuildServicePage()
    {
        float width=_scroll.Size.X,y=0;
        var rows=_model.TryGetValue("rows",out var entries)?entries.AsGodotArray():new GArray();
        string body=_model.TryGetValue("message",out var message)?message.AsString():_model.TryGetValue("body",out var document)?document.AsString():"";
        var detailFace=PageTitle==Wa2PhoneUi.TransferTitle?Wa2MenuTypography.Body:Wa2MenuTypography.Context;
        float Paragraph(string text,float x,float top,float available,int font)
            =>PlaceWrappedText(MenuText(text,detailFace,font,SupportingInk),new Vector2(x,top),available);
        if(body.Length>0){
            var rule=new Wa2MobileSettingsRule {Atlas=_sectionInk,Position=new Vector2(8,2),Size=new Vector2(width-16,20),MouseFilter=MouseFilterEnum.Ignore};_content.AddChild(rule);
            var bodyPanel=new Wa2MobileOptionsGroup {Atlas=_sectionAtlas,MouseFilter=MouseFilterEnum.Ignore};_content.AddChild(bodyPanel);_content.MoveChild(bodyPanel,0);
            bool shortLandscape=_viewport.X>_viewport.Y && _viewport.Y<=400;
            var bodyFace=Wa2MenuTypography.Body;
            _documentBody=MenuText(body,bodyFace,16,Color.Color8(219,237,240));
            y=PlaceWrappedText(_documentBody,new Vector2(16,shortLandscape?8:16),width-32,uniformLines:true)+(shortLandscape?16:32);
            bodyPanel.Size=new Vector2(width,y-(shortLandscape?4:8));
        }
        string group="";Wa2MobileOptionsGroup panel=null;float start=0;
        foreach(var item in rows){
            var row=item.AsGodotDictionary();string action=row["action"].AsString(),title=row["title"].AsString();
            if(row.TryGetValue("displayTitle",out var displayTitle))title=displayTitle.AsString();
            bool profile=action.StartsWith("translation:")||action.StartsWith("language:");
            string nextGroup=row.TryGetValue("group",out var rowGroup)?rowGroup.AsString():
                profile?"INSTALLED LANGUAGES":action=="apply_translation"?"APPLY SELECTION":"ACTIONS";
            if(nextGroup!=group){
                if(panel!=null)panel.Size=new Vector2(width,y-start-8);
                group=nextGroup;start=y;panel=new Wa2MobileOptionsGroup {Atlas=_sectionAtlas,Position=new Vector2(0,y),MouseFilter=MouseFilterEnum.Ignore};_content.AddChild(panel);
                AddSettingHeading(group,y,width);y+=29;
            }
            _rowAnchors.Add((action,(int)y));
            bool primary=row.TryGetValue("primary",out var p)&&p.AsBool();
            string badge=row.TryGetValue("badge",out var b)?b.AsString():"";
            bool selected=badge is "Active" or "Selected";
            string buttonText=row.TryGetValue("buttonCaption",out var caption)?caption.AsString():
                profile?(selected?badge:"Select"):primary?title:action=="phone_files"?"Choose file":"Open";
            float buttonWidth=primary?Math.Min(width-32,300):Math.Min(120,width*.36f);
            float buttonX=primary?(width-buttonWidth)/2:width-buttonWidth-16;
            string detail=row.TryGetValue("detail",out var d)?d.AsString():"";
            bool sideBySideDetail=!primary && _viewport.X>_viewport.Y && detail.Length>0;
            bool showLeaders=_viewport.X>_viewport.Y;
            float rowHeight=44;
            float? buttonY=null;
            if(!primary){
                float titleHeight=28;
                float column=buttonX*.66f;
                float nameWidth=showLeaders?column-26:buttonX-26;
                float centerY;
                if(action.StartsWith("controller:",StringComparison.Ordinal))
                {
                    var titleInk=new Wa2MenuSmallCaps {Text=title,FontSize=17,Position=new Vector2(16,y+6),
                        Size=new Vector2(nameWidth,titleHeight),Tint=selected?CurrentInk:OptionsMenu.OptionLabelTint};
                    _content.AddChild(titleInk);
                    centerY=titleInk.Position.Y+titleInk.InkCenterY();
                }
                else titleHeight=PlaceMenuCaption(title,new Vector2(16,y+6),nameWidth,17,
                    selected?CurrentInk:OptionsMenu.OptionLabelTint,out centerY);
                rowHeight=Math.Max(rowHeight,titleHeight+10);
                if(sideBySideDetail)
                    rowHeight=Math.Max(rowHeight,6+titleHeight+Paragraph(detail,16,y+6+titleHeight,buttonX-26,14));
                if(showLeaders)
                {
                    var leader=Wa2MobileSettingsRule.AddLeader(_content);
                    leader.PlaceLeader(column,buttonX,centerY);
                    buttonY=centerY-22;
                }
            }
            var button=SettingsButton(_content,buttonText,action,new Rect2(buttonX,buttonY??y+(rowHeight-44)/2,buttonWidth,44),selected||primary,command:row);
            button.Disabled=row.TryGetValue("enabled",out var enabled)&&!enabled.AsBool();
            var bounds=new Control {Position=new Vector2(8,y),Size=new Vector2(width-16,rowHeight),MouseFilter=MouseFilterEnum.Ignore};
            _content.AddChild(bounds);
            var focus=Wa2SettingFocus.Add(_content,new Wa2SettingFocus {Key=action,AccessibilityName=title,
                FocusFrame=bounds,Choices=[button],Disabled=button.Disabled},button.GetIndex());
            _controllerRows.Add(focus);
            if(button.Disabled && !selected)button.Modulate=new Color(1,1,1,.5f);
            y+=rowHeight+2;
            if(detail.Length>0 && !sideBySideDetail)y+=Paragraph(detail,16,y,width-32,14);
            y+=_viewport.X>_viewport.Y?8:14;
        }
        if(panel!=null)panel.Size=new Vector2(width,y-start-4);
        if(_model.TryGetValue("recoveryHint",out var recovery))
        {
            var recoveryPanel=new Wa2MobileOptionsGroup {Name="ControllerRecoveryHint",Atlas=_sectionAtlas,
                Position=new Vector2(0,y),MouseFilter=MouseFilterEnum.Ignore};
            _content.AddChild(recoveryPanel);
            AddSettingRule(y,width);
            float height=PlaceWrappedText(MenuText(recovery.AsString(),Wa2MenuTypography.Body,16,Color.Color8(219,237,240)),
                new Vector2(16,y+12),width-32);
            recoveryPanel.Size=new Vector2(width,height+18);
            y+=recoveryPanel.Size.Y+4;
        }
        _content.CustomMinimumSize=new Vector2(width,Math.Max(1,y));_content.Size=_content.CustomMinimumSize;_track.QueueRedraw();
    }
    private float PlaceWrappedText(Label label,Vector2 position,float width,bool uniformLines=false)
    {
        label.AutowrapMode=TextServer.AutowrapMode.WordSmart;label.VerticalAlignment=VerticalAlignment.Top;
        label.Position=position;label.Size=new Vector2(width,1);_content.AddChild(label);
        int lines=label.GetLineCount();float height=6+Math.Max(0,lines-1)*label.GetThemeConstant("line_spacing");
        if(uniformLines)height+=lines*label.GetLineHeight();
        else for(int line=0;line<lines;line++)height+=label.GetLineHeight(line);
        label.Size=new Vector2(width,height);return height;
    }

}

public partial class Wa2MobileSettingsButtonArt : Control
{
    public Texture2D Base,Active;public Wa2Button Button;public bool Selected,Tab;
    public float PlateHeight=30;
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,ImageTexture> CleanButtons=new();
    private Texture2D _baseButton,_activeButton,_outline;
    private Color _captionTint=Colors.White;
    public Wa2MenuSmallCaps Caption {get;private set;}
    internal void SetCaptionSelected(bool selected)
    {
        Selected=selected;
        _captionTint=selected?Colors.White:new Color(.48f,.67f,.69f);
        RefreshCaption();
        QueueRedraw();
    }
    private void RefreshCaption()
    {
        if(Caption!=null)Caption.Tint=Button.AuthoredHover?new Color(1,.957f,.361f):_captionTint;
    }
    internal static Wa2MobileSettingsButtonArt AddCaption(Wa2Button button,string text,int fontSize=16,float plateHeight=30,bool tab=false,int iconGutter=0)
    {
        var art=new Wa2MobileSettingsButtonArt {Button=button,MouseFilter=MouseFilterEnum.Ignore,PlateHeight=plateHeight,Tab=tab,
            Base=Wa2Resource.GetTgaImage(tab?"sys_03011.tga":"sys_03100.tga"),Active=tab?null:Wa2Resource.GetTgaImage("sys_03201.tga")};
        button.AddChild(art);
        var caption=new Wa2MenuSmallCaps {Text=text,FontSize=fontSize,Centered=true,ClipContents=iconGutter>0};
        art.Caption=caption;art.AddChild(caption);
        void Align(){
            bool compactIcon=iconGutter>0 && button.Size.X<80;
            float left=(compactIcon?5:7)+iconGutter;
            float right=compactIcon?3:7;
            caption.Position=new Vector2(left,0);
            caption.Size=new Vector2(Math.Max(1,button.Size.X-left-right),button.Size.Y);
        }
        button.Resized+=Align;Align();
        return art;
    }
    private static ImageTexture ExtractButton(Texture2D atlas,bool removePanel)
    {
        using var image=atlas.GetImage();
        using var clean=removePanel?Wa2PhoneTheme.RemoveButtonMatte(image):null;
        using var crop=(clean??image).GetRegion(new Rect2I(458,14,252,36));
        return ImageTexture.CreateFromImage(crop);
    }
    public override void _Ready(){
        if(!Tab){_baseButton=CleanButtons.GetValue(Base,texture=>ExtractButton(texture,true));_activeButton=CleanButtons.GetValue(Active,texture=>ExtractButton(texture,false));_outline=Wa2OptionHoverFrame.PlateOutline();}
        Button.AuthoredHoverChanged+=_=>{RefreshCaption();QueueRedraw();};
        Size=Button.Size;
        Button.ButtonDown+=QueueRedraw;
        Button.ButtonUp+=QueueRedraw;
        Button.Resized+=()=>{Size=Button.Size;QueueRedraw();};
    }
    internal Rect2 PlateBounds
    {
        get
        {
            float height=Mathf.Min(Size.Y,Tab?Mathf.Min(28,Size.X/6):PlateHeight);
            return new Rect2(0,(Size.Y-height)/2,Size.X,height);
        }
    }
    public override void _Draw()
    {
        bool pressed=Button.VisuallyPressed;
        var bounds=PlateBounds;
        if(Tab){float sy=pressed||Button.AuthoredHover?32:Selected?0:64,h=bounds.Size.Y,y=bounds.Position.Y;DrawTextureRectRegion(Base,new Rect2(0,y,8,h),new Rect2(0,sy,8,32));DrawTextureRectRegion(Base,new Rect2(8,y,Size.X-24,h),new Rect2(8,sy,1,32));DrawTextureRectRegion(Base,new Rect2(Size.X-16,y,16,h),new Rect2(176,sy,16,32));return;}
        var source=Selected||pressed?_activeButton:_baseButton;
        float height=bounds.Size.Y,top=bounds.Position.Y,cap=Math.Min(height*32/30,Size.X/3);
        void DrawPlate(Texture2D art)
        {
            DrawTextureRectRegion(art,new Rect2(0,top,cap,height),new Rect2(0,0,48,36));
            DrawTextureRectRegion(art,new Rect2(cap,top,Math.Max(0,Size.X-2*cap),height),new Rect2(48,0,1,36));
            DrawTextureRectRegion(art,new Rect2(Size.X-cap,top,cap,height),new Rect2(204,0,48,36));
        }
        DrawPlate(source);
        if(Button.AuthoredHover && !Button.Disabled)DrawPlate(_outline);
    }
}
public partial class Wa2MobileSettingsRule : Control
{
    public Texture2D Atlas;public bool Dots;
    private Texture2D _dots;
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,ImageTexture> DotTiles=new();
    private sealed record CaptionInk(float Right,float Center);
    private static readonly System.Runtime.CompilerServices.ConditionalWeakTable<Texture2D,CaptionInk> CaptionBounds=new();

    internal static Wa2MobileSettingsRule AddLeader(Control parent)
    {
        var leader=new Wa2MobileSettingsRule {Name="SettingDotLeader",Dots=true,MouseFilter=MouseFilterEnum.Ignore};
        parent.AddChild(leader);
        return leader;
    }

    internal void PlaceLeader(float column,float controls,float centerY)
    {
        const float tile=8, gap=12;
        Position=new Vector2(column,centerY-3);
        Size=new Vector2(Math.Max(0,tile*Mathf.Floor((controls-column-gap)/tile)),6);
        Visible=Size.X>=tile;
        QueueRedraw();
    }

    private static CaptionInk Ink(Texture2D texture)=>CaptionBounds.GetValue(texture,source=>{
        using var pixels=source.GetImage();
        var bounds=pixels.GetUsedRect();
        return new CaptionInk(Math.Max(1,bounds.End.X),bounds.GetCenter().Y/(float)pixels.GetHeight());
    });

    internal static float TextureInkWidth(TextureRect caption,float fallback)=>
        caption.Texture is { } texture?Ink(texture).Right:fallback;

    internal static float TextureInkCenter(TextureRect caption)
    {
        if(caption.Texture is not { } texture)return caption.Size.Y/2;
        return Ink(texture).Center*caption.Size.Y;
    }

    public override void _Ready()
    {
        if(!Dots)return;
        var original=Wa2Resource.GetTgaImage("sys_03100.tga");
        _dots=DotTiles.GetValue(original,texture=>{
            using var source=texture.GetImage();
            using var cleaned=Wa2PhoneTheme.RemoveButtonMatte(source);
            using var tile=(cleaned??source).GetRegion(new Rect2I(268,28,8,6));
            return ImageTexture.CreateFromImage(tile);
        });
    }
    public override void _Draw()
    {
        if(Dots){
            for(float x=0;x<Size.X;x+=8)
            {
                float width=Math.Min(8,Size.X-x);
                DrawTextureRectRegion(_dots,new Rect2(x,0,width,6),new Rect2(0,0,width,6));
            }
        }
        else if(Size.Y<=1)DrawTextureRectRegion(Atlas,new Rect2(0,0,Size.X,1),new Rect2(980,6,1,1));
        else {DrawTextureRectRegion(Atlas,new Rect2(0,0,3,17),new Rect2(26,6,4,24));DrawTextureRectRegion(Atlas,new Rect2(3,0,Size.X-3,1),new Rect2(980,6,1,1));}
    }
}
