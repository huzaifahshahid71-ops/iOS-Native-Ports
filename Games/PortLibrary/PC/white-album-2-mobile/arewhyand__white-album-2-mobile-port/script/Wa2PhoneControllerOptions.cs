// SPDX-License-Identifier: Apache-2.0
using System;
using Godot;
using GDict=Godot.Collections.Dictionary;
using GArray=Godot.Collections.Array;

public partial class Wa2PhoneUi
{
    private static GDict ControllerOption(string title,string action,string caption,string group,string glyph="")=>new() {
        ["title"]=title,["action"]=action,["buttonCaption"]=caption,["group"]=group,["controllerGlyph"]=glyph};

    private static GDict ControllerMenu(string feedback="")
    {
        var family=Wa2ControllerSettings.Family;
        var rows=new GArray {
            ControllerOption("Button icons","controller:icons",Wa2ControllerSettings.Families[(int)Wa2ControllerSettings.ChosenFamily],"BUTTON ICONS")};
        var vibration=ControllerOption("Controller vibration","controller:vibration",Wa2ControllerSettings.StoryVibration?"On":"Off","FEEDBACK");
        vibration["detail"]="Send vibration to a supported controller. While connected, story vibration is routed to the controller only.";
        rows.Add(vibration);
        foreach(var action in Enum.GetValues<Wa2ControllerAction>())
        {
            var button=Wa2ControllerSettings.Button(action);
            var row=ControllerOption(Wa2ControllerSettings.Actions[(int)action],$"controller:bind:{(int)action}",
                Wa2ControllerSettings.ButtonName(family,button),"HOTKEYS",Wa2ControllerSettings.Glyph(family,button));
            row["glyphOnly"]=true;
            row["unassigned"]=button==Wa2ControllerSettings.Unassigned;
            row["liveControllerButton"]=(int)button;
            rows.Add(row);
        }
        var menu=ControllerPage("Controller",rows);
        const string hint="Hold D-pad Right to restore defaults.";
        menu["recoveryHint"]=feedback.Length>0?$"{feedback}\n{hint}":hint;
        return menu;
    }

    private static GDict ControllerPage(string title,GArray rows,string body="")=>new() {
        ["title"]=title,["rows"]=rows,["body"]=body};

    private void ActivateControllerOption(string command,Wa2EngineMain game)
    {
        var parts=command.Split(':');
        switch(parts[1])
        {
            case "open":
                if(PresentSharedExtras(ControllerMenu()))
                    SharedExtras.RestoreControllerBindings=()=>ConfirmControllerReset(game,recovery:true);
                return;
            case "icons":
                var types=new GArray();
                for(int index=0;index<Wa2ControllerSettings.Families.Length;index++)
                {
                    var family=(Wa2ControllerFamily)index;
                    var title=Wa2ControllerSettings.Families[index];
                    var row=ControllerOption(title,$"controller:style:{index}",title,"BUTTON ICONS");
                    row["iconFamily"]=(int)family;
                    if(family==Wa2ControllerSettings.ChosenFamily)row["badge"]="Selected";
                    types.Add(row);
                }
                PresentSharedExtras(ControllerPage("Button icons",types));return;
            case "style" when parts.Length==3 && int.TryParse(parts[2],out int style) && style>=0 && style<Wa2ControllerSettings.Families.Length:
                try {Wa2ControllerSettings.SetFamily((Wa2ControllerFamily)style);}
                catch(System.IO.IOException){game.UiMgr.OpenNotice("Unable to save the controller settings.");return;}
                SharedExtras.ReturnToUpdatedParent(ControllerMenu());return;
            case "vibration":
                try
                {
                    Wa2ControllerSettings.SetStoryVibration(!Wa2ControllerSettings.StoryVibration);
                    SharedExtras.ShowModel(ControllerMenu());
                }
                catch(System.IO.IOException){game.UiMgr.OpenNotice("Unable to save the controller settings.");}
                return;
            case "bind" when parts.Length==3 && int.TryParse(parts[2],out int binding) && binding>=0 && binding<Wa2ControllerSettings.Actions.Length:
                var action=(Wa2ControllerAction)binding;
                SharedExtras.PreferredControllerAction=$"controller:bind:{binding}";
                SharedExtras.OpenAssignment(action,key=>ApplyControllerBinding(action,key,false),()=>PresentManualControllerAssignment(action));
                return;
            case "set" when parts.Length==4 && int.TryParse(parts[2],out int index) && index>=0 && index<Wa2ControllerSettings.Actions.Length &&
                int.TryParse(parts[3],out int key):
                var result=ApplyControllerBinding((Wa2ControllerAction)index,(JoyButton)key,true);
                if(result!=null)game.UiMgr.OpenNotice(result);
                return;
            case "reset":
                ConfirmControllerReset(game,recovery:false);
                return;
        }
    }

    private void PresentManualControllerAssignment(Wa2ControllerAction action)
    {
        var rows=new GArray();
        var family=Wa2ControllerSettings.Family;
        foreach(var button in Wa2ControllerSettings.Buttons)
        {
            var row=ControllerOption(Wa2ControllerSettings.ButtonName(Wa2ControllerFamily.Generic,button),
                $"controller:set:{(int)action}:{(int)button}","Select","BUTTONS",Wa2ControllerSettings.Glyph(family,button));
            row["liveControllerButton"]=(int)button;
            row["glyphOnly"]=true;
            if(button==Wa2ControllerSettings.Button(action))row["badge"]="Selected";
            rows.Add(row);
        }
        if(!Wa2ControllerSettings.Essential(action))
            rows.Add(ControllerOption("Clear assignment",$"controller:set:{(int)action}:-1","Clear","BUTTONS"));
        PresentSharedExtras(ControllerPage(Wa2ControllerSettings.Actions[(int)action],rows,
            "Select a button. If it already has a hotkey, the two assignments swap."));
    }

    private string ApplyControllerBinding(Wa2ControllerAction action,JoyButton button,bool manual)
    {
        try
        {
            var before=Wa2ControllerSettings.Button(action);
            if(!Wa2ControllerSettings.TryBind(action,button,out var changed))
                return "That change would remove a required control.";
            string feedback=changed is { } other?BindingMoved(other):
                before==button?"":button==Wa2ControllerSettings.Unassigned?"Assignment cleared.":"Binding updated.";
            SharedExtras.PreferredControllerAction=$"controller:bind:{(int)action}";
            if(manual)SharedExtras.ReturnToUpdatedParent(ControllerMenu(feedback));
            else if(before!=button)PresentSharedExtras(ControllerMenu(feedback));
            return null;
        }
        catch(System.IO.IOException){return "Could not save the controller settings.";}
    }

    private static string BindingMoved(Wa2ControllerAction action)
    {
        var title=Wa2ControllerSettings.Actions[(int)action];
        var input=Wa2ControllerSettings.ButtonName(Wa2ControllerSettings.Family,Wa2ControllerSettings.Button(action));
        return Wa2MenuText.Local($"{title} now uses {input}.",$"「{Wa2MenuText.Display(title)}」を {input} に割り当てました。");
    }

    private void ConfirmControllerReset(Wa2EngineMain game,bool recovery)
    {
        string ask="Restore default controller settings?";
        if(recovery)
        {
            var family=Wa2ControllerSettings.Family;
            string confirm=Wa2ControllerSettings.ButtonName(family,JoyButton.A),back=Wa2ControllerSettings.ButtonName(family,JoyButton.B);
            ask+="\n"+Wa2MenuText.Local($"{confirm} confirms. {back} cancels.",$"{confirm} で決定、{back} でキャンセル。");
        }
        game.UiMgr.OpenConfirm(ask,"",true,()=>{
            try {Wa2ControllerSettings.Reset();PresentSharedExtras(ControllerMenu("Default bindings restored."));}
            catch(System.IO.IOException){game.UiMgr.OpenNotice("Unable to save controller settings.");}
        });
        game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
        if(recovery)
        {
            var prompt=game.UiMgr.UIConfirm;
            prompt.SetMeta("controller_recovery",true);
            void ClearRecovery()
            {
                prompt.Closed-=ClearRecovery;
                prompt.RemoveMeta("controller_recovery");
            }
            prompt.Closed+=ClearRecovery;
        }
    }
}
