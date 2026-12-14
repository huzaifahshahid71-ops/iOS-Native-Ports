// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class UIConfirm
{
    private Rect2 _mobileSafe;
    private ScrollContainer _messageScroll;
    private Control _messageContent;
    private Wa2ConfirmPanel _panelArt;
    private Wa2MobileBacklogTrack _messageTrack;
    private Wa2MobileTouchList _messageInput;
    private Wa2Label.ScrollAnchor? _messageAnchor;
    private int? _restoredMessageOffset;
    private int _messageLayoutRevision;
    public Rect2 MobileMessageRect=>_messageScroll?.GetGlobalRect() ?? default;
    public bool MobileMessageOverflows=>_messageScroll!=null && _messageContent.Size.Y>_messageScroll.Size.Y+1;
    public int MobileMessageScrollPosition=>_messageScroll?.ScrollVertical ?? 0;
    public Wa2Label MobileMessageText=>_messageText;

    private void LayoutMobileConfirmation(Rect2 safe,bool reset=false)
    {
        var anchor=reset?null:CaptureMessageAnchor();
        CancelMobileConfirmationInput();
        if(reset)ClearMessageAnchor();
        _mobileSafe=safe;
        if(_messageScroll==null)
        {
            foreach(var button in new[]{ConfirmBtn,CancelBtn}) {
                button.HoverArtwork=button.TextureNormal;
                button.TextureFocused=null;
                button.ActionMode=BaseButton.ActionModeEnum.Release;
                Wa2OptionHoverFrame.AttachPlate(button);
            }
            var original=(TextureRect)ConfirmMessage;
            _panelArt=new Wa2ConfirmPanel {Texture=original.Texture,MouseFilter=MouseFilterEnum.Ignore};
            original.SelfModulate=Colors.Transparent;
            original.ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize;
            original.AddChild(_panelArt);original.MoveChild(_panelArt,0);
            _messageScroll=new ScrollContainer {HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled,
                VerticalScrollMode=ScrollContainer.ScrollMode.ShowNever,FollowFocus=false};
            original.AddChild(_messageScroll);
            _messageContent=new Control {MouseFilter=MouseFilterEnum.Ignore};_messageScroll.AddChild(_messageContent);
            _messageText.Reparent(_messageContent,false);
            _messageTrack=new Wa2MobileBacklogTrack {Name="MessageTrack",Bar=_messageScroll.GetVScrollBar(),Atlas=Wa2Resource.GetTgaImage("sys_00030.tga")};
            original.AddChild(_messageTrack);_messageTrack.Bar.Changed+=_messageTrack.QueueRedraw;
            _messageTrack.Bar.ValueChanged+=_=>_messageTrack.QueueRedraw();
            bool Active()=>IsVisibleInTree() && ConfirmMessage.Visible && !_accepted &&
                _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
            _messageTrack.Active=Active;
            _messageInput=new Wa2MobileTouchList {Scroll=_messageScroll,Buttons=()=>new[]{ConfirmBtn,CancelBtn},
                ScrollGestureChanged=_messageTrack.SetScrollInteraction,
                ScrollAttempt=()=>{ClearMessageAnchor();_messageTrack.FlashScrollIndicator();},Active=Active};
            _messageTrack.UserInteraction=()=>{_messageInput.StopMomentum();ClearMessageAnchor();};
            original.AddChild(_messageInput);
        }
        float scale=Math.Min(1,(safe.Size.X-24)/544f);
        // Keep authored panel proportions while the text wraps at a readable
        // logical size on narrow displays.
        const float minimumMessageFont=16;
        _messageText.FontSize=Math.Max(24,Mathf.CeilToInt(minimumMessageFont/scale));
        _messageText.Color=Color.Color8(241,253,254);
        _messageText.ShadowColor=Color.Color8(7,36,47,245);
        _messageText.MaxLines=1000;
        // The texture's sides include a transparent shadow and an inner bevel.
        // Reserve the scrollbar and its hit area inside that beveled frame.
        const float innerInset=36;
        var innerFrame=new Rect2(innerInset,0,544-2*innerInset,0);
        var column=Wa2MenuColumn.Fit(innerFrame,448,44/scale,30/scale);
        _messageText.PixelWidth=(int)column.Width;
        _messageText.MaxChars=Math.Max(1,(int)(column.Width/_messageText.FontSize));
        _messageText.SetText(ConfirmLabel.Text,-1);
        float textHeight=_messageText.TextBounds.Size.Y;
        float buttonHeight=Math.Max(40,44/scale);
        float noticeHeight=_noticeMode && _noticeToggle.Visible?buttonHeight+8:0;
        float height=Math.Min(Math.Max(216,48+textHeight+24+buttonHeight+44+noticeHeight),(safe.Size.Y-24)/scale);
        float buttonY=height-44-buttonHeight;
        // Preserve the original 128px button baseline for short prompts.
        if(height==216)buttonY=Math.Min(128,buttonY);
        ConfirmMessage.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        ConfirmMessage.Size=new Vector2(544,height);ConfirmMessage.Scale=Vector2.One*scale;
        ConfirmMessage.Position=safe.Position+(safe.Size-ConfirmMessage.Size*scale)/2;
        _panelArt.Size=ConfirmMessage.Size;_panelArt.QueueRedraw();
        float bodyWidth=column.Width;
        _messageScroll.Position=new Vector2(column.Left,48);
        _messageScroll.Size=new Vector2(bodyWidth,Math.Max(24,buttonY-64-noticeHeight));
        _messageTrack.Visible=textHeight>_messageScroll.Size.Y;
        column.PlaceTrack(_messageTrack,48,_messageScroll.Size.Y);
        _messageContent.CustomMinimumSize=new Vector2(bodyWidth,textHeight);
        _messageContent.Size=_messageContent.CustomMinimumSize;
        _messageText.Position=new Vector2((bodyWidth-_messageText.TextBounds.Size.X)/2-_messageText.TextBounds.Position.X,-_messageText.TextBounds.Position.Y);
        if(reset)_messageScroll.ScrollVertical=0;
        var buttons=ConfirmBtn.GetParent<Control>();buttons.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        buttons.Position=new Vector2(104,buttonY);
        foreach(var button in new[]{ConfirmBtn,CancelBtn})
        {button.IgnoreTextureSize=true;button.StretchMode=TextureButton.StretchModeEnum.KeepAspectCentered;button.CustomMinimumSize=new Vector2(160,buttonHeight);}
        if(noticeHeight>0){_noticeToggle.Position=new Vector2(48,buttonY-noticeHeight);_noticeToggle.Size=new Vector2(448,buttonHeight);}
        TipMessage.SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);TipMessage.Scale=Vector2.One*scale;
        TipMessage.Position=safe.Position+(safe.Size-TipMessage.Size*scale)/2;
        if(anchor is { } readingAnchor)RestoreMessageAnchor(readingAnchor);
    }

    private void CancelMobileConfirmationInput()
    {
        if(_messageInput==null)return;
        _messageInput.CancelGesture();
        _messageTrack.ReleaseGrip();
        ConfirmBtn.CancelHeldPhonePress();
        CancelBtn.CancelHeldPhonePress();
        _noticeToggle?.CancelHeldPhonePress();
    }

    private void ClearMessageAnchor()
    {
        _messageLayoutRevision++;
        _messageAnchor=null;
        _restoredMessageOffset=null;
    }

    private Wa2Label.ScrollAnchor? CaptureMessageAnchor()
    {
        if(_messageScroll==null || !ConfirmMessage.IsVisibleInTree())return null;
        int offset=_messageScroll.ScrollVertical;
        if(_messageAnchor.HasValue && (_restoredMessageOffset==null || _restoredMessageOffset==offset))return _messageAnchor;
        return offset>0?_messageText.CaptureScrollAnchor(offset+_messageText.TextBounds.Position.Y):null;
    }

    private async void RestoreMessageAnchor(Wa2Label.ScrollAnchor anchor)
    {
        int revision=++_messageLayoutRevision;
        _messageAnchor=anchor;
        _restoredMessageOffset=null;
        var tree=GetTree();
        // The container updates its scroll range after the new line metrics.
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        await ToSignal(tree,SceneTree.SignalName.ProcessFrame);
        if(revision!=_messageLayoutRevision || !ConfirmMessage.IsVisibleInTree())return;
        float offset=_messageText.ResolveScrollAnchor(anchor)-_messageText.TextBounds.Position.Y;
        _messageScroll.ScrollVertical=Mathf.RoundToInt(offset);
        _restoredMessageOffset=_messageScroll.ScrollVertical;
    }
}

// Preserve the complete original snowflake, bevels and gradient. For longer
// mobile messages extend only the empty cyan field above the bottom border.
public partial class Wa2ConfirmPanel : Control
{
    public Texture2D Texture;
    public override void _Draw()
    {
        if(Size.Y<=216){DrawTextureRect(Texture,new Rect2(Vector2.Zero,Size),false);return;}
        DrawTextureRectRegion(Texture,new Rect2(0,0,544,168),new Rect2(0,0,544,168));
        float middle=Size.Y-216;
        // The bevel ends at y194, followed by transparent shadow, not at the
        // texture's bottom. Sample straight sides above the diagonal corner.
        DrawTextureRectRegion(Texture,new Rect2(0,168,36,middle),new Rect2(0,168,36,1));
        DrawTextureRectRegion(Texture,new Rect2(36,168,472,middle),new Rect2(300,168,1,1));
        DrawTextureRectRegion(Texture,new Rect2(508,168,36,middle),new Rect2(508,168,36,1));
        DrawTextureRectRegion(Texture,new Rect2(0,Size.Y-48,544,48),new Rect2(0,168,544,48));
    }
}
