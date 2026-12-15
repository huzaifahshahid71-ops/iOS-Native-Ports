// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

internal readonly record struct Wa2GalleryEntry(bool Exists,int Preview,int Chapter,string Caption)
{
    internal void Apply(Wa2Button button,TextureRect picture,bool showPreview)
    {
        button.AccessibilityName=Caption;
        button.Disabled=Preview==0;
        button.TextureNormal=ResourceLoader.Load<Texture2D>($"res://assets/grp/sys_0590{(Preview==0?Chapter:3)}.png");
        if(showPreview)picture.Texture=Preview==0?null:Wa2Resource.GetTvImage(Preview);
    }
}

// Keep the original tiles and page order in one scrollable column of grids.
public partial class Wa2MobileGallery : Control
{
    private const float TabSize=44,PageCaptionWidth=72,PageGap=14;
    private sealed record Tile(Wa2Button Button,TextureRect Picture)
    {
        internal int Preview,LoadedPreview;
        internal void ShowPreview(int id)
        {
            if(LoadedPreview==id)return;
            LoadedPreview=id;
            Picture.Texture=id==0?null:Wa2Resource.GetTvImage(id);
        }
    }
    private ScrollContainer _scroll,_tabs;
    private Wa2MobileBacklogTrack _track;
    private VBoxContainer _sections;
    private GridContainer[] _pages;
    private Tile[][] _tiles;
    private Wa2Button[] _slotButtons;
    private BasePage _page;
    private HBoxContainer _tabButtons;
    private Wa2GalleryPageStrip _pageStrip;
    private Wa2MobileTouchList _gridInput,_tabInput;
    private Func<int,Wa2GalleryEntry> _describe;
    private Action<int> _pageChanged;
    private int _selectedPage,_layoutRevision;
    private bool _laidOut,_previewQueued;
    private Tween _tabReveal;

    public int ScrollPosition => _scroll.ScrollVertical;
    internal (Control item,float fraction)? CaptureScrollAnchor()=>_gridInput.CaptureVerticalPosition(_sections);
    internal void RestoreScrollAnchor((Control item,float fraction)? anchor,Control reveal=null)
        =>_gridInput.RestoreVerticalPosition(anchor,reveal);
    internal Wa2Button TileAt(int index)=>_slotButtons[index];
    internal IEnumerable<Wa2Button> VisibleTiles=>_slotButtons.Where(TileInView);
    internal IEnumerable<Wa2Button> CurrentPageTiles=>_tiles[_selectedPage].Select(tile=>tile.Button);
    internal bool TileInView(Wa2Button button)=>button.IsVisibleInTree() && ScrollRect.Intersects(button.GetGlobalRect());
    internal IEnumerable<Wa2Button> NavigationTiles(int direction)
    {
        float row=_slotButtons[0].Size.Y+PageGap;
        var area=ScrollRect.GrowIndividual(0,direction<0?row:0,0,direction>0?row:0);
        return _slotButtons.Where(button=>button.IsVisibleInTree() && area.Intersects(button.GetGlobalRect()));
    }
    public Rect2 ScrollRect => _scroll.GetGlobalRect();
    public Rect2 PageTabsRect => _tabs.GetGlobalRect();

    internal void Initialize(BasePage page,GridContainer firstGrid,HBoxContainer tabs,int selection,
        Func<int,Wa2GalleryEntry> describe,Action<int> open,Action<int> pageChanged)
    {
        _page=page;_tabButtons=tabs;_describe=describe;_pageChanged=pageChanged;_selectedPage=selection;
        MouseFilter=MouseFilterEnum.Ignore;
        _pageStrip=new Wa2GalleryPageStrip {Name="GalleryPageStrip",Atlas=Wa2Resource.GetTgaImage("sys_05200.tga"),
            OptionsMatte=Wa2Resource.GetTgaImage("sys_03010.tga"),MouseFilter=MouseFilterEnum.Ignore};
        AddChild(_pageStrip);
        _scroll=new ScrollContainer {Name="GalleryScroll",HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
            VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};
        AddChild(_scroll);
        _track=new Wa2MobileBacklogTrack {Name="GalleryTrack",Bar=_scroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};
        AddChild(_track);
        _track.Bar.Changed+=_track.QueueRedraw;
        _track.Bar.ValueChanged+=_=>{_track.QueueRedraw();SyncScroll();};
        _sections=new VBoxContainer {Name="GallerySections",MouseFilter=MouseFilterEnum.Ignore};
        _sections.AddThemeConstantOverride("separation",(int)PageGap);
        _scroll.AddChild(_sections);
        BuildSections(firstGrid,open);
        _tabs=new ScrollContainer {Name="GalleryPageTabs",HorizontalScrollMode=ScrollContainer.ScrollMode.ShowNever,
            VerticalScrollMode=ScrollContainer.ScrollMode.Disabled,FollowFocus=false};
        AddChild(_tabs);
        tabs.Reparent(_tabs,false);
        tabs.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        bool Active()=>_page.IsVisibleInTree() && !_page.AnimationPlayer.IsPlaying() &&
            !_page._engine.UiMgr.Transition.Busy && _page._engine.UiMgr.UiQueue.TryPeek(out var top) && top==_page &&
            !(_page is CGModeMenu cg && cg.CGViewer.Visible);
        _track.Active=Active;
        _gridInput=new Wa2MobileTouchList {Scroll=_scroll,Buttons=()=>_slotButtons,
            Active=Active,DimWhileDragging=true,ScrollGestureChanged=_track.SetScrollInteraction,ScrollAttempt=_track.FlashScrollIndicator};
        AddChild(_gridInput);
        _track.UserInteraction=_gridInput.CancelLayoutRestore;
        _track.GripChanged=_gridInput.SetScrollbarGrip;
        _tabInput=new Wa2MobileTouchList {Scroll=_tabs,Horizontal=true,Buttons=()=>_tabButtons.GetChildren().Cast<Wa2Button>().ToArray(),
            Active=Active,ScrollGestureChanged=dragging=>{if(dragging)_tabReveal?.Kill();},ScrollSettled=SnapPageTabs};
        AddChild(_tabInput);
        foreach(Wa2Button tab in tabs.GetChildren())
        {
            tab.IgnoreTextureSize=true;tab.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
            tab.CustomMinimumSize=new Vector2(TabSize,TabSize);
            tab.AccessibilityName=$"Page {tab.GetIndex()+1}";
            tab.ActionMode=BaseButton.ActionModeEnum.Release;
            tab.AddChild(new Wa2PageNumberArt {Button=tab,Baseline=37});
        }
        RefreshTiles();
    }

    private void BuildSections(GridContainer firstGrid,Action<int> open)
    {
        var source=firstGrid.GetChildren().OfType<Wa2Button>().ToArray();
        int pageCount=_tabButtons.GetChildCount();
        _pages=new GridContainer[pageCount];
        _tiles=new Tile[pageCount][];
        _slotButtons=new Wa2Button[pageCount*source.Length];
        firstGrid.Reparent(_sections,false);
        firstGrid.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        var stroke=new StyleBoxFlat {DrawCenter=false,BorderColor=new Color(.39f,.90f,.96f,.86f)};
        stroke.SetBorderWidthAll(1);
        for(int page=0;page<pageCount;page++)
        {
            var grid=page==0?firstGrid:new GridContainer {Name=$"DataPage{page+1}"};
            if(page!=0)_sections.AddChild(grid);
            grid.MouseFilter=MouseFilterEnum.Ignore;
            grid.AddThemeConstantOverride("h_separation",8);
            grid.AddThemeConstantOverride("v_separation",10);
            _pages[page]=grid;
            _tiles[page]=new Tile[source.Length];
            for(int i=0;i<source.Length;i++)
            {
                int index=page*source.Length+i;
                // Copy the authored tile and its screenshot holder, with actions
                // bound to the source entry even while both pages are visible.
                var slot=page==0?source[i]:(Wa2Button)source[i].Duplicate((int)DuplicateFlags.Scripts);
                if(page!=0)
                {
                    var clonedPicture=slot.GetChild<TextureRect>(0);
                    clonedPicture.GetNodeOrNull<Panel>("GalleryTileHover")?.Free();
                    grid.AddChild(slot);
                    slot.Pressed+=()=>open(index);
                }
                var picture=slot.GetChild<TextureRect>(0);
                picture.Texture=null;
                var rim=new Panel {Name="GalleryTileHover",Visible=false,MouseFilter=MouseFilterEnum.Ignore};
                rim.AddThemeStyleboxOverride("panel",stroke);
                picture.AddChild(rim);
                rim.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
                slot.AuthoredHoverChanged+=highlighted=>{
                    picture.SelfModulate=highlighted?new Color(1.06f,1.06f,1.06f):Colors.White;
                    rim.Visible=highlighted;
                };
                slot.FocusMode=FocusModeEnum.None;
                _slotButtons[index]=slot;
                _tiles[page][i]=new Tile(slot,picture);
            }
        }
    }

    internal void RefreshTiles()
    {
        int index=0;
        foreach(var group in _tiles)
        foreach(var tile in group)
        {
            var entry=_describe(index++);
            tile.Button.Visible=entry.Exists;
            if(tile.Preview!=entry.Preview)tile.ShowPreview(0);
            tile.Preview=entry.Preview;
            entry.Apply(tile.Button,tile.Picture,showPreview:false);
        }
        QueuePreviews();
    }

    public async void Configure(Vector2 viewport,Rect2 safe,Rect2 logo,float bodyTop,float bottom)
    {
        bool first=_layoutRevision==0;
        bool atEnd=!first && _selectedPage==_pages.Length-1 && Wa2ContinuousPages.AtEnd(_scroll);
        int revision=++_layoutRevision;
        _laidOut=false;
        _gridInput.PreserveVerticalPosition(_sections);
        _tabInput.CancelGesture();
        _tabReveal?.Kill();
        CancelHeldControls();
        Size=viewport;
        var column=Wa2MenuColumn.Fit(safe,Math.Min(960,safe.Size.X-64));
        float width=column.Width,x=column.Left;
        bool portrait=viewport.Y>viewport.X;
        int pages=_tabButtons.GetChildCount();
        float pageY=bodyTop+64,pageX=x,pageWidth=width,listTop=pageY+TabSize+4;
        float right=safe.End.X-8,room=right-logo.End.X-12;
        if(!portrait && room>=PageCaptionWidth+TabSize)
        {
            int visibleTabs=Math.Min(pages,Mathf.FloorToInt((room-PageCaptionWidth)/TabSize));
            pageWidth=PageCaptionWidth+visibleTabs*TabSize;
            pageX=right-pageWidth;
            pageY=bodyTop+8;
            listTop=Math.Max(pageY+TabSize+4,logo.End.Y+6);
        }
        else
        {
            int visibleTabs=Math.Clamp(Mathf.FloorToInt((pageWidth-PageCaptionWidth)/TabSize),1,pages);
            pageWidth=PageCaptionWidth+visibleTabs*TabSize;
            pageX=x+width-pageWidth;
        }
        _pageStrip.Position=new Vector2(pageX,pageY);
        _pageStrip.Size=new Vector2(pageWidth,TabSize);
        _pageStrip.BackingWidth=Math.Min(pageWidth,PageCaptionWidth+pages*TabSize);
        _pageStrip.QueueRedraw();
        _tabs.Position=new Vector2(pageX+PageCaptionWidth,pageY);
        _tabs.Size=new Vector2(pageWidth-PageCaptionWidth,TabSize);
        int columns=portrait?(width>=550?3:2):(width>=750?4:3);
        float w=(width-8*(columns-1))/columns,s=w/272;
        foreach(var (grid,index) in _pages.Select((grid,index)=>(grid,index)))
        {
            grid.Columns=columns;
            grid.CustomMinimumSize=new Vector2(width,0);
            grid.Size=new Vector2(width,0);
            foreach(var tile in _tiles[index])
            {
                var slot=tile.Button;
                slot.IgnoreTextureSize=true;
                slot.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
                slot.CustomMinimumSize=new Vector2(w,Mathf.Ceil(160*s));
                slot.Size=slot.CustomMinimumSize;
                slot.ActionMode=BaseButton.ActionModeEnum.Release;
                var picture=tile.Picture;
                picture.CustomMinimumSize=Vector2.Zero;
                picture.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
                picture.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
                picture.Position=new Vector2(8,4)*s;
                picture.Size=new Vector2(256,144)*s;
                picture.MouseFilter=MouseFilterEnum.Ignore;
            }
        }
        _sections.CustomMinimumSize=new Vector2(width,0);
        _sections.Size=new Vector2(width,0);
        _scroll.Position=new Vector2(x,listTop);
        _scroll.Size=new Vector2(width,Math.Max(44,bottom-listTop));
        column.PlaceTrack(_track,listTop,_scroll.Size.Y);
        _track.QueueRedraw();
        var tree=GetTree();
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        if(!IsInstanceValid(this) || revision!=_layoutRevision)return;
        _laidOut=true;
        if(atEnd)JumpToPage(_pages.Length-1);
        else if(first && _selectedPage!=0)JumpToPage(_selectedPage);
        else
        {
            SyncScroll();
            RevealSelectedTab(animate:false);
        }
    }

    private void CancelHeldControls()
    {
        _track.ReleaseGrip();
        foreach(var slot in _slotButtons)slot.CancelHeldPhonePress();
        foreach(Wa2Button tab in _tabButtons.GetChildren())tab.CancelHeldPhonePress();
    }

    private void SyncScroll()
    {
        if(!_laidOut)return;
        int next=Wa2ContinuousPages.Current(_scroll,_pages);
        if(next!=_selectedPage)MarkPage(next);
        QueuePreviews();
    }

    private void QueuePreviews()
    {
        if(_previewQueued)return;
        _previewQueued=true;
        Callable.From(UpdatePreviews).CallDeferred();
    }

    private void UpdatePreviews()
    {
        _previewQueued=false;
        if(!_laidOut || !IsVisibleInTree())return;
        float near=_scroll.ScrollVertical-_scroll.Size.Y*.5f;
        float far=near+_scroll.Size.Y*2;
        for(int page=0;page<_pages.Length;page++)
        {
            var group=_pages[page];
            bool nearby=group.Position.Y<far && group.Position.Y+group.Size.Y>near;
            foreach(var tile in _tiles[page])tile.ShowPreview(nearby?tile.Preview:0);
        }
    }

    private void MarkPage(int page)
    {
        _selectedPage=page;
        _tabButtons.GetChild<Wa2Button>(page).ButtonPressed=true;
        _pageChanged(page);
        RevealSelectedTab();
    }

    internal void JumpToPage(int page)
    {
        if(!_laidOut)return;
        _gridInput.CancelGesture();
        _gridInput.CancelLayoutRestore();
        _tabInput.CancelGesture();
        int y=Mathf.RoundToInt(_pages[page].Position.Y);
        _scroll.ScrollVertical=y;
        MarkPage(page);
        QueuePreviews();
    }

    private void RevealSelectedTab(bool animate=true)
        =>_tabReveal=Wa2ContinuousPages.RevealTab(_tabs,_selectedPage,TabSize,_tabReveal,
            animate && _page._engine.UiMgr.MobileMotionEnabled ? .28*_page._engine.UiMgr.MobileMotionScale:0);

    private void SnapPageTabs()=>_tabs.ScrollHorizontal=Mathf.RoundToInt(_tabs.ScrollHorizontal/TabSize)*(int)TabSize;

    internal bool StepPage(int direction)
    {
        if(!_laidOut)return false;
        int next=Math.Clamp(_selectedPage+direction,0,_tabButtons.GetChildCount()-1);
        if(next==_selectedPage)return false;
        JumpToPage(next);
        return true;
    }

    internal void ScrollController(int direction)
    {
        _gridInput.CancelLayoutRestore();
        _track.FlashScrollIndicator();
        _scroll.ScrollVertical+=direction*Mathf.RoundToInt(_scroll.Size.Y*.28f);
    }
}

// Carry the original DATA PAGE caption and thin rule with the relocated tabs.
public partial class Wa2GalleryPageStrip : Control
{
    public Texture2D Atlas;
    public Texture2D OptionsMatte;
    public float BackingWidth;
    public override void _Draw()
    {
        if(OptionsMatte!=null)
        {
            float edge=Math.Min(36,BackingWidth/3);
            var cap=new Rect2(0,14,edge,24);
            var source=new Rect2(0,0,160,48);
            DrawTextureRectRegion(OptionsMatte,cap,source);
            DrawTextureRectRegion(OptionsMatte,new Rect2(edge,14,BackingWidth-2*edge,24),new Rect2(400,0,1,48));
            DrawSetTransform(new Vector2(BackingWidth,0),0,new Vector2(-1,1));
            DrawTextureRectRegion(OptionsMatte,cap,source);
            DrawSetTransform(Vector2.Zero);
        }
        DrawTextureRectRegion(Atlas,new Rect2(16,25,50,12),new Rect2(56,0,88,21));
        DrawTextureRectRegion(Atlas,new Rect2(0,37,Size.X,2),new Rect2(160,17,1,2));
    }
}

public partial class BasePage
{
    protected Wa2MobileGallery GalleryLayout;
    internal Wa2MobileGallery MobileGallery => GalleryLayout;
    private Vector2 _galleryViewport;
    private Rect2 _gallerySafe;
    private protected void ConfigureGallery(Vector2 viewport,Rect2 safe,GridContainer grid,HBoxContainer tabs,int selection,
        Func<int,Wa2GalleryEntry> describe,Action<int> open,Action<int> pageChanged)
    {
        if(GalleryLayout!=null && _galleryViewport==viewport && _gallerySafe==safe && FooterMatchesInput)return;
        _galleryViewport=viewport;_gallerySafe=safe;
        ConfigureFrame(viewport,safe);
        if(GalleryLayout==null)
        {
            GalleryLayout=new Wa2MobileGallery();
            AddChild(GalleryLayout);
            GalleryLayout.Initialize(this,grid,tabs,selection,describe,open,pageChanged);
        }
        ConfigureTitleBackdrop(viewport);
        foreach(string name in new[]{"TextureRect","TextureRect2","TextureRect3"})GetNodeOrNull<CanvasItem>(name)?.Hide();
        var content=MobileFrame.ContentArea;
        var logo=GetNode<TextureRect>("Logo");logo.Scale=Vector2.One*0.5f;logo.Position=new Vector2(content.Position.X+8,MobileFrame.BodyTop-8);
        var logoBounds=new Rect2(logo.Position,logo.Size*logo.Scale);
        GalleryLayout.Configure(viewport,content,logoBounds,MobileFrame.BodyTop,viewport.Y-MobileFrame.ContentFooterHeight-16);
    }
    protected void ConfigureTitleBackdrop(Vector2 viewport)
    {
        if(GetNodeOrNull<TextureRect>("MobileTitleBackdrop")==null)
        {
            var backdrop=new TextureRect {Name="MobileTitleBackdrop",Texture=Wa2Resource.GetTgaImage("t0000.tga"),ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize,StretchMode=TextureRect.StretchModeEnum.KeepAspectCovered,MouseFilter=MouseFilterEnum.Ignore};
            AddChild(backdrop);MoveChild(backdrop,0);
        }
        GetNode<TextureRect>("MobileTitleBackdrop").Size=viewport;
        GetNode<TextureRect>("MobileTitleBackdrop").Hide();
    }
}

public partial class CGModeMenu
{
    internal Wa2Button ArtworkBack {get;private set;}

    public override void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        ConfigureGallery(viewport,safe,CGSlots,Tabs,_pageNum,DescribeCg,OpenCgSlot,page=>_pageNum=page);
        CGViewer.ConfigureMobile(viewport);
        CGViewer.InputAllowed=()=>!AnimationPlayer.IsPlaying() && !_engine.UiMgr.Transition.Busy &&
            _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
        CGViewer.ZIndex=20;
        ConfigureArtworkBack(safe);
    }

    private void ConfigureArtworkBack(Rect2 safe)
    {
        if(ArtworkBack==null)
        {
            var atlas=Wa2Resource.GetTgaImage("sys_07020.tga");
            if(atlas==null)
            {
                ExitBtn.ZIndex=21;
                CGViewer.BypassTouch=point=>ExitBtn.GetGlobalRect().HasPoint(point);
                return;
            }
            // The original framed Back control remains readable over CG art.
            // Keep the footer's Exit and its action on the gallery itself.
            var normal=new AtlasTexture {Atlas=atlas,Region=new Rect2(0,0,160,40)};
            ArtworkBack=new Wa2Button {TopLevel=true,ZIndex=21,IgnoreTextureSize=true,
                StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,AccessibilityName="Back to CG gallery",
                TextureNormal=normal,HoverArtwork=normal,TexturePressed=new AtlasTexture {Atlas=atlas,Region=new Rect2(0,40,160,40)},
                ClickStream=ExitBtn.ClickStream,ActionMode=BaseButton.ActionModeEnum.Release};
            AddChild(ArtworkBack);
            ArtworkBack.Pressed+=()=>{if(CGViewer.Visible && CGViewer.InputAllowed())CGViewer.Close();};
            CGViewer.VisibilityChanged+=SyncArtworkBack;
            CGViewer.BypassTouch=point=>ArtworkBack.GetGlobalRect().HasPoint(point);
        }
        var target=new Rect2(safe.Position.X+12,safe.End.Y-44,120,44);
        if(ArtworkBack.GetGlobalRect()!=target)ArtworkBack.CancelHeldPhonePress();
        ArtworkBack.Position=target.Position;
        ArtworkBack.Size=target.Size;
        SyncArtworkBack();
    }

    private void SyncArtworkBack()
    {
        ArtworkBack.Visible=CGViewer.Visible;
        ExitBtn.Visible=!CGViewer.Visible;
    }
}
public partial class SceneReplayMenu
{
    public override void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)=>
        ConfigureGallery(viewport,safe,SceneSlots,Tabs,_pageNum,DescribeReplay,index=>OnSelectScene(index+1),page=>_pageNum=page);
}
