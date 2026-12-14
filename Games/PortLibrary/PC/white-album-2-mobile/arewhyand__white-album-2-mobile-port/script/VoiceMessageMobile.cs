// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

public partial class VoiceMessageMenu
{
    private static readonly Color CharacterIdleTint = new(.65f,.65f,.65f);
    private ScrollContainer _mobileScroll;
    private Control _mobileCharacters;
    private Wa2MobileBacklogTrack _mobileTrack;
    private Wa2MobileTouchList _mobileInput;
    private Wa2Button[] _characterButtons;
    private Wa2Button _profileZoomButton;
    private Wa2MenuSmallCaps _profileZoomCaption;
    private Vector2 _viewport;
    private Rect2 _safe;
    public Wa2Button[] CharacterButtons=>_characterButtons;
    public Rect2 MobileListRect=>_mobileScroll.GetGlobalRect();
    public int MobileScrollPosition=>_mobileScroll.ScrollVertical;
    internal Wa2Button ControllerZoom=>_profileZoomButton;
    private void SyncMobileProfileFade()
    {
        if(!UsesSharedMobileLayout)return;
        // Back is top-level so artwork zoom cannot move its touch target.
        // It therefore needs the original profile/page opacity explicitly.
        BackButton.Modulate=new Color(1,1,1,VoiceTexture.Visible?VoiceTexture.Modulate.A*Modulate.A:0);
        if(_profileZoomButton!=null)
        {
            _profileZoomButton.Visible=VoiceTexture.Visible && _viewport.Y>_viewport.X;
            _profileZoomButton.Modulate=BackButton.Modulate;
        }
        // The profile already has its own Back action. Restore the selector's
        // Exit after the profile has fully returned.
        ExitBtn.Visible=!VoiceTexture.Visible;
    }
    public override void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
    {
        if(_mobileScroll!=null && _viewport==viewport && _safe==safe && FooterMatchesInput)return;
        if(_mobileInput!=null)
        {
            _mobileInput.CancelGesture();
            _mobileTrack.ReleaseGrip();
            foreach(var button in _characterButtons)
            {
                button.CancelHeldPhonePress();
                button.Modulate=CharacterIdleTint;
            }
            BackButton.CancelHeldPhonePress();
            _profileZoomButton.CancelHeldPhonePress();
            ExitBtn.CancelHeldPhonePress();
            VoiceTexture.ResetPointerOwnership();
        }
        _viewport=viewport;_safe=safe;ConfigureFrame(viewport,safe);ConfigureTitleBackdrop(viewport);
        if(_mobileScroll==null)
        {
            _characterButtons=VoiceButtonContainer.GetChildren().Cast<Wa2Button>().ToArray();
            _mobileScroll=new ScrollContainer {HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};AddChild(_mobileScroll);
            _mobileCharacters=new Control();_mobileScroll.AddChild(_mobileCharacters);
            foreach(var button in _characterButtons)
            {
                button.Reparent(_mobileCharacters,false);button.TextureNormal=button.TexturePressed;
                button.Modulate=CharacterIdleTint;button.FocusMode=FocusModeEnum.None;
                button.ActionMode=BaseButton.ActionModeEnum.Release;
                void Highlight(bool active)=>button.Modulate=active?Colors.White:CharacterIdleTint;
                button.AuthoredHoverChanged+=Highlight;
            }
            VoiceButtonContainer.Hide();GetNode<TextureRect>("TextureRect").Hide();
            _mobileTrack=new Wa2MobileBacklogTrack {Bar=_mobileScroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};AddChild(_mobileTrack);
            _mobileTrack.Bar.Changed+=_mobileTrack.QueueRedraw;_mobileTrack.Bar.ValueChanged+=_=>_mobileTrack.QueueRedraw();
            bool Active()=>!AnimationPlayer.IsPlaying() && !VoiceTexture.Visible && _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
            _mobileTrack.Active=Active;
            _mobileInput=new Wa2MobileTouchList {Scroll=_mobileScroll,Buttons=()=>_characterButtons,Active=Active,
                DimWhileDragging=true,ScrollGestureChanged=_mobileTrack.SetScrollInteraction,ScrollAttempt=_mobileTrack.FlashScrollIndicator};
            AddChild(_mobileInput);
            _mobileTrack.GripChanged=_mobileInput.SetScrollbarGrip;
            _profileZoomButton=new Wa2Button {Name="ProfileZoom",TopLevel=true,IgnoreTextureSize=true,
                ZIndex=12,ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=BackButton.ClickStream};
            AddChild(_profileZoomButton);
            _profileZoomCaption=Wa2MobileSettingsButtonArt.AddCaption(_profileZoomButton,"Zoom",16,25).Caption;
            _profileZoomButton.AccessibilityName="Zoom profile";
            _profileZoomButton.Pressed+=()=>{
                if(VoiceTexture.InputAllowed?.Invoke()!=true)return;
                // The five imported profile cards alternate which side
                // carries the written details.
                float center=_profileIndex is 0 or 2 or 4 ? .72f : .28f;
                VoiceTexture.ToggleDetailZoom(new Vector2(center,.5f));
            };
            VoiceTexture.ZoomModeChanged+=()=>{
                bool zoomed=VoiceTexture.Zoom>1;
                _profileZoomCaption.Text=zoomed?"Fit":"Zoom";
                _profileZoomButton.AccessibilityName=zoomed?"Fit entire profile":"Zoom profile";
            };
        }
        bool portrait=viewport.Y>viewport.X;
        var content=MobileFrame.ContentArea;
        var column=Wa2MenuColumn.Fit(content,content.Size.X-60);
        float width=column.Width,left=column.Left,top=MobileFrame.BodyTop+12,bottom=viewport.Y-MobileFrame.ContentFooterHeight-56;
        _mobileScroll.Position=new Vector2(left,top);_mobileScroll.Size=new Vector2(width,Math.Max(44,bottom-top));
        column.PlaceTrack(_mobileTrack,top,_mobileScroll.Size.Y);_mobileTrack.QueueRedraw();
        int columns=portrait?3:5,rows=portrait?2:1;
        const float gap=4;
        // Equal, uncropped archive portraits. Centre each row independently;
        // a GridContainer left-aligns the incomplete second row.
        float cardWidth=Math.Max(44,Math.Min((width-gap*(columns-1))/columns,
            (_mobileScroll.Size.Y-gap*(rows-1))/rows*256/720));
        float cardHeight=cardWidth*720/256,contentHeight=rows*cardHeight+gap*(rows-1);
        _mobileCharacters.CustomMinimumSize=new Vector2(width,contentHeight);
        _mobileCharacters.Size=new Vector2(width,Math.Max(contentHeight,_mobileScroll.Size.Y));
        float y=Math.Max(0,(_mobileScroll.Size.Y-contentHeight)/2);
        // Portrait composition requested by the reader. Reorder the actual
        // controls, not their artwork, so each original voice binding survives.
        int[] order=portrait?new[]{0,2,4,1,3}:new[]{0,1,2,3,4};
        for(int i=0;i<order.Length;i++){
            int row=i/columns,col=i%columns,count=Math.Min(columns,_characterButtons.Length-row*columns);
            var button=_characterButtons[order[i]];button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
            button.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
            button.CustomMinimumSize=new Vector2(cardWidth,cardHeight);
            button.Size=button.CustomMinimumSize;
            button.Position=new Vector2((width-count*cardWidth-gap*(count-1))/2+col*(cardWidth+gap),y+row*(cardHeight+gap));
        }
        _mobileTrack.Visible=contentHeight>_mobileScroll.Size.Y+1;
        var prompt=GetNode<TextureRect>("TextureRect3");prompt.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);prompt.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;prompt.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;
        prompt.Position=new Vector2(safe.GetCenter().X-144,bottom+4);prompt.Size=new Vector2(288,40);prompt.MouseFilter=MouseFilterEnum.Ignore;
        VoiceTexture.ConfigureMobile(viewport);VoiceTexture.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;VoiceTexture.StretchMode=TextureRect.StretchModeEnum.KeepAspectCentered;VoiceTexture.ZIndex=10;
        VoiceTexture.BypassTouch=point=>BackButton.GetGlobalRect().HasPoint(point) ||
            (_profileZoomButton.IsVisibleInTree() && _profileZoomButton.GetGlobalRect().HasPoint(point));
        VoiceTexture.InputAllowed=()=>!AnimationPlayer.IsPlaying() && !ProfileClosing &&
            _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
        ExitBtn.ZIndex=12;BackButton.TopLevel=true;BackButton.IgnoreTextureSize=true;
        BackButton.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);BackButton.Position=new Vector2(safe.Position.X+12,safe.End.Y-44);BackButton.Size=new Vector2(120,44);
        _profileZoomButton.Position=new Vector2(safe.End.X-132,safe.End.Y-44);
        _profileZoomButton.Size=new Vector2(120,44);
        BackButton.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;
        BackButton.ZIndex=12;
        if(BackButton.TextureNormal is AtlasTexture back)
        {BackButton.TexturePressed=new AtlasTexture{Atlas=back.Atlas,Region=new Rect2(0,40,160,40)};BackButton.HoverArtwork=BackButton.TextureNormal;}
        SyncMobileProfileFade();
    }
}
