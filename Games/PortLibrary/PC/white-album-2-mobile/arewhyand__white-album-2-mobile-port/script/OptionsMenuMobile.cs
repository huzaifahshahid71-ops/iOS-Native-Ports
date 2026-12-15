// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;
using GDict=Godot.Collections.Dictionary;

public partial class OptionsMenu
{
    // Recompose the mounted game's atlases around the existing controls. No
    // second settings model and no game artwork ships with this layout.
    internal const float MobileOptionHeight=50;
    internal static readonly Color OptionLabelTint=new(.83f,.84f,.85f);
    internal static readonly Color OptionHeadingTint=new(.90f,.93f,.94f);
    internal const float OptionHeadingInkLift=.23f;
    private const int MobileMeterButtonWidth=48;
    private sealed class MobileRow
    {
        public Control Root;
        public TextureRect Label;
        public Container Buttons;
        public TextureProgressBar Meter;
        public TextureRect MeterBase;
        public Wa2MobileOptionMeter Scrubber;
        public Wa2MenuSmallCaps Caption,Qualifier;
        public Wa2MobileSettingsRule Leader;
        public string Detail,SettingKey;
        public int[] Values;
        public int AudioBus=-1;
        public bool WideChoices;
        public Wa2MobileSettingsButtonArt[] ChoiceArtwork;
        public bool IsService=>SettingKey!=null && Meter==null && Values==null;
    }
    private readonly List<MobileRow>[] _mobileRows={new(),new(),new(),new()};
    private readonly List<(TextureRect image,Wa2MobileSettingsRule rule,int row)>[] _mobileHeadings={new(),new(),new(),new()};
    private readonly (Control item,float fraction)?[] _pageScroll=new (Control,float)?[4];
    private ScrollContainer _optionsScroll;
    private Wa2MobileBacklogTrack _optionsTrack;
    private Wa2MobileTouchList _optionsTouch;
    private Wa2Button _heldMeterArrow;
    internal void ClearPointerMeter()=>_optionsTouch?.ClearPointerMeter();
    internal bool SliderAdjusting=>_optionsTouch?.MeterAdjusting==true;
    internal Func<bool> ControllerMeterHeld;
    private Vector2 _optionsViewport;
    private Rect2 _optionsSafe;
    private HBoxContainer[] _voiceRows;
    private Wa2SettingFocus _controllerTabs;
    internal Wa2PhoneUi PhoneSettings { get; set; }

    internal void RefreshRelocatedOptions()
    {
        if(PhoneSettings==null)return;
        foreach(var rows in _mobileRows)
        foreach(var row in rows)
        {
            if(row.SettingKey==null)continue;
            int selected=PhoneSettings.ReadRelocatedOption(row.SettingKey);
            if(row.Meter!=null)
            {
                row.Meter.SetValueNoSignal(selected);
                continue;
            }
            bool available=PhoneSettings.ConfigurationOptionAvailable(row.SettingKey);
            foreach(Wa2Button button in row.Buttons.GetChildren())
            {
                if(button.Disabled==!available)continue;
                button.Disabled=!available;
                button.Modulate=available?Colors.White:Wa2MobileTouchList.ScrollControlTint;
            }
            if(row.Values==null)continue;
            for(int i=0;i<row.Values.Length;i++)
                row.ChoiceArtwork[i].SetCaptionSelected(row.Values[i]==selected);
        }
    }
    private readonly List<BaseButton>[] _controllerRows={new(),new(),new(),new()};
    internal Wa2SettingFocus ControllerTabs=>_controllerTabs;
    internal string ControllerPageKey=>$"option:{_page}";
    internal IEnumerable<BaseButton> ControllerRows=>_controllerRows[_page];
    internal bool ControllerSettingsBusy=>PageTransitionBusy || AnimationPlayer.IsPlaying();
    private Texture2D _sectionMatte;
    private Wa2MobilePageStrip _pageStrip;
    private readonly List<Wa2MobileOptionsGroup>[] _sectionPanels={new(),new(),new(),new()};
    private readonly List<Wa2MobileSettingsRule> _voiceLeaders=new();
    public Rect2 MobileScrollRect => _optionsScroll?.GetGlobalRect() ?? default;
    public int MobileScrollPosition => _optionsScroll?.ScrollVertical ?? 0;

    private void BindMeterArrows(Container arrows,TextureProgressBar meter,int increment=1)
    {
        Bind(arrows.GetChild<Wa2Button>(0),-increment);
        Bind(arrows.GetChild<Wa2Button>(1),increment);

        void Bind(Wa2Button button,int step)
        {
            button.ClickStream??=AutoMaxBtnList.GetChild<Wa2Button>(0).ClickStream;
            int revision=0;
            bool repeated=false;
            button.Pressed+=()=>{if(!repeated)meter.Value+=step;repeated=false;};
            button.ButtonUp+=()=>{
                revision++;
                if(_heldMeterArrow==button)_heldMeterArrow=null;
            };
            button.ButtonDown+=async ()=>
            {
                repeated=false;
                if(!UsesSharedMobileLayout)return;
                _heldMeterArrow=button;
                _optionsTouch?.StopMomentum();
                if(_optionsTrack!=null)
                {
                    _optionsTrack.ReleaseGrip();
                    Wa2ScrollEdges.Interrupt(_optionsTrack.Bar);
                }
                int press=++revision;
                ulong started=Time.GetTicksMsec();
                double wait=Wa2SettingFocus.RepeatDelay;
                while(true)
                {
                    await ToSignal(GetTree().CreateTimer(wait,ignoreTimeScale:true),SceneTreeTimer.SignalName.Timeout);
                    if(!IsInstanceValid(button) || press!=revision || button.Disabled || !button.IsVisibleInTree() ||
                        !_engine.UiMgr.UiQueue.TryPeek(out var top) || top!=this || !button._HasPoint(button.GetLocalMousePosition()))return;
                    repeated=true;
                    double previous=meter.Value;
                    meter.Value+=step;
                    if(meter.Value!=previous && Wa2Haptics.HasHeldSince(started))Wa2Haptics.Adjust();
                    ulong held=Time.GetTicksMsec()-started;
                    wait=Wa2SettingFocus.RepeatInterval(held/1000.0);
                }
            };
        }
    }

    private void DimMobileMeters(bool dimmed)
    {
        var tint=dimmed ? Wa2MobileTouchList.ScrollControlTint : Colors.White;
        foreach(var row in _mobileRows.SelectMany(rows=>rows))
        {
            if(row.Meter==null)continue;
            row.Meter.Modulate=row.MeterBase.Modulate=tint;
        }
    }

    private TextureRect Crop(Control parent, Texture2D atlas, Rect2 region)
    {
        var image=new TextureRect {Texture=new AtlasTexture {Atlas=atlas,Region=region},
            MouseFilter=MouseFilterEnum.Ignore,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,
            StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered};
        parent.AddChild(image); return image;
    }
    private static bool SpecialEnglish => Wa2GameData.Current is { IsSpecialContents: true, Language: "en" };
    private static void EnglishCaption(TextureRect target,string text,int size,Color tint)
    {
        target.SelfModulate=Colors.Transparent;
        var caption=new Wa2MenuSmallCaps { Text=text, FontSize=size, InkLift=OptionHeadingInkLift,Tint=tint };
        target.AddChild(caption);
        caption.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
    }
    private void MakeMobileRows()
    {
        _sectionMatte=PageList.GetChild<TextureRect>(0).Texture;
        MakeMobileDetails();
        _optionsScroll=new ScrollContainer {Name="MobileOptionsScroll",HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
            VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};
        AddChild(_optionsScroll);
        _optionsTrack=new Wa2MobileBacklogTrack {Name="OptionsTrack",Bar=_optionsScroll.GetVScrollBar(),
            Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};
        AddChild(_optionsTrack);_optionsTrack.Bar.ValueChanged+=_=>_optionsTrack.QueueRedraw();
        _optionsTrack.Bar.Changed+=_optionsTrack.QueueRedraw;
        bool Active()=>Visible && !AnimationPlayer.IsPlaying() && !PageTransitionBusy &&
            _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
        _optionsTrack.Active=()=>Active() && !SliderAdjusting && ControllerMeterHeld?.Invoke()!=true;
        _optionsTouch=new Wa2MobileTouchList {Scroll=_optionsScroll,Buttons=()=>GetAllButtons(this).ToArray(),Active=Active,DimWhileDragging=true,
            ScrollBlocked=()=>ControllerMeterHeld?.Invoke()==true,
            MeterArrowHeld=()=>IsInstanceValid(_heldMeterArrow) && _heldMeterArrow.IsVisibleInTree() && _heldMeterArrow.IsPressed(),
            ScrollGestureChanged=held=>{DimMobileMeters(held);_optionsTrack.SetScrollInteraction(held);},
            MeterAt=point=>_mobileRows[_page].Select(row=>row.Scrubber).FirstOrDefault(meter=>meter!=null &&
                meter.IsVisibleInTree() && meter.GetGlobalRect().GrowIndividual(0,12,0,12).HasPoint(point))};
        AddChild(_optionsTouch);
        _optionsTrack.UserInteraction=_optionsTouch.CancelLayoutRestore;
        _optionsTrack.GripChanged=_optionsTouch.SetScrollbarGrip;
        PageList.Reparent(_optionsScroll,false);
        PageList.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        for(int p=0;p<3;p++)
        {
            var page=PageList.GetChild<TextureRect>(p);page.SelfModulate=Colors.Transparent;
            using var original=page.Texture.GetImage();
            using var clean=Wa2PhoneTheme.RemoveButtonMatte(original);
            if(clean!=null)page.Texture=ImageTexture.CreateFromImage(clean);
            page.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
            foreach(var child in page.GetChildren()) if(child is Control control)control.Hide();
        }
        PageList.AddChild(new TextureRect {Name="Option4",Texture=PageList.GetChild<TextureRect>(0).Texture,
            SelfModulate=Colors.Transparent,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore});
        var phoneRows=PhoneSettings?.ConfigurationRows().ToDictionary(row=>row["action"].AsString());
        void Heading(int p,int y,string caption=null)
        {
            var page=PageList.GetChild<TextureRect>(p);
            var panel=new Wa2MobileOptionsGroup {Atlas=_sectionMatte,MouseFilter=MouseFilterEnum.Ignore};
            page.AddChild(panel);page.MoveChild(panel,0);_sectionPanels[p].Add(panel);
            // The Japanese sheet packs the first option label against the header.
            // Leave its top fringe outside the crop and clamp filtering to the slice.
            var title=Crop(page,page.Texture,new Rect2(26,y,360,Wa2MenuText.Japanese?14:16));
            ((AtlasTexture)title.Texture).FilterClip=true;
            var tint=p==2?Colors.White:OptionHeadingTint;
            title.SelfModulate=new Color(1.12f,1.46f,1.46f)*tint;
            if(caption==null && SpecialEnglish && p!=0)
                caption=p==2?"Character voices":y==6?"System setting":y==110?"Volume setting":"Voice setting";
            Wa2MobileSettingsRule rule=null;
            if(caption!=null)
            {
                rule=new Wa2MobileSettingsRule {Atlas=_sectionMatte,MouseFilter=MouseFilterEnum.Ignore};
                page.AddChild(rule);page.MoveChild(rule,title.GetIndex());
                title.SelfModulate=Colors.Transparent;
                title.AddChild(new Wa2MenuSmallCaps {Text=caption,FontSize=14,UseCaptionInk=false,
                    Tint=Color.Color8(54,114,166)*OptionHeadingTint,Position=new Vector2(6,0),Size=new Vector2(330,17)});
            }
            _mobileHeadings[p].Add((title,rule,_mobileRows[p].Count));
        }
        void Row(int p,int y,int height,Container buttons,string detail,TextureProgressBar meter=null,int labelWidth=340)
        {
            var page=PageList.GetChild<TextureRect>(p);
            var root=new Control {MouseFilter=MouseFilterEnum.Pass};page.AddChild(root);
            var label=Crop(root,page.Texture,new Rect2(32,y,labelWidth,height));
            Wa2MenuSmallCaps caption=null,qualifier=null;
            if(Wa2GameData.Current.Language=="en" && p<2)
            {
                string[] titles=p==0
                    ? new[]{"Text speed","Skip mode","Auto mode speed","Effects speed","Window opacity","Window opacity","BG opacity","Icon dock opacity"}
                    : new[]{"Confirmation dialogues","Master volume","Music volume","Sound effects volume","Voice volume","Voice on page turn","Adult-scene voices"};
                int index=_mobileRows[p].Count(row=>row.SettingKey==null);
                label.SelfModulate=Colors.Transparent;
                caption=new Wa2MenuSmallCaps {Text=titles[index],FontSize=18,Tint=OptionLabelTint};
                label.AddChild(caption);
                if(p==0 && index is 4 or 5 or 6)
                {
                    qualifier=new Wa2MenuSmallCaps {Text=index==4?"Normal scenes":index==5?"Visual scenes":"Digital novels",
                        FontSize=12,Tint=OptionLabelTint};
                    label.AddChild(qualifier);
                }
            }
            else if (SpecialEnglish && p == 2)
            {
                int index=_mobileRows[p].Count;
                EnglishCaption(label,Wa2PhoneOptions.Characters[index],16,Colors.White);
            }
            else if(p<2)label.SelfModulate=OptionLabelTint;
            label.MouseFilter=MouseFilterEnum.Pass;
            BindOptionDetail(label,detail);
            if(buttons.GetParent() is Control oldParent)oldParent.Show();
            buttons.Reparent(root,false);buttons.Show();
            buttons.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
            buttons.AddThemeConstantOverride("separation",6);
            foreach(Wa2Button button in buttons.GetChildren())
            {
                BindOptionDetail(button,detail);
                // In the PC scene, unselected pixels live in the full-page
                // background. Moving the button requires carrying those pixels.
                if(button.TextureNormal==null && button.TexturePressed is AtlasTexture pressed)
                    button.TextureNormal=new AtlasTexture {Atlas=page.Texture,Region=pressed.Region};
                if(meter!=null && button.TextureNormal is AtlasTexture arrow)
                {
                    button.TextureNormal=new AtlasTexture {Atlas=PageList.GetChild<TextureRect>(1).Texture,Region=arrow.Region};
                    // A lifted finger can leave Godot's emulated pointer over
                    // the arrow. Only the active press gets the yellow artwork.
                    button.HoverArtwork=null;
                    button.TexturePressed=new AtlasTexture {Atlas=Wa2Resource.GetTgaImage("sys_03211.tga"),Region=arrow.Region};
                    button.ControllerHoverArtwork=button.TexturePressed;
                    button.TextureDisabled=button.TextureNormal;button.TextureFocused=null;
                }
                button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
                button.SizeFlagsHorizontal=SizeFlags.ExpandFill;button.CustomMinimumSize=new Vector2(meter==null ? 0 : MobileMeterButtonWidth,MobileOptionHeight);
                button.ActionMode=BaseButton.ActionModeEnum.Release;
                // Changes follow release, so dragging a list does not alter a
                // preference merely because the finger began on a button.
            }
            TextureRect meterBase=null;
            Wa2MobileOptionMeter scrubber=null;
            if(meter!=null)
            {
                // Meters also used their parent atlas as the empty track.
                var area=((AtlasTexture)meter.TextureProgress).Region;
                meterBase=Crop(root,page.Texture,new Rect2(area.Position.X,area.Position.Y-2,area.Size.X,36));
                meter.Reparent(root,false);meter.Show();meter.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
                scrubber=new Wa2MobileOptionMeter {Name="MeterScrubber",Meter=meter,MouseFilter=MouseFilterEnum.Ignore};
                root.AddChild(scrubber);
            }
            _mobileRows[p].Add(new MobileRow {Root=root,Label=label,Buttons=buttons,Meter=meter,MeterBase=meterBase,
                Scrubber=scrubber,Caption=caption,Qualifier=qualifier,Detail=detail});
        }
        void AddPhoneRows(int p,string[] actions)
        {
            if(phoneRows==null)return;
            foreach(var action in actions)
            {
                if(!phoneRows.TryGetValue(action,out var spec))continue;
                string title=spec["title"].AsString();
                string detail=spec.TryGetValue("detail",out var explanation)?explanation.AsString():"";
                var root=new Control {Name="Setting_"+action.Replace(':','_'),MouseFilter=MouseFilterEnum.Pass};
                PageList.GetChild<Control>(p).AddChild(root);
                var label=new TextureRect {MouseFilter=MouseFilterEnum.Pass,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize};
                root.AddChild(label);
                var caption=new Wa2MenuSmallCaps {Text=title,FontSize=18,Tint=OptionLabelTint};
                label.AddChild(caption);
                BindOptionDetail(label,detail,action);
                string kind=spec.TryGetValue("kind",out var type)?type.AsString():"";
                if(kind=="slider")
                {
                    AddPercentMeter(p,root,label,caption,action,detail);
                    continue;
                }
                if(kind!="option")
                {
                    caption.FontSize=17;
                    var buttonsForService=new HBoxContainer {Name="ServiceAction"};
                    root.AddChild(buttonsForService);
                    var button=CreatePhoneButton(action=="restore_notices"?"Restore":"Open",buttonsForService,detail,action);
                    button.SetMeta("action",action);
                    button.Pressed+=()=>PhoneSettings.OpenConfigurationService(action);
                    _mobileRows[p].Add(new MobileRow {Root=root,Buttons=buttonsForService,Label=label,
                        Caption=caption,SettingKey=action,Detail=detail});
                    continue;
                }
                var labels=spec["choices"].AsGodotArray();
                int[] values=spec["values"].AsGodotArray().Select(value=>value.AsInt32()).ToArray();
                bool wideChoices=action=="setting:"+Wa2ChapterProgress.Preference;
                Container buttons=labels.Count==4 || wideChoices?new GridContainer {Columns=labels.Count}:new HBoxContainer();
                buttons.AddThemeConstantOverride("separation",6);
                buttons.AddThemeConstantOverride("h_separation",6);
                buttons.AddThemeConstantOverride("v_separation",4);
                root.AddChild(buttons);
                var artwork=new Wa2MobileSettingsButtonArt[values.Length];
                var details=spec.TryGetValue("choiceDetails",out var descriptions)?descriptions.AsGodotArray():null;
                for(int i=0;i<values.Length;i++)
                {
                    int value=values[i];
                    string choice=labels[i].AsString();
                    var button=CreatePhoneButton(choice,buttons,details?[i].AsString()??detail,action);
                    artwork[i]=button.GetChild<Wa2MobileSettingsButtonArt>(0);
                    button.Pressed+=()=>PhoneSettings.ChangeRelocatedOption(action,value);
                }
                _mobileRows[p].Add(new MobileRow {Root=root,Buttons=buttons,Label=label,Caption=caption,
                    SettingKey=action,Detail=detail,Values=values,ChoiceArtwork=artwork,WideChoices=wideChoices});
            }
        }
        Wa2Button CreatePhoneButton(string text,Container buttons,string detail,string action)
        {
            var button=new Wa2Button {AccessibilityName=text,IgnoreTextureSize=true,
                SizeFlagsHorizontal=SizeFlags.ExpandFill,CustomMinimumSize=new Vector2(0,MobileOptionHeight),
                ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)};
            buttons.AddChild(button);
            Wa2MobileSettingsButtonArt.AddCaption(button,text,16,32);
            BindOptionDetail(button,detail,action);
            return button;
        }
        void AddPercentMeter(int p,Control root,TextureRect label,Wa2MenuSmallCaps caption,string action,string detail)
        {
            var buttons=new HBoxContainer {Name="MeterArrows"};
            root.AddChild(buttons);
            var arrowAtlas=Wa2Resource.GetTgaImage("sys_03211.tga");
            for(int i=0;i<2;i++)
            {
                var original=WindowAlphaBtnList.GetChild<Wa2Button>(i);
                var region=((AtlasTexture)original.TextureNormal).Region;
                var normal=new AtlasTexture {Atlas=PageList.GetChild<TextureRect>(1).Texture,Region=region};
                var focus=new AtlasTexture {Atlas=arrowAtlas,Region=region};
                var arrow=new Wa2Button {TextureNormal=normal,TextureDisabled=normal,TexturePressed=focus,ControllerHoverArtwork=focus,
                    IgnoreTextureSize=true,CustomMinimumSize=new Vector2(MobileMeterButtonWidth,MobileOptionHeight),
                    StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,ActionMode=BaseButton.ActionModeEnum.Release,
                    AccessibilityName=i==0?"Decrease "+caption.Text:"Increase "+caption.Text,
                    ClickStream=WindowAlphaBtnList.GetChild<Wa2Button>(0).ClickStream};
                buttons.AddChild(arrow);
                BindOptionDetail(arrow,detail);
            }
            var fill=(AtlasTexture)WindowAlphaBar.TextureProgress;
            var area=fill.Region;
            var backing=Crop(root,PageList.GetChild<TextureRect>(0).Texture,new Rect2(area.Position.X,area.Position.Y-2,area.Size.X,36));
            var meter=new TextureProgressBar {Name="PercentMeter",TextureProgress=fill,MaxValue=100,
                Value=PhoneSettings.ReadRelocatedOption(action),MouseFilter=MouseFilterEnum.Ignore};
            root.AddChild(meter);
            var scrubber=new Wa2MobileOptionMeter {Name="MeterScrubber",Meter=meter,Segments=(int)WindowAlphaBar.MaxValue,
                MouseFilter=MouseFilterEnum.Ignore};
            root.AddChild(scrubber);
            BindMeterArrows(buttons,meter,5);
            string key=action[8..];
            meter.ValueChanged+=value=>Wa2PhoneOptions.TrySet(_engine.Prefs,key,(int)value);
            _mobileRows[p].Add(new MobileRow {Root=root,Label=label,Buttons=buttons,Caption=caption,Detail=detail,
                SettingKey=action,Meter=meter,MeterBase=backing,Scrubber=scrubber});
        }
        var speedGrid=new GridContainer {Name="MobileTextSpeeds",Columns=4};
        speedGrid.AddThemeConstantOverride("h_separation",6);
        speedGrid.AddThemeConstantOverride("v_separation",4);
        var authoredSpeedRow=MsgWaitBtnList;
        authoredSpeedRow.GetParent().AddChild(speedGrid);
        foreach(var button in authoredSpeedRow.GetChildren())button.Reparent(speedGrid,false);
        authoredSpeedRow.Hide();authoredSpeedRow.QueueFree();
        MsgWaitBtnList=speedGrid;
        if(Wa2GameData.Current.Language=="en")
        {
            string[] speeds={"Instant","Fast","Normal","Slow"};
            for(int i=0;i<speeds.Length;i++)StyleClassicToggle(speedGrid.GetChild<Wa2Button>(i),speeds[i],16,32);
        }
        Heading(0,70);
        Row(0,88,27,MsgWaitBtnList,Guide("Changes how quickly dialogue appears.","メッセージの表示速度を変更します。","调整对话的显示速度。","調整對話的顯示速度。"));
        Row(0,124,28,MsgCutOptinAllBtn.GetParent<HBoxContainer>(),
            Guide("Skip all dialogue or only passages you have read.","全て／既読のみをスキップします。","跳过全部对话或仅跳过已读对话。","跳過全部對話或僅跳過已讀對話。"));
        Row(0,164,30,AutoMaxBtnList,Guide("Sets the pause before Auto advances.","オートモードで次に進むまでの待ち時間です。","调整自动播放时的等待时间。","調整自動播放時的等待時間。"),AutoMaxBar);
        AddPhoneRows(0,Wa2PhoneUi.TextOptions);
        Heading(0,214);
        Row(0,232,27,WaitFastBtn.GetParent<HBoxContainer>(),
            Guide("Changes the speed of scene effects.","画面効果の速度を変更します。","调整画面效果的速度。","調整畫面效果的速度。"));
        string normalWindow=Guide("Sets dialogue window opacity in normal scenes.","通常シーンのメッセージウィンドウの濃さです。","调整普通场景的对话框不透明度。","調整普通場景的對話框不透明度。");
        Row(0,263,40,WindowAlphaBtnList,normalWindow,WindowAlphaBar);
        _windowToggleRoot.Reparent(_mobileRows[0][^1].Root,false);
        _windowToggleRoot.Show();
        foreach(var button in new[]{WindowOnButton,WindowOffButton})
            StyleClassicToggle(button,button==WindowOnButton?"Window on":"Window off",15,34);
        string windowToggle=Guide("Shows or hides the dialogue window decoration.","対話枠の装飾を表示・非表示にします。","显示或隐藏对话框装饰。","顯示或隱藏對話框裝飾。");
        BindOptionDetail(WindowOnButton,windowToggle);BindOptionDetail(WindowOffButton,windowToggle);
        Row(0,303,40,WindowAlphaVisBtnList,
            Guide("Sets dialogue window opacity over CG artwork.","イベントCGの会話ウィンドウの濃さです。","调整 CG 场景的对话框不透明度。","調整 CG 場景的對話框不透明度。"),WindowAlphaVisBar);
        Row(0,343,40,WindowAlphaNovelBtnList,
            Guide("Sets the opacity of the black background when reading the digital novels.","デジタルノベルの背景の濃さを変更します。","调整电子小说背景的不透明度。","調整電子小說背景的不透明度。"),WindowAlphaNovelBar);
        if(PhoneSettings!=null)
        {
            AddPhoneRows(0,Wa2PhoneUi.VisualOptions);
            Heading(0,70,"Screen settings");AddPhoneRows(0,Wa2PhoneUi.ScreenOptions);
            Heading(0,70,"Full-page reader");AddPhoneRows(0,Wa2PhoneUi.FullPageOptions);
            Heading(0,70,"Reading dock");AddPhoneRows(0,Wa2PhoneUi.DockOptions[..1]);
        }
        Row(0,387,30,PageList.GetChild(0).GetNode<HBoxContainer>("DockAlphaBtnList"),
            Guide("Sets the opacity of the reading dock icons.","アイコンドックの濃さを変更します。","调整阅读工具栏图标的不透明度。","調整閱讀工具列圖示的不透明度。"),_dockAlphaBar);
        if(PhoneSettings!=null)
        {
            AddPhoneRows(0,Wa2PhoneUi.DockOptions[1..]);
            Heading(0,70,"Layout");AddPhoneRows(0,new[]{Wa2PhoneUi.LayoutOption});
        }
        Heading(1,6);Row(1,23,30,YesNoBtnList,
            Guide("Shows a confirmation before saving or loading.","セーブ・ロード時に確認画面を表示します。","存档或读档前显示确认提示。","存檔或讀檔前顯示確認提示。"));
        Heading(1,110);
        var volumeRows=VolumeBtnList.GetChildren().Cast<HBoxContainer>().ToArray();
        TextureProgressBar[] meters={AllVolumeBar,BgmVolumeBar,SeVolumeBar,VoiceVolumeBar};
        string[] volumes={
            Guide("Changes the overall game volume.","ゲーム全体の音量を変更します。","调整游戏的总音量。","調整遊戲的總音量。"),
            Guide("Changes the background music volume.","BGMの音量を変更します。","调整背景音乐音量。","調整背景音樂音量。"),
            Guide("Changes the sound effect volume.","効果音の音量を変更します。","调整音效音量。","調整音效音量。"),
            Guide("Changes the dialogue voice volume.","ボイスの音量を変更します。","调整语音音量。","調整語音音量。")};
        var mute=Guide("Mutes or restores this channel at its saved level.","音量を保持して再生を切り替えます。","关闭此声道或恢复原音量。","關閉此聲道或恢復原音量。");
        for(int i=0;i<4;i++){
            Row(1,124+i*40,30,volumeRows[i],volumes[i],meters[i]);
            _mobileRows[1][^1].AudioBus=i;
            _audioToggleRoots[i].Reparent(_mobileRows[1][^1].Root,false);_audioToggleRoots[i].Show();
            if(Wa2GameData.Current.Language=="en"){
                StyleClassicToggle(AudioOnButtons[i],"On",15,32);
                StyleClassicToggle(AudioOffButtons[i],"Off",15,32);
            }
            BindOptionDetail(AudioOnButtons[i],mute);BindOptionDetail(AudioOffButtons[i],mute);
            if(i>=2){
                var preview=AudioPreviewButtons[i-2];
                preview.Reparent(_mobileRows[1][^1].Root,false);preview.Show();
                BindOptionDetail(preview,Guide("Plays a sample at the current volume.","現在の音量で試聴します。","以当前音量播放试听。","以目前音量播放試聽。"));
            }
        }
        AddPhoneRows(1,new[]{Wa2PhoneUi.AudioMixOption});
        Heading(1,294);
        Row(1,310,30,PageVoiceYesBtn.GetParent<HBoxContainer>(),
            Guide("Continue or stop the voice when turning the page.","ページを送ったときのボイス再生を設定します。","翻页时继续播放或停止语音。","翻頁時繼續播放或停止語音。"),labelWidth:420);
        Row(1,350,30,EroVoiceYesBtn.GetParent<HBoxContainer>(),
            Guide("Chooses which voices play in adult scenes.","成人向けシーンで再生するボイスを設定します。","选择成人场景中播放的语音。","選擇成人場景中播放的語音。"),labelWidth:420);
        if(SpecialEnglish)
        {
            StyleClassicToggle(YesNoBtnList.GetChild<Wa2Button>(0),"On",15,32);
            StyleClassicToggle(YesNoBtnList.GetChild<Wa2Button>(1),"Off",15,32);
            StyleClassicToggle(PageVoiceYesBtn,"Stop",15,32);
            StyleClassicToggle(PageVoiceNoBtn,"Continue",15,32);
        }
        if(Wa2GameData.Current.Language=="en")
        {
            StyleClassicToggle(EroVoiceYesBtn,"Female voices only",15,32);
            StyleClassicToggle(EroVoiceNoBtn,"All voices",15,32);
        }
        Heading(2,6);
        string characterVoice=Guide("Lets you individually toggle voices for characters on and off.","このキャラクターのボイスを切り替えます。","开启或关闭此角色的语音。","開啟或關閉此角色的語音。");
        for(int i=0;i<10;i++)
        {
            Row(2,24+i*40,30,_voiceRows[i],characterVoice,labelWidth:208);
            Control row=_mobileRows[2][i].Root;
            row.Name="CharacterVoiceSettings"+i;
            _voiceLeaders.Add(Wa2MobileSettingsRule.AddLeader(row));
            foreach(Wa2Button button in _voiceRows[i].GetChildren())
            {
                if (SpecialEnglish)
                {
                    StyleClassicToggle(button,button.GetIndex()==0?"On":"Off",16,32);
                    continue;
                }
                button.SelfModulate=Colors.Transparent;
                button.AddChild(new Wa2MobileCompactToggle {Button=button,MouseFilter=MouseFilterEnum.Ignore});
            }
        }
        if(PhoneSettings!=null)
            foreach(var (title,actions) in Wa2PhoneUi.SystemOptionGroups)
            {Heading(3,70,title);AddPhoneRows(3,actions);}
        var option4=new Wa2Button {Name="Option4",AccessibilityName="Option 4",IgnoreTextureSize=true,FocusMode=FocusModeEnum.None,
            ClickStream=OptionButtonList.GetChild<Wa2Button>(0).ClickStream};
        OptionButtonList.AddChild(option4);option4.Pressed+=()=>ChangePage(3);
        for(int i=0;i<PageCount;i++){
            var tab=OptionButtonList.GetChild<Wa2Button>(i);tab.SelfModulate=Colors.Transparent;
            tab.AddChild(new Wa2OptionTabArt {Name="TabArtwork",Atlas=Wa2Resource.GetTgaImage("sys_03011.tga"),Button=tab,OriginalIndex=i,Selected=i==_page});
        }
        _controllerTabs=Wa2SettingFocus.Add(this,new Wa2SettingFocus {
            Key=Wa2SettingFocus.PrimaryTabs,AccessibilityName="Option pages",SelectedIndex=()=>_page,
            Choices=OptionButtonList.GetChildren().OfType<Wa2Button>().ToArray()
        },OptionButtonList.GetIndex());
        for(int p=0;p<_mobileRows.Length;p++)
        {
            for(int index=0;index<_mobileRows[p].Count;index++)
            {
                var row=_mobileRows[p][index];
                Wa2Button[] toggle=p==0 && row.Meter==WindowAlphaBar?new[]{WindowOnButton,WindowOffButton}:
                    row.AudioBus>=0?new[]{AudioOnButtons[row.AudioBus],AudioOffButtons[row.AudioBus]}:Array.Empty<Wa2Button>();
                var heading=_mobileHeadings[p].FirstOrDefault(item=>item.row==index).image;
                Control label=row.Caption is { } caption?caption:row.Label;
                if(toggle.Length>0)
                {
                    string detail=p==1?Guide("Turn this audio channel on or off.","この音声チャンネルのオン／オフを切り替えます。",
                        "开启或关闭此音频声道。","開啟或關閉此音訊聲道。"):row.Detail;
                    if(row.AudioBus>=2)toggle=toggle.Append(AudioPreviewButtons[row.AudioBus-2]).ToArray();
                    var power=Wa2SettingFocus.Add(row.Root,new Wa2SettingFocus {
                        Key=$"toggle:{index}",AccessibilityName=row.Caption?.Text??detail,Label=label,Choices=toggle,ScrollAnchor=heading
                    },0);
                    BindOptionDetail(power,detail);
                    _controllerRows[p].Add(power);
                }
                var target=Wa2SettingFocus.Add(row.Root,new Wa2SettingFocus {
                    Key=row.SettingKey??$"row:{index}",AccessibilityName=row.Caption?.Text??row.Detail,Label=toggle.Length==0?label:null,
                    Meter=row.Meter,Scrubber=row.Scrubber,MeterStep=row.SettingKey!=null&&row.Meter!=null?5:1,ScrollAnchor=toggle.Length==0?heading:null,
                    SelectedIndex=row.Values==null?null:()=>Array.IndexOf(row.Values,PhoneSettings.ReadRelocatedOption(row.SettingKey)),
                    Choices=row.Buttons.GetChildren().OfType<Wa2Button>().ToArray()
                },0);
                BindOptionDetail(target,row.Detail,row.SettingKey);
                _controllerRows[p].Add(target);
            }
            if(p==3)continue;
            var hoverAtlas=Wa2Resource.GetTgaImage($"sys_032{p}0.tga");
            foreach(var row in _mobileRows[p])
            foreach(var button in row.Buttons.GetChildren().OfType<Wa2Button>())
                if(!button.HasAuthoredHoverFeedback && button.TextureNormal is AtlasTexture art &&
                    art.GetWidth()>=120 && art.GetHeight()<=40)
                    Wa2OptionHoverFrame.Attach(button,hoverAtlas,art);
        }
        RefreshRelocatedOptions();
    }

    public event Action MobileTitleRequested;
    private bool _optionsReadingFooter,_optionsPadFooter;
    private Texture2D _restoreDefaultsArtwork;
    internal Texture2D RestoreDefaultsArtwork => _restoreDefaultsArtwork??=Wa2FooterTexture.DefaultButton(DefaultBtn.TextureNormal);

    public override void ConfigureMobileViewport(Vector2 viewport,Rect2 safeArea)
    {
        if(GetNodeOrNull<TextureRect>("MobileTitleBackdrop") is TextureRect title)title.Hide();
        bool reading=_engine.State==Wa2EngineMain.GameState.GAME;
        bool portrait=viewport.Y>viewport.X;
        if(_optionsScroll!=null && _optionsViewport==viewport && _optionsSafe==safeArea && _optionsReadingFooter==reading &&
            _optionsPadFooter==UsesControllerFooter && FooterMatchesInput)
        {
            var stableContent=MobileFrame.ContentArea;
            bool compactFooter=UsesCompactRestoreFooter;
            ConfigureTitleShortcut(stableContent,()=>MobileTitleRequested?.Invoke(),compactFooter);
            FitSettingsFooter(stableContent,true);
            PlaceRestoreDefaults(DefaultBtn,stableContent,RestoreDefaultsArtwork);
            return;
        }
        if(_optionsTouch!=null)
        {
            var currentPage=PageList.GetChild<Control>(_page);
            _optionsTouch.PreserveVerticalPosition(currentPage,item=>_mobileRows[_page].Any(row=>row.Root==item));
            _optionsTrack.ReleaseGrip();
            foreach(var button in GetAllButtons(this))button.CancelHeldPhonePress();
        }
        _optionsViewport=viewport;_optionsSafe=safeArea;_optionsReadingFooter=reading;
        base.ConfigureMobileViewport(viewport,safeArea);
        var content=MobileFrame.ContentArea;
        bool restoreInCompactFooter=UsesCompactRestoreFooter;
        ConfigureTitleShortcut(content,()=>MobileTitleRequested?.Invoke(),restoreInCompactFooter);
        FitSettingsFooter(content,true);
        _optionsPadFooter=UsesControllerFooter;
        if(_optionsScroll==null)MakeMobileRows();
        if(GetNodeOrNull<TextureRect>("MobileTitleBackdrop")==null)
        {
            var backdrop=new TextureRect {Name="MobileTitleBackdrop",Texture=Wa2Resource.GetTgaImage("t0000.tga"),
                ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCovered,MouseFilter=MouseFilterEnum.Ignore};
            AddChild(backdrop);MoveChild(backdrop,0);
        }
        var titleBackdrop=GetNode<TextureRect>("MobileTitleBackdrop");titleBackdrop.Size=viewport;
        titleBackdrop.Hide();
        GetNode<Control>("TextureRect2").Hide();GetNode<Control>("TextureRect3").Hide();
        var logo=GetNode<TextureRect>("Logo");logo.Scale=Vector2.One*0.55f;
        logo.Position=new Vector2(content.Position.X+8,MobileFrame.BodyTop-8);
        var column=Wa2MenuColumn.Fit(content,content.Size.X-96);
        float width=column.Width,x=column.Left;
        var tabs=Wa2OptionTabArt.GetMobileStrip(content,portrait,MobileFrame.BodyTop);
        float tabsTop=tabs.Position.Y;
        OptionButtonList.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        OptionButtonList.Position=tabs.Position;
        OptionButtonList.Size=tabs.Size;
        if(_pageStrip==null){_pageStrip=new Wa2MobilePageStrip {Atlas=Wa2Resource.GetTgaImage("sys_03010.tga"),MouseFilter=MouseFilterEnum.Ignore};AddChild(_pageStrip);MoveChild(_pageStrip,OptionButtonList.GetIndex());}
        _pageStrip.Position=tabs.Position-new Vector2(60,0);
        _pageStrip.ArtworkHeight=tabs.Size.X/24;
        _pageStrip.Size=new Vector2(tabs.Size.X+72,48);_pageStrip.QueueRedraw();
        foreach(Wa2Button tab in OptionButtonList.GetChildren())
        {tab.IgnoreTextureSize=true;tab.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;tab.CustomMinimumSize=new Vector2(0,Wa2OptionTabArt.MobileTabHeight);tab.SizeFlagsHorizontal=SizeFlags.ExpandFill;}
        OptionButtonList.CallDeferred(Control.MethodName.SetSize,tabs.Size);
        float guideHeight=OptionsGuideHeight(viewport);
        float navigationTop=viewport.Y-MobileFrame.FooterHeight-46;
        float bottom=navigationTop-guideHeight-2;
        bool stackedLabels=portrait;
        float labelW=stackedLabels?width:Math.Min(268,width*.42f);
        float leaderColumn=Math.Min(labelW*.74f,labelW-42);
        float rowHeight=stackedLabels ? 84 : 58;
        for(int p=0;p<PageCount;p++)
        {
            float y=0;var sectionStarts=new List<float>();
            var page=PageList.GetChild<Control>(p);page.Position=Vector2.Zero;page.Size=new Vector2(width,0);
            for(int i=0;i<_mobileRows[p].Count;i++)
            {
                foreach(var heading in _mobileHeadings[p])if(heading.row==i)
                {
                    sectionStarts.Add(y);heading.image.Position=new Vector2(8,y+4);
                    var headingAtlas=(AtlasTexture)heading.image.Texture;
                    float headingWidth=Math.Min(360,width-16);
                    // Keep both language captions in the Japanese artwork when the
                    // available space is narrower than the original section heading.
                    float captionWidth=Wa2MenuText.Japanese?(p==2?360:228):0;
                    float sourceWidth=Math.Max(headingWidth,captionWidth);
                    headingAtlas.Region=new Rect2(headingAtlas.Region.Position,new Vector2(sourceWidth,headingAtlas.Region.Size.Y));
                    heading.image.Size=new Vector2(headingWidth,16);
                    if(heading.rule!=null)
                    {
                        heading.image.GetChild<Wa2MenuSmallCaps>(0).Size=new Vector2(headingWidth-6,17);
                        heading.rule.Position=heading.image.Position;
                        heading.rule.Size=new Vector2(width-16,20);
                        heading.rule.QueueRedraw();
                    }
                    y+=26;
                }
                var row=_mobileRows[p][i];row.Root.Position=new Vector2(0,y);row.Root.Size=new Vector2(width,rowHeight);
                if(row.IsService)
                {
                    y+=LayoutServiceOption(row,width,stackedLabels?null:leaderColumn);
                    continue;
                }
                float labelInkWidth=stackedLabels?labelW-16:leaderColumn-18;
                row.Label.Position=new Vector2(8,stackedLabels ? 0 : 8);
                var labelSize=row.Label.Texture?.GetSize()??new Vector2(268,28);
                float sourceLabelWidth=stackedLabels?labelSize.X:Wa2MobileSettingsRule.TextureInkWidth(row.Label,labelSize.X);
                float labelScale=Math.Min(width>=720?.85f:.75f,labelInkWidth/sourceLabelWidth);
                row.Label.Size=labelSize*labelScale;
                row.Label.StretchMode=TextureRect.StretchModeEnum.KeepAspect;
                if(row.Caption!=null)
                {
                    row.Label.Size=new Vector2(labelInkWidth,rowHeight);
                    row.Caption.Size=new Vector2(labelInkWidth,row.Qualifier==null?28:20);
                    if(row.Qualifier!=null)
                    {
                        row.Qualifier.Position=new Vector2(0,18);
                        row.Qualifier.Size=new Vector2(labelInkWidth,13);
                    }
                }
                float controlX=stackedLabels ? 8 : labelW, controlY=stackedLabels ? 28 : 0;
                float firstControlX=controlX;
                float controlWidth=width-controlX-8;
                float extraHeight=0;
                if(row.Buttons is GridContainer grid)
                {
                    grid.Columns=row.WideChoices?(controlWidth<450?1:3):(controlWidth<400?2:4);
                    extraHeight=(Mathf.CeilToInt(grid.GetChildCount()/(float)grid.Columns)-1)*(MobileOptionHeight+4);
                }
                bool windowRow=row.Meter==WindowAlphaBar;
                int audioBus=row.AudioBus;
                bool hasToggles=windowRow || audioBus>=0;
                // The desktop order fits wide tablets. Keep full-sized
                // toggle/arrow/preview targets and enough room for the meter.
                const int toggleSpan=176, previewSpan=50, meterControls=250, gap=8;
                bool inlineToggles=hasToggles && !stackedLabels && controlWidth>=toggleSpan+previewSpan+meterControls+gap;
                if(hasToggles){
                    var root=windowRow?_windowToggleRoot:_audioToggleRoots[audioBus];
                    var on=windowRow?WindowOnButton:AudioOnButtons[audioBus];
                    var off=windowRow?WindowOffButton:AudioOffButtons[audioBus];
                    float toggleWidth=inlineToggles?toggleSpan:Math.Min(264,controlWidth-(audioBus>=2?56:0));
                    float buttonWidth=(toggleWidth-12)/2;
                    float toggleX=windowRow && !inlineToggles ? controlX+(controlWidth-toggleWidth)/2 : controlX;
                    if(!stackedLabels)toggleX=Math.Max(leaderColumn+25,controlX-18);
                    firstControlX=toggleX;
                    root.Position=new Vector2(toggleX,controlY);root.Size=new Vector2(toggleWidth,MobileOptionHeight);
                    on.Position=Vector2.Zero;off.Position=new Vector2(buttonWidth+12,0);
                    on.Size=off.Size=new Vector2(buttonWidth,MobileOptionHeight);
                    if(audioBus>=2){
                        var preview=AudioPreviewButtons[audioBus-2];
                        preview.Position=new Vector2(controlX+controlWidth-44,controlY);preview.Size=new Vector2(44,MobileOptionHeight);
                    }
                    if(inlineToggles){
                        controlX+=toggleSpan+gap;
                        controlWidth-=toggleSpan+gap+(audioBus>=0?previewSpan:0);
                    }
                    else controlY+=MobileOptionHeight;
                }
                if(row.Meter!=null)
                {
                    // Preserve the iPhone's arrow spacing and stop the group
                    // growing once its source track has reached full size.
                    const float meterGroupMaxWidth=Wa2MobileMenuFrame.LandscapeReferenceWidth-96-268-8;
                    float inset=!stackedLabels && !hasToggles?Math.Clamp(controlWidth-264,0,18):0;
                    float meterGroupWidth=Math.Min(meterGroupMaxWidth,controlWidth-inset);
                    controlX+=(controlWidth+inset-meterGroupWidth)/2;
                    controlWidth=meterGroupWidth;
                    if(!hasToggles)firstControlX=controlX;
                    row.Buttons.AddThemeConstantOverride("separation",Math.Max(0,(int)controlWidth-2*MobileMeterButtonWidth));
                    foreach(Control button in row.Buttons.GetChildren()){button.SizeFlagsHorizontal=SizeFlags.ShrinkBegin;button.CustomMinimumSize=new Vector2(MobileMeterButtonWidth,MobileOptionHeight);}
                    LayoutMobileMeter(row.Meter,row.MeterBase,new Vector2(controlX,controlY),controlWidth);
                    row.Scrubber.Position=row.Meter.Position;
                    row.Scrubber.Size=row.Meter.TextureProgress.GetSize()*row.Meter.Scale;
                }
                // Update the minimum width before shrinking the arrow row.
                // A previous wider separation can leave its hit area over Preview.
                row.Buttons.Position=new Vector2(controlX,controlY);
                row.Buttons.Size=new Vector2(controlWidth,MobileOptionHeight+extraHeight);
                if(p!=2 && !stackedLabels)
                {
                    var leader=row.Leader??=Wa2MobileSettingsRule.AddLeader(row.Root);
                    AlignLandscapeLeader(row,leader,leaderColumn,firstControlX);
                }
                else row.Leader?.Hide();
                if(p==2)
                {
                    float nameWidth=Math.Min(240,Math.Max(108,width*.46f));
                    float controlsX=width>=560?width*.43f:nameWidth;
                    float nameSpace=(portrait?controlsX:Math.Min(controlsX,leaderColumn))-24;
                    float voiceColumn=portrait?controlsX-22:leaderColumn;
                    float nameScale=Math.Min(1.10f,nameSpace/Wa2MobileSettingsRule.TextureInkWidth(row.Label,labelSize.X));
                    row.Label.Size=labelSize*nameScale;
                    row.Label.Position=new Vector2(12,(MobileOptionHeight-row.Label.Size.Y)/2);
                    row.Buttons.Position=new Vector2(controlsX,0);
                    row.Buttons.Size=new Vector2(width-controlsX-8,MobileOptionHeight);
                    var leaders=_voiceLeaders[i];
                    if(portrait)leaders.PlaceLeader(voiceColumn,controlsX,CaptionCenter(row));
                    else AlignLandscapeLeader(row,leaders,voiceColumn,controlsX);
                    row.Root.Size=new Vector2(width,MobileOptionHeight+4);
                    y+=row.Root.Size.Y;
                }
                else {row.Root.Size=new Vector2(width,rowHeight+extraHeight+(hasToggles && !inlineToggles?MobileOptionHeight:0));y+=row.Root.Size.Y;}
            }
            for(int g=0;g<sectionStarts.Count;g++)
            {var panel=_sectionPanels[p][g];panel.Position=new Vector2(0,sectionStarts[g]);panel.Size=new Vector2(width,(g+1<sectionStarts.Count ? sectionStarts[g+1] : y)-sectionStarts[g]-4);panel.QueueRedraw();}
            page.CustomMinimumSize=new Vector2(width,y);page.Size=new Vector2(width,y);
        }
        LayoutMobilePage(false);
        // Page minimums must shrink before the containing scroll area. A
        // landscape-to-portrait rotation otherwise retains invisible width.
        PageList.Size=new Vector2(width,PageList.CustomMinimumSize.Y);
        _optionsScroll.Position=new Vector2(x,tabsTop+Wa2OptionTabArt.MobileTabHeight+4);_optionsScroll.Size=new Vector2(width,Math.Max(40,bottom-tabsTop-Wa2OptionTabArt.MobileTabHeight-4));
        column.PlaceTrack(_optionsTrack,_optionsScroll.Position.Y,_optionsScroll.Size.Y);_optionsTrack.QueueRedraw();
        var caption=GetNode<TextureRect>("OriginalPageCaption");caption.Show();
        caption.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;caption.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
        var nav=CenterPageControls(new Rect2(x,0,width,0),content.GetCenter().X,navigationTop,portrait?328:260);
        float navWidth=nav.Size.X,navX=nav.Position.X,navY=nav.Position.Y;
        LayoutMobileDetails(new Rect2(x,bottom+2,width,guideHeight));
        caption.Position=new Vector2(navX+48,navY);caption.Size=new Vector2(navWidth-96,44);
        var previous=GetNode<Wa2Button>("PreviousPage");var next=GetNode<Wa2Button>("NextPage");
        foreach(var arrow in new[]{previous,next})
        {
            arrow.IgnoreTextureSize=true;arrow.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
            arrow.HoverArtwork=arrow.TextureNormal;
            arrow.Size=new Vector2(44,44);
        }
        previous.Position=new Vector2(navX,navY);next.Position=new Vector2(navX+navWidth-44,navY);
        DefaultBtn.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);DefaultBtn.IgnoreTextureSize=true;DefaultBtn.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
        DefaultBtn.ZIndex=6;
        PlaceRestoreDefaults(DefaultBtn,content,RestoreDefaultsArtwork);
        _engine.UiMgr.UIConfirm.ConfigureMobileViewport(viewport,safeArea);
    }

    private static float CaptionCenter(MobileRow row)=>row.Label.Position.Y+(row.Caption is { } caption?
        caption.Position.Y+caption.InkCenterY():Wa2MobileSettingsRule.TextureInkCenter(row.Label));

    private static void AlignLandscapeLeader(MobileRow row,Wa2MobileSettingsRule leader,float column,float controlsX)
    {
        // The first line of controls also anchors rows that have a second
        // line of buttons or a stacked meter beneath the toggle.
        const float centerY=MobileOptionHeight/2;
        row.Label.Position+=new Vector2(0,centerY-CaptionCenter(row));
        leader.PlaceLeader(column,controlsX,centerY);
    }

    private static float LayoutServiceOption(MobileRow row,float width,float? leaderColumn)
    {
        const float inset=8, labelHeight=28, gap=10;
        float usable=width-2*inset;
        float buttonWidth=Math.Min(usable,Math.Clamp(usable*.28f,96,140));
        float inlineLabelWidth=usable-buttonWidth-gap;
        bool inline=row.Caption.WidthAt(14)+2<=inlineLabelWidth;
        float controlY=inline?0:labelHeight;
        float labelWidth=inline?inlineLabelWidth:usable;
        if(inline && leaderColumn is float column)labelWidth=Math.Min(labelWidth,column-inset-gap);
        row.Label.Position=new Vector2(inset,inline?(MobileOptionHeight-labelHeight)/2:0);
        row.Label.Size=row.Caption.Size=new Vector2(labelWidth,labelHeight);
        row.Buttons.Position=new Vector2(inline?width-inset-buttonWidth:(width-buttonWidth)/2,controlY);
        row.Buttons.Size=new Vector2(buttonWidth,MobileOptionHeight);
        if(inline && leaderColumn is float start)
        {
            var leader=row.Leader??=Wa2MobileSettingsRule.AddLeader(row.Root);
            AlignLandscapeLeader(row,leader,start,row.Buttons.Position.X);
        }
        else row.Leader?.Hide();
        float height=controlY+MobileOptionHeight+6;
        row.Root.Size=new Vector2(width,height);
        return height;
    }

    private static void LayoutMobileMeter(TextureProgressBar meter,TextureRect backing,Vector2 origin,float controlsWidth)
    {
        float width=Math.Clamp(controlsWidth-100,1,334),scale=width/334;
        // Scale the complete track uniformly, including its end captions.
        // The authored height is the maximum even when a tablet has space.
        backing.Position=origin+new Vector2((controlsWidth-width)/2,(MobileOptionHeight-36*scale)/2);
        backing.Size=new Vector2(width,backing.Texture.GetHeight()*scale);
        meter.Position=backing.Position+new Vector2(0,2*scale);
        meter.Scale=Vector2.One*scale;
    }

    private void LayoutMobilePage(bool resetScroll=true)
    {
        if(_optionsScroll==null)return;
        for(int i=0;i<PageCount;i++)PageList.GetChild<Control>(i).Visible=i==_page;
        PageList.CustomMinimumSize=PageList.GetChild<Control>(_page).CustomMinimumSize;
        PageList.Size=PageList.CustomMinimumSize;
        PlaceMobileDetails();
        if(resetScroll){
            _optionsTouch.CancelGesture();
            _optionsTouch.CancelLayoutRestore();
            _optionsScroll.GetMinimumSize();
            _optionsScroll.GetVScrollBar().MaxValue=PageList.CustomMinimumSize.Y;
            _optionsScroll.QueueSort();
            var mark=_pageScroll[_page];
            _optionsScroll.ScrollVertical=mark is { } row
                ?Mathf.RoundToInt(row.item.Position.Y+row.fraction*row.item.Size.Y):0;
            // ScrollContainer settles the new visible child's range during
            // its queued sort. Reapply the anchor once the range is current.
            _optionsTouch.RestoreVerticalPosition(mark);
            _optionsTrack.ShowIdleIndicator();
        }
    }
    private void RememberMobileScroll()
    {
        if(_optionsScroll==null)return;
        var page=PageList.GetChild<Control>(_page);
        _pageScroll[_page]=_optionsTouch.CaptureVerticalPosition(page,item=>_mobileRows[_page].Any(row=>row.Root==item));
    }
    private static void StyleClassicToggle(Wa2Button button,string text,int size,int height)
    {
        button.AccessibilityName=text;
        button.TextureNormal=button.TexturePressed=button.HoverArtwork=null;
        var art=Wa2MobileSettingsButtonArt.AddCaption(button,text,size,height);
        void Restyle()=>art.SetCaptionSelected(button.ButtonPressed);
        button.Toggled+=_=>Restyle();
        button.ButtonUp+=Restyle;
        Restyle();
    }
}

// The PC On/Off buttons are 248px wide. Preserve their lettering and end caps,
// removing only the decorative blank spans instead of shrinking text to a dash.
public partial class Wa2MobileCompactToggle : Control
{
    public Wa2Button Button;
    private Texture2D _outline;
    public bool ShowingPress=>Button.AuthoredHover && !Button.Disabled;
    public override void _Ready()
    {
        Button.Resized+=()=>{Size=Button.Size;QueueRedraw();};Size=Button.Size;
        Button.Toggled+=_=>QueueRedraw();
        Button.AuthoredHoverChanged+=_=>QueueRedraw();
        if(Button.TextureNormal is AtlasTexture original)
            _outline=Wa2OptionHoverFrame.Outline(Wa2Resource.GetTgaImage("sys_03220.tga"),(Rect2I)original.Region);
    }
    public override void _Draw()
    {
        bool pressed=ShowingPress;
        var texture=Button.ButtonPressed ? Button.TexturePressed : Button.TextureNormal;
        if(texture==null)return;
        float sourceWidth=texture.GetWidth(),sourceHeight=texture.GetHeight();
        float scale=Math.Min(.93f,Size.X/112),width=Math.Min(Size.X,sourceWidth*scale),h=sourceHeight*scale;
        float x=(Size.X-width)/2,y=(Size.Y-h)/2,cap=24*scale,letter=64*scale;
        float fill=Math.Max(0,(width-2*cap-letter)/2),middle=(sourceWidth-64)/2;
        // Light the held plate without giving it the selected appearance.
        // Move only the artwork, keeping the full hit target stationary.
        if(pressed && Wa2EngineMain.Engine.UiMgr.MobileMotionEnabled)y+=1;
        float light=pressed?(Button.ButtonPressed?1.14f:1.46f):1;
        var tint=new Color(light,light,light);
        void DrawPlate(Texture2D art,Color modulate)
        {
            void Slice(float targetX,float targetWidth,float sourceX,float sampleWidth) =>
                DrawTextureRectRegion(art,new Rect2(x+targetX,y,targetWidth,h),new Rect2(sourceX,0,sampleWidth,sourceHeight),modulate);
            Slice(0,cap,0,24);
            if(fill>0)Slice(cap,fill,25,middle-25);
            Slice(cap+fill,letter,middle,64);
            if(fill>0)Slice(cap+fill+letter,fill,middle+64,sourceWidth-middle-88);
            Slice(width-cap,cap,sourceWidth-24,24);
        }
        DrawPlate(texture,tint);
        if(_outline!=null && pressed)
            DrawPlate(_outline,Colors.White);
    }
}

// Source section matte and corner shape from the original display-settings
// group. Only the empty field expands; lettering and ornament are separate.
public partial class Wa2MobileOptionsGroup : Control
{
    public Texture2D Atlas;
    public override void _Draw()
    {
        if(Atlas==null)return;
        float c=12;
        void Part(Rect2 source,Rect2 target)=>DrawTextureRectRegion(Atlas,target,source);
        Part(new Rect2(8,24,1,1),new Rect2(c,c,Size.X-2*c,Size.Y-2*c));
        Part(new Rect2(20,0,1,20),new Rect2(c,0,Size.X-2*c,c));
        Part(new Rect2(20,36,1,20),new Rect2(c,Size.Y-c,Size.X-2*c,c));
        Part(new Rect2(0,24,20,1),new Rect2(0,c,c,Size.Y-2*c));
        Part(new Rect2(1004,24,20,1),new Rect2(Size.X-c,c,c,Size.Y-2*c));
        Part(new Rect2(0,0,20,20),new Rect2(0,0,c,c));
        Part(new Rect2(1004,0,20,20),new Rect2(Size.X-c,0,c,c));
        Part(new Rect2(0,36,20,20),new Rect2(0,Size.Y-c,c,c));
        Part(new Rect2(1004,36,20,20),new Rect2(Size.X-c,Size.Y-c,c,c));
    }

}
