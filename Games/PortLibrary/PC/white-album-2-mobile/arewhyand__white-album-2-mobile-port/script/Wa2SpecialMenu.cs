// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

// The Special Contents edition supplies its own title art and section strips.
// Its story entries still launch through the same engine as the main title.
public partial class Wa2SpecialMenu : Control
{
    private const float NavigationButtonHeight=54;
    private Wa2EngineMain _game;
    private ScrollContainer _scroll;
    private GridContainer _entries;
    private Wa2MobileBacklogTrack _track;
    private Wa2MobileTouchList _touchList;
    private GpuParticles2D _snow;
    private Wa2NovelDocumentView _document;
    private TextureRect _street, _logo, _credit, _heading, _hint;
    private Texture2D _glows, _sectionArt, _letters;
    private Texture2D _hintSheet;
    private Wa2Button _hoverRow, _focusRow, _hintRow;
    private Wa2Button _coveredRow;
    private Texture2D _coveredRowNormal;
    private enum HintInput { Mouse, Touch, Focus }
    private HintInput _hintInput=HintInput.Mouse;
    private AudioStream _selectSound, _confirmSound;
    private Wa2Button _back, _categoryContinue, _categoryOptions;
    private Vector2 _viewport;
    private Rect2 _safe;
    private int _section;
    private Tween _sectionFade;
    private int _destination;
    private static readonly string[] Sections = { "Title Menu", "Mini After Story", "Digital Novel", "Voice Drama", "Extra Episode" };
    private static readonly (string English,string Japanese)[] DramaNames = {
        ("Before the Festival","祭りの前～ふたりの二十四時間～"),
        ("Day of the Festival","祭りの日～舞台の下の物語～"),
        ("One-Night Triumphant Return","一泊二日の凱旋"),
        ("Reunion and Redemption During New Year","再会と贖罪のニューイヤー"),
        ("New Year’s Eve 2016","2016年の大晦日"),
        ("Bedtime Stories","幸せの日～ベッドの上の物語～")
    };
    internal static string DramaTitle(int collection)
    {
        var title=DramaNames[collection-80];
        return Wa2MenuText.Local(title.English,title.Japanese);
    }
    private static readonly string[][] Stories = {
        Array.Empty<string>(), new[]{"6001","6101"}, new[]{"5400","5000","5300","5200","5100","7300","7000","7100","7200"},
        Array.Empty<string>(), new[]{"4000"}
    };
    // Five titles in the original left column, then four on the right.
    private static readonly string[] NovelGridOrder={"5400","7300","5000","7000","5300","7100","5200","7200","5100"};
    public bool AtTitle => _section==0;
    internal int ControllerSection=>_section;
    internal bool ControllerBusy=>!CanInteract();
    internal Control ControllerDocument=>_document;
    internal Wa2SettingFocus ControllerList {get;private set;}
    internal IEnumerable<BaseButton> ControllerRows()
    {
        if(ControllerList!=null)yield return ControllerList;
        else foreach(var row in _entries.GetChildren().OfType<Wa2Button>())yield return row;
        yield return _categoryContinue;
        yield return _categoryOptions;
        yield return _back;
    }
    public bool UsesSharedMobileLayout { get; private set; }
    public Rect2 CatalogBounds => _scroll.GetGlobalRect();

    public override void _Ready()
    {
        _game = Wa2EngineMain.Engine;
        _glows = Wa2Resource.GetTgaImage("t0101.tga");
        _sectionArt = EditionArt("201");
        _letters = EditionArt("100", requireLocalText:true);
        _hintSheet = EditionArt("200", requireLocalText:true);
        _selectSound = Wa2Resource.GetSeStream(9212);
        _confirmSound = Wa2Resource.GetSeStream(8905);
        _street = Artwork(this,EditionArt("000"),TextureRect.StretchModeEnum.KeepAspectCovered);
        // The companion ships its street and logo separately. Snow sits between
        // them, using the same mounted weather sheet and simulation as the title.
        _snow = (GpuParticles2D)_game.UiMgr.TitleMenu.GetNode<GpuParticles2D>("GPUParticles2D").Duplicate();
        _snow.Name = "CatalogSnow";
        _snow.Preprocess = 1.5;
        _snow.Visible = _snow.Emitting = false;
        AddChild(_snow);
        VisibilityChanged += ApplyMotion;
        _logo = Artwork(this,EditionArt("011"));
        _logo.Name = "EditionLogo";
        _credit = Artwork(this,Wa2Resource.GetTgaImage("t0020.tga"));
        _heading = Artwork(this,Region(_sectionArt,0,288,40));
        _hint = Artwork(_heading,null);
        _hint.Name="CommandHint";
        _hint.Hide();
        _scroll = new ScrollContainer { Name="Catalog", HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
            VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever, FollowFocus=false };
        AddChild(_scroll);
        _entries = new GridContainer { Columns=1,Name="Contents", SizeFlagsHorizontal=SizeFlags.ExpandFill };
        _entries.AddThemeConstantOverride("v_separation",1);
        _entries.AddThemeConstantOverride("h_separation",8);
        _scroll.AddChild(_entries);
        _entries.MinimumSizeChanged+=()=>{if(_viewport.X>0)Layout(_viewport,_safe);};
        _track = new Wa2MobileBacklogTrack { Bar=_scroll.GetVScrollBar(), Atlas=Wa2Resource.GetTgaImage("sys_00030.tga"), Active=CanInteract };
        AddChild(_track);
        _track.Bar.Changed += RefreshTrack;
        _track.Bar.ValueChanged += _ => _track.QueueRedraw();
        _touchList = new Wa2MobileTouchList { Scroll=_scroll, Buttons=()=>_entries.GetChildren().OfType<Wa2Button>().ToArray(),
            Active=CanInteract,ScrollGestureChanged=_track.SetScrollInteraction,ScrollAttempt=_track.FlashScrollIndicator };
        _touchList.PressCanceled=()=>{_hoverRow=null;RefreshHint();};
        AddChild(_touchList);
        _track.UserInteraction=_touchList.CancelLayoutRestore;
        _track.GripChanged=_touchList.SetScrollbarGrip;
        var backRow = new BoxContainer { Vertical=true, Name="Navigation", Alignment=BoxContainer.AlignmentMode.Center };
        backRow.AddThemeConstantOverride("separation",0);
        AddChild(backRow);
        _categoryContinue=AddRow(backRow,"Continue","CategoryContinue",21,()=>OpenPage(_game.UiMgr.LoadSaveMenu,_game.UiMgr.OpenLoadMenu),navigation:true);
        _categoryOptions=AddRow(backRow,"Options","CategoryOptions",22,()=>OpenPage(_game.UiMgr.OptionsMenu,_game.UiMgr.OpenOptionsMenu),navigation:true);
        _back = AddRow(backRow,"Return","Back",23,ReturnToParent,navigation:true);
        SelectSection(0);
        Layout(new Vector2(1280,720),new Rect2(0,0,1280,720));
        Hide();
    }

    public void ShowTitle()
    {
        CloseDocument();
        _sectionFade?.Kill();
        _sectionFade=null;
        _scroll.Modulate=_heading.Modulate=Colors.White;
        SelectSection(0);
    }

    internal void ReturnToParent()
    {
        if(_document!=null)CloseDocument();
        else if(CanInteract() && !AtTitle)Navigate(0);
    }

    private void Navigate(int section)
    {
        if(!UsesSharedMobileLayout || !_game.UiMgr.MobileMotionEnabled){SelectSection(section);return;}
        _destination=section;
        _sectionFade=CreateTween();
        double duration=.12*_game.UiMgr.MobileMotionScale;
        _sectionFade.TweenProperty(_scroll,"modulate:a",0,duration);
        _sectionFade.Parallel().TweenProperty(_heading,"modulate:a",0,duration);
        _sectionFade.TweenCallback(Callable.From(()=>{
            SelectSection(section);
            _scroll.Modulate=Colors.White;
            RevealRows(0);
        }));
        _sectionFade.TweenMethod(Callable.From<float>(RevealRows),0f,1f,duration*2);
        _sectionFade.Parallel().TweenProperty(_heading,"modulate:a",1,duration);
        _sectionFade.TweenCallback(Callable.From(()=>_sectionFade=null));
    }

    private void RevealRows(float progress)
    {
        int row=0;
        foreach(Wa2Button button in _entries.GetChildren().OfType<Wa2Button>())
        {
            float alpha=Math.Clamp(progress*2-Math.Min(row++,5)/5f,0f,1f);
            button.Modulate=new Color(button.Modulate,alpha);
        }
    }

    private void SelectSection(int section)
    {
        ClearHint();
        _touchList.ResetForReplacedContent();
        _track.ReleaseGrip();
        if(ControllerList!=null)
        {
            RemoveChild(ControllerList);
            ControllerList.QueueFree();
            ControllerList=null;
        }
        foreach (Node child in _entries.GetChildren()) { _entries.RemoveChild(child); child.QueueFree(); }
        _section=section;
        _scroll.ScrollVertical=0;
        _heading.Texture=Region(_sectionArt,section*40,288,40);
        _categoryContinue.Visible=section is 1 or 2 or 4;
        _categoryOptions.Visible=section!=0;
        _back.GetParent<Control>().Visible=section!=0;
        if(section==0)
        {
            for(int i=1;i<Sections.Length;i++)
            {
                int target=i;
                var button=AddRow(_entries,Sections[i],"Section"+i,i-1,()=>Navigate(target));
                bool available=i switch {
                    2 when Wa2GameData.Current.UsesExternalNovels => Stories[i].Any(script =>
                        System.IO.File.Exists(Wa2GameData.Current.Resolve("Digital Novel/"+Wa2NovelDocument.Edition(script).File))),
                    3 => Wa2DramaPlayer.HasAvailableAudio(),
                    _ => Stories[i].Any(Wa2Resource.HasScriptPair)
                };
                SetAvailable(button,available);
            }
            _entries.AddChild(new Control { Name="SystemSpacer", CustomMinimumSize=new Vector2(0,18), MouseFilter=MouseFilterEnum.Ignore });
            AddRow(_entries,"Continue","Continue",21,()=>OpenPage(_game.UiMgr.LoadSaveMenu,_game.UiMgr.OpenLoadMenu));
            AddRow(_entries,"Options","Options",22,()=>OpenPage(_game.UiMgr.OptionsMenu,_game.UiMgr.OpenOptionsMenu));
        }
        else if(section==3)
        {
            for(int i=0;i<DramaNames.Length;i++)
            {
                int id=80+i;
                var button=AddRow(_entries,DramaTitle(id),"DramaCollection"+id,14+i,()=>OpenRadioDramas(id));
                SetAvailable(button,Wa2DramaPlayer.HasAvailableAudio(id));
            }
        }
        else foreach(string script in Stories[section])
        {
            var entry=Wa2Content.SpecialEntries.First(e=>e.Script==script);
            int row=script switch { "6001"=>4,"6101"=>5,"5400"=>6,"5000"=>7,"5300"=>8,"5200"=>9,
                "5100"=>10,"7000"=>11,"7100"=>12,"7200"=>13,"4000"=>20,"7300"=>25,_=>-1 };
            if(section==2 && Wa2GameData.Current.UsesExternalNovels)
            {
                var (file,excerpt)=Wa2NovelDocument.Edition(script);
                bool pdf=file.EndsWith(".pdf",StringComparison.OrdinalIgnoreCase);
                string path=Wa2GameData.Current.Resolve("Digital Novel/"+file);
                bool available=System.IO.File.Exists(path);
                string detail=available ? (pdf ? "PDF" : excerpt ? "Local excerpt" : "Local text") : "File missing";
                var document=AddRow(_entries,entry.English,"Document"+script,row,()=>{
                    if(pdf)OpenDocument(path,entry.English);
                    else OpenArticle(path,entry.English,excerpt);
                },detail);
                SetAvailable(document,available);
                continue;
            }
            var button=AddRow(_entries,entry.Label(Wa2GameData.Current.Language),"Story"+script,row,()=>Start(script));
            SetAvailable(button,Wa2Resource.HasScriptPair(script));
        }
        if(section is 2 or 3)
        {
            var choices=_entries.GetChildren().OfType<Wa2Button>().Where(button=>!button.Disabled).ToArray();
            if(choices.Length>0)ControllerList=Wa2SettingFocus.Add(this,new Wa2SettingFocus {
                Name="ControllerCatalogList",Key="catalog-list",AccessibilityName=Wa2MenuText.Display(Sections[section]),
                FocusFrame=_scroll,HighlightFrame=true,Choices=choices},_scroll.GetIndex());
        }
        if(_viewport.X>0)Layout(_viewport,_safe);
    }

    private static void SetAvailable(Wa2Button button,bool available)
    {
        button.Disabled=!available;
        button.Modulate=available ? Colors.White : new Color(.72f,.77f,.78f);
    }

    private Wa2Button AddRow(Container parent,string title,string name,int row,Action action,string detail=null,bool navigation=false)
    {
        // Mirror the mounted title menu's distinction between browsing a
        // category and committing a story, opening a document, or returning.
        bool commit=name=="Back" || name.StartsWith("Story",StringComparison.Ordinal) || name.StartsWith("Document",StringComparison.Ordinal);
        var button=AddContentButton(parent,_glows,commit?_confirmSound:_selectSound,title,name,()=>{if(CanInteract())action();});
        TextureRect lettering=null;
        if(_letters!=null && row>=0 && (row+1)*40<=_letters.GetHeight())
        {
            // Two English names begin one pixel above the nominal next cell.
            // Sample the entire name and leave the following label in its own row.
            int y=row*40;
            int height=40;
            if(Wa2GameData.Current.Language=="en"){y=Math.Max(0,y-1);height=39;}
            var cell=Region(_letters,y,400,height);
            if(navigation)cell.Region=NavigationInk(y,height);
            cell.FilterClip=true;
            lettering=Artwork(button,cell);
            lettering.Name="CatalogLettering";
            lettering.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
            button.GetChild<Label>(0).Hide();
        }
        if(detail!=null || lettering==null)FitTitleRow(button,detail,lettering,navigation?NavigationButtonHeight:44);
        if(navigation)
        {
            button.CustomMinimumSize=new Vector2(0,NavigationButtonHeight);
            if(lettering!=null)
            {
                // Fit the visible lettering instead of scaling its full-width atlas cell.
                lettering.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
                void FitLettering()
                {
                    float height=Math.Min(24,button.Size.Y);
                    lettering.Position=new Vector2(6,(button.Size.Y-height)/2);
                    lettering.Size=new Vector2(Math.Max(1,button.Size.X-12),height);
                }
                button.Resized+=FitLettering;
                FitLettering();
            }
            else if(button.FindChild("NavigationLabel",true,false) is Label caption)
                caption.AddThemeFontSizeOverride("font_size",23);
        }
        if(row>=0)
        {
            button.SetMeta("caption_row",row);
            button.HoverArtwork=name.StartsWith("DramaCollection",StringComparison.Ordinal)
                ?button.TextureNormal:button.TexturePressed;
            button.AuthoredHoverChanged+=active=>{if(active)_hoverRow=button;else if(_hoverRow==button)_hoverRow=null;RefreshHint();};
            button.FocusEntered+=()=>{_focusRow=button;RefreshHint();};
            button.FocusExited+=()=>{if(_focusRow==button)_focusRow=null;RefreshHint();};
        }
        return button;
    }

    private Rect2 NavigationInk(int y,int height)
    {
        var original=new Rect2I(0,y,400,height);
        using var sheet=_letters.GetImage();
        using var normal=sheet.GetRegion(original);
        using var selected=sheet.GetRegion(new Rect2I(400,y,400,height));
        var blank=new Rect2I(Vector2I.Zero,original.Size);
        var ink=normal.GetUsedRect().Merge(selected.GetUsedRect()).Grow(1).Intersection(blank);
        return ink.HasArea() ? new Rect2(ink.Position+original.Position,ink.Size) : original;
    }

    private static void FitTitleRow(Wa2Button button,string detail,TextureRect lettering,float minimumHeight)
    {
        var title=button.GetChild<Label>(0);
        var captions=new VBoxContainer {Alignment=BoxContainer.AlignmentMode.Center,MouseFilter=MouseFilterEnum.Ignore};
        captions.AddThemeConstantOverride("separation",1);
        button.AddChild(captions);
        captions.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        captions.OffsetLeft=8;captions.OffsetRight=-8;
        title.Reparent(captions,false);
        if(lettering!=null)
        {
            lettering.Reparent(captions,false);
            lettering.CustomMinimumSize=new Vector2(0,33);
        }
        if(detail!=null)
        {
            button.AccessibilityName=title.Text+", "+detail;
            var format=new Label {Name="DocumentFormat",Text=detail,HorizontalAlignment=HorizontalAlignment.Center,
                MouseFilter=MouseFilterEnum.Ignore,TextureFilter=TextureFilterEnum.Linear};
            format.AddThemeFontOverride("font",Wa2EditionTypeface.Current);
            format.AddThemeFontSizeOverride("font_size",15);
            format.AddThemeColorOverride("font_color",new Color(.80f,.94f,.95f));
            format.AddThemeColorOverride("font_shadow_color",new Color(.025f,.04f,.05f,.92f));
            format.AddThemeConstantOverride("shadow_offset_y",1);
            captions.AddChild(format);
        }
        void Fit()=>button.CustomMinimumSize=new Vector2(button.CustomMinimumSize.X,Math.Max(minimumHeight,captions.GetCombinedMinimumSize().Y+8));
        captions.MinimumSizeChanged+=Fit;
        Fit();
    }

    // The English companion executable uses Te***, the Japanese executable
    // uses T0***. Both verified English editions carry the same menu sheets.
    private static Texture2D EditionArt(string number,bool requireLocalText=false)
    {
        string language=Wa2GameData.Current.Language;
        string translated="te"+number+".tga";
        if(language=="en" && Wa2Resource.FileDic.ContainsKey(translated))
            return Wa2Resource.GetTgaImage(translated);
        return requireLocalText && language!="ja" ? null : Wa2Resource.GetTgaImage("t0"+number+".tga");
    }

    public override void _Input(InputEvent input)
    {
        if(!IsVisibleInTree())return;
        switch(input)
        {
            case InputEventScreenTouch { Index:0 } or InputEventScreenDrag { Index:0 } or InputEventMouseButton {Device:-1}:
                _hintInput=HintInput.Touch;
                break;
            case InputEventMouseMotion { Device:not -1 } or InputEventMouseButton { Device:not -1 }:
                _hintInput=HintInput.Mouse;
                break;
            case InputEventKey or InputEventJoypadButton or InputEventJoypadMotion:
                _hintInput=HintInput.Focus;
                break;
            default:return;
        }
        RefreshHint();
    }

    private void ClearHint()
    {
        _hoverRow=_focusRow=null;
        CommitReturnedFocus();
        SetHint(null);
    }

    internal void ReturnFromCoveredPage()
    {
        if(!Wa2ControllerSettings.ControllerPresent)CommitReturnedFocus();
        ApplyMotion();
    }

    internal void CommitReturnedFocus()
    {
        if(_coveredRow==null)return;
        if(IsInstanceValid(_coveredRow))_coveredRow.TextureNormal=_coveredRowNormal;
        _coveredRow=null;_coveredRowNormal=null;
        RefreshHint();
    }

    private void RefreshHint()
    {
        if(_hint==null)return;
        if(IsInstanceValid(_coveredRow))
        {
            SetHint(_coveredRow);
            return;
        }
        bool controller=Wa2ControllerSettings.ActiveDevice.HasValue;
        var row=controller?_focusRow:_hoverRow??(_hintInput==HintInput.Focus?_focusRow:null);
        if(!IsInstanceValid(row) || row.Disabled || !row.IsVisibleInTree() || !CanInteract())row=null;
        SetHint(row);
    }

    private void SetHint(Wa2Button row)
    {
        if(_hintRow==row)return;
        void Ink(Wa2Button button,float x)
        {
            if(IsInstanceValid(button) && button.FindChild("CatalogLettering",true,false) is TextureRect art &&
                art.Texture is AtlasTexture cell)
                cell.Region=new Rect2(new Vector2(x+cell.Region.Position.X%400,cell.Region.Position.Y),cell.Region.Size);
        }
        Ink(_hintRow,0);
        _hintRow=row;
        Ink(row,400);
        if(row!=null && _hintSheet!=null)
        {
            int offset=row.GetMeta("caption_row").AsInt32()*20;
            if(offset+20<=_hintSheet.GetHeight())
            {
                var cell=Region(_hintSheet,offset,288,20);
                cell.FilterClip=true;
                _hint.Texture=cell;
                _hint.Show();
                return;
            }
        }
        _hint.Hide();
    }

    private void ApplyMotion()
    {
        bool active=IsVisibleInTree() && _game.UiMgr.UiQueue.TryPeek(out var top) && top==this;
        bool chrome=active && _document==null;
        if(_logo.Visible!=chrome)
        {
            if(!chrome)ClearHint();
            _logo.Visible=_heading.Visible=_scroll.Visible=_credit.Visible=chrome;
            _back.GetParent<Control>().Visible=chrome && _section!=0;
            RefreshTrack();
        }
        if(!_game.UiMgr.MobileMotionEnabled && _sectionFade!=null)
        {
            _sectionFade.Kill();
            _sectionFade=null;
            SelectSection(_destination);
            _scroll.Modulate=_heading.Modulate=Colors.White;
        }
        bool enabled=chrome && _game.UiMgr.MobileMotionEnabled;
        _snow.Visible=enabled;
        if(_snow.Emitting!=enabled)_snow.Emitting=enabled;
        if(chrome)RefreshHint();
    }

    public override void _Process(double delta)
    {
        // Desktop has no phone layout callback to refresh the covered menu.
        if(!UsesSharedMobileLayout && IsVisibleInTree())ApplyMotion();
    }

    public void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        ApplyMotion();
        if(UsesSharedMobileLayout && viewport==_viewport && safe==_safe)return;
        UsesSharedMobileLayout=true;
        TopLevel=true;
        Layout(viewport,safe);
    }

    private void RefreshTrack()
    {
        _track.Visible=_scroll.Visible && _document==null && _track.Bar.MaxValue>_track.Bar.Page+1;
        _track.QueueRedraw();
    }

    private void Layout(Vector2 viewport,Rect2 safe)
    {
        _touchList.PreserveVerticalPosition(_entries);
        _track.ReleaseGrip();
        _viewport=viewport;
        _safe=safe;
        SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        Position=Vector2.Zero; Size=viewport; _street.Size=viewport;
        bool portrait=viewport.Y>viewport.X;
        TitleMenu.LayoutTitleSnow(_snow,viewport);
        // The PC title stacks its logo, story categories, system commands,
        // and section caption on one axis. Preserve it where six touch targets
        // fit below the logo, and share the width on short landscape screens.
        bool twoColumns=_section==2 && safe.Size.X>=680 && (!portrait || safe.Size.X>=800);
        bool stacked=portrait || safe.Size.Y>=560 || twoColumns;
        _entries.Columns=twoColumns?2:1;
        if(_section==2 && _entries.GetChildCount()==Stories[2].Length)
        {
            string prefix=Wa2GameData.Current.UsesExternalNovels?"Document":"Story";
            var order=twoColumns?NovelGridOrder:Stories[2];
            for(int i=0;i<order.Length;i++)
            {
                var entry=_entries.GetNodeOrNull<Wa2Button>(prefix+order[i]);
                if(entry!=null && entry.GetIndex()!=i)_entries.MoveChild(entry,i);
            }
        }
        float center=stacked?safe.GetCenter().X:safe.Position.X+safe.Size.X*.69f;
        float preferred=Math.Min(stacked?safe.Size.X-54:safe.Size.X*.52f,twoColumns?820:400);
        var column=stacked?Wa2MenuColumn.Fit(safe,preferred)
            :new Wa2MenuColumn(center-preferred/2,preferred,Math.Min(44,safe.End.X-center-preferred/2));
        float width=column.Width;
        float logoWidth=Math.Min(stacked?safe.Size.X*.88f:safe.Size.X*.43f,540);
        if(twoColumns && safe.Size.Y<560)logoWidth=Math.Min(logoWidth,safe.Size.Y*.5f);
        _logo.Size=new Vector2(logoWidth,logoWidth*448/752);
        _logo.Position=new Vector2((stacked?safe.GetCenter().X:safe.Position.X+safe.Size.X*.22f)-logoWidth/2,
            stacked?safe.Position.Y:safe.GetCenter().Y-_logo.Size.Y*.58f);
        float start=stacked?safe.Position.Y+_logo.Size.Y*.75f:safe.Position.Y+6;
        float end=safe.End.Y-28;
        var nav=_back.GetParent<BoxContainer>();
        int navCount=_categoryContinue.Visible?3:2;
        float navWidth=Math.Min(safe.Size.X-24,Math.Max(width,navCount*110));
        nav.Vertical=navWidth<navCount*110;
        int navRows=nav.Vertical?(_categoryContinue.Visible?3:2):1;
        float navigationHeight=_section==0?0:NavigationButtonHeight*navRows;
        float limit=Math.Max(44,end-start-36-navigationHeight);
        float height=Math.Min(_entries.GetCombinedMinimumSize().Y,limit);
        float top=start+Math.Max(0,limit-height)*(stacked?.25f:.5f);
        _scroll.Position=new Vector2(column.Left,top);
        _scroll.Size=new Vector2(width,height);
        _heading.Position=new Vector2(center-width/2,top+height+navigationHeight);
        _heading.Size=new Vector2(width,36);
        // In each 40-pixel section cell the line is at y=20. The 20-pixel
        // command cell occupies the otherwise clear area immediately above it.
        float scale=Math.Min(width/288f,_heading.Size.Y/40f);
        _hint.Size=new Vector2(288,20)*scale;
        _hint.Position=(_heading.Size-new Vector2(288,40)*scale)/2;
        column.PlaceTrack(_track,top,height);
        float navMin=safe.Position.X+12;
        float navLeft=Math.Clamp(center-navWidth/2,navMin,Math.Max(navMin,safe.End.X-12-navWidth));
        nav.Position=new Vector2(navLeft,_scroll.Position.Y+height);
        nav.Size=new Vector2(navWidth,navigationHeight);
        _credit.Size=new Vector2(194,18);
        _credit.Position=new Vector2(safe.End.X-202,safe.End.Y-22);
        RefreshTrack();
        _document?.Layout(safe);
    }

    internal static Wa2Button AddContentButton(Container parent,Texture2D glows,AudioStream sound,string title,string name,Action action)
    {
        title=Wa2MenuText.Display(title);
        var button=new Wa2Button {Name=name,AccessibilityName=title,IgnoreTextureSize=true,
            StretchMode=TextureButton.StretchModeEnum.Scale,
            ActionMode=BaseButton.ActionModeEnum.Release,
            CustomMinimumSize=new Vector2(0,44),SizeFlagsHorizontal=SizeFlags.ExpandFill,
            TextureNormal=Region(glows,0,320,40),TexturePressed=Region(glows,40,320,40),ClickStream=sound};
        parent.AddChild(button);
        var label=new Label {Name="NavigationLabel",Text=title,HorizontalAlignment=HorizontalAlignment.Center,VerticalAlignment=VerticalAlignment.Center,
            AutowrapMode=TextServer.AutowrapMode.WordSmart,MouseFilter=MouseFilterEnum.Ignore};
        label.AddThemeFontOverride("font",Wa2EditionTypeface.Current);label.AddThemeFontSizeOverride("font_size",19);
        label.TextureFilter=TextureFilterEnum.Linear;
        label.AddThemeColorOverride("font_shadow_color",new Color(.025f,.04f,.05f,.92f));
        label.AddThemeConstantOverride("shadow_offset_x",1);label.AddThemeConstantOverride("shadow_offset_y",1);
        label.AddThemeConstantOverride("outline_size",3);label.AddThemeColorOverride("font_outline_color",new Color(.025f,.04f,.05f));
        button.AddChild(label);label.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        label.OffsetLeft=8;label.OffsetRight=-8;
        var selectedInk=new Color(1,.93f,.48f);
        void RestoreInk()=>label.Modulate=button.AuthoredHover || button.ToggleMode && button.ButtonPressed?selectedInk:Colors.White;
        button.Toggled+=_=>RestoreInk();
        button.AuthoredHoverChanged+=hovered=>{if(hovered)label.Modulate=selectedInk;else RestoreInk();};
        button.Pressed+=action;
        return button;
    }

    internal static TextureRect Artwork(Control parent,Texture2D texture,TextureRect.StretchModeEnum stretch=TextureRect.StretchModeEnum.KeepAspectCentered)
    {
        var image=new TextureRect {Texture=texture,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=stretch,MouseFilter=MouseFilterEnum.Ignore};
        parent.AddChild(image);
        return image;
    }
    internal static AtlasTexture Region(Texture2D texture,int y,int width,int height)=>
        new(){Atlas=texture,Region=new Rect2(0,y,width,height)};
    private bool CanInteract()=>_document==null && IsVisibleInTree() && _sectionFade==null && !_game.UiMgr.Transition.Busy &&
        _game.UiMgr.UiQueue.TryPeek(out var top) && top==this;
    private void OpenPage(BasePage page,Action open)
    {
        var source=_focusRow;
        if(UsesSharedMobileLayout)page.ConfigureMobileViewport(_viewport,_safe);
        open();
        if(UsesSharedMobileLayout && Wa2ControllerSettings.ControllerPresent && IsInstanceValid(source) &&
            _game.UiMgr.UiQueue.TryPeek(out var active) && active==page)
        {
            _coveredRow=source;
            _coveredRowNormal=source.TextureNormal;
            source.TextureNormal=source.TexturePressed;
            SetHint(source);
        }
    }
    private void OpenArticle(string path,string title,bool excerpt)
    {
        try
        {
            string article=Wa2NovelDocument.Read(path);
            _document=new Wa2NovelDocumentView();
            AddChild(_document);
            _document.Open(title,article,excerpt,_glows,_confirmSound,CloseDocument);
            _document.Layout(_safe);
            ApplyMotion();
        }
        catch(Exception ex) when(ex is System.IO.IOException or System.IO.InvalidDataException or
            UnauthorizedAccessException or System.Text.DecoderFallbackException)
        {
            _game.UiMgr.OpenNotice("The story text could not be read from this imported document.");
        }
    }

    private void CloseDocument()
    {
        if(_document==null)return;
        _document.Hide();
        _document.QueueFree();
        _document=null;
        ApplyMotion();
    }

    private void OpenDocument(string path,string title)
    {
        if (path == null || !System.IO.File.Exists(path))
        {
            _game.UiMgr.OpenNotice("This document is missing from the imported edition.");
            return;
        }
        try
        {
            using var file = System.IO.File.OpenRead(path);
            Span<byte> signature = stackalloc byte[5];
            if (file.Length > 128L * 1024 * 1024 || file.Read(signature) != signature.Length ||
                !signature.SequenceEqual("%PDF-"u8))
            {
                _game.UiMgr.OpenNotice("This story PDF is unreadable or too large. Copy it again from your Special Contents edition.");
                return;
            }
            if (Wa2PhoneUi.IsNativeMobile) Wa2PhoneUi.PreviewLocalDocument(path, title);
            else if (OS.ShellOpen(new Uri(path).AbsoluteUri) != Error.Ok)
                _game.UiMgr.OpenNotice("This device could not open the PDF.");
        }
        catch (Exception ex) when (ex is System.IO.IOException or UnauthorizedAccessException)
        {
            _game.UiMgr.OpenNotice("This story PDF could not be read. Check the file in your imported edition.");
        }
    }

    private void OpenRadioDramas(int collection)
    {
        if(!Wa2DramaPlayer.HasAvailableAudio())return;
        var player=new Wa2DramaPlayer { Collection=collection };
        _game.UiMgr.AddChild(player);
        if(UsesSharedMobileLayout)player.ConfigureMobileViewport(_viewport,_safe);
        player.Open();
    }
    private async void Start(string script)
    {
        if(!Wa2Resource.HasScriptPair(script))return;
        try
        {
            await _game.UiMgr.Transition.Run(()=>{
                _game.StartScript(script);
                _game.UiMgr.OpenGame();
            });
        }
        catch(Exception ex){_game.UiMgr.OpenNotice("This story could not be opened.\n\n"+ex.Message);}
    }
}
