// SPDX-License-Identifier: Apache-2.0
using Godot;

// Informational warnings reuse the real confirmation controller, resource
// panel, scroll handling and modal stack. No independent notification sheet.
public partial class UIConfirm
{
    private bool _noticeMode;
    private Control _noticeClose;
    private Wa2Button _noticeToggle;
    public Wa2Button NoticeSuppressionButton=>_noticeToggle;
    private void ResetNoticePresentation()
    {
        _noticeMode=false;ConfirmBtn.SelfModulate=Colors.White;CancelBtn.Show();
        _noticeClose?.Hide();_noticeToggle?.Hide();
        ConfirmBtn.GetParent<HBoxContainer>().Alignment=BoxContainer.AlignmentMode.Begin;
    }
    private void ConfigureNoticePresentation(bool allowSuppression)
    {
        _noticeMode=true;
        if(_noticeClose==null){
            _noticeClose=NoticeButtonArt(ConfirmBtn,"Close",24);
            _noticeToggle=new Wa2Button {ToggleMode=true,IgnoreTextureSize=true,FocusMode=FocusModeEnum.None,
                ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)};
            ConfirmMessage.AddChild(_noticeToggle);
            var art=NoticeButtonArt(_noticeToggle,"Don't remind me again",18);
            _noticeToggle.Toggled+=selected=>{((Wa2MobileSettingsButtonArt)art).Selected=selected;art.QueueRedraw();};
        }
        _noticeClose.Show();ConfirmBtn.SelfModulate=Colors.Transparent;CancelBtn.Hide();
        ConfirmBtn.GetParent<HBoxContainer>().Alignment=BoxContainer.AlignmentMode.Center;
        _noticeToggle.SetPressedNoSignal(false);((Wa2MobileSettingsButtonArt)_noticeToggle.GetChild(0)).Selected=false;
        _noticeToggle.Visible=allowSuppression;_noticeToggle.GetChild<Control>(0).QueueRedraw();
    }
    private Control NoticeButtonArt(Wa2Button button,string text,int fontSize)
    {
        var art=new Wa2MobileSettingsButtonArt {Button=button,MouseFilter=MouseFilterEnum.Ignore,
            Base=Wa2Resource.GetTgaImage("sys_03100.tga"),Active=Wa2Resource.GetTgaImage("sys_03201.tga")};
        button.AddChild(art);
        var label=new Wa2MenuSmallCaps {Text=text,FontSize=fontSize,Centered=true,Tint=Colors.White};
        button.AddChild(label);
        button.ButtonDown+=()=>label.Tint=new Color(1,.957f,.361f);
        button.ButtonUp+=()=>label.Tint=Colors.White;
        void Align(){label.Position=Vector2.Zero;label.Size=button.Size;}
        button.Resized+=Align;Align();
        // Both layers belong to the disposable notice treatment, not the
        // original Yes artwork which remains available for the next prompt.
        if(button==ConfirmBtn){label.Reparent(art,false);art.VisibilityChanged+=()=>label.Visible=art.Visible;}
        return art;
    }
}
