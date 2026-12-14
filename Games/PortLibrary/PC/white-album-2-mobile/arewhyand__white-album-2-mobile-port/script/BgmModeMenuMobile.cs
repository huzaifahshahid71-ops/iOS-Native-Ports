// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using System.Collections.Generic;

public partial class BgmModeMenu
{
    private ScrollContainer _mobileScroll;
    private VBoxContainer _trackSections;
    private GridContainer[] _trackPages;
    private Wa2Button[] _mobileTracks;
    private Wa2Button[] _trackTabs;
    private Wa2GalleryPageStrip _trackPageStrip;
    private int _trackLayoutRevision;
    private bool _trackLayoutReady;
    private Wa2MobileBacklogTrack _mobileTrack;
    private Wa2MobileTouchList _trackInput;
    private Vector2 _viewport;
    private Rect2 _safe;
    public int MobileScrollPosition=>_mobileScroll?.ScrollVertical??0;
    public double MobileScrollOverflow=>_mobileScroll==null?0:Math.Max(0,_mobileScroll.GetVScrollBar().MaxValue-_mobileScroll.GetVScrollBar().Page);
    public Rect2 MobileListRect=>_mobileScroll?.GetGlobalRect()??new Rect2();
    private void ResetMobileScroll()
    {
        if(_mobileScroll==null)return;
        _trackInput.CancelLayoutRestore();
        _mobileScroll.ScrollVertical=0;
        if(_trackLayoutReady)MarkTrackPage(0);
    }
    private void CancelHeldTrackControls()
    {
        if(_trackInput==null)return;
        _trackInput.CancelGesture();
        _mobileTrack.ReleaseGrip();
        foreach(var button in _mobileTracks)button.CancelHeldPhonePress();
        foreach(var tab in _trackTabs)tab.CancelHeldPhonePress();
        PreBtn.CancelHeldPhonePress();
        NextBtn.CancelHeldPhonePress();
    }
    public override async void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        if(_mobileScroll!=null && _viewport==viewport && _safe==safe && FooterMatchesInput)return;
        CancelHeldTrackControls();
        ExitBtn.CancelHeldPhonePress();
        _viewport=viewport;_safe=safe;ConfigureFrame(viewport,safe);ConfigureTitleBackdrop(viewport);
        if(_mobileScroll==null)
        {
            _mobileScroll=new ScrollContainer {Name="MusicTrackList",HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};AddChild(_mobileScroll);
            BuildTrackPages();
            BgmBtnContainer.Hide();
            bool Active()=>!AnimationPlayer.IsPlaying() && _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
            _mobileTrack=new Wa2MobileBacklogTrack {Name="MusicTrackScrollbar",Bar=_mobileScroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};AddChild(_mobileTrack);
            _trackInput=new Wa2MobileTouchList {Scroll=_mobileScroll,Buttons=()=>_mobileTracks,Active=Active,
                DimWhileDragging=true,ScrollGestureChanged=_mobileTrack.SetScrollInteraction,ScrollAttempt=_mobileTrack.FlashScrollIndicator};
            AddChild(_trackInput);
            _mobileTrack.Active=Active;
            _mobileTrack.UserInteraction=_trackInput.CancelLayoutRestore;
            _mobileTrack.GripChanged=_trackInput.SetScrollbarGrip;
            _mobileTrack.Bar.Changed+=_mobileTrack.QueueRedraw;
            _mobileTrack.Bar.ValueChanged+=_=>{
                _mobileTrack.QueueRedraw();
                if(_trackLayoutReady)MarkTrackPage(Wa2ContinuousPages.Current(_mobileScroll,_trackPages));
            };
            UpdatePage();
        }
        bool atEnd=_trackLayoutReady && Wa2ContinuousPages.AtEnd(_mobileScroll);
        int revision=++_trackLayoutRevision;
        _trackLayoutReady=false;
        _trackInput.PreserveVerticalPosition(_trackSections);
        var content=MobileFrame.ContentArea;
        var logo=GetNode<TextureRect>("Logo");logo.Scale=Vector2.One*.5f;logo.Position=new Vector2(content.Position.X+8,MobileFrame.BodyTop-8);
        float available=Math.Min(1040,content.Size.X-64);
        int columns=Math.Clamp((int)(available/280),1,3);
        // Keep the authored 400px track strip at or below its source scale.
        // Compact landscape can use two readable columns instead of enlarging
        // one low-resolution row across the entire screen. Touch height stays 44.
        var column=Wa2MenuColumn.Fit(content,Math.Min(available,columns*400+8*(columns-1)));
        float width=column.Width,left=column.Left;
        const float tabWidth=44,captionWidth=72;
        float stripWidth=captionWidth+_trackTabs.Length*tabWidth;
        bool aboveList=viewport.Y>viewport.X || content.End.X-stripWidth<logo.Position.X+logo.Size.X*logo.Scale.X+12;
        float stripY=MobileFrame.BodyTop+(aboveList?64:4);
        float stripX=aboveList?left+width-stripWidth:content.End.X-8-stripWidth;
        _trackPageStrip.Position=new Vector2(stripX,stripY);
        _trackPageStrip.Size=new Vector2(stripWidth,tabWidth);
        _trackPageStrip.BackingWidth=stripWidth;
        _trackPageStrip.QueueRedraw();
        for(int i=0;i<_trackTabs.Length;i++)
            _trackTabs[i].Position=new Vector2(captionWidth+i*tabWidth,0);
        float top=Math.Max(MobileFrame.BodyTop+56,stripY+tabWidth+4),bottom=viewport.Y-MobileFrame.FooterHeight-132;
        float rowWidth=(width-8*(columns-1))/columns;
        foreach(var grid in _trackPages)
        {
            grid.Columns=columns;
            grid.CustomMinimumSize=new Vector2(width,0);
            grid.Size=new Vector2(width,0);
        }
        foreach(var button in _mobileTracks)
        {
            button.CustomMinimumSize=new Vector2(rowWidth,44);button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
            var label=button.GetChild<TextureRect>(0);float scale=rowWidth/400;
            label.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;label.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
            label.Position=new Vector2(36*scale,(44-24*scale)/2);label.Size=new Vector2(344,24)*scale;label.MouseFilter=MouseFilterEnum.Ignore;
        }
        _trackSections.CustomMinimumSize=new Vector2(width,0);
        _trackSections.Size=new Vector2(width,0);
        _mobileScroll.Position=new Vector2(left,top);_mobileScroll.Size=new Vector2(width,Math.Max(44,bottom-top));
        column.PlaceTrack(_mobileTrack,top,_mobileScroll.Size.Y);_mobileTrack.QueueRedraw();
        var playing=GetNode<TextureRect>("TextureRect");
        playing.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);playing.Position=new Vector2(left,bottom+4);
        // The original narrow title/underline is kept proportional; move its
        // bitmap track/credit children into two readable rows on a phone.
        playing.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;playing.Size=new Vector2(width,80);playing.SelfModulate=Colors.Transparent;
        var panel=playing.GetNodeOrNull<Wa2MobileMusicPanel>("MobilePanel");
        if(panel==null){panel=new Wa2MobileMusicPanel {Name="MobilePanel",Atlas=playing.Texture,MouseFilter=MouseFilterEnum.Ignore};playing.AddChild(panel);playing.MoveChild(panel,0);}
        panel.Size=playing.Size;panel.QueueRedraw();
        foreach(var label in new[]{BgmName,BgmAuthor}){label.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;label.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;label.MouseFilter=MouseFilterEnum.Ignore;}
        BgmName.Position=new Vector2(12,24);BgmName.Size=new Vector2(Math.Min(width,344),24);
        BgmAuthor.Position=new Vector2(12,49);BgmAuthor.Size=new Vector2(width,24);
        var navigation=GetNode<TextureRect>("TextureRect2");navigation.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        float navWidth=Math.Min(240,width-100);navigation.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;navigation.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
        var nav=CenterPageControls(content,content.GetCenter().X,viewport.Y-MobileFrame.FooterHeight-44,navWidth+96);
        navigation.Position=nav.Position+new Vector2(48,0);navigation.Size=new Vector2(nav.Size.X-96,44);
        foreach(var button in new[]{PreBtn,NextBtn}){button.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;button.Size=new Vector2(44,44);button.ActionMode=BaseButton.ActionModeEnum.Release;}
        PreBtn.Position=new Vector2(-48,0);NextBtn.Position=new Vector2(navigation.Size.X+4,0);
        var tree=GetTree();
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        if(!IsInstanceValid(this) || revision!=_trackLayoutRevision)return;
        _trackLayoutReady=true;
        if(atEnd)_mobileScroll.ScrollVertical=int.MaxValue;
        else MarkTrackPage(Wa2ContinuousPages.Current(_mobileScroll,_trackPages));
    }

    private void BuildTrackPages()
    {
        _trackSections=new VBoxContainer {Name="MusicPages"};
        _trackSections.AddThemeConstantOverride("separation",14);
        _mobileScroll.AddChild(_trackSections);
        _trackPages=new GridContainer[2];
        for(int page=0;page<_trackPages.Length;page++)
        {
            var grid=new GridContainer {Name=$"TrackPage{page+1}"};
            grid.AddThemeConstantOverride("h_separation",8);
            grid.AddThemeConstantOverride("v_separation",2);
            _trackSections.AddChild(grid);
            _trackPages[page]=grid;
        }

        _mobileTracks=new Wa2Button[Wa2Def.BgmSlot.Length];
        for(int i=0;i<_mobileTracks.Length;i++)
        {
            var grid=_trackPages[i<31?0:1];
            Wa2Button button;
            if(i<TrackButtons.Length)
            {
                button=TrackButtons[i];
                button.Reparent(grid,false);
            }
            else
            {
                button=(Wa2Button)TrackButtons[0].Duplicate((int)DuplicateFlags.Scripts);
                var label=button.GetChild<TextureRect>(0);
                label.Texture=(Texture2D)label.Texture.Duplicate();
                grid.AddChild(button);
                int index=i;
                button.Pressed+=()=>PlayTrack(index);
            }
            button.Show();
            button.ActionMode=BaseButton.ActionModeEnum.Release;
            button.ControllerHoverArtwork=button.TexturePressed;
            _mobileTracks[i]=button;
        }

        var atlas=Wa2Resource.GetTgaImage("sys_05200.tga");
        var numbers=GD.Load<Texture2D>("res://assets/grp/sys_05201.png");
        _trackPageStrip=new Wa2GalleryPageStrip {Name="MusicPageStrip",Atlas=atlas,
            OptionsMatte=Wa2Resource.GetTgaImage("sys_03010.tga"),MouseFilter=MouseFilterEnum.Ignore};
        AddChild(_trackPageStrip);
        _trackTabs=new Wa2Button[_trackPages.Length];
        var tabs=new ButtonGroup();
        for(int i=0;i<_trackTabs.Length;i++)
        {
            int page=i;
            var tab=new Wa2Button {Name=$"MusicPage{page+1}",AccessibilityName=$"Page {page+1}",ButtonGroup=tabs,ToggleMode=true,
                Size=new Vector2(44,44),IgnoreTextureSize=true,StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered,
                ActionMode=BaseButton.ActionModeEnum.Release,HoverStream=Wa2Resource.GetSeStream(9211),ClickStream=Wa2Resource.GetSeStream(9212),
                TextureNormal=new AtlasTexture {Atlas=numbers,Region=new Rect2(page*60,64,60,32)},
                TexturePressed=new AtlasTexture {Atlas=numbers,Region=new Rect2(page*60,0,60,32)}};
            _trackPageStrip.AddChild(tab);
            tab.AddChild(new Wa2PageNumberArt {Button=tab,Baseline=37});
            tab.Pressed+=()=>{if(CanInteract)JumpToTrackPage(page);};
            _trackTabs[i]=tab;
        }
    }

    private void MarkTrackPage(int page)
    {
        _pageNum=page;
        _trackTabs[page].ButtonPressed=true;
    }

    private void StepTrackPage(int direction)
    {
        if(!_trackLayoutReady)return;
        int next=Math.Clamp(_pageNum+direction,0,_trackPages.Length-1);
        if(next!=_pageNum)JumpToTrackPage(next);
    }

    private void JumpToTrackPage(int page)
    {
        if(!_trackLayoutReady)return;
        CancelHeldTrackControls();
        _trackInput.CancelLayoutRestore();
        _mobileScroll.ScrollVertical=Mathf.RoundToInt(_trackPages[page].Position.Y);
        MarkTrackPage(page);
    }

    internal bool TrackInView(Wa2Button button)=>button.IsVisibleInTree() && MobileListRect.Intersects(button.GetGlobalRect());

    internal IEnumerable<Wa2Button> NavigationTracks(int direction)
    {
        if(_mobileTracks==null)return TrackButtons;
        var area=MobileListRect.GrowIndividual(0,direction<0?46:0,0,direction>0?46:0);
        return _mobileTracks.Where(button=>area.Intersects(button.GetGlobalRect()));
    }

    internal void ScrollControllerTracks(int direction)
    {
        if(_mobileScroll==null)return;
        _trackInput.CancelLayoutRestore();
        _mobileTrack.FlashScrollIndicator();
        _mobileScroll.ScrollVertical+=direction*Mathf.RoundToInt(_mobileScroll.Size.Y*.28f);
    }

}

public partial class Wa2MobileMusicPanel : Control
{
    public Texture2D Atlas;
    public override void _Draw()
    {
        if(Atlas==null)return;
        float[] sx={0,190,1004,1024},sy={0,32,36,56};
        float[] dx={0,142.5f,Size.X-15,Size.X},dy={0,24,Size.Y-15,Size.Y};
        for(int y=0;y<3;y++)for(int x=0;x<3;x++)
            DrawTextureRectRegion(Atlas,new Rect2(dx[x],dy[y],dx[x+1]-dx[x],dy[y+1]-dy[y]),new Rect2(sx[x],sy[y],sx[x+1]-sx[x],sy[y+1]-sy[y]));
    }
}
