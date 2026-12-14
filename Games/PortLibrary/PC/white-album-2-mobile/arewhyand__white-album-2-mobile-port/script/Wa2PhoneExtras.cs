// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using GDict=Godot.Collections.Dictionary;
using GArray=Godot.Collections.Array;

public partial class Wa2PhoneUi
{
    public Wa2MobileExtrasMenu SharedExtras {get;private set;}
    private PackedScene _phoneExtrasScene;
    private ulong _phoneExtrasGameId;
    private GDict _phonePreferences=new();
    private bool _voiceOver;
    private bool _systemLowPower, _refreshPowerSettings;
    internal static readonly string[] TextOptions={"native_text_size","setting:reader_spacing","setting:read_per_translation","setting:"+Wa2ChapterProgress.Preference};
    internal static readonly string[] VisualOptions={"setting:hide_character_portraits","setting:"+Wa2Prefs.SceneDimPercentKey};
    internal static readonly string[] ScreenOptions={"native_orientation","native_scene_layout","native_backdrop"};
    internal static readonly string[] FullPageOptions={"native_text_layout","setting:"+Wa2Prefs.PageTintPercentKey};
    internal static readonly string[] DockOptions={"setting:dock_style","setting:dock_left_handed","setting:dock_quick_shortcuts"};
    internal const string AudioMixOption="native_mix_audio";
    internal const string HoldActionOption="setting:"+Wa2Prefs.HoldActionKey;
    internal const string LayoutOption="edit_hud_layout";
    internal static readonly (string title,string[] actions)[] SystemOptionGroups={
        ("Controller",new[]{"controller:open"}),
        ("Touch controls",new[]{"setting:reader_tap_anywhere","setting:reader_next_swipe","setting:reader_backlog_swipe",HoldActionOption}),
        ("Feedback",new[]{"setting:"+Wa2StoryHaptics.Preference,"setting:"+Wa2Haptics.ControlPreference,"native_animations","native_tap_feedback"}),
        ("Performance",new[]{"native_low_power"}),
        ("Game management",new[]{"save_transfers","languages","translations","setting:translation_notices","restore_notices","game_setup","setting:auto_resume"}),
        ("Information",new[]{"resource_diagnostics","licenses"})
    };

    internal GDict[] ConfigurationRows()
    {
        var rows=BuildSettingsRows().Select(value=>value.AsGodotDictionary()).ToArray();
        foreach(var row in rows)PreparePhoneOption(row,row["action"].AsString());
        return rows;
    }

    internal bool ConfigurationOptionAvailable(string action)=>!IsPowerLocked(action) && action switch {
        LayoutOption=>CanOpenHudEditor,
        "setting:"+Wa2ChapterProgress.Preference=>Wa2EngineMain.Engine.ChapterProgress!=null,
        _=>true
    };

    internal string ConfigurationDetail(string action,string detail)=>action switch {
        "native_low_power"=>Wa2MenuText.Japanese
            ? $"{Wa2MenuText.Display(LowPowerActive?"Active":"Inactive")}。{Wa2MenuText.Display(detail)}"
            : $"{(LowPowerActive?"Active":"Inactive")}. {detail}",
        _ when IsPowerLocked(action)=>"Off while Low Power Mode is active.",
        "setting:"+Wa2ChapterProgress.Preference when !ConfigurationOptionAvailable(action)=>"A compatible chapter index is required.",
        _=>detail
    };

    internal int ReadRelocatedOption(string action)=>action switch {
        "setting:"+Wa2Prefs.PageTintPercentKey=>Wa2EngineMain.Engine.Prefs.PageTintPercent,
        "setting:"+Wa2Prefs.SceneDimPercentKey=>Wa2EngineMain.Engine.Prefs.SceneDimPercent,
        HoldActionOption=>(int)Wa2EngineMain.Engine.Prefs.HoldAction,
        _=>action.StartsWith("setting:")?Wa2EngineMain.Engine.Prefs.GetConfig(action[8..]):
            IsPowerLocked(action)?0:PhonePreference(action)
    };

    internal void ChangeRelocatedOption(string action,int value)
    {
        if(!ConfigurationOptionAvailable(action))return;
        if(action.StartsWith("setting:"))Act(action+":"+value,false);
        else RequestPhoneSelection(action,value);
        Wa2EngineMain.Engine?.UiMgr.OptionsMenu.RefreshRelocatedOptions();
    }

    internal void OpenConfigurationService(string action)
    {
        if(!ConfigurationOptionAvailable(action))return;
        try{Act(action,false);}
        catch(Exception ex){Present("Unable to complete action",new GArray(),ex.Message);}
    }

    internal void RestoreRelocatedPhoneDefaults()
    {
        foreach(var action in new[]{"native_text_size","native_text_layout","native_scene_layout","native_backdrop",AudioMixOption,"native_orientation"})
        {
            int value=DefaultPhonePreference(action);
            if(PhonePreference(action)!=value)RequestPhoneSelection(action,value);
        }
    }

    internal void RestoreSystemPageDefaults()
    {
        var game=Wa2EngineMain.Engine;
        Wa2PhoneOptions.RestoreMobileDefaults(game.Prefs);
        game.StopSkip();
        game.RefreshReadPolicy();
        PlatformRequest(new GDict {["platformAction"]="native_restore_mobile_defaults"});
        if(Wa2UiInspection.Enabled)Act("phone_mobile_defaults_restored");
    }

    private void RequestPhoneSelection(string action,int value)
    {
        PlatformRequest(new GDict {["platformSelection"]=new GDict {["action"]=action,["index"]=value}});
        if(Wa2UiInspection.Enabled)Act($"phone_applied:{action}:{value}");
    }
    private static readonly (string action,string title,string[] labels)[] PhoneChoices={
        ("native_orientation","Orientation",new[]{"Automatic","Portrait","Landscape"}),
        ("native_text_size","Text size",new[]{"Small","Normal","Large"}),
        ("native_text_layout","Reading mode",new[]{"Dialogue panel","Full-screen reading"}),
        ("native_scene_layout","Scene layout",new[]{"Original framing","Portrait composition"}),
        ("native_low_power","Low Power Mode",new[]{"Follow System","On","Off"}),
        ("native_mix_audio","Allow other audio",new[]{"Off","On"}),
        ("native_animations","Menu animations",new[]{"Off","Subtle","Normal"}),
        ("native_tap_feedback","Touch feedback",new[]{"Off","Subtle snowflake","Larger snowflake"}),
        ("native_backdrop","Backdrop",new[]{"Plain","Soft scene colors","Winter ornaments"})
    };
    private int PhonePreference(string action)=>_phonePreferences.TryGetValue(action,out var value)?value.AsInt32():DefaultPhonePreference(action);
    private static int DefaultPhonePreference(string action)=>action switch {
        "native_text_size" or "native_tap_feedback"=>1,"native_animations"=>2,_=>0};
    private bool LowPowerActive=>PhonePreference("native_low_power") switch {1=>true,2=>false,_=>_systemLowPower};
    private bool IsPowerLocked(string action)=>LowPowerActive && action is ("native_animations" or "native_tap_feedback");
    private void PlatformRequest(GDict request)
    {
        if(OS.GetName()=="iOS")wa2_phone_present(Json.Stringify(request));
        else if(OS.GetName()=="Android") AndroidPlatformRequest(request);
        else if(!Wa2UiInspection.Enabled)throw new PlatformNotSupportedException("This action requires a mobile build.");
    }
    internal void WarmSharedExtras()
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || (_phoneExtrasScene!=null && _phoneExtrasGameId==game.GetInstanceId()))return;
        _phoneExtrasScene=ResourceLoader.Load<PackedScene>("res://scene/MobileExtras.tscn",
            cacheMode:ResourceLoader.CacheMode.IgnoreDeep);
        _phoneExtrasGameId=game.GetInstanceId();
        Wa2MobileExtrasMenu.WarmArtwork();
    }
    private bool PresentSharedExtras(GDict model)
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || _screen.X<=0 || _voiceOver)return false;
        if(SharedExtras==null)
        {
            Resume();Dismiss();game.StopAutoMode();game.StopSkip();
            // Keep the managed scene alive across close/reopen. Reload its
            // localized resources when another game or translation mounts.
            WarmSharedExtras();
            SharedExtras=_phoneExtrasScene.Instantiate<Wa2MobileExtrasMenu>();
            SharedExtras.OpenedFromOptions=game.UiMgr.UiQueue.Count>0 && game.UiMgr.UiQueue.Peek()==game.UiMgr.OptionsMenu;
            SharedExtras.ZIndex=10;game.UiMgr.AddChild(SharedExtras);_modal=SharedExtras;game.UiMgr.UiQueue.Push(SharedExtras);
            SharedExtras.Bind(ActivateExtra,()=>{Resume();RestoreSharedMenu();});
            SharedExtras.ConfigureMobileViewport(_screen,_safeArea);SharedExtras.ShowModel(model,true);
            SharedExtras.Open();
        }
        else SharedExtras.ShowModel(model);
        _legacyUi=true;return true;
    }
    private void PreparePhoneOption(GDict row,string action)
    {
        var choice=PhoneChoices.FirstOrDefault(c=>c.action==action);
        if(choice.labels!=null){
            row["kind"]="option";row["choices"]=new GArray(choice.labels.Select(x=>Variant.From(x)));
            row["values"]=new GArray(Enumerable.Range(0,choice.labels.Length).Select(x=>Variant.From(x)));
            row["selected"]=IsPowerLocked(action)?0:PhonePreference(action);row["choicePrefix"]="phone_choice:"+action;
        } else if(action.StartsWith("setting:"))row["selected"]=ReadRelocatedOption(action);
        string[] shortChoices=action switch {
            "native_orientation"=>new[]{"Auto","Portrait","Landscape"},
            "native_scene_layout"=>new[]{"Original","Portrait"},
            "native_text_layout"=>new[]{"Dialogue","Full page"},
            "native_tap_feedback"=>new[]{"Off","Subtle","Larger"},
            "native_backdrop"=>new[]{"Plain","Soft colors","Winter"},
            "setting:read_per_translation"=>new[]{"Shared","Per translation"},
            "setting:auto_resume"=>new[]{"Title","Resume"},_=>null};
        if(shortChoices!=null)row["choices"]=new GArray(shortChoices.Select(x=>Variant.From(x)));
        if(action=="native_low_power")
            row["status"]=LowPowerActive?"Active":"Inactive";
        else if(IsPowerLocked(action))
            row["status"]="Off while Low Power Mode is active";
        if(action=="setting:dock_style")row["detail"]=Wa2EngineMain.Engine.Prefs.GetConfig("dock_style") switch {
            1=>"Tap the double arrow to show the save and load controls.",
            2=>"Tap the double arrow to show the reading dock.",
            _=>"Keep the full White Album 2 dock visible."};
        if(action=="setting:"+Wa2StoryHaptics.Preference)row["detail"]="Feel selected story moments through gentle taps and vibration.";
        if(action=="setting:"+Wa2Haptics.ControlPreference)row["detail"]="Feel a short pulse when you hold a control or keep adjusting a slider.";
        if(action=="setting:read_per_translation")row["detail"]="Share read history across translations or track it separately for each one.";
        if(action=="setting:"+Wa2ChapterProgress.Preference)row["detail"]="Choose what occupied save slots show about reading progress.";
        if(action=="restore_notices")row["title"]="Dismissed notices";
        if(action=="setting:auto_resume")row["title"]="Resume at launch";
        if(action=="setting:dock_left_handed")row["detail"]="Move reading shortcuts and menu exit buttons closer to your left thumb.";
        if(action=="setting:dock_quick_shortcuts")row["detail"]="Show or hide Quick Save and Quick Load. Regular Save and Load stay available.";
        if(action=="setting:hide_character_portraits")row["detail"]="Show or hide character sprites during reading.";
        if(action=="setting:reader_tap_anywhere")row["detail"]="Tap empty space outside the text to continue reading.";
        if(action=="setting:reader_next_swipe")row["detail"]="Swipe across the dialogue to read on.";
        if(action=="setting:reader_backlog_swipe")row["detail"]="Swipe across the dialogue to open the backlog.";
        if(action=="setting:"+Wa2ChapterProgress.Preference && Wa2EngineMain.Engine.ChapterProgress==null)
        {
            row["enabled"]=false;
            row["status"]="A compatible chapter index is required.";
        }
        if(action=="confirm_title")row["detail"]=Wa2EngineMain.Engine.ReplayMode>0?
            "Leave the current replay and return to the gallery.":"Leave the current story and return to the title menu.";
    }

    private void ActivateExtra(GDict row)
    {
        var game=Wa2EngineMain.Engine;
        if(SharedExtras==null || !SharedExtras.Visible || SharedExtras.PageTransitionBusy || SharedExtras.AnimationPlayer.IsPlaying()
            || game==null || game.UiMgr.UiQueue.Count==0 || game.UiMgr.UiQueue.Peek()!=SharedExtras)return;
        try
        {
            string action=row["action"].AsString();
            if(action.StartsWith("controller:",StringComparison.Ordinal)){ActivateControllerOption(action,game);return;}
            var native=PhoneChoices.FirstOrDefault(c=>c.action==action);
            if(native.labels!=null)
            {
                if(IsPowerLocked(action))return;
                var choices=new GArray();int selected=PhonePreference(action);
                for(int n=0;n<native.labels.Length;n++){var option=Row(native.labels[n],$"phone_choice:{action}:{n}");if(n==selected)option["badge"]="Active";choices.Add(option);}
                PresentSharedExtras(new GDict {["title"]=native.title,["rows"]=choices});return;
            }
            if(action.StartsWith("phone_choice:"))
            {
                var parts=action.Split(':');if(parts.Length!=3)return;var spec=PhoneChoices.FirstOrDefault(c=>c.action==parts[1]);
                if(spec.labels==null || IsPowerLocked(parts[1]) || !int.TryParse(parts[2],out int index) || index<0 || index>=spec.labels.Length)return;
                RequestPhoneSelection(parts[1],index);return;
            }
            if(row.TryGetValue("kind",out var kind) && kind.AsString()=="option")
            {
                var labels=row["choices"].AsGodotArray();var values=row["values"].AsGodotArray();var choices=new GArray();
                for(int n=0;n<labels.Count;n++){
                    var option=Row(labels[n].AsString(),action+":"+values[n].AsInt32());
                    if(action.StartsWith("setting:") && Wa2EngineMain.Engine.Prefs.GetConfig(action[8..])==values[n].AsInt32())option["badge"]="Active";
                    choices.Add(option);
                }
                PresentSharedExtras(new GDict {["title"]=row["title"],["rows"]=choices});return;
            }
            if(action=="native_import_translation")
            {
                PresentSharedExtras(new GDict {["title"]="Import English patch",["message"]="Choose en.pak or a patch ZIP from Files. The import is checked before it becomes available. Your original game and numbered saves are kept.",
                    ["rows"]=new GArray {Row("Choose patch file","phone_files", "Matching supplementary subtitles are included when present in the ZIP.")}});return;
            }
            if(action is "phone_files" or "native_mao_release")
            {
                PlatformRequest(new GDict {["platformAction"]=action=="phone_files"?"native_import_translation":action});return;
            }
            Act(action,false);
        }
        catch(Exception ex){Present("Unable to complete action",new GArray(),ex.Message);}
    }
}
