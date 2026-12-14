// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;

// An input target for a setting. The existing controls still own the value,
// artwork and actions, including any confirmation required to change it.
internal partial class Wa2SettingFocus : BaseButton
{
    internal const double RepeatDelay = .26;
    internal static double RepeatInterval(double held) => held < .55 ? .14 : held < .9 ? .075 : .035;
    internal const string PrimaryTabs = "option-tabs";
    internal string Key { get; init; }
    internal Wa2Button[] Choices { get; init; } = Array.Empty<Wa2Button>();
    internal TextureProgressBar Meter { get; init; }
    internal Wa2MobileOptionMeter Scrubber { get; init; }
    internal int MeterStep { get; init; }=1;
    internal Control Label { get; init; }
    internal Control FocusFrame { get; init; }
    internal bool HighlightFrame { get; init; }
    internal Func<int> SelectedIndex { get; init; }
    internal bool IsTabGroup => Key==PrimaryTabs;
    internal Control ScrollAnchor { get; init; }
    internal Wa2Button[] EditingChoices()=>Choices.Where(IsEnabled).ToArray();

    internal static Wa2SettingFocus Add(Control parent,Wa2SettingFocus target,int index)
    {
        target.MouseFilter=MouseFilterEnum.Ignore;
        target.FocusMode=FocusModeEnum.None;
        parent.AddChild(target);
        // The focus proxy carries the aura and is drawn before the controls.
        parent.MoveChild(target,index);
        return target;
    }

    private static bool IsEnabled(Wa2Button button) => IsInstanceValid(button) &&
        button.IsVisibleInTree() && !button.Disabled && !button.IsQueuedForDeletion();

    internal bool CanFocus() => IsVisibleInTree() && (FocusFrame?.IsVisibleInTree()==true || Choices.Any(IsEnabled));

    internal void Fit()
    {
        if(GetParent() is not Control parent)return;
        var fromGlobal=parent.GetGlobalTransform().AffineInverse();
        Rect2? bounds=null;
        void Include(Control control)
        {
            if(!IsInstanceValid(control) || !control.IsVisibleInTree())return;
            var rect=fromGlobal*control.GetGlobalRect();
            if(rect.HasArea())bounds=bounds?.Merge(rect)??rect;
        }
        if(FocusFrame!=null)Include(FocusFrame);
        else
        {
            Include(Label);
            Include(Meter);
            foreach(var choice in Choices)Include(choice);
        }
        if(bounds is not Rect2 area)return;
        Position=area.Position;
        Size=area.Size;
    }

    internal Wa2Button CurrentChoice()
    {
        int index=SelectedIndex?.Invoke()??-1;
        if(index>=0 && index<Choices.Length && IsEnabled(Choices[index]))return Choices[index];
        return Choices.FirstOrDefault(choice=>IsEnabled(choice) && choice.ButtonPressed)??Choices.FirstOrDefault(IsEnabled);
    }

    internal void Adjust(int direction,double heldSeconds=0)
    {
        if(Meter!=null)
        {
            int arrow=direction<0?0:Choices.Length-1;
            if(IsEnabled(Choices[arrow]))
            {
                double previous=Meter.Value;
                Meter.Value+=direction*MeterStep;
                if(Meter.Value!=previous && heldSeconds>=Wa2Haptics.HoldDelaySeconds)Wa2Haptics.Adjust();
                if(heldSeconds==0 || Meter.Value!=previous)Choices[arrow].OnClick();
                Scrubber?.ShowCurrent();
            }
            return;
        }
        var choices=Choices.Where(IsEnabled).ToArray();
        int current=Array.IndexOf(choices,CurrentChoice());
        if(current<0 || choices.Length<2)return;
        int next=IsTabGroup?(current+direction+choices.Length)%choices.Length:Math.Clamp(current+direction,0,choices.Length-1);
        if(next!=current)Activate(choices[next]);
    }

    internal static void Activate(Wa2Button button)
    {
        if(!IsEnabled(button))return;
        if(button.ToggleMode)button.ButtonPressed=true;
        button.EmitSignal(SignalName.Pressed);
    }
}
