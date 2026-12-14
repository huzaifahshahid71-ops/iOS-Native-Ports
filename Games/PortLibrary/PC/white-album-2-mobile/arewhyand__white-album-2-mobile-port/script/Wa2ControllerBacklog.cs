// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

public partial class Wa2RemoteNavigation
{
    private bool _historyFreeScroll;
    private float _historyStick;

    private static bool IsMobileHistory(Control scope)=>scope is
        BackLogMenu {UsesSharedMobileLayout:true} or NovelBackLogMenu {UsesSharedMobileLayout:true};

    private static List<BaseButton> BacklogVoices(Control scope)
    {
        if(scope is BackLogMenu history)
            return history.ControllerVoices.Where(button=>Available(button,scope)).Cast<BaseButton>().ToList();
        if(scope is NovelBackLogMenu novel && Available(novel.ControllerVoice,scope))return [novel.ControllerVoice];
        return new();
    }

    private static BaseButton VisibleHistoryVoice(Control scope,List<BaseButton> voices,int direction=-1)
    {
        if(scope is not BackLogMenu history)return voices.FirstOrDefault();
        var area=history.ControllerReadingBounds;
        return (direction<0?voices.LastOrDefault(Visible):voices.FirstOrDefault(Visible));
        bool Visible(BaseButton button)=>area.HasPoint(button.GetGlobalRect().GetCenter());
    }

    private bool CanReplayControllerVoice(Control scope,BaseButton button)=>!_historyFreeScroll &&
        button!=null && Available(button,scope) &&
        (scope is not BackLogMenu history || history.ControllerReadingBounds.HasPoint(button.GetGlobalRect().GetCenter()));

    private void MoveThroughBacklog(Control scope,int direction)
    {
        if(_historyStick!=0)return;
        _lastBacklogInput=Time.GetTicksMsec();
        bool fromScroll=_historyFreeScroll;
        _historyFreeScroll=false;
        if(scope is NovelBackLogMenu novel)
        {
            if(novel.StepControllerVoice(direction,includeCurrent:fromScroll || _focused==null))
                Focus(novel.ControllerVoice,playHover:true);
            return;
        }
        var voices=BacklogVoices(scope);
        if(voices.Count==0)return;
        int current=voices.IndexOf(_focused);
        var target=fromScroll || current<0 ? VisibleHistoryVoice(scope,voices,direction):
            voices[Mathf.Clamp(current+direction,0,voices.Count-1)];
        target??=voices.MinBy(button=>Math.Abs(button.GetGlobalRect().GetCenter().Y-
            ((BackLogMenu)scope).ControllerReadingBounds.GetCenter().Y));
        Focus(target,playHover:true);
    }

    private void ScrollControllerHistory(Control scope,double pages,bool pageTurn=false)
    {
        if(scope is not BasePage page || page.AnimationPlayer.IsPlaying())return;
        EndConfirm(false);
        _historyFreeScroll=true;
        if(scope is BackLogMenu history)history.ScrollWithController(pages);
        else if(scope is NovelBackLogMenu novel)
        {
            if(pageTurn)novel.StepControllerPage(Math.Sign(pages));
            else novel.ScrollWithController(pages);
        }
    }
}
