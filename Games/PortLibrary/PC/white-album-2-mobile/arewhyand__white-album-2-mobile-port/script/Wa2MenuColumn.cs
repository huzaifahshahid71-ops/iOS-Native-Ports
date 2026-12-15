// SPDX-License-Identifier: Apache-2.0
using System;
using Godot;

// Fit content to the safe-area axis with matching clearances on each side.
// The scrollbar lives in the right clearance and never contributes to width.
internal readonly record struct Wa2MenuColumn(float Left,float Width,float TrackWidth)
{
    internal static Wa2MenuColumn Fit(Rect2 area,float preferred,float trackWidth=44,float minimumTrack=30)
    {
        float clearance=Math.Clamp((area.Size.X-preferred)/2,minimumTrack,trackWidth);
        clearance=Math.Min(clearance,Math.Max(0,(area.Size.X-1)/2));
        float width=Math.Max(1,Math.Min(preferred,area.Size.X-2*clearance));
        return new(area.GetCenter().X-width/2,width,clearance);
    }

    internal Rect2 Bounds(float top,float height)=>new(Left,top,Width,height);

    internal void PlaceTrack(Control track,float top,float height)
    {
        track.Position=new Vector2(Left+Width,top);
        track.Size=new Vector2(TrackWidth,height);
    }

    internal static void BalanceNativeScrollbar(ScrollContainer scroll,Control content)
    {
        // Reserve keeps the native scrollbar slot even when the range fits.
        // Mirror that space so the content remains centered through fades.
        scroll.VerticalScrollMode=ScrollContainer.ScrollMode.Reserve;
        var mirror=new MarginContainer {SizeFlagsHorizontal=Control.SizeFlags.ExpandFill,
            SizeFlagsVertical=Control.SizeFlags.ExpandFill};
        scroll.AddChild(mirror);
        content.Reparent(mirror,false);
        var bar=scroll.GetVScrollBar();
        void Match()=>mirror.AddThemeConstantOverride("margin_left",
            Mathf.CeilToInt(bar.GetCombinedMinimumSize().X)+scroll.GetThemeConstant("scrollbar_h_separation"));
        bar.MinimumSizeChanged+=Match;
        scroll.ThemeChanged+=Match;
        Match();
    }
}
