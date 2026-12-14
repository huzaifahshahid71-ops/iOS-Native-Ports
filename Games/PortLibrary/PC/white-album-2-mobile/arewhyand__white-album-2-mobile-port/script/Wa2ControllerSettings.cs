// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using Godot;

internal enum Wa2ControllerAction { Confirm, Back, Dock, Pause, Title, Skip }
internal enum Wa2ControllerFamily { Automatic, PlayStation, Xbox, Switch, Generic }

internal static class Wa2ControllerSettings
{
    // Analog triggers use reserved profile values outside Godot's button range.
    internal const JoyButton LeftTrigger=(JoyButton)100,RightTrigger=(JoyButton)101;
    private static readonly JoyButton[] Defaults=[JoyButton.A,JoyButton.B,JoyButton.Y,JoyButton.Start,JoyButton.X,RightTrigger];
    internal static readonly JoyButton[] Buttons=[JoyButton.A,JoyButton.B,JoyButton.X,JoyButton.Y,
        JoyButton.LeftShoulder,JoyButton.RightShoulder,LeftTrigger,RightTrigger,JoyButton.Start,JoyButton.Back,JoyButton.LeftStick,JoyButton.RightStick];
    internal static readonly string[] Actions=["Confirm / advance","Back / exit","Focus reading dock","Pause menu","Return to title","Skip"];
    internal static readonly string[] Families=["Automatic","Icons 1","Icons 2","Icons 3","Icons 4"];
    private static JoyButton[] _buttons=(JoyButton[])Defaults.Clone();
    private static JoyButton[] _optionsButtons;
    private static Wa2ControllerFamily _family;
    private static bool _storyVibration=true;
    private static string _loadedPath;
    internal const JoyButton Unassigned=(JoyButton)(-1);
    private static int? _activeDevice,_preferredDevice;
    internal static int? ConnectedDevice=>_activeDevice??_preferredDevice;
    internal static bool ControllerPresent=>_activeDevice.HasValue;
    internal static bool KeepControllerFooterForTouch {get;set;}
    internal static bool ControllerFooter=>ControllerPresent || KeepControllerFooterForTouch;
    internal static bool ControllerDetected { get; private set; }
    internal static bool Essential(Wa2ControllerAction action) =>
        action is Wa2ControllerAction.Confirm or Wa2ControllerAction.Back or Wa2ControllerAction.Pause;
    internal static Wa2ControllerFamily DetectedFamily {get;private set;}=Wa2ControllerFamily.Generic;
    internal static int? ActiveDevice
    {
        get=>_activeDevice;
        set
        {
            _activeDevice=value;
            // Touch ends gamepad navigation but keeps the detected controller.
            if(value is int device && _preferredDevice!=device)
                SetPreferredController(device,Input.GetJoyName);
        }
    }

    internal static void RefreshConnectedControllers()=>
        RefreshConnectedControllers(Input.GetConnectedJoypads(),Input.GetJoyName);

    internal static void RefreshConnectedControllers(IEnumerable<int> connected,Func<int,string> getName)
    {
        int? preferred=null;
        foreach(int device in connected)
        {
            preferred??=device;
            if(device!=_preferredDevice)continue;
            preferred=device;
            break;
        }
        ControllerDetected=preferred.HasValue;
        SetPreferredController(preferred,getName);
    }

    private static void SetPreferredController(int? device,Func<int,string> getName)
    {
        _preferredDevice=device;
        string name=device is int id?getName(id):"";
#if DEBUG
        if(_previewHostFamily is { } hostFamily && device is int forwardedDevice &&
            Input.GetJoyGuid(forwardedDevice)==PreviewGamepadGuid)
        {
            DetectedFamily=hostFamily;
            return;
        }
#endif
        DetectedFamily=DetectFamily(name);
    }

#if DEBUG
    // Godot derives this Android GUID from the leading bytes of "Microsoft X-Box 360 Pad"
    // before the controller database renames the device to "Xbox Controller".
    private const string PreviewGamepadGuid="4d6963726f736f667420582d426f7820";
    private static Wa2ControllerFamily? _previewHostFamily;
    private static ulong _nextPreviewFamilyCheck;

    // The local scrcpy preview gives all forwarded pads the same Xbox name.
    // Only a fresh hint from that launcher can override the alias in Android debug builds.
    internal static void RefreshPreviewControllerFamily()
    {
        ulong now=Time.GetTicksMsec();
        if(now<_nextPreviewFamilyCheck)return;
        _nextPreviewFamilyCheck=now+1000;
        string path=ProjectSettings.GlobalizePath("user://wa2-preview-controller-family");
        Wa2ControllerFamily? family=null;
        try
        {
            if(File.Exists(path) && DateTime.UtcNow-File.GetLastWriteTimeUtc(path)<TimeSpan.FromSeconds(25))
                family=File.ReadAllText(path).Trim() switch {
                    "playstation"=>Wa2ControllerFamily.PlayStation,
                    "xbox"=>Wa2ControllerFamily.Xbox,
                    "switch"=>Wa2ControllerFamily.Switch,
                    _=>null};
        }
        catch(IOException){}
        catch(UnauthorizedAccessException){}
        if(_previewHostFamily==family)return;
        _previewHostFamily=family;
        SetPreferredController(_preferredDevice,Input.GetJoyName);
    }
#endif

    private static string PathName=>Path.Combine(Wa2UiInspection.Enabled?Wa2UiInspection.Root:ProjectSettings.GlobalizePath("user://"),
        Wa2FactoryReset.ControllerSettingsFile);
    private static void Load()
    {
        string path=PathName;
        if(_loadedPath==path)return;
        _loadedPath=path;
        _optionsButtons=null;
        _family=Wa2ControllerFamily.Automatic;
        _storyVibration=true;
        _buttons=(JoyButton[])Defaults.Clone();
        using var file=new ConfigFile();
        if(file.Load(path)!=Error.Ok)return;
        _storyVibration=file.GetValue("Controller","story_vibration",true).AsBool();
        int family=file.GetValue("Controller","icons",0).AsInt32();
        if(family>=0 && family<Families.Length)_family=(Wa2ControllerFamily)family;
        var values=Enum.GetValues<Wa2ControllerAction>().Select(action=>
            (JoyButton)file.GetValue("Buttons",action.ToString(),(int)Defaults[(int)action]).AsInt32()).ToArray();
        if(Valid(values))_buttons=values;
    }

    internal static Wa2ControllerFamily ChosenFamily {get{Load();return _family;}}
    internal static bool StoryVibration {get{Load();return _storyVibration;}}
    internal static JoyButton Button(Wa2ControllerAction action){Load();return _buttons[(int)action];}
    internal static JoyButton OptionsButton(Wa2ControllerAction action)
    {
        Load();
        // Shoulders always change the top Options page. Any action assigned
        // to one still has an available shortcut within these four pages.
        if(_optionsButtons!=null)return _optionsButtons[(int)action];
        var local=(JoyButton[])_buttons.Clone();
        for(int i=0;i<local.Length;i++)
        {
            if(local[i] is not (JoyButton.LeftShoulder or JoyButton.RightShoulder) &&
                !(i==(int)Wa2ControllerAction.Dock && local[i]==Unassigned))continue;
            var preferred=Defaults[i];
            local[i]=local.Contains(preferred)?Buttons.First(candidate=>
                candidate is not (JoyButton.LeftShoulder or JoyButton.RightShoulder) && !local.Contains(candidate)):preferred;
        }
        _optionsButtons=local;
        return local[(int)action];
    }
    internal static Wa2ControllerFamily Family => ChosenFamily==Wa2ControllerFamily.Automatic?DetectedFamily:ChosenFamily;

    internal static Wa2ControllerFamily DetectFamily(string name)
    {
        name=name.ToLowerInvariant();
        if(name.Contains("dualsense") || name.Contains("dualshock") || name.Contains("playstation") ||
            name.Contains("sony") || name.Contains("ps4 controller") || name.Contains("ps5 controller"))
            return Wa2ControllerFamily.PlayStation;
        if(name.Contains("nintendo") || name.Contains("switch") || name.Contains("joy-con"))return Wa2ControllerFamily.Switch;
        if(name.Contains("xbox") || name.Contains("x-box") || name.Contains("xinput"))return Wa2ControllerFamily.Xbox;
        return Wa2ControllerFamily.Generic;
    }

    internal static string Glyph(Wa2ControllerFamily family,JoyButton button)
    {
        if(button==Unassigned)return "";
        if((int)button>=0 && (int)button<=3)
            return family switch {
                Wa2ControllerFamily.PlayStation=>new[]{"×","○","□","△"}[(int)button],
                Wa2ControllerFamily.Xbox=>"ABXY"[(int)button].ToString(),
                Wa2ControllerFamily.Switch=>"BAYX"[(int)button].ToString(),
                _=>new[]{"face-down","face-right","face-left","face-up"}[(int)button]};
        return button switch {
            JoyButton.LeftShoulder=>family==Wa2ControllerFamily.Xbox?"LB":family==Wa2ControllerFamily.Switch?"L":"L1",
            JoyButton.RightShoulder=>family==Wa2ControllerFamily.Xbox?"RB":family==Wa2ControllerFamily.Switch?"R":"R1",
            LeftTrigger=>family==Wa2ControllerFamily.Xbox?"LT":family==Wa2ControllerFamily.Switch?"ZL":"L2",
            RightTrigger=>family==Wa2ControllerFamily.Xbox?"RT":family==Wa2ControllerFamily.Switch?"ZR":"R2",
            JoyButton.LeftStick=>family==Wa2ControllerFamily.PlayStation?"L3":"LS",
            JoyButton.RightStick=>family==Wa2ControllerFamily.PlayStation?"R3":"RS",
            JoyButton.Start=>family==Wa2ControllerFamily.Switch?"+":"≡",
            JoyButton.Back=>family==Wa2ControllerFamily.Switch?"−":"▱",_=>"?"};
    }

    internal static string ButtonName(Wa2ControllerFamily family,JoyButton button) => (family,button) switch {
        (_,Unassigned)=>"Unassigned",
        (_,JoyButton.Start)=>family==Wa2ControllerFamily.PlayStation?"Options":family==Wa2ControllerFamily.Switch?"Plus":"Menu",
        (_,JoyButton.Back)=>family==Wa2ControllerFamily.Xbox?"View":family==Wa2ControllerFamily.Switch?"Minus":"Select",
        (Wa2ControllerFamily.PlayStation,JoyButton.A)=>"Cross",
        (Wa2ControllerFamily.PlayStation,JoyButton.B)=>"Circle",
        (Wa2ControllerFamily.PlayStation,JoyButton.X)=>"Square",
        (Wa2ControllerFamily.PlayStation,JoyButton.Y)=>"Triangle",
        (Wa2ControllerFamily.Generic,JoyButton.A)=>"Bottom face",
        (Wa2ControllerFamily.Generic,JoyButton.B)=>"Right face",
        (Wa2ControllerFamily.Generic,JoyButton.X)=>"Left face",
        (Wa2ControllerFamily.Generic,JoyButton.Y)=>"Top face",
        (Wa2ControllerFamily.Generic,JoyButton.LeftShoulder)=>"Left shoulder",
        (Wa2ControllerFamily.Generic,JoyButton.RightShoulder)=>"Right shoulder",
        (Wa2ControllerFamily.Generic,LeftTrigger)=>"Left trigger",
        (Wa2ControllerFamily.Generic,RightTrigger)=>"Right trigger",
        (Wa2ControllerFamily.Generic,JoyButton.LeftStick)=>"Left stick click",
        (Wa2ControllerFamily.Generic,JoyButton.RightStick)=>"Right stick click",
        _=>Glyph(family,button)};

    internal static void SetFamily(Wa2ControllerFamily family)
    {
        Load();
        Save(family,_buttons,_storyVibration);
    }

    internal static void SetStoryVibration(bool enabled)
    {
        Load();
        Save(_family,_buttons,enabled);
    }

    private static bool Valid(JoyButton[] values)
    {
        var assigned=values.Where(button=>button!=Unassigned).ToArray();
        return assigned.All(Buttons.Contains) && assigned.Distinct().Count()==assigned.Length &&
            Enum.GetValues<Wa2ControllerAction>().All(action=>!Essential(action) || values[(int)action]!=Unassigned);
    }

    internal static void Bind(Wa2ControllerAction action,JoyButton button)=>TryBind(action,button,out _);

    internal static bool TryBind(Wa2ControllerAction action,JoyButton button,out Wa2ControllerAction? changed)
    {
        Load();
        changed=null;
        if(button!=Unassigned && !Buttons.Contains(button))return false;
        int target=(int)action;
        if(_buttons[target]==button)return true;
        var next=(JoyButton[])_buttons.Clone();
        int previous=button==Unassigned?-1:Array.IndexOf(next,button);
        if(previous>=0)next[previous]=next[target];
        next[target]=button;
        if(!Valid(next))return false;
        Save(_family,next,_storyVibration);
        if(previous>=0)changed=(Wa2ControllerAction)previous;
        return true;
    }

    internal static void Reset()=>Save(Wa2ControllerFamily.Automatic,(JoyButton[])Defaults.Clone(),true);
    internal static void Forget()=>_loadedPath=null;

    private static void Save(Wa2ControllerFamily family,JoyButton[] buttons,bool storyVibration)
    {
        string path=PathName;
        using var file=new ConfigFile();
        file.SetValue("Controller","icons",(int)family);
        file.SetValue("Controller","story_vibration",storyVibration);
        foreach(var action in Enum.GetValues<Wa2ControllerAction>())file.SetValue("Buttons",action.ToString(),(int)buttons[(int)action]);
        var result=file.Save(path+".pending");
        if(result!=Error.Ok)throw new IOException("Unable to save controller settings.");
        try {File.Move(path+".pending",path,overwrite:true);}
        catch(UnauthorizedAccessException error){throw new IOException("Unable to save controller settings.",error);}
        _loadedPath=path;_family=family;_buttons=buttons;_storyVibration=storyVibration;_optionsButtons=null;
    }
}
