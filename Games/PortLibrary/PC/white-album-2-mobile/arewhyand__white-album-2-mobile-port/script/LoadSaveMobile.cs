// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

public partial class LoadSaveMenu
{
    private ScrollContainer _saveScroll,_tabScroll;
    private VBoxContainer _saveSections;
    private GridContainer[] _savePages;
    private DataSlot[] _mobileSlots;
    private bool[] _loadedSavePages;
    private bool _saveLayoutReady,_savePageRefreshQueued;
    private int _saveLayoutRevision;
    private int _pendingSavePageSteps;
    private Tween _saveTabReveal;
    private Wa2MobilePageStrip _pageStrip;
    private Wa2MobileBacklogTrack _saveTrack;
    private Wa2MobileTouchList _saveListInput,_saveTabInput,_quickSaveInput;
    private Vector2 _saveViewport;
    private Wa2MenuColumn _saveColumn;
    private Rect2 _saveSafe;
    private Wa2Button _previousPage,_nextPage;
    private TextureRect _pageCaption;
    private Wa2QuickSaveCard _quickCard;
    private Wa2MenuSmallCaps _importInstructions;
    internal Wa2SettingFocus ControllerNumbered {get;private set;}
    internal Wa2SettingFocus ControllerQuick {get;private set;}
    internal bool HasControllerSaveGroups=>ControllerNumbered!=null;
    internal bool ControllerSaveBusy=>!CanInteractWithSlots();
    internal string ControllerSavePageKey=>Importing ? "saves:import" : $"saves:{_mode}";
    internal bool ControllerDeleteAvailable=>CanDeleteSave(GetViewport().GuiGetFocusOwner());
    private bool _savePadFooter;
    public Rect2 MobileScrollRect=>_saveScroll?.GetGlobalRect() ?? default;
    public int MobileScrollPosition=>_saveScroll?.ScrollVertical ?? 0;
    public Rect2 MobileTabRect=>_tabScroll?.GetGlobalRect() ?? default;
    public int MobileTabPosition=>_tabScroll?.ScrollHorizontal ?? 0;

    public override async void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        if(_saveScroll!=null && _saveViewport==viewport && _saveSafe==safe && _savePadFooter==UsesControllerFooter && FooterMatchesInput)
            return;
        bool first=_saveScroll==null;
        var focused=GetViewport().GuiGetFocusOwner() as DataSlot;
        bool revealFocus=!first && focused!=null && focused.IsVisibleInTree() && _saveScroll.IsAncestorOf(focused);
        bool atEnd=!first && !revealFocus && _pageNum==_savePages.Length-1 && Wa2ContinuousPages.AtEnd(_saveScroll);
        int revision=++_saveLayoutRevision;
        _saveLayoutReady=false;
        CancelMobilePageInput(preserveRow:true);
        _saveViewport=viewport;_saveSafe=safe;
        base.ConfigureMobileViewport(viewport,safe);
        if(_saveScroll==null)
        {
            _saveScroll=new ScrollContainer {Name="MobileSaveSlots",HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
                VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};
            AddChild(_saveScroll);
            BuildMobileSavePages();
            _saveTrack=new Wa2MobileBacklogTrack {Name="SaveSlotTrack",Bar=_saveScroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};
            _saveTrack.Active=CanInteractWithSlots;
            AddChild(_saveTrack);_saveTrack.Bar.ValueChanged+=_=>{
                _saveTrack.QueueRedraw();
                SyncSaveScroll();
            };
            _saveTrack.Bar.Changed+=_saveTrack.QueueRedraw;
            _saveListInput=new Wa2MobileTouchList {Scroll=_saveScroll,
                Buttons=()=>_mobileSlots,
                Active=CanInteractWithSlots,
                CanLongPress=button=>!Importing && ((DataSlot)button).HasMobileSave,
                LongPress=button=>ConfirmDelete((DataSlot)button),ScrollGestureChanged=_saveTrack.SetScrollInteraction,
                ScrollAttempt=_saveTrack.FlashScrollIndicator};
            AddChild(_saveListInput);
            _saveTrack.UserInteraction=_saveListInput.CancelLayoutRestore;
            _tabScroll=new ScrollContainer {Name="MobileSavePages",HorizontalScrollMode=ScrollContainer.ScrollMode.ShowNever,
                VerticalScrollMode=ScrollContainer.ScrollMode.Disabled,FollowFocus=false};
            _pageStrip=new Wa2MobilePageStrip {Atlas=Wa2Resource.GetTgaImage("sys_01020.tga"),SavePages=true,MouseFilter=MouseFilterEnum.Ignore};
            AddChild(_pageStrip);
            AddChild(_tabScroll);Tabs.Reparent(_tabScroll,false);Tabs.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
            Tabs.AddThemeConstantOverride("separation",0);
            foreach(Wa2Button tab in Tabs.GetChildren())
            {tab.IgnoreTextureSize=true;tab.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;tab.CustomMinimumSize=new Vector2(44,44);tab.ActionMode=BaseButton.ActionModeEnum.Release;tab.AddChild(new Wa2PageNumberArt {Button=tab});}
            foreach(Wa2Button tab in Tabs.GetChildren())
                if(tab.TextureNormal is AtlasTexture normal)
                {
                    tab.HoverArtwork=new AtlasTexture {Atlas=normal.Atlas,Region=new Rect2(normal.Region.Position.X,32,64,32)};
                    tab.TexturePressed=new AtlasTexture {Atlas=normal.Atlas,Region=new Rect2(normal.Region.Position.X,0,64,32)};
                }
            _saveTabInput=new Wa2MobileTouchList {Scroll=_tabScroll,Horizontal=true,Buttons=()=>Tabs.GetChildren().Cast<Wa2Button>().ToArray(),
                Active=CanInteractWithSlots,
                ScrollGestureChanged=dragging=>{if(dragging)_saveTabReveal?.Kill();},
                ScrollSettled=()=>_tabScroll.ScrollHorizontal=Mathf.RoundToInt(_tabScroll.ScrollHorizontal/44f)*44};
            AddChild(_saveTabInput);
            var arrows=Wa2Resource.GetTgaImage("sys_01022.tga");
            for(int n=0;n<2;n++)
            {
                int direction=n==0 ? -1 : 1;
                var button=new Wa2Button {IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,
                    TextureNormal=new AtlasTexture {Atlas=arrows,Region=new Rect2(0,n*64,48,64)},
                    TexturePressed=new AtlasTexture {Atlas=arrows,Region=new Rect2(96,n*64,48,64)},ClickStream=Wa2Resource.GetSeStream(9212)};
                button.HoverArtwork=button.TextureNormal;
                AddChild(button);
                button.Pressed+=()=>{
                    if(!CanInteractWithSlots())return;
                    StepControllerPage(direction);
                };
                if(n==0)_previousPage=button;else _nextPage=button;
            }
            _pageCaption=new TextureRect {ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};AddChild(_pageCaption);
            _quickCard=new Wa2QuickSaveCard { Name="QuickSaveCard",ActionMode=BaseButton.ActionModeEnum.Release };
            AddChild(_quickCard);_quickCard.Pressed+=OpenQuickSave;
            _importInstructions=new Wa2MenuSmallCaps {Name="ImportSlotCaption",FontSize=15,
                Centered=true,MouseFilter=MouseFilterEnum.Ignore,Visible=false};
            AddChild(_importInstructions);
            ControllerNumbered=Wa2SettingFocus.Add(this,new Wa2SettingFocus {Name="ControllerNumberedSaves",Key="numbered",
                AccessibilityName="Numbered saves",FocusFrame=_saveScroll,HighlightFrame=true,Choices=_mobileSlots,SelectedIndex=FirstVisibleSaveIndex},_saveScroll.GetIndex());
            ControllerQuick=Wa2SettingFocus.Add(this,new Wa2SettingFocus {Name="ControllerQuickSave",Key="quick",
                AccessibilityName="Quick Save Data",Choices=new Wa2Button[]{_quickCard}},_quickCard.GetIndex());
            var quickButtons=new Wa2Button[]{_quickCard};
            _quickSaveInput=new Wa2MobileTouchList {TouchSurface=_quickCard,Buttons=()=>quickButtons,
                Active=CanInteractWithSlots,LongPress=_=>ConfirmDeleteQuickSave()};
            AddChild(_quickSaveInput);
            var backdrop=new TextureRect {Name="MobileTitleBackdrop",Texture=Wa2Resource.GetTgaImage("t0000.tga"),
                ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCovered,MouseFilter=MouseFilterEnum.Ignore};
            AddChild(backdrop);MoveChild(backdrop,0);
        }
        GetNode<Control>("TextureRect4").Hide();GetNode<Control>("TextureRect").Hide();
        var titleBackdrop=GetNode<TextureRect>("MobileTitleBackdrop");titleBackdrop.Size=viewport;
        titleBackdrop.Hide(); // The actual title remains beneath the translucent menu.
        var content=MobileFrame.ContentArea;
        _savePadFooter=UsesControllerFooter;
        var logo=GetNode<TextureRect>("Logo");logo.Scale=Vector2.One*0.55f;logo.Position=new Vector2(content.Position.X+8,MobileFrame.BodyTop-8);
        bool portrait=viewport.X<viewport.Y;
        _saveColumn=Wa2MenuColumn.Fit(content,Math.Min(900,content.Size.X-64));
        float width=_saveColumn.Width,x=_saveColumn.Left;
        // Use the available landscape width for all ten 44-point page targets.
        // The old fixed span hid page 10 even on a wide iPhone. Compact/portrait
        // layouts retain horizontal scrolling rather than shrinking targets.
        float tabSpan=portrait?width:Math.Min(488,content.Size.X-232);
        _tabScroll.Position=new Vector2(portrait ? x : content.End.X-12-tabSpan,MobileFrame.BodyTop+(portrait ? 72 : 4));
        _tabScroll.Size=new Vector2(tabSpan-48,44);
        _pageStrip.Position=_tabScroll.Position-new Vector2(12,0);
        _pageStrip.Size=new Vector2(_tabScroll.Size.X+60,48);_pageStrip.QueueRedraw();
        _tabScroll.Position+=new Vector2(48,0);
        float top=_tabScroll.Position.Y+50;
        _saveScroll.Position=new Vector2(x,top);
        // A compact landscape pair reduced chapter captions to five points.
        // Keep a chronological column until two readable original cards fit.
        int columns=portrait || width<732 ? 1 : 2;
        float cardWidth=(width-(columns-1)*12)/columns;
        for(int page=0;page<_savePages.Length;page++)
        {
            var grid=_savePages[page];
            grid.Columns=columns;
            for(int i=0;i<_slots.Length;i++)
            {
                // Preserve the original numbering down the left column, then the right.
                int index=columns==1?i:i/2+5*(i%2);
                var slot=_mobileSlots[page*_slots.Length+index];
                if(slot.GetIndex()!=i)grid.MoveChild(slot,i);
                slot.ConfigureMobile(cardWidth);
            }
            grid.CustomMinimumSize=new Vector2(width,0);
            grid.Size=new Vector2(width,0);
        }
        _saveSections.CustomMinimumSize=new Vector2(width,0);
        _saveSections.Size=new Vector2(width,0);
        _saveScroll.Size=new Vector2(width,_saveScroll.Size.Y);
        _engine.UiMgr.UIConfirm.ConfigureMobileViewport(viewport,safe);
        RefreshMobileSavePage();
        var tree=GetTree();
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        if(!IsInstanceValid(this) || revision!=_saveLayoutRevision)return;
        _saveLayoutReady=true;
        if(revealFocus && focused.IsVisibleInTree())
        {
            // Read the card in list coordinates. The scrollbar value and the
            // viewport transform can settle on separate frames after reflow.
            var area=_saveSections.GetGlobalTransform().AffineInverse()*focused.GetGlobalRect();
            int cardTop=Mathf.FloorToInt(area.Position.Y);
            int bottom=Mathf.CeilToInt(area.End.Y-_saveScroll.Size.Y);
            _saveScroll.ScrollVertical=Mathf.Clamp(_saveScroll.ScrollVertical,Math.Min(bottom,cardTop),cardTop);
        }
        else if(atEnd)_saveScroll.ScrollVertical=int.MaxValue;
        else if(first && _pageNum>0)JumpToSavePage(_pageNum);
        SyncSaveScroll();
        int pendingSteps=_pendingSavePageSteps;
        _pendingSavePageSteps=0;
        if(pendingSteps!=0 && Wa2ControllerSettings.ControllerPresent)
            StepControllerPage(pendingSteps);
        RevealSelectedSavePage(animate:false);
    }

    private void BuildMobileSavePages()
    {
        var cardScene=GD.Load<PackedScene>("res://scene/data_slot.tscn");
        _saveSections=new VBoxContainer {Name="SavePages"};
        _saveSections.AddThemeConstantOverride("separation",14);
        _saveScroll.AddChild(_saveSections);
        _savePages=new GridContainer[Tabs.GetChildCount()];
        _loadedSavePages=new bool[_savePages.Length];
        _mobileSlots=new DataSlot[_savePages.Length*_slots.Length];
        DataSlots.Reparent(_saveSections,false);
        DataSlots.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        for(int page=0;page<_savePages.Length;page++)
        {
            var grid=page==0?DataSlots:new GridContainer {Name=$"SavePage{page+1}"};
            if(page!=0)_saveSections.AddChild(grid);
            grid.AddThemeConstantOverride("h_separation",12);
            grid.AddThemeConstantOverride("v_separation",10);
            _savePages[page]=grid;
            for(int i=0;i<_slots.Length;i++)
            {
                int index=page*_slots.Length+i;
                var slot=page==0?_slots[i]:cardScene.Instantiate<DataSlot>();
                if(page!=0)
                {
                    slot.ButtonGroup=_slots[0].ButtonGroup;
                    grid.AddChild(slot);
                    slot.Pressed+=()=>OnDataSlotPressed(slot);
                }
                slot.SetSlotIndex(index);
                slot.Clear();
                _mobileSlots[index]=slot;
            }
        }
    }

    private int FirstVisibleSaveIndex()
    {
        var frame=_saveScroll.GetGlobalRect().Grow(.5f);
        int partial=-1;
        for(int page=0;page<_savePages.Length;page++)
        {
            var grid=_savePages[page];
            if(!frame.Intersects(grid.GetGlobalRect()))continue;
            foreach(DataSlot slot in grid.GetChildren())
            {
                var area=slot.GetGlobalRect();
                if(frame.Encloses(area))return slot.SlotIndex;
                if(partial<0 && frame.Intersects(area))partial=slot.SlotIndex;
            }
        }
        return partial>=0?partial:_pageNum*_slots.Length;
    }

#if DEBUG
    public bool InspectLandscapeSaveFooter() =>
        (!_quickCard.Disabled || _saveScroll.GetGlobalRect().End.Y + DataSlots.GetThemeConstant("v_separation") <=
            (_quickCard.Visible ? _quickCard.GetGlobalRect() : _previousPage.GetGlobalRect()).Position.Y + .01f) &&
        (!_quickCard.Visible || _quickCard.GetGlobalRect().End.Y<=_pageCaption.GetGlobalRect().Position.Y &&
            Mathf.IsEqualApprox(_quickCard.GetGlobalRect().GetCenter().X,_pageCaption.GetGlobalRect().GetCenter().X)) &&
        _previousPage.GetGlobalRect().End.X<=_pageCaption.GetGlobalRect().Position.X &&
        _pageCaption.GetGlobalRect().End.X<=_nextPage.GetGlobalRect().Position.X;
#endif

    private void LayoutMobileSaveFooter()
    {
        PlaceSecondaryBack(InImportSession,Close);
        var content=MobileFrame.ContentArea;
        float navY=_saveViewport.Y-MobileFrame.FooterHeight-46;
        var nav=CenterPageControls(content,content.GetCenter().X,navY,Math.Min(316,_saveScroll.Size.X));
        _previousPage.Position=nav.Position;
        _nextPage.Position=new Vector2(nav.End.X-44,navY);
        _previousPage.Size=_nextPage.Size=new Vector2(44,44);
        _pageCaption.Position=nav.Position+new Vector2(48,0);
        _pageCaption.Size=new Vector2(nav.Size.X-96,44);
        // An occupied quick save can also be managed from Save.
        var quick=CenterPageControls(content,content.GetCenter().X,navY-44,Math.Min(228,_saveScroll.Size.X));
        _quickCard.Position=quick.Position;
        _quickCard.Size=quick.Size;
        _importInstructions.Position=_pageCaption.Position;
        _importInstructions.Size=_pageCaption.Size;
        float footerTop=_quickCard.Visible?quick.Position.Y:navY;
        float gap=_quickCard.Disabled?DataSlots.GetThemeConstant("v_separation"):6;
        float bottom=footerTop-gap;
        _saveScroll.Size=new Vector2(_saveScroll.Size.X,Math.Max(44,bottom-_saveScroll.Position.Y));
        _saveColumn.PlaceTrack(_saveTrack,_saveScroll.Position.Y,_saveScroll.Size.Y);
    }

    internal void StepControllerPage(int direction)
    {
        if(!CanInteractWithSlots())return;
        if(_savePages==null){_pageNum=(_pageNum+direction+10)%10;UpdatePage();return;}
        if(!_saveLayoutReady)
        {
            _pendingSavePageSteps=(_pendingSavePageSteps+direction+_savePages.Length)%_savePages.Length;
            return;
        }
        JumpToSavePage((_pageNum+direction+_savePages.Length)%_savePages.Length);
    }

    private void CancelMobilePageInput(bool preserveRow=false)
    {
        if(_saveListInput==null)return;
        if(preserveRow)_saveListInput.PreserveVerticalPosition(_saveSections);
        else _saveListInput.CancelGesture();
        _saveTabInput.CancelGesture();
        _quickSaveInput.CancelGesture();
        _saveTrack.ReleaseGrip();
        _saveTabReveal?.Kill();
        foreach(var button in GetAllButtons(this))button.CancelHeldPhonePress();
    }

    private void RevealSelectedSavePage(bool animate=true)
    {
        if(!_tabScroll.IsVisibleInTree())return;
        _saveTabReveal=Wa2ContinuousPages.RevealTab(_tabScroll,_pageNum,44,_saveTabReveal,
            animate && _engine.UiMgr.MobileMotionEnabled ? .28*_engine.UiMgr.MobileMotionScale:0);
    }

    private void MarkSavePage(int page)
    {
        _pageNum=page;
        Tabs.GetChild<Wa2Button>(page).ButtonPressed=true;
        RevealSelectedSavePage();
    }

    private void JumpToSavePage(int page)
    {
        if(!_saveLayoutReady)return;
        CancelMobilePageInput();
        _saveListInput.CancelLayoutRestore();
        _saveScroll.ScrollVertical=Mathf.RoundToInt(_savePages[page].Position.Y);
        MarkSavePage(page);
        LoadMobileSavePage(page);
        QueueNearbySavePages();
    }

    private void SyncSaveScroll()
    {
        if(!_saveLayoutReady)return;
        int page=Wa2ContinuousPages.Current(_saveScroll,_savePages);
        if(page!=_pageNum || !Tabs.GetChild<Wa2Button>(page).ButtonPressed)MarkSavePage(page);
        QueueNearbySavePages();
    }

    private void QueueNearbySavePages()
    {
        if(_savePageRefreshQueued)return;
        _savePageRefreshQueued=true;
        Callable.From(LoadNearbySavePages).CallDeferred();
    }

    private void LoadNearbySavePages()
    {
        _savePageRefreshQueued=false;
        if(!_saveLayoutReady || !IsVisibleInTree())return;
        float near=_saveScroll.ScrollVertical-_saveScroll.Size.Y*.5f;
        float far=near+_saveScroll.Size.Y*2;
        for(int page=0;page<_savePages.Length;page++)
        {
            var grid=_savePages[page];
            if(grid.Position.Y<far && grid.Position.Y+grid.Size.Y>near)LoadMobileSavePage(page);
        }
    }

    private void LoadMobileSavePage(int page)
    {
        if(_loadedSavePages[page])return;
        _loadedSavePages[page]=true;
        int start=page*_slots.Length;
        for(int i=start;i<start+_slots.Length;i++)
        {
            _mobileSlots[i].Update(i);
            _mobileSlots[i].SetMobileNewest(i==_newDataIdx);
        }
    }

    private void RefreshMobileSavePage()
    {
        if(_saveScroll==null)return;
        _quickCard.Refresh(_engine,_mode==DataMode.Save);
        _quickCard.Visible=!Importing && (_mode==DataMode.Load || !_quickCard.Disabled);
        _pageCaption.Visible=!Importing;
        _importInstructions.Visible=Importing;
        _importInstructions.Text=Wa2GameData.Current?.Language switch {
            "ja" => "取り込み先を選択",
            "zh-Hans" => "选择导入存档位置",
            "zh-Hant" => "選擇匯入存檔位置",
            _ => "Choose Import Slot"
        };
        LayoutMobileSaveFooter();
        MobileFrame.Header=PageTop.Texture;MobileFrame.QueueRedraw();
        GetNode<TextureRect>("MobileTitleBackdrop").Hide();
        _pageCaption.Texture=new AtlasTexture {Atlas=Wa2Resource.GetTgaImage("sys_01022.tga"),Region=new Rect2(144,_mode==DataMode.Save?0:40,288,40)};
        NewDataTexture.Hide();
        var outline=Wa2Resource.GetTgaImage(_mode==DataMode.Save?"sys_01011.tga":"sys_02011.tga");
        foreach(var slot in _mobileSlots)
        {
            slot.SetMobileSlotOutline(outline);
            slot.SetMobileNewest(slot.SlotIndex==_newDataIdx);
        }
        _saveTrack.QueueRedraw();
    }
    private void OpenQuickSave()
    {
        if(Importing || !CanInteractWithSlots() || _quickCard.Disabled)return;
        if(_mode==DataMode.Save)
        {
            if(_engine.CanSavePassage)_engine.UiMgr.OpenConfirm("Overwrite quick save?","File Saved",true,()=>SaveData(null));
            return;
        }
        _engine.UiMgr.OpenConfirm("Load Quicksave?","",_engine.Prefs.GetConfig("yes_no")==1,
            ()=>LoadSelected(_engine.GameSav.LoadQuickSave));
    }

    private bool CanDeleteSave(Control target) => !Importing && CanInteractWithSlots() &&
        (target==_quickCard && _quickCard is {Visible:true,Disabled:false} ||
         target is DataSlot {HasMobileSave:true,Disabled:false} slot && _saveScroll?.IsAncestorOf(slot)==true);

    internal void DeleteControllerSelection(Wa2Button target)
    {
        if(!CanDeleteSave(target))return;
        if(target is DataSlot slot)ConfirmDelete(slot);
        else ConfirmDeleteQuickSave();
    }

}

public partial class DataSlot
{
    public int SlotIndex {get;private set;}
    private Wa2SaveDigits _mobileIndex;
    private Wa2SaveDigits _mobileDate;
    private Wa2SaveDigits _mobileStoryDay;
    private Wa2ChapterPercentage? _mobilePercentage;
    private Wa2SaveProgressInk _mobileProgressInk;
    public bool MobileStoryDateVisible=>_mobileStoryDay?.Visible==true && Month.Visible;
    public float MobileDateInkHeight=>_mobileDate==null?0:16*_mobileDate.Scale.Y;
    public Rect2 MobileDateRect=>_mobileDate==null?default:new Rect2(_mobileDate.Position,new Vector2(_mobileDate.Text.Length*12,16)*_mobileDate.Scale);
    public Rect2 MobileIndexRect=>_mobileIndex==null?default:new Rect2(_mobileIndex.Position,_mobileIndex.Size*_mobileIndex.Scale);
    internal Rect2 MobileIndexInkRect=>_mobileIndex==null?default:new Rect2(
        new Vector2(MobileIndexRect.End.X-_mobileIndex.Text.Length*12*_mobileIndex.Scale.X,MobileIndexRect.Position.Y),
        new Vector2(_mobileIndex.Text.Length*12,16)*_mobileIndex.Scale);
    public Rect2 MobileChapterRect=>new Rect2(Category.Position,Category.Size);
    public Rect2 MobileExcerptRect=>new Rect2(FirstSentenceLabel.Position,FirstSentenceLabel.TextBounds.Size);
    private TextureRect _mobileNew;
    private TextureRect _mobileSlotOutline;
    private bool _mobileSlotSelected;
    private float _mobileCardWidth;
    private string _previewText="";
    internal bool HasMobileSave=>ExistData.Visible;
    internal void SetMobileSlotOutline(Texture2D texture)
    {
        if(_mobileSlotOutline!=null)_mobileSlotOutline.Texture=texture;
    }
    internal void SetMobileSlotSelected(bool selected)
    {
        _mobileSlotSelected=selected;
        RefreshMobileSlotState();
    }
    internal void ClearMobileSlotState()
    {
        _mobileSlotSelected=false;
        RefreshMobileSlotState();
    }
    private void RefreshMobileSlotState()
    {
        if(_mobileSlotOutline!=null)_mobileSlotOutline.Visible=!Disabled &&
            (_mobileSlotSelected || AuthoredHover);
    }

    public void ConfigureMobile(float width)
    {
        _mobileCardWidth=width;IgnoreTextureSize=true;ActionMode=BaseButton.ActionModeEnum.Release;
        CustomMinimumSize=new Vector2(width,Math.Max(64,width*96/632));Size=CustomMinimumSize;
        float s=width/632,top=(Size.Y-96*s)/2;
        foreach(var plate in new[]{NoData,ExistData})
        {plate.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;plate.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;plate.Position=new Vector2(0,top);plate.Size=new Vector2(width,96*s);plate.MouseFilter=MouseFilterEnum.Ignore;}
        if(_mobileIndex==null)
        {
            _mobileSlotOutline=new TextureRect {Name="SlotSelection",Visible=false,ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,
                StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};
            AddChild(_mobileSlotOutline);
            AuthoredHoverChanged+=_=>RefreshMobileSlotState();
            _mobileIndex=new Wa2SaveDigits {RightAligned=true,Size=new Vector2(48,16)};AddChild(_mobileIndex);
            _mobileDate=new Wa2SaveDigits();AddChild(_mobileDate);
            _mobileStoryDay=new Wa2SaveDigits();AddChild(_mobileStoryDay);
            _mobileNew=new TextureRect {Name="NewestSaveBadge",Texture=Wa2Resource.GetTgaImage("sys_01014.tga"),ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,
                StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered,MouseFilter=MouseFilterEnum.Ignore};AddChild(_mobileNew);
        }
        _mobileSlotOutline.Position=new Vector2(0,top);
        _mobileSlotOutline.Size=new Vector2(width,96*s);
        foreach(var child in GetChildren())if(child is Control control)control.MouseFilter=MouseFilterEnum.Ignore;
        IdxLabel.Hide();DateLabel.Hide();DayLabel.Hide();Month.Hide();
        _mobileIndex.Text=IdxLabel.Text;
        float indexScale=width<560?Math.Max(s,.75f):s;
        // Slot 100 still uses the full-size archive digits. Extend only the
        // number gutter where they would otherwise extend left of the plate.
        float indexInset=(IdxLabel.Text.Length>2?12:5)*s;
        float indexRight=Math.Max(48*s,IdxLabel.Text.Length*12*indexScale+indexInset);
        float gutterExtra=indexRight-48*s;
        _mobileIndex.Size=new Vector2(indexRight/indexScale,16);
        _mobileIndex.Position=new Vector2(0,top+Math.Max(4,20*s));_mobileIndex.Scale=Vector2.One*indexScale;
        SaveTexture.CustomMinimumSize=Vector2.Zero;SaveTexture.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
        SaveTexture.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
        SaveTexture.TextureFilter=TextureFilterEnum.LinearWithMipmaps;
        SaveTexture.Position=new Vector2(54*s+gutterExtra,top+10*s);SaveTexture.Size=new Vector2(128*s,72*s);
        float textX=192*s+gutterExtra,textWidth=width-textX-12;
        _mobileDate.Position=new Vector2(textX,top+20*s);_mobileDate.Scale=Vector2.One*s;_mobileDate.Size=new Vector2(192,16);_mobileDate.Text=DateLabel.Text;_mobileDate.Visible=ExistData.Visible;
        // Roomier cards can keep the original date and chapter on the same
        // row. Leave a gutter between the complete timestamp and the chapter.
        float chapterScale=.9f*s,chapterX=400*s,chapterY=top+16*s;
        Category.Position=new Vector2(chapterX,chapterY);Category.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
        Category.StretchMode=TextureRect.StretchModeEnum.KeepAspect;Category.Size=new Vector2(248,24)*chapterScale;
        Month.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;Month.StretchMode=TextureRect.StretchModeEnum.KeepAspect;
        Month.Position=new Vector2(chapterX+164*chapterScale,chapterY);Month.Size=new Vector2(40,24)*chapterScale;Month.Visible=_hasStoryDate;
        _mobileStoryDay.Position=new Vector2(chapterX+208*chapterScale,chapterY);_mobileStoryDay.Scale=Vector2.One*chapterScale;
        _mobileStoryDay.Text=DayLabel.Text;_mobileStoryDay.Visible=_hasStoryDate;
        FirstSentenceLabel.Position=new Vector2(textX,top+42*s);FirstSentenceLabel.FontSize=14;
        FirstSentenceLabel.MaxLines=1;FirstSentenceLabel.MaxChars=2000;
        var badgeSize=(_mobileNew.Texture?.GetSize()??Vector2.Zero)*Math.Min(1,s);
        _mobileNew.Position=new Vector2(textX,top+72*s);_mobileNew.Size=badgeSize;
        if(width<560)
        {
            // Keep the original plate and thumbnail proportional. On a phone,
            // move chapter metadata below the excerpt instead of shrinking
            // both the timestamp and chapter onto the same miniature row.
            float plateHeight=96*s,inkScale=Math.Max(s,.75f);
            _mobileDate.Scale=Vector2.One*inkScale;
            bool compact=plateHeight<56;
            _mobileDate.Position=new Vector2(textX,top+(compact?2:plateHeight*.08f));
            FirstSentenceLabel.FontSize=compact?11:14;
            const float categoryScale=.5f;
            float categoryY=top+plateHeight-24*categoryScale-(compact?2:5);
            float earliestExcerpt=_mobileDate.Position.Y+16*inkScale+1;
            int glyphPadding=FirstSentenceLabel.EnglishLayout?4:0;
            FirstSentenceLabel.FontSize=Math.Clamp((int)Math.Floor(categoryY-earliestExcerpt-glyphPadding),10,14);
            float excerptY=categoryY-FirstSentenceLabel.FontSize-glyphPadding;
            FirstSentenceLabel.Position=new Vector2(textX,Math.Max(earliestExcerpt,excerptY));
            Category.Position=new Vector2(textX,categoryY);Category.Size=new Vector2(248,24)*categoryScale;
            Month.Position=new Vector2(textX+164*categoryScale,categoryY);Month.Size=new Vector2(40,24)*categoryScale;
            _mobileStoryDay.Position=new Vector2(textX+208*categoryScale,categoryY);_mobileStoryDay.Scale=Vector2.One*categoryScale;
            // NEW DATA has its own space after the chapter label, never over
            // the preview image or the timestamp. The original atlas is used.
            float newWidth=Math.Min(badgeSize.X,Math.Max(0,textWidth-248*categoryScale-4));
            _mobileNew.Position=new Vector2(width-12-newWidth,categoryY);
            _mobileNew.Size=new Vector2(newWidth,Math.Min(badgeSize.Y,24*categoryScale));
        }
        if(ExistData.Visible)
        {
            PositionMobileProgress(textX, top, width);
            SetMobilePreview(_mobileProgressInk is {Visible:true} progress ? progress.Position.X - 6 : width - 12);
        }
    }
    private void PositionMobileProgress(float textX, float top, float width)
    {
        if (_mobilePercentage == null)
        {
            _mobileProgressInk?.Hide();
            return;
        }
        if (_mobileProgressInk == null)
        {
            _mobileProgressInk = new Wa2SaveProgressInk { Name = "ChapterProgress" };
            AddChild(_mobileProgressInk);
        }
        float right = width - 12;
        float bottom = width < 560 ? Category.Position.Y : _mobileNew.Position.Y;
        int fontSize = Math.Clamp((int)Math.Round(MobileDateRect.Size.Y),11,15);
        float height = Wa2SaveProgressInk.RequiredHeight(fontSize,true);
        float y = Math.Max(top + 2, bottom - 2 - height);
        float column = Math.Min(right - textX, 56);
        // The progress group sits below the date where possible. If a
        // shallow card brings them onto the same row, keep the time readable.
        if (y < MobileDateRect.End.Y + 1 && MobileDateRect.End.X + 5 > right - column &&
            _mobileDate.Text.Length > 5 && _mobileDate.Text[4] == ' ')
        {
            _mobileDate.Text = _mobileDate.Text[5..];
        }
        if (y < MobileDateRect.End.Y + 1)column = Math.Min(column, right - MobileDateRect.End.X - 5);
        _mobileProgressInk.Place(_mobilePercentage, new Rect2(right-column,y,column,bottom-y), fontSize, true);
    }
    private void SetMobilePreview(float right)
    {
        if(_mobileCardWidth<=0)return;
        string text=Wa2PhoneUi.Clean(_previewText);
        // Measure the actual installed font. Long text never grows the card,
        // thumbnail or decoration and never spills into the neighbouring slot.
        float width=Math.Max(0,right-FirstSentenceLabel.Position.X);
        FirstSentenceLabel.SetText(text);
        while(text.Length>0 && FirstSentenceLabel.TextBounds.Size.X>width)
        {text=text[..^1];FirstSentenceLabel.SetText(text+"…");}
    }
    public void SetMobileNewest(bool newest)
    {
        if(_mobileNew==null)return;
        _mobileNew.Visible=newest && ExistData.Visible;
        AccessibilityDescription=_mobileNew.Visible?"Newest numbered save":"";
    }
}
