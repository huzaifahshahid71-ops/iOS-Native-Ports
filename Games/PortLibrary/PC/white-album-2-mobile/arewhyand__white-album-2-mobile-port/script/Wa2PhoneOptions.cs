// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using GDict = Godot.Collections.Dictionary;
using GArray = Godot.Collections.Array;

public enum Wa2DockStyle { Classic = 0, Compact = 1, Immersive = 2 }
public enum Wa2SwipeDirection { Off, Left, Right }
public enum Wa2HoldAction { HideMessage, ShowOptions, ShowSaveMenu, Skip }

// The phone view describes existing preferences; this is not another settings
// store. Keep accepted keys/ranges together with the menu that exposes them.
public static class Wa2PhoneOptions
{
    internal static readonly string[] PortraitPositionKeys={"portrait_scene_y","portrait_reader_y","portrait_dock_y"};
    private static string PresetGroup(string key) => key switch {
        "portrait_dock_y"=>"dock","portrait_scene_y"=>"scene",_=>"dialogue"
    };
    internal static float PortraitOffset(Wa2Prefs prefs,string key,bool portrait,float distance,string group=null) {
        if(!portrait || prefs==null || prefs.Placement.IgnoresPreset(group??PresetGroup(key)))return 0;
        return prefs.GetConfig(key) switch {1=>-distance,2=>distance,_=>0};
    }
    public static readonly string[] Characters = { "Kitahara Haruki", "Ogiso Setsuna", "Touma Kazusa", "Sugiura Koharu",
        "Izumi Chiaki", "Kazaoka Mari", "Iizuka Takeya", "Mizusawa Io", "Other males", "Other females" };
    private static readonly HashSet<string> Toggles = new() { "page_voice", "ero_voice", "yes_no", "reader_tap_anywhere", "checkskip", "auto_resume", Wa2StoryHaptics.Preference, Wa2Haptics.ControlPreference, "translation_notices", "read_per_translation", "dock_left_handed", "dock_quick_shortcuts", "hide_character_portraits" };
    private static readonly HashSet<string> Levels = new() { "win_alpha", "win_alpha_vis", "win_alpha_novel", "win_alpha_command" };
    public static void RestoreMobileDefaults(Wa2Prefs prefs)
    {
        var defaults=new Wa2Prefs();
        defaults.SetDefault(false);
        using var config=defaults.ConfigFile;
        foreach(string key in new[]{"reader_spacing","reader_page_tint",Wa2Prefs.PageTintPercentKey,Wa2Prefs.SceneDimPercentKey,"dock_style","dock_left_handed","dock_quick_shortcuts",
            "reader_tap_anywhere","reader_next_swipe","reader_backlog_swipe","checkskip",Wa2Prefs.HoldActionKey,"read_per_translation","auto_resume",
            "yes_no",Wa2StoryHaptics.Preference,Wa2Haptics.ControlPreference,"hide_character_portraits","background_dim","translation_notices",Wa2ChapterProgress.Preference})
            prefs.SetConfig(key,defaults.GetConfig(key));
        foreach(string key in PortraitPositionKeys)prefs.SetConfig(key,0);
        if(prefs.ConfigFile.HasSection("HudPlacement"))prefs.ConfigFile.EraseSection("HudPlacement");
        prefs.Placement.Reload();
        prefs.Save();
    }

    public static bool IsSwipeSetting(string key) => key is "reader_next_swipe" or "reader_backlog_swipe";
    public static bool RefreshesSelection(string key) =>
        key is Wa2Prefs.HoldActionKey or "reader_spacing" or "reader_page_tint" or "dock_style" or "background_dim" or Wa2ChapterProgress.Preference || Array.IndexOf(PortraitPositionKeys,key)>=0 || IsSwipeSetting(key) ||
        Toggles.Contains(key) || key.StartsWith("char_voice",StringComparison.Ordinal);
    public static bool HasSwipeConflict(Wa2Prefs prefs, string key, int value) =>
        value is (int)Wa2SwipeDirection.Left or (int)Wa2SwipeDirection.Right &&
        (key == "reader_next_swipe" && prefs.GetConfig("reader_backlog_swipe") == value ||
         key == "reader_backlog_swipe" && prefs.GetConfig("reader_next_swipe") == value);
    public static bool TrySet(Wa2Prefs prefs, string key, int value)
    {
        if (key == "auto_max") { prefs.SetConfig(key, 60 + Math.Clamp(value, 0, 256) * 540 / 256); return true; }
        bool characterSwitch = key.StartsWith("char_voice") && int.TryParse(key[10..], out int index) && index >= 0 && index < 10;
        if (Toggles.Contains(key) || characterSwitch) { if (value is not (0 or 1)) return false; }
        else if(key is Wa2Prefs.PageTintPercentKey or Wa2Prefs.SceneDimPercentKey)
        {
            if(value is <0 or >100)return false;
        }
        else if(key==Wa2Prefs.HoldActionKey) { if(value is <0 or >3)return false; }
        else if (key == "background_dim") { if (value is < 0 or > 3) return false; }
        else if (Array.IndexOf(PortraitPositionKeys,key)>=0) {
            if(value is <0 or >2)return false;
            prefs.Placement.RestorePreset(PresetGroup(key));
            if(key=="portrait_scene_y")prefs.Placement.RestorePreset("cast");
            if(key=="portrait_reader_y")prefs.Placement.RestorePreset("reader");
        }
        else if (key is "reader_spacing" or "reader_page_tint") { if (value < 0 || value > 2) return false; }
        else if (key == Wa2ChapterProgress.Preference) { if (value is < 0 or > 2) return false; }
        else if (key == "dock_style") { if (value is < (int)Wa2DockStyle.Classic or > (int)Wa2DockStyle.Immersive) return false; }
        else if (IsSwipeSetting(key))
        {
            if (value is < (int)Wa2SwipeDirection.Off or > (int)Wa2SwipeDirection.Right || HasSwipeConflict(prefs,key,value)) return false;
        }
        else if (Levels.Contains(key)) { if (value < 0 || value > 256) return false; }
        else return false;
        prefs.SetConfig(key, value); return true;
    }
    public static void Add(GArray rows, Wa2Prefs prefs)
    {
        void Slider(string title, string key, int page, int value = -1)
        {
            rows.Add(new GDict { ["title"] = title, ["action"] = "setting:" + key, ["kind"] = "slider",
                ["enabled"] = true, ["value"] = value < 0 ? prefs.GetConfig(key) : value, ["page"] = page });
        }
        void Toggle(string title, string key, int page, string off, string on)
        {
            rows.Add(new GDict { ["title"] = title, ["action"] = "setting:" + key, ["kind"] = "option",
                ["enabled"] = true, ["detail"] = prefs.GetConfig(key) == 0 ? off : on,
                ["choices"] = new GArray { off, on }, ["values"] = new GArray { 0, 1 }, ["page"] = page });
        }
        Slider("Auto advance delay", "auto_max", 0, Math.Clamp((prefs.GetConfig("auto_max") - 60) * 256 / 540, 0, 256));
        Slider("Dialogue window opacity", "win_alpha", 0);
        Slider("CG dialogue opacity", "win_alpha_vis", 0);
        Slider("Novel page opacity", "win_alpha_novel", 0);
        rows.Add(new GDict { ["title"]="Full Page Reader Tint", ["action"]="setting:"+Wa2Prefs.PageTintPercentKey,
            ["kind"]="slider",["value"]=prefs.PageTintPercent,["maximum"]=100,["enabled"]=true,["page"]=0,
            ["detail"]="Darken the panel behind full-page dialogue." });
        Slider("Quick menu opacity", "win_alpha_command", 3);
        Toggle("Voices when advancing", "page_voice", 1, "Keep playing", "Stop on page turn");
        Toggle("Adult-scene voices", "ero_voice", 1, "All voices", "Heroines only");
        Toggle("Save and load confirmation", "yes_no", 3, "Off", "On");
        rows.Add(new GDict { ["title"]="Scene dimming", ["action"]="setting:"+Wa2Prefs.SceneDimPercentKey,
            ["kind"]="slider",["value"]=prefs.SceneDimPercent,["maximum"]=100,["enabled"]=true,["page"]=0,
            ["detail"]="Dim the artwork and portraits while keeping the text bright." });
        void PortraitPosition(string title,string key,string detail) =>
            rows.Add(new GDict {["title"]=title,["action"]="setting:"+key,["kind"]="option",["enabled"]=true,["detail"]=detail,
                ["choices"]=new GArray {"Higher","Normal","Lower"},["values"]=new GArray {1,0,2},["page"]=3});
        PortraitPosition("Scene position","portrait_scene_y","Move the scene or character portraits up or down in portrait.");
        PortraitPosition("Text position","portrait_reader_y","Move the dialogue window or full-page reader in portrait.");
        PortraitPosition("Dock position","portrait_dock_y","Move the toolbar and its glow in portrait.");
        Toggle("Character sprites", "hide_character_portraits", 3, "Show", "Hide");
        Toggle("Resume reading at launch", "auto_resume", 3, "Show title screen", "Continue from recovery save");
        rows.Add(new GDict {["title"]="Translation notices",["action"]="setting:translation_notices",["kind"]="option",
            ["enabled"]=true,["page"]=3,["detail"]="Show notices about the selected translation and optional content.",
            ["choices"]=new GArray {"Hidden","Shown"},["values"]=new GArray {0,1} });
        Toggle("Tap anywhere to advance", "reader_tap_anywhere", 3, "Off", "On");
        var tapAnywhere=rows[rows.Count-1].AsGodotDictionary();
        tapAnywhere["choices"]=new GArray {"On","Off"};
        tapAnywhere["values"]=new GArray {1,0};
        rows.Add(new GDict {["title"]="Hold Action",["action"]="setting:"+Wa2Prefs.HoldActionKey,["kind"]="option",["page"]=1,
            ["enabled"]=true,["detail"]="Choose what happens when you hold the dialogue. Skip follows the current skip policy.",
            ["choices"]=new GArray {"Hide Msg Window","Show Options","Show Save Menu","Skip"},["values"]=new GArray {0,1,2,3}});
        rows.Add(new GDict { ["title"] = "Dock layout", ["action"] = "setting:dock_style", ["kind"] = "option",
            ["enabled"] = true, ["choices"] = new GArray { "Classic", "Compact", "Immersive" },
            ["values"] = new GArray { 0, 1, 2 }, ["page"] = 3 });
        Toggle("Story haptics", Wa2StoryHaptics.Preference, 3, "Off", "On");
        Toggle("Control haptics", Wa2Haptics.ControlPreference, 3, "Off", "On");
        Toggle("Left-handed controls", "dock_left_handed", 3, "Off", "On");
        Toggle("Quick save shortcuts", "dock_quick_shortcuts", 3, "Hide", "Show");
        foreach(var (title, key) in new[]{("Next passage swipe", "reader_next_swipe"), ("Backlog swipe", "reader_backlog_swipe")})
        {
            var modes = new GArray { "Off", "Swipe left", "Swipe right" };
            rows.Add(new GDict { ["title"] = title, ["action"] = "setting:" + key, ["kind"] = "option",
                ["enabled"] = true, ["choices"] = modes, ["values"] = new GArray { 0, 1, 2 }, ["page"] = 3,
                ["detail"] = modes[Math.Clamp(prefs.GetConfig(key), 0, 2)] });
        }
        Toggle("Read history", "read_per_translation", 0, "Shared across translations", "Separate for each translation (tracked from this update)");
        if(Wa2GameData.Current?.IsSpecialContents!=true)
            rows.Add(new GDict { ["title"] = "Progress Indicator", ["action"] = "setting:" + Wa2ChapterProgress.Preference, ["kind"] = "option",
                ["enabled"] = true, ["page"] = 0, ["choices"] = new GArray { "Off", "Current Playthrough", "Chapter Completion" },
                ["values"] = new GArray { 0, 1, 2 }, ["choiceDetails"] = new GArray {
                    "Hide reading progress information.",
                    "Display estimated progress through the current chapter playthrough, including the active narrative path.",
                    "Display the proportion of unique story content experienced across all scenarios within the chapter." } });
        rows.Add(new GDict { ["title"] = "Line spacing", ["action"] = "setting:reader_spacing", ["kind"] = "option",
            ["enabled"] = true, ["detail"] = "Adjust the space between lines in dialogue and history.",
            ["choices"] = new GArray { "Compact", "Normal", "Relaxed" }, ["values"] = new GArray { 0, 1, 2 }, ["page"] = 3 });
        for (int n = 0; n < Characters.Length; n++)
        {
            rows.Add(new GDict { ["title"] = Characters[n], ["action"] = "setting:char_voice" + n,
                ["kind"] = "voice", ["enabled"] = true, ["page"] = 2,
                ["voiceOn"] = prefs.GetConfig("char_voice" + n) != 0 });
        }
        rows.Add(new GDict { ["title"] = "Restore the default settings?", ["action"] = "restore_settings", ["kind"] = "option",
            ["enabled"] = true, ["choices"] = new GArray { "Cancel", "Restore defaults" }, ["values"] = new GArray { 0, 1 }, ["page"] = 3 });
    }
}
