// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text.Json;
using Godot;

internal static class Wa2Haptics
{
    internal const string ControlPreference = "control_haptics";
    internal const int HoldDelayMs = 320;
    internal const double HoldDelaySeconds = HoldDelayMs / 1000.0;
    internal const float HoldSlop = 8f;
    private const ulong AdjustmentIntervalMs = 75;
    internal readonly record struct Pulse(float Strength, float Sharpness, float Duration = 0,
        float Time = 0, float Attack = 0, float Release = 0);

    private static readonly Pulse[] Held = [new(.40f, .56f, .018f, Release: .005f)];
    private static readonly Pulse[] Detent = [new(.28f, .62f, .012f, Release: .003f)];
    private static ulong _nextControlCue;
    private static ulong _storyCueUntil;

    [DllImport("__Internal")]
    private static extern void wa2_phone_haptic([In] byte[] pattern,int length,[MarshalAs(UnmanagedType.LPUTF8Str)] string controller,int controllerOnly);

    internal static void Hold() => PlayControl("hold",Held);
    internal static void Adjust() => PlayControl("adjust",Detent);
    internal static bool HasHeldSince(ulong started) => Time.GetTicksMsec()-started>=HoldDelayMs;

    private static void PlayControl(string cue,Pulse[] pulses)
    {
        var prefs=Wa2EngineMain.Engine?.Prefs;
        if(prefs==null || prefs.GetConfig(ControlPreference)!=1 ||
           Wa2ControllerSettings.ActiveDevice.HasValue && !Wa2ControllerSettings.StoryVibration)return;
        ulong now=Time.GetTicksMsec();
        // Keep a fast-moving slider perceptible without making the motor
        // run continuously or interrupting an authored vibration.
        if(now<_nextControlCue || now<_storyCueUntil)return;
        _nextControlCue=now+AdjustmentIntervalMs;
        string controller=Wa2ControllerSettings.ActiveDevice is int device
            ? Input.GetJoyName(device):null;
        Play(pulses,controller,controllerOnly:false);
#if DEBUG
        if(Wa2UiInspection.Enabled)GD.Print($"Control haptic {cue}");
#endif
    }

    internal static bool PlayStory(Pulse[] pulses)
    {
        int? device=Wa2ControllerSettings.ConnectedDevice;
        if(device.HasValue && !Wa2ControllerSettings.StoryVibration)return false;
        _storyCueUntil=Time.GetTicksMsec()+(ulong)Math.Ceiling(pulses.Max(pulse=>pulse.Time+AndroidDuration(pulse))*1000);
        Play(pulses,device is int id?Input.GetJoyName(id):null,controllerOnly:device.HasValue);
#if DEBUG
        if(Wa2UiInspection.Enabled)GD.Print(device.HasValue?"Story haptic route controller":"Story haptic route phone");
#endif
        return true;
    }

    private static void Play(Pulse[] pulses,string controller,bool controllerOnly)
    {
        if(OS.GetName()=="Android" && Engine.HasSingleton("Wa2Android"))
            PlayAndroid(pulses,Engine.GetSingleton("Wa2Android"),controller,controllerOnly);
        if(OS.GetName()!="iOS")return;
        byte[] pattern=Encode(pulses);
        wa2_phone_haptic(pattern,pattern.Length,controller,controllerOnly?1:0);
    }

    private static float AndroidDuration(Pulse pulse) => pulse.Duration > 0 ? pulse.Duration : .025f;

    private static void PlayAndroid(Pulse[] pulses,GodotObject android,string controller,bool controllerOnly)
    {
        // Sample the authored envelope once. Android accepts it as a single waveform,
        // so a second pulse can overlap the first without replacing it.
        const int stepMillis = 5;
        int endMillis = (int)Math.Ceiling(pulses.Max(pulse => pulse.Time + AndroidDuration(pulse)) * 1000);
        var timings = new List<int>();
        var amplitudes = new List<int>();
        for (int elapsed = 0; elapsed < endMillis; elapsed += stepMillis)
        {
            float time = (elapsed + stepMillis * .5f) / 1000f;
            float strength = 0;
            foreach (var pulse in pulses)
            {
                float since = time - pulse.Time;
                float remaining = AndroidDuration(pulse) - since;
                if (since < 0 || remaining <= 0) continue;
                float attack = pulse.Attack > 0 ? Math.Min(1, since / pulse.Attack) : 1;
                float release = pulse.Release > 0 ? Math.Min(1, remaining / pulse.Release) : 1;
                strength = Math.Max(strength, pulse.Strength * Math.Min(attack, release));
            }
            int amplitude = Mathf.RoundToInt(Mathf.Clamp(strength, 0, 1) * 255);
            int duration = Math.Min(stepMillis, endMillis - elapsed);
            if (amplitudes.Count > 0 && amplitudes[^1] == amplitude) timings[^1] += duration;
            else { timings.Add(duration); amplitudes.Add(amplitude); }
        }
        android.Call("playStoryHaptic",timings.ToArray(),amplitudes.ToArray(),controller??"",controllerOnly);
    }
    internal static byte[] Encode(Pulse[] pulses)
    {
        using var buffer=new MemoryStream();
        using(var writer=new Utf8JsonWriter(buffer))
        {
            writer.WriteStartObject();
            writer.WriteNumber("Version",1);
            writer.WriteStartArray("Pattern");
            foreach(var pulse in pulses)
            {
                writer.WriteStartObject();
                writer.WriteStartObject("Event");
                writer.WriteString("EventType",pulse.Duration>0?"HapticContinuous":"HapticTransient");
                writer.WriteNumber("Time",pulse.Time);
                if(pulse.Duration>0)writer.WriteNumber("EventDuration",pulse.Duration);
                writer.WriteStartArray("EventParameters");
                Parameter(writer,"HapticIntensity",pulse.Strength);
                Parameter(writer,"HapticSharpness",pulse.Sharpness);
                if(pulse.Attack>0)Parameter(writer,"AttackTime",pulse.Attack);
                if(pulse.Release>0)Parameter(writer,"ReleaseTime",pulse.Release);
                writer.WriteEndArray();
                writer.WriteEndObject();
                writer.WriteEndObject();
            }
            writer.WriteEndArray();
            writer.WriteEndObject();
        }
        return buffer.ToArray();
    }

    private static void Parameter(Utf8JsonWriter writer,string id,float value)
    {
        writer.WriteStartObject();
        writer.WriteString("ParameterID",id);
        writer.WriteNumber("ParameterValue",value);
        writer.WriteEndObject();
    }
}
