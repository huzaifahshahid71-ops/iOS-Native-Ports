// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using System.Runtime.CompilerServices;

internal sealed partial class Wa2ScrollEdges : Node2D
{
    private static readonly ConditionalWeakTable<ScrollBar,Wa2ScrollEdges> ByRange=new();
    private static GradientTexture2D _verticalFade,_horizontalFade;
    private Control _surface;
    private ScrollBar _range;
    private bool _horizontal;
    private Tween _bounce;
    private CanvasItem[] _contents=Array.Empty<CanvasItem>();

    internal static void Attach(Control surface,ScrollBar range,bool horizontal=false)
    {
        if(surface==null || range==null || ByRange.TryGetValue(range,out _))return;
        var edges=new Wa2ScrollEdges {Name="ScrollEdgeEffects",ZIndex=4,
            _surface=surface,_range=range,_horizontal=horizontal};
        ByRange.Add(range,edges);
        // A Node2D is not laid out as a child of a ScrollContainer, so the
        // fades stay at the clip edges while its Control children scroll.
        surface.AddChild(edges);
    }

    public override void _Ready()
    {
        SetProcessInput(false);
        _range.ValueChanged+=OnValueChanged;
        _range.Changed+=ResetEdges;
        _range.VisibilityChanged+=ResetEdges;
        _surface.Resized+=ResetEdges;
        _surface.VisibilityChanged+=ResetEdges;
    }

    public override void _ExitTree()
    {
        StopBounce();
        if(IsInstanceValid(_range))
        {
            _range.ValueChanged-=OnValueChanged;
            _range.Changed-=ResetEdges;
            _range.VisibilityChanged-=ResetEdges;
            ByRange.Remove(_range);
        }
        if(IsInstanceValid(_surface))
        {
            _surface.Resized-=ResetEdges;
            _surface.VisibilityChanged-=ResetEdges;
        }
    }

    private void OnValueChanged(double value)=>ResetEdges();

    private void ResetEdges()
    {
        StopBounce();
        QueueRedraw();
    }

    internal static void AtBoundary(ScrollBar range,float speed)
    {
        if(ByRange.TryGetValue(range,out var edges) && IsInstanceValid(edges))
            edges.Bounce(speed);
    }

    internal static bool Interrupt(ScrollBar range)
    {
        if(range==null || !ByRange.TryGetValue(range,out var edges) || !IsInstanceValid(edges) || edges._bounce==null)
            return false;
        edges.StopBounce();
        return true;
    }

    private void Bounce(float speed)
    {
        if(!IsVisibleInTree() || Wa2EngineMain.Engine?.UiMgr?.MobileMotionEnabled==false)return;
        StopBounce();
        _contents=_surface.GetChildren().OfType<CanvasItem>().Where(child=>child!=this && child is not ScrollBar).ToArray();
        if(_contents.Length==0)return;
        float length=_horizontal?_surface.Size.X:_surface.Size.Y;
        float distance=-Mathf.Sign(speed)*Mathf.Min(Mathf.Clamp(Mathf.Abs(speed)*.008f,4,21),length*.08f);
        if(distance==0)return;
        SetProcessInput(true);
        _bounce=CreateTween();
        _bounce.TweenMethod(Callable.From<float>(MoveInk),0f,distance,.085)
            .SetTrans(Tween.TransitionType.Quad).SetEase(Tween.EaseType.Out);
        _bounce.TweenMethod(Callable.From<float>(MoveInk),distance,0f,.19)
            .SetTrans(Tween.TransitionType.Cubic).SetEase(Tween.EaseType.Out);
        _bounce.Finished+=StopBounce;
    }

    private void MoveInk(float amount)
    {
        var offset=_horizontal?new Vector2(amount,0):new Vector2(0,amount);
        foreach(var child in _contents)
            if(IsInstanceValid(child) && child.IsInsideTree())
                SetVisualOffset(child,child.GetParent()==_surface?offset:Vector2.Zero);
        // The legacy license reader owns its scrollbar inside the text view.
        // Leave that indicator in place when the enclosing clip moves the text.
        if(IsInstanceValid(_range) && _range.GetParent() is CanvasItem parent && Array.IndexOf(_contents,parent)>=0)
            SetVisualOffset(_range,-offset);
    }

    private static void SetVisualOffset(CanvasItem item,Vector2 offset)
    {
        var transform=item.GetTransform();
        transform.Origin+=offset;
        RenderingServer.CanvasItemSetTransform(item.GetCanvasItem(),transform);
    }

    private void StopBounce()
    {
        if(_bounce==null)return;
        _bounce.Kill();
        _bounce=null;
        MoveInk(0);
        _contents=Array.Empty<CanvasItem>();
        SetProcessInput(false);
    }

    public override void _Input(InputEvent input)
    {
        // The list takes over presses inside its clip so that the same
        // gesture can reverse a bounce without activating a moving row.
        switch(input)
        {
            case InputEventScreenTouch {Pressed:true} finger:
                if(!_surface.GetGlobalRect().HasPoint(finger.Position))StopBounce();
                return;
            case InputEventMouseButton {Pressed:true,ButtonIndex:MouseButton.Left} mouse:
                if(!_surface.GetGlobalRect().HasPoint(mouse.Position))StopBounce();
                return;
        }
        if(Wa2ScrollMomentum.Interrupts(input))StopBounce();
    }

    public override void _Notification(int what)
    {
        if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused)StopBounce();
    }

    private static GradientTexture2D MakeFade(bool horizontal)
    {
        var ink=new Color(.015f,.034f,.047f,.42f);
        var gradient=new Gradient {Colors=[ink,new Color(ink,0)],Offsets=[0,1]};
        return new GradientTexture2D {Gradient=gradient,FillTo=horizontal?Vector2.Right:Vector2.Down,
            Width=horizontal?32:1,Height=horizontal?1:32};
    }

    public override void _Draw()
    {
        double max=_range.MaxValue-_range.Page;
        double start=_range.Value-_range.MinValue,end=max-_range.Value;
        if(max<=_range.MinValue || _surface.Size.X<=0 || _surface.Size.Y<=0)return;

        var usable=_surface.Size;
        if(_range.IsVisibleInTree() && _range.GetParent() is Control owner &&
            (owner==_surface || owner.GetParent()==_surface))
        {
            float leading=_horizontal?_range.Position.Y:_range.Position.X;
            if(leading>0)
            {
                if(_horizontal)usable.Y=Math.Min(usable.Y,leading);
                else usable.X=Math.Min(usable.X,leading);
            }
        }
        float width=_horizontal?usable.X:usable.Y;
        float thickness=Math.Clamp(width*.08f,0,16);
        var size=_horizontal?new Vector2(thickness,usable.Y):new Vector2(usable.X,thickness);
        var texture=_horizontal?(_horizontalFade??=MakeFade(true)):(_verticalFade??=MakeFade(false));
        if(start>.5)DrawTextureRect(texture,new Rect2(Vector2.Zero,size),false,new Color(1,1,1,(float)Math.Min(1,start/12)));
        if(end<=.5)return;
        var origin=_horizontal?new Vector2(usable.X,0):new Vector2(0,usable.Y);
        var flip=_horizontal?new Vector2(-1,1):new Vector2(1,-1);
        DrawSetTransform(origin,0,flip);
        DrawTextureRect(texture,new Rect2(Vector2.Zero,size),false,new Color(1,1,1,(float)Math.Min(1,end/12)));
    }
}
