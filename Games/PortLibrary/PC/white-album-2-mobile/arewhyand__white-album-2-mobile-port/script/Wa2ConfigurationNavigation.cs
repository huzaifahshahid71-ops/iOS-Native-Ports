// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

public partial class Wa2RemoteNavigation
{
    private readonly Dictionary<string,string> _settingsPositions=new();
    private string _activeSettingsPage;
    private (string Page,string Row)? _editingSetting;
    private Wa2MobileOptionMeter _editedMeter;
    private int _editingChoice;
    private int _meterDirection;
    private (int Device,JoyButton? Button,Wa2SettingFocus Target,int Direction)? _heldSetting;
    private double _settingHoldTime,_nextSettingStep;
    private readonly Dictionary<string,string> _catalogChoices=new();
    private (Control Menu,string Page)? _resumeCatalogList;

    private bool UseConfigurationNavigation(Control scope)=>Wa2ControllerSettings.ActiveDevice.HasValue &&
        scope is (OptionsMenu { ControllerTabs:not null } or Wa2MobileExtrasMenu or LoadSaveMenu { HasControllerSaveGroups:true } or Wa2SpecialMenu);

    private static bool IsTitleScope(Control scope)=>
        scope is Wa2SpecialMenu { AtTitle:true } || scope is TitleMenu title && title.MenuBttons.IsVisibleInTree();

    private static string SettingsPage(Control scope)=>scope switch
    {
        OptionsMenu options=>options.ControllerPageKey,
        Wa2MobileExtrasMenu extras=>"extras:"+extras.PageTitle,
        LoadSaveMenu saves=>saves.ControllerSavePageKey,
        Wa2SpecialMenu catalog=>$"catalog:{catalog.ControllerSection}",
        _=>null
    };

    private static bool ConfigurationBusy(Control scope)=>scope switch
    {
        OptionsMenu options=>options.ControllerSettingsBusy,
        Wa2MobileExtrasMenu extras=>extras.ControllerSettingsBusy,
        LoadSaveMenu saves=>saves.ControllerSaveBusy,
        Wa2SpecialMenu catalog=>catalog.ControllerBusy,
        _=>false
    };

    private static Wa2SettingFocus PrimarySettingsTabs(Control scope)=>(scope as OptionsMenu)?.ControllerTabs;

    private static bool IsSettingsFooter(Control scope,BaseButton button)=>scope is BasePage page &&
        scope is (OptionsMenu or Wa2MobileExtrasMenu) &&
        (button==page.ExitBtn || button==page.ControllerTitleButton ||
        scope is Wa2MobileExtrasMenu extras && button==extras.ControllerRestoreDefaults);

    private List<BaseButton> ConfigurationButtons(Control scope)
    {
        if(ConfigurationBusy(scope))return new();
        var buttons=new List<BaseButton>();
        if(scope is OptionsMenu options)buttons.AddRange(options.ControllerRows);
        if(scope is Wa2SpecialMenu catalog)buttons.AddRange(catalog.ControllerRows());
        if(scope is LoadSaveMenu saves)
        {
            buttons.Add(saves.ControllerNumbered);
            buttons.Add(saves.ControllerQuick);
        }
        if(scope is Wa2MobileExtrasMenu extras)buttons.AddRange(extras.ControllerRows);
        foreach(var button in buttons.OfType<Wa2SettingFocus>())button.Fit();
        return buttons.Where(button=>Available(button,scope)).ToList();
    }

    private static string SettingKey(BaseButton button)=>button switch
    {
        Wa2SettingFocus setting=>setting.Key,
        _ when button.HasMeta("action")=>button.GetMeta("action").AsString(),
        _=>button.Name.ToString()
    };

    private BaseButton FirstControllerButton(Control scope,List<BaseButton> buttons)
    {
        if(IsMobileHistory(scope))return VisibleHistoryVoice(scope,buttons)??buttons[^1];
        if(scope is Wa2RemotePauseMenu pause && buttons.Contains(pause.ResumeButton))return pause.ResumeButton;
        if(scope is TitleMenu {CoveredControllerButton:{ } covered} && buttons.Contains(covered))return covered;
        if(scope is BasePage {UsesExtrasController:true} extrasPage && _extrasFocus.TryGetValue(extrasPage,out var extraChoice) &&
            buttons.Contains(extraChoice))return extraChoice;
        if(IsTitleScope(scope) && _titleFocus.TryGetValue(scope,out var remembered) &&
            buttons.FirstOrDefault(button=>SettingKey(button)==remembered) is { } titleButton)return titleButton;
        if(scope is Wa2HudEditor editor && buttons.Contains(editor.LastControllerTool))return editor.LastControllerTool;
        if(scope is Wa2MobileExtrasMenu extras && extras.IsControllerBindings &&
            extras.PreferredControllerAction is { } action &&
            buttons.FirstOrDefault(button=>SettingKey(button)==action) is { } preferred)return preferred;
        if(!UseConfigurationNavigation(scope))return buttons[0];
        if(_settingsPositions.TryGetValue(SettingsPage(scope),out var key) &&
            buttons.FirstOrDefault(button=>SettingKey(button)==key) is { } previous)return previous;
        return buttons.FirstOrDefault(button=>button is not Wa2SettingFocus { IsTabGroup:true })??buttons[0];
    }

    private bool ControllerSliderAdjusting(Control scope)=>scope is OptionsMenu && _heldSetting!=null;

    private void MoveThroughSettings(Control scope,List<BaseButton> buttons,int dx,int dy)
    {
        if(scope is OptionsMenu { SliderAdjusting:true })return;
        int current=buttons.IndexOf(_focused);
        _scope=scope;
        _activeSettingsPage=SettingsPage(scope);
        if(current<0)
        {
            var initial=FirstControllerButton(scope,buttons);
            bool resuming=_activeSettingsPage!=null && _settingsPositions.TryGetValue(_activeSettingsPage,out var key) && key==SettingKey(initial);
            Focus(initial);
            if(!resuming)return;
            current=buttons.IndexOf(initial);
        }
        if(_focused is Wa2SettingFocus setting && EditingSetting(setting) && MoveInsideSetting(setting,dx,dy))return;
        if(scope is Wa2SpecialMenu catalog)
        {
            if(_editingSetting!=null)return;
            int next=dy>0 && _focused==catalog.ControllerList?
                Math.Min(current+1,buttons.Count-1):
                Wa2FocusNavigation.NextInRows(buttons.Select(ControllerBounds).ToArray(),current,dx,dy);
            Focus(buttons[next],playHover:true);
            return;
        }
        if(dy!=0)
        {
            int next=Mathf.Clamp(current+dy,0,buttons.Count-1);
            if(next==current)
            {
                var scroll=ControllerScroll(_focused);
                if(scroll!=null)scroll.ScrollVertical=dy<0?0:Mathf.CeilToInt(scroll.GetVScrollBar().MaxValue);
                return;
            }
            if(_editingSetting!=null && scope is LoadSaveMenu)return;
            bool editing=_editingSetting!=null;
            LeaveSetting();
            Focus(buttons[next],playHover:!editing || buttons[next] is not Wa2SettingFocus);
            if(next==0 && ControllerScroll(buttons[next]) is { } firstScroll)firstScroll.ScrollVertical=0;
            if(editing && buttons[next] is Wa2SettingFocus nextSetting)
            {
                EnterSetting(nextSetting,fromVerticalNavigation:true);
                EditedChoice(nextSetting)?.PlayHoverCue();
            }
        }
    }

    private bool EditingSetting(Wa2SettingFocus setting)=>_editingSetting==(_activeSettingsPage,setting.Key);

    private void LeaveSetting(bool playBackCue=false)
    {
        if(playBackCue && _editingSetting!=null)
            Wa2EngineMain.Engine?.SoundMgr.PlayMenuCue(Wa2Resource.GetSeStream(9213));
        _editingSetting=null;
        if(IsInstanceValid(_editedMeter))_editedMeter.Release();
        _editedMeter=null;
        _heldSetting=null;
        _meterDirection=0;
    }

    private Wa2Button EditedChoice(Wa2SettingFocus setting)
    {
        var buttons=setting.EditingChoices();
        if(buttons.Length==0)return null;
        if(setting.Meter!=null)
            return buttons[_meterDirection>0?Math.Min(1,buttons.Length-1):0];
        return buttons[Mathf.Clamp(_editingChoice,0,buttons.Length-1)];
    }

    private void EnterSetting(Wa2SettingFocus setting,bool fromVerticalNavigation=false)
    {
        if(IsInstanceValid(_editedMeter))_editedMeter.Release();
        _editedMeter=setting.Scrubber;
        _editedMeter?.ShowCurrent();
        _editingSetting=(_activeSettingsPage,setting.Key);
        _editingChoice=fromVerticalNavigation && _scope is not LoadSaveMenu?0:Math.Max(0,Array.IndexOf(setting.EditingChoices(),setting.CurrentChoice()));
        if(_scope is Wa2SpecialMenu && _catalogChoices.TryGetValue(_activeSettingsPage,out var key))
            _editingChoice=Math.Max(0,Array.FindIndex(setting.EditingChoices(),button=>SettingKey(button)==key));
        _meterDirection=0;
        RevealControllerFocus(EditedChoice(setting));
    }

    private void ConfirmSetting(Wa2SettingFocus setting)
    {
        if(!EditingSetting(setting))
        {
            EnterSetting(setting);
            var click=setting.CurrentChoice()?.ClickStream??Wa2Resource.GetSeStream(9212);
            Wa2EngineMain.Engine?.SoundMgr.PlayMenuCue(click);
            return;
        }
        if(setting.Meter!=null){LeaveSetting(playBackCue:true);return;}
        var choice=EditedChoice(setting);
        if(choice!=null && _scope is Wa2SpecialMenu)
        {
            _catalogChoices[_activeSettingsPage]=SettingKey(choice);
            _resumeCatalogList=(_scope,_activeSettingsPage);
        }
        if(setting.IsTabGroup)
        {
            if(choice==setting.CurrentChoice())return;
            LeaveSetting();
        }
        Wa2SettingFocus.Activate(choice);
    }

    private bool MoveInsideSetting(Wa2SettingFocus setting,int dx,int dy)
    {
        if(setting.Meter!=null)
        {
            if(dx==0)return false;
            _meterDirection=dx;
            setting.Adjust(dx);
            return true;
        }
        var choices=setting.EditingChoices();
        if(choices.Length==0)return false;
        int current=Mathf.Clamp(_editingChoice,0,choices.Length-1);
        var bounds=choices.Select(ControllerBounds).ToArray();
        int next=_scope is LoadSaveMenu or Wa2SpecialMenu?Wa2FocusNavigation.NextInRows(bounds,current,dx,dy):
            Wa2FocusNavigation.Next(bounds,current,dx,dy,aligned:true);
        if(next==current)return false;
        _editingChoice=next;
        if(_scope is Wa2SpecialMenu)_catalogChoices[_activeSettingsPage]=SettingKey(choices[next]);
        RevealControllerFocus(choices[next]);
        choices[next].PlayHoverCue();
        return true;
    }

    private static bool RestoreDefaultsAvailable(Control scope,out Wa2Button button)
    {
        button=scope switch
        {
            OptionsMenu options=>options.DefaultBtn,
            Wa2MobileExtrasMenu extras=>extras.ControllerRestoreDefaults,
            _=>null
        };
        return button!=null && !ConfigurationBusy(scope) && Available(button,scope);
    }

    private void BeginSettingRepeat(int device,JoyButton? button,int direction)
    {
        _heldSetting=null;
        if(_focused is not Wa2SettingFocus { Meter:not null } target ||
            !EditingSetting(target) || _scope!=ActiveScope() || !Available(target,_scope))return;
        _heldSetting=(device,button,target,direction);
        if(_scope is OptionsMenu options)options.ControllerMeterHeld=()=>ControllerSliderAdjusting(options);
        _settingHoldTime=0;
        _nextSettingStep=Wa2SettingFocus.RepeatDelay;
    }

    private void RepeatSetting(double delta,Control scope)
    {
        if(_heldSetting is not { } held)return;
        if(scope!=_scope || _focused!=held.Target || !EditingSetting(held.Target) || ConfigurationBusy(scope) || !Available(held.Target,scope))
        {
            _heldSetting=null;
            return;
        }
        _settingHoldTime+=delta;
        if(_settingHoldTime<_nextSettingStep)return;
        held.Target.Adjust(held.Direction,_settingHoldTime);
        _nextSettingStep=_settingHoldTime+Wa2SettingFocus.RepeatInterval(_settingHoldTime);
    }

    private void ReleaseCurrentFocus()
    {
        if(!IsInstanceValid(_focused))return;
        if(_focused.IsInsideTree())_focused.ReleaseFocus();
        if(_focused is Wa2SettingFocus)_focused.FocusMode=FocusModeEnum.None;
    }
}
