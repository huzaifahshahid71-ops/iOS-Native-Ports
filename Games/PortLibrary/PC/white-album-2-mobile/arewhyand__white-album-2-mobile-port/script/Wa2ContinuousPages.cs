// SPDX-License-Identifier: Apache-2.0
using Godot;

internal static class Wa2ContinuousPages
{
    internal static bool AtEnd(ScrollContainer scroll)
    {
        var bar=scroll.GetVScrollBar();
        double end=bar.MaxValue-bar.Page;
        return end>0 && scroll.ScrollVertical>=System.Math.Floor(end);
    }

    internal static int Current(ScrollContainer scroll,GridContainer[] pages)
    {
        if(AtEnd(scroll))return pages.Length-1;
        int page=0;
        while(page+1<pages.Length && pages[page+1].Position.Y<=scroll.ScrollVertical+.5f)page++;
        return page;
    }

    internal static Tween RevealTab(ScrollContainer tabs,int index,float tabSize,Tween previous,double seconds)
    {
        previous?.Kill();
        int current=tabs.ScrollHorizontal;
        float left=index*tabSize;
        int target=current;
        if(left<current)target=(int)left;
        else if(left+tabSize>current+tabs.Size.X)target=Mathf.CeilToInt(left+tabSize-tabs.Size.X);
        if(target==current)return null;
        if(seconds<=0){tabs.ScrollHorizontal=target;return null;}
        var tween=tabs.CreateTween().SetTrans(Tween.TransitionType.Sine).SetEase(Tween.EaseType.InOut);
        tween.TweenMethod(Callable.From<float>(value=>tabs.ScrollHorizontal=Mathf.RoundToInt(value)),current,target,seconds);
        return tween;
    }
}
