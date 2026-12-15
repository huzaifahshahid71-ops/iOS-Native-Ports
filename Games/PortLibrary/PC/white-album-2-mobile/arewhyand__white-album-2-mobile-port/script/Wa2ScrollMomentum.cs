// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Runtime.CompilerServices;

// Shared by touch lists and the scripted reader, which owns its own gestures.
internal sealed class Wa2ScrollMomentum
{
    private const double DragTimeout=.095, MinimumSpeed=65, MaximumSpeed=3000, Friction=7;
    private ulong _sampleTime,_frameTime;
    private double _speed,_position,_lastValue,_minimum,_maximum;
    private ScrollBar _range;
    private static readonly ConditionalWeakTable<ScrollBar,Wa2ScrollMomentum> ActiveGlides=new();
    internal bool Gliding {get;private set;}

    internal void Begin()
    {
        Stop();
        _sampleTime=Time.GetTicksUsec();
    }

    internal void Sample(float distance)
    {
        ulong now=Time.GetTicksUsec();
        double elapsed=(now-_sampleTime)/1_000_000.0;
        double sample=Math.Clamp(distance/Math.Max(elapsed,1.0/120),-MaximumSpeed,MaximumSpeed);
        _speed=elapsed>=DragTimeout || sample*_speed<=0?sample:_speed+(sample-_speed)*.55;
        _sampleTime=now;
    }

    internal bool Release(ScrollBar bar)
    {
        _frameTime=Time.GetTicksUsec();
        if((_frameTime-_sampleTime)/1_000_000.0>=DragTimeout ||
            Math.Abs(_speed)<MinimumSpeed || !GodotObject.IsInstanceValid(bar))return false;
        _minimum=bar.MinValue;
        _maximum=Math.Max(_minimum,bar.MaxValue-bar.Page);
        _position=_lastValue=bar.Value;
        if(_maximum<=_minimum)return false;
        Interrupt(bar);
        _range=bar;
        ActiveGlides.Add(bar,this);
        return Gliding=true;
    }

    // A new page, resize or programmatic jump takes ownership immediately.
    internal bool Owns(ScrollBar bar)=>Gliding && bar.Value==_lastValue &&
        bar.MinValue==_minimum && bar.MaxValue-bar.Page==_maximum;

    internal bool Advance(ScrollBar bar)
    {
        ulong now=Time.GetTicksUsec();
        double elapsed=(now-_frameTime)/1_000_000.0;
        _frameTime=now;
        if(elapsed>.25)return false;
        double retain=Math.Exp(-Friction*elapsed);
        double next=_position+_speed*(1-retain)/Friction;
        _position=Math.Clamp(next,_minimum,_maximum);
        _speed*=retain;
        bar.Value=_position;
        _lastValue=bar.Value;
        if(next<=_minimum || next>=_maximum)Wa2ScrollEdges.AtBoundary(bar,(float)_speed);
        return CanAdvance();
    }

    private bool CanAdvance()=>Math.Abs(_speed)>=MinimumSpeed &&
        (_speed>0?_position<_maximum:_position>_minimum);

    internal void Stop()
    {
        if(_range!=null)ActiveGlides.Remove(_range);
        _range=null;
        Gliding=false;
        _speed=0;
    }

    // The list and its scrollbar can start a glide on the same range.
    internal static bool Interrupt(ScrollBar bar)
    {
        if(bar==null || !ActiveGlides.TryGetValue(bar,out var glide))return false;
        glide.Stop();
        return true;
    }

    internal static bool Interrupts(InputEvent input)=>input is
        InputEventJoypadButton {Pressed:true} or InputEventJoypadMotion {AxisValue:> .45f or < -.45f} or
        InputEventKey {Pressed:true} or InputEventPanGesture or InputEventMouseButton {Pressed:true,Device:not -1};
}
