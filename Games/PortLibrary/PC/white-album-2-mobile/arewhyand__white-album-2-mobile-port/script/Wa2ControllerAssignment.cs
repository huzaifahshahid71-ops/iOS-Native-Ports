// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

internal partial class Wa2ControllerAssignment : Control
{
    private const ulong HoldMilliseconds=700;
    private readonly System.Collections.Generic.HashSet<JoyButton> _down=new();
    private JoyButton? _candidate;
    private bool _ambiguous;
    private ulong _pressedAt;
    private Control _panel;
    private Label _instruction;
    private Wa2MenuSmallCaps _title;
    private Wa2ControllerBadge _glyph;
    private Wa2Button _clear,_cancel,_manual;
    private readonly Wa2ControllerAction _action;
    private readonly Func<JoyButton,string> _commit;
    private readonly Action _close,_choose;
    internal int? Device { get; private set; }

    internal Wa2ControllerAssignment(Wa2ControllerAction action,Func<JoyButton,string> commit,Action close,Action choose)
    {
        _action=action;_commit=commit;_close=close;_choose=choose;
        Device=Wa2ControllerSettings.ConnectedDevice;
        if(Device is int device)
            foreach(var button in Wa2ControllerSettings.Buttons)
                if(button switch { Wa2ControllerSettings.LeftTrigger=>Input.GetJoyAxis(device,JoyAxis.TriggerLeft)>=.70f,
                    Wa2ControllerSettings.RightTrigger=>Input.GetJoyAxis(device,JoyAxis.TriggerRight)>=.70f,
                    _=>Input.IsJoyButtonPressed(device,button)})_down.Add(button);
        _ambiguous=_down.Count>0;
    }

    public override void _Ready()
    {
        Name="ControllerAssignment";ZIndex=32;MouseFilter=MouseFilterEnum.Stop;
        _panel=new Wa2MobileOptionsGroup {Atlas=Wa2Resource.GetTgaImage("sys_03100.tga"),
            MouseFilter=MouseFilterEnum.Ignore};
        AddChild(_panel);
        _title=new Wa2MenuSmallCaps {Text=Wa2ControllerSettings.Actions[(int)_action],FontSize=20,Centered=true};
        _panel.AddChild(_title);
        var assigned=Wa2ControllerSettings.Button(_action);
        _glyph=new Wa2ControllerBadge {LiveButton=assigned,Boxed=false,MouseFilter=MouseFilterEnum.Ignore};
        if(assigned==Wa2ControllerSettings.Unassigned)
            _glyph.AddChild(new Wa2MenuSmallCaps {Text="Unassigned",FontSize=14,Centered=true,Size=new Vector2(100,35)});
        _panel.AddChild(_glyph);
        _instruction=new Label {HorizontalAlignment=HorizontalAlignment.Center,VerticalAlignment=VerticalAlignment.Center,
            AutowrapMode=TextServer.AutowrapMode.WordSmart,MouseFilter=MouseFilterEnum.Ignore};
        _instruction.AddThemeFontOverride("font",Wa2MenuTypography.Body);
        _instruction.AddThemeFontSizeOverride("font_size",15);
        _instruction.AddThemeColorOverride("font_color",new Color(.76f,.94f,.95f));
        _panel.AddChild(_instruction);
        SetInstruction();
        _clear=Button("Clear",()=>Apply(Wa2ControllerSettings.Unassigned));
        _clear.Disabled=Wa2ControllerSettings.Essential(_action) || assigned==Wa2ControllerSettings.Unassigned;
        _clear.Modulate=_clear.Disabled?new Color(1,1,1,.42f):Colors.White;
        _cancel=Button("Cancel",_close);
        _manual=Button("Choose button",_choose);
    }

    private Wa2Button Button(string caption,Action action)
    {
        var button=new Wa2Button {IgnoreTextureSize=true,AccessibilityName=caption,FocusMode=FocusModeEnum.None,
            ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)};
        _panel.AddChild(button);
        Wa2MobileSettingsButtonArt.AddCaption(button,caption,15,30);
        button.Pressed+=action;
        return button;
    }

    internal void Fit(Vector2 viewport,Rect2 safe)
    {
        Size=viewport;
        float width=Math.Min(352,safe.Size.X-16),height=224;
        float scale=Mathf.Clamp((safe.Size.Y-12)/height,.55f,1);
        _panel.Scale=Vector2.One*scale;
        _panel.Position=safe.GetCenter()-new Vector2(width,height)*scale/2;
        _panel.Size=new Vector2(width,height);
        _title.Position=new Vector2(12,10);_title.Size=new Vector2(width-24,28);
        _glyph.Size=Wa2ControllerSettings.Button(_action)==Wa2ControllerSettings.Unassigned?new(100,35):new(56,40);
        _glyph.Position=new Vector2((width-_glyph.Size.X)/2,47);
        _instruction.Position=new Vector2(12,91);_instruction.Size=new Vector2(width-24,66);
        float cell=(width-28)/3;
        int i=0;
        foreach(var button in new[]{_clear,_manual,_cancel})
        {
            button.Position=new Vector2(10+i++*(cell+4),168);button.Size=new Vector2(cell,44);
        }
        _panel.QueueRedraw();
        QueueRedraw();
    }

    public override void _Draw()
    {
        DrawRect(new Rect2(Vector2.Zero,Size),new Color(.006f,.025f,.04f,.62f));
        if(_panel==null)return;
        var rect=new Rect2(_panel.Position,_panel.Size*_panel.Scale);
        DrawRect(rect,new Color(.006f,.045f,.066f,.81f));
        if(Device.HasValue)
            DrawLine(rect.Position+new Vector2(12,1),new Vector2(rect.End.X-12,rect.Position.Y+1),new Color(.42f,.82f,.89f,.56f));
    }

    private void SetInstruction(string message=null)
    {
        string cancel=Wa2ControllerSettings.ButtonName(Wa2ControllerSettings.Family,JoyButton.B);
        string clear=Wa2ControllerSettings.ButtonName(Wa2ControllerSettings.Family,JoyButton.A);
        string holds=Wa2ControllerSettings.Essential(_action)?$"Hold {cancel} to cancel.":
            $"Hold {clear} to clear or {cancel} to cancel.";
        if(Wa2MenuText.Japanese)
            holds=Wa2ControllerSettings.Essential(_action)?$"{cancel} 長押しでキャンセル。":
                $"{clear} 長押しで解除、{cancel} 長押しでキャンセル。";
        _instruction.Text=Wa2MenuText.Message(message??(Device.HasValue?$"Press a controller button.\n{holds}":
            "Press a controller button or choose one below."),Wa2MenuText.Japanese);
        _instruction.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Body,_instruction.Text,Wa2MenuText.Japanese));
    }

    internal void Cancel()=>_close();

    private void Apply(JoyButton button)
    {
        string feedback=_commit(button);
        if(feedback==null)_close();
        else SetInstruction(feedback+"\nTry another button or cancel.");
    }

    internal void Handle(int device,JoyButton button,bool pressed)
    {
        if(Device is int assigned && device!=assigned)return;
        if(pressed)
        {
            Device??=device;
            if(!_down.Add(button))return;
            if(_down.Count>1){_ambiguous=true;return;}
            _candidate=Array.Exists(Wa2ControllerSettings.Buttons,candidate=>candidate==button)?button:null;
            _pressedAt=Time.GetTicksMsec();
            if(_candidate==button && button is JoyButton.A or JoyButton.B)CueHeldShortcut(button,_pressedAt);
            SetInstruction();
            return;
        }
        if(!_down.Remove(button))return;
        if(_ambiguous)
        {
            if(_down.Count==0){_ambiguous=false;_candidate=null;SetInstruction();}
            return;
        }
        if(_candidate!=button)return;
        _candidate=null;
        bool held=Time.GetTicksMsec()-_pressedAt>=HoldMilliseconds;
        if(held && button==JoyButton.B)_close();
        else if(held && button==JoyButton.A)
        {
            if(Wa2ControllerSettings.Essential(_action))SetInstruction("This action is required.\nPress a button to reassign it.");
            else Apply(Wa2ControllerSettings.Unassigned);
        }
        else Apply(button);
    }

    private async void CueHeldShortcut(JoyButton button,ulong pressedAt)
    {
        await ToSignal(GetTree().CreateTimer(HoldMilliseconds/1000.0,ignoreTimeScale:true),SceneTreeTimer.SignalName.Timeout);
        if(IsInstanceValid(this) && IsVisibleInTree() && !_ambiguous && _candidate==button && _pressedAt==pressedAt)
            Wa2Haptics.Hold();
    }
}
