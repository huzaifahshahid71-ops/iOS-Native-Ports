// SPDX-License-Identifier: Apache-2.0
using Godot;
using System.Collections.Generic;

internal sealed class Wa2HudPlacement
{
    private static readonly string[] Groups = { "scene", "cast", "dialogue", "reader", "dock" };
    internal const float MinScale=.35f,MaxScale=2f;
    private const string Section = "HudPlacement";
    private readonly Wa2Prefs _prefs;
    private record struct Layout(Vector2 Offset, Vector2 Scale, bool ResetPreset, bool ProtectDock=false);
    private Dictionary<(bool Portrait,string Group),Layout> _saved,_draft;
    private Dictionary<(bool Portrait,string Group),Layout> Saved
    {
        get
        {
            if(_saved!=null)return _saved;
            _saved=new();
            foreach(bool portrait in new[]{false,true})
                foreach(string group in Groups)
                {
                    string key=Key(portrait,group);
                    _saved[(portrait,group)]=new Layout(
                        _prefs.ConfigFile.GetValue(Section,key,Vector2.Zero).AsVector2(),
                        _prefs.ConfigFile.GetValue(Section,key+"_scale",Vector2.One).AsVector2(),
                        _prefs.ConfigFile.GetValue(Section,key+"_reset",false).AsBool(),
                        _prefs.ConfigFile.GetValue(Section,key+"_safe",false).AsBool());
                }
            return _saved;
        }
    }
    internal void Reload() => _saved=null;
    internal bool IgnoresPreset(string group) => (_draft??Saved)[(true,group)].ResetPreset;
    internal void RestorePreset(string group) {
        var key=(true,group);
        if(!Saved[key].ResetPreset)return;
        Saved[key]=Saved[key] with {ResetPreset=false};
        _prefs.ConfigFile.SetValue(Section,Key(true,group)+"_reset",false);
    }
    internal bool Previewing {get;set;}
    internal bool ProtectsDock(Vector2 screen)
    {
        var key=(screen.Y>screen.X,"dock");
        return !Editing || Previewing || SameLayout(_draft[key],Saved[key])
            ? (_draft??Saved)[key].ProtectDock : false;
    }
    internal Vector2 Factor(Vector2 size,string group) => SafeScale((_draft??Saved)[(size.Y>size.X,group)].Scale);
    private static Vector2 SafeScale(Vector2 scale) =>
        scale.IsFinite()?scale.Clamp(Vector2.One*MinScale,Vector2.One*MaxScale):Vector2.One;
    internal static float ConstrainRatio(Vector2 scale,float ratio) => Mathf.Clamp(ratio,
        MinScale/Mathf.Min(scale.X,scale.Y),MaxScale/Mathf.Max(scale.X,scale.Y));
    internal void Resize(Vector2 size,string group,Vector2 scale) {
        var key=(size.Y>size.X,group);
        _draft[key]=_draft[key] with {Scale=SafeScale(scale)};
    }
    internal Rect2 Transform(Rect2 original,Rect2 safe,Vector2 screen,string group) {
        var size=original.Size*Factor(screen,group);
        var offset=Offset(screen,group);
        if(offset==Vector2.Zero && size==original.Size)return original;
        return new Rect2(original.Position+offset,size);
    }
    internal int? PreviewDockStyle {get;set;}
    internal bool HasUnsavedChanges {
        get {
            if(_draft==null)return false;
            foreach(var entry in _draft)
                if(!SameLayout(entry.Value,Saved[entry.Key]))return true;
            return false;
        }
    }
    internal bool Editing => _draft != null;
    internal Wa2HudPlacement(Wa2Prefs prefs) => _prefs = prefs;
    private static string Key(bool portrait,string group) => (portrait ? "portrait_" : "landscape_") + group;
    internal Vector2 Offset(Vector2 size,string group)
    {
        Vector2 fraction=(_draft??Saved)[(size.Y>size.X,group)].Offset;
        return fraction.IsFinite()?fraction.Clamp(-Vector2.One,Vector2.One)*size:Vector2.Zero;
    }
    internal void Begin()
    {
        _draft=new(Saved);
    }
    internal void Move(Vector2 size,string group,Vector2 offset) =>
        _draft[(size.Y>size.X,group)]=_draft[(size.Y>size.X,group)] with { Offset=(offset/size).Clamp(-Vector2.One,Vector2.One) };
    internal void Reset(Vector2 size)
    {
        foreach(string group in Groups) ResetElement(size,group);
    }
    private static bool SameLayout(Layout a,Layout b) =>
        a.Offset.IsEqualApprox(b.Offset) && a.Scale.IsEqualApprox(b.Scale) && a.ResetPreset==b.ResetPreset;
    private Layout DefaultLayout(bool portrait,string group) {
        string key=group switch {"scene" or "cast"=>"portrait_scene_y","dock"=>"portrait_dock_y",_=>"portrait_reader_y"};
        bool skipPreset=_draft[(portrait,group)].ResetPreset || (portrait && _prefs.GetConfig(key) is 1 or 2);
        return new Layout(Vector2.Zero,Vector2.One,skipPreset);
    }
    internal bool CanResetElement(Vector2 size,string group) {
        bool portrait=size.Y>size.X;
        return !SameLayout(_draft[(portrait,group)],DefaultLayout(portrait,group));
    }
    internal bool CanResetAll {
        get {
            foreach(var entry in _draft)
                if(!SameLayout(entry.Value,DefaultLayout(entry.Key.Portrait,entry.Key.Group)))return true;
            return false;
        }
    }
    internal void ResetElement(Vector2 size,string group) {
        bool portrait=size.Y>size.X;
        _draft[(portrait,group)]=DefaultLayout(portrait,group);
    }
    internal void ResetAll() {
        foreach(bool portrait in new[]{true,false})
            foreach(string group in Groups)
                _draft[(portrait,group)]=DefaultLayout(portrait,group);
    }
    internal void Apply()
    {
        if(!HasUnsavedChanges)return;
        foreach(bool portrait in new[]{false,true})
        {
            var dock=(portrait,"dock");
            if(!SameLayout(_draft[dock],Saved[dock]))_draft[dock]=_draft[dock] with {ProtectDock=true};
        }
        foreach(var pair in _draft) {
            string key=Key(pair.Key.Portrait,pair.Key.Group);
            _prefs.ConfigFile.SetValue(Section,key,pair.Value.Offset);
            _prefs.ConfigFile.SetValue(Section,key+"_scale",pair.Value.Scale);
            _prefs.ConfigFile.SetValue(Section,key+"_reset",pair.Value.ResetPreset);
            if(pair.Key.Group=="dock")_prefs.ConfigFile.SetValue(Section,key+"_safe",pair.Value.ProtectDock);
        }
        _prefs.Save();
        _saved=new(_draft);
    }
    internal void Finish(bool save)
    {
        if(save)Apply();
        Previewing=false;
        PreviewDockStyle=null;
        _draft=null;
    }
}
