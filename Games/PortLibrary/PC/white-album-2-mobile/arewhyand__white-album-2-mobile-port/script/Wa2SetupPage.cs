// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using GArray=Godot.Collections.Array;

internal sealed partial class Wa2SetupPage : ColorRect
{
    private static readonly Color SecondaryInk=Color.Color8(171,185,193);
    private readonly VBoxContainer _column=new();
    private readonly ScrollContainer _scroll=new() { HorizontalScrollMode=ScrollContainer.ScrollMode.Disabled };
    private readonly VBoxContainer _content=new();
    private Wa2MobileTouchList _scrollInput;
    private Action _close;
    private bool _readOnly;

    public override void _Ready()
    {
        Name="SetupDetails";
        Color=Color.Color8(16,23,29);
        Theme=Wa2UiMetrics.CreateTheme(16);
        SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        _column.AddThemeConstantOverride("separation",10);
        AddChild(_column);
        var bar=_scroll.GetVScrollBar();
        var fade=new Wa2MobileBacklogTrack {Bar=bar,Indicator=bar,MouseFilter=MouseFilterEnum.Ignore,Active=IsVisibleInTree};
        AddChild(fade);
        _scrollInput=new Wa2MobileTouchList {
            Scroll=_scroll, Buttons=Array.Empty<Wa2Button>, Active=IsVisibleInTree,
            PressCanceled=CancelRowPresses,ScrollGestureChanged=fade.SetScrollInteraction,ScrollAttempt=fade.FlashScrollIndicator
        };
        AddChild(_scrollInput);
    }

    internal void ShowPage(string title,GArray rows,string body,bool japanese,Action<string> activate,Action close,bool refresh)
    {
        _scrollInput.CancelGesture();
        _close=close;
        _readOnly=rows.Count==0;
        int previous=refresh?_scroll.ScrollVertical:0;
        foreach(var child in _column.GetChildren())
        {
            _column.RemoveChild(child);
            if(child!=_scroll)child.QueueFree();
        }
        foreach(var child in _content.GetChildren())
        {
            _content.RemoveChild(child);
            child.QueueFree();
        }
        var heading=new HBoxContainer();
        heading.AddThemeConstantOverride("separation",14);
        _column.AddChild(heading);
        var back=MakeButton(japanese?"戻る":"Back");
        back.Text=back.AccessibilityName;
        back.CustomMinimumSize=new Vector2(68,44);
        back.Pressed+=Close;
        heading.AddChild(back);
        var caption=Text(title,23);
        caption.SizeFlagsHorizontal=SizeFlags.ExpandFill;
        caption.VerticalAlignment=VerticalAlignment.Center;
        heading.AddChild(caption);
        _column.AddChild(new HSeparator());
        _scroll.SizeFlagsVertical=SizeFlags.ExpandFill;
        _column.AddChild(_scroll);
        _content.SizeFlagsHorizontal=SizeFlags.ExpandFill;
        _content.AddThemeConstantOverride("separation",5);
        if(_content.GetParent()==null)
        {
            _scroll.AddChild(_content);
            Wa2MenuColumn.BalanceNativeScrollbar(_scroll,_content);
        }
        if(body.Length>0)_content.AddChild(Text(body,16,SecondaryInk));
        foreach(var value in rows)
        {
            var row=value.AsGodotDictionary();
            string name=row["title"].AsString(), detail=row["detail"].AsString();
            bool selected=row.TryGetValue("badge",out var badge) && badge.AsString() is "Active" or "Selected";
            bool enabled=row["enabled"].AsBool();
            var item=new Container { MouseFilter=MouseFilterEnum.Ignore };
            var hit=MakeButton(name);
            hit.Disabled=!enabled;
            hit.AccessibilityDescription=selected?(japanese?"選択中":"Selected"):detail;
            hit.Pressed+=()=>activate(row["action"].AsString());
            item.AddChild(hit);
            hit.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
            var padding=new MarginContainer { MouseFilter=MouseFilterEnum.Ignore };
            foreach(string side in new[]{"left","right","top","bottom"})
                padding.AddThemeConstantOverride("margin_"+side,side is "left" or "right"?12:8);
            item.AddChild(padding);
            padding.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
            var labels=new VBoxContainer {MouseFilter=MouseFilterEnum.Ignore};padding.AddChild(labels);
            var nameLine=new HBoxContainer {MouseFilter=MouseFilterEnum.Ignore};labels.AddChild(nameLine);
            var nameLabel=Text(name,16,!enabled && !selected?SecondaryInk:null);
            nameLabel.SizeFlagsHorizontal=SizeFlags.ExpandFill;
            nameLine.AddChild(nameLabel);
            if(selected)
            {
                var status=Text(japanese?"選択中":"Selected",14,Color.Color8(137,204,213));
                status.AutowrapMode=TextServer.AutowrapMode.Off;
                status.VerticalAlignment=VerticalAlignment.Center;
                nameLine.AddChild(status);
            }
            if(detail.Length>0)labels.AddChild(Text(detail,14,SecondaryInk));
            // Measure the wrapping labels at their assigned width. The button's
            // full-row hit target then follows the content's natural height.
            void Fit()=>item.CustomMinimumSize=new Vector2(0,Math.Max(48,padding.GetCombinedMinimumSize().Y));
            padding.MinimumSizeChanged+=Fit;
            _content.AddChild(item);
            Fit();
        }
        _scroll.SetDeferred(ScrollContainer.PropertyName.ScrollVertical,previous);
    }

    internal void Arrange(Rect2 safe)
    {
        float width=Math.Min(580,safe.Size.X-32);
        _column.Position=new Vector2(safe.GetCenter().X-width/2,safe.Position.Y+12);
        _column.Size=new Vector2(width,Math.Max(1,safe.Size.Y-24));
    }

    internal void Close()=>_close?.Invoke();

    internal bool ScrollDocument(int direction)
    {
        if(!_readOnly)return false;
        _scroll.ScrollVertical+=Mathf.RoundToInt(direction*_scroll.Size.Y*.18f);
        return true;
    }

    private void CancelRowPresses()
    {
        foreach(var row in _content.GetChildren())
        {
            if(row.GetChildCount()==0 || row.GetChild(0) is not Button {Disabled:false} hit || !hit.IsPressed())continue;
            hit.Disabled=true;
            hit.Disabled=false;
        }
    }

    private static Label Text(string text,int size,Color? ink=null)
    {
        var label=new Label { Text=text,AutowrapMode=TextServer.AutowrapMode.WordSmart,MouseFilter=MouseFilterEnum.Ignore };
        label.AddThemeFontSizeOverride("font_size",size);
        if(ink.HasValue)label.AddThemeColorOverride("font_color",ink.Value);
        return label;
    }

    private static Button MakeButton(string title)
    {
        var button=new Button { AccessibilityName=title,ActionMode=BaseButton.ActionModeEnum.Release };
        StyleBoxFlat Fill(Color color)=>new() {
            BgColor=color,CornerRadiusTopLeft=4,CornerRadiusTopRight=4,CornerRadiusBottomLeft=4,CornerRadiusBottomRight=4
        };
        button.AddThemeStyleboxOverride("normal",Fill(Color.Color8(25,34,42)));
        button.AddThemeStyleboxOverride("disabled",Fill(Color.Color8(23,30,37)));
        button.AddThemeStyleboxOverride("hover",Fill(Color.Color8(32,47,55)));
        button.AddThemeStyleboxOverride("pressed",Fill(Color.Color8(40,61,69)));
        return button;
    }
}
