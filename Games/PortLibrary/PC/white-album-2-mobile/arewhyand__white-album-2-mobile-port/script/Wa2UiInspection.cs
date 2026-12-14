// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using GDict=Godot.Collections.Dictionary;

public static class Wa2UiInspection
{
    private static GDict _plan;
    public static bool Enabled {
        get {
#if DEBUG
            return !string.IsNullOrEmpty(OS.GetEnvironment("WA2_UI_INSPECTION_PLAN"));
#else
            return false;
#endif
        }
    }
    public static bool HistorySearchProbe => Enabled && OS.GetEnvironment("WA2_INSPECT_HISTORY_SEARCH")=="1";
    public static GDict Plan()
    {
        if(!Enabled) throw new InvalidOperationException("Inspection is development-only.");
        if(_plan!=null)return _plan;
        string path=Path.GetFullPath(OS.GetEnvironment("WA2_UI_INSPECTION_PLAN"));
        string root=Path.GetDirectoryName(path);
        if(!File.Exists(Path.Combine(root,".wa2-inspection")) || File.ReadAllText(Path.Combine(root,".wa2-inspection")).Trim()!="isolated-ui-fixture-v1")
            throw new InvalidOperationException("Inspection requires a marked, isolated output directory.");
        return _plan=Json.ParseString(File.ReadAllText(path)).AsGodotDictionary();
    }
    public static string Root => Path.GetDirectoryName(Path.GetFullPath(OS.GetEnvironment("WA2_UI_INSPECTION_PLAN")));
    public static string LauncherConfig => Enabled ? Path.Combine(CheckedRoot(),"launcher.cfg") : "user://launcher.cfg";
    public static string TranslationConfig => Enabled ? Path.Combine(CheckedRoot(),"translation.cfg") : "user://translation.cfg";
    private static string CheckedRoot(){Plan();return Root;}
    public static string Saves(string profile)
    {
        string path=Path.Combine(CheckedRoot(),"saves",profile)+Path.DirectorySeparatorChar;
        Directory.CreateDirectory(path); return path;
    }
    public static void AttachGame(SceneTree tree, Wa2EngineMain game)
    {
#if DEBUG
        if(Enabled)
        {
            var plan=Plan();
            if(plan["screen"].AsString()=="launcher" && tree.CurrentScene is SubViewport launcherViewport)
            {
                // The launcher and game share a window in production. Keeping
                // both in this viewport captures the visible handoff as well.
                launcherViewport.AddChild(game);
                return;
            }
            var size=new Vector2I(plan["width"].AsInt32(),plan["height"].AsInt32());
            int scale=plan.TryGetValue("renderScale",out var value) ? value.AsInt32() : 1;
            // Attach before _Ready. Reparenting a running game triggers its
            // legitimate teardown/progress flush and clears the engine singleton.
            var viewport=new Godot.SubViewport { Size=size*scale, Size2DOverride=size,
                Size2DOverrideStretch=true, Disable3D=true,
                RenderTargetUpdateMode=Godot.SubViewport.UpdateMode.Always };
            tree.Root.AddChild(viewport); viewport.AddChild(game); return;
        }
#endif
        tree.Root.AddChild(game);
    }
}
