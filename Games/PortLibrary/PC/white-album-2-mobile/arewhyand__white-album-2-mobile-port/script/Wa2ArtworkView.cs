// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

public partial class Wa2ArtworkView : TextureRect
{
    internal enum BackdropStyle { Plain, Soft, Winter }

    public Vector2 MobileViewport {get;private set;}
    public float Zoom {get;private set;}=1;
    private readonly Dictionary<int,Vector2> _touches=new();
    private Vector2 _pan,_press;
    private bool _gesture;
    private bool _mousePressed;
    private ulong _lastTouch;
    private ColorRect _backing;
    private TextureRect _surround;
    private BackdropStyle _backdropStyle;
    private Texture2D _winterArt;
    public override void _Ready()
    {
        VisibilityChanged+=()=>{if(!IsVisibleInTree())ResetPointerOwnership();};
    }
    public override void _Notification(int what)
    {
        if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused)
            ResetPointerOwnership();
    }
    internal void ResetPointerOwnership()
    {
        _touches.Clear();_gesture=false;_mousePressed=false;
    }
    public void ConfigureMobile(Vector2 viewport)
    {
        if(MobileViewport==viewport)return;
        var texture=Texture;
        float oldFit=IsVisibleInTree() && MobileViewport.X>0 && texture!=null ? Fit(texture,MobileViewport) : 0;
        MobileViewport=viewport;ExpandMode=ExpandModeEnum.IgnoreSize;StretchMode=StretchModeEnum.KeepAspectCentered;
        SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);Size=viewport;
        if(_backing==null)
        {
            _backing=new ColorRect {Color=Colors.Black,MouseFilter=MouseFilterEnum.Ignore,ShowBehindParent=true};
            AddChild(_backing);
        }
        if(oldFit<=0){ResetMobileZoom();return;}
        // Keep the same image-space center when the viewport changes. Clamp
        // only the axes where the new card no longer has room to pan.
        _pan*=Fit(texture,viewport)/oldFit;
        ResetPointerOwnership();
        ApplyPan();
    }
    protected void ResetMobileZoom()
    {
        bool changed=Zoom>1;
        Zoom=1;_pan=Vector2.Zero;ResetPointerOwnership();
        if(MobileViewport.X>0){Scale=Vector2.One;Position=Vector2.Zero;}
        UpdateBackdrop();
        if(changed)ZoomModeChanged?.Invoke();
    }
    internal void ToggleDetailZoom(Vector2 focus)
    {
        if(Texture==null || !IsVisibleInTree() || MobileViewport.X<=0)return;
        if(Zoom>1){ResetMobileZoom();return;}

        Zoom=2.25f;
        Vector2 fittedSize=Texture.GetSize()*Fit(Texture,MobileViewport);
        _pan=(Vector2.One/2-focus)*fittedSize*Zoom;
        ResetPointerOwnership();
        ApplyPan();
        ZoomModeChanged?.Invoke();
    }
    private void SetZoom(float zoom,Vector2 anchor)
    {
        bool wasZoomed=Zoom>1;
        float next=Mathf.Clamp(zoom,1,4);
        Vector2 local=(anchor-Position)/Zoom;
        _pan=anchor-local*next-(MobileViewport-MobileViewport*next)/2;
        Zoom=next;ApplyPan();
        if(wasZoomed!=(Zoom>1))ZoomModeChanged?.Invoke();
    }
    private static float Fit(Texture2D texture,Vector2 viewport)
    {
        var size=texture.GetSize();
        return Mathf.Min(viewport.X/size.X,viewport.Y/size.Y);
    }
    private void ApplyPan()
    {
        if(Texture==null)return;
        Vector2 image=Texture.GetSize();float fit=Fit(Texture,MobileViewport);
        Vector2 limit=(image*fit*Zoom-MobileViewport)/2;
        _pan=new Vector2(Mathf.Clamp(_pan.X,-Mathf.Max(0,limit.X),Mathf.Max(0,limit.X)),Mathf.Clamp(_pan.Y,-Mathf.Max(0,limit.Y),Mathf.Max(0,limit.Y)));
        Scale=Vector2.One*Zoom;Position=(MobileViewport-MobileViewport*Zoom)/2+_pan;
        UpdateBackdrop();
    }

    internal void SetMobileBackdrop(BackdropStyle style)
    {
        if(_backdropStyle==style)return;
        _backdropStyle=style;
        UpdateBackdrop();
    }

    private void UpdateBackdrop()
    {
        if(_backing==null)return;
        // Keep the surround fixed to the viewport while the artwork pans or
        // zooms. It inherits the artwork's opacity and never owns input.
        _backing.Position=-Position/Zoom;
        _backing.Scale=Vector2.One/Zoom;
        _backing.Size=MobileViewport;
        var field=Texture!=null && Texture.HasMeta("wa2_surround")
            ? Texture.GetMeta("wa2_surround").AsGodotObject() as Texture2D : null;
        // The color field already covers the viewport. Fading a second
        // black surface below it would keep the gallery darker mid-fade.
        _backing.SelfModulate=_backdropStyle==BackdropStyle.Plain || field==null ? Colors.White : Colors.Transparent;
        if(_backdropStyle==BackdropStyle.Plain || field==null)
        {
            if(_surround!=null){_surround.Hide();_surround.Texture=null;}
            return;
        }
        if(_surround==null)
        {
            _surround=new TextureRect {ExpandMode=ExpandModeEnum.IgnoreSize,MouseFilter=MouseFilterEnum.Ignore,
                TextureFilter=TextureFilterEnum.Linear,
                Material=new ShaderMaterial {Shader=GD.Load<Shader>("res://shader/phone_ambient.gdshader")}};
            _backing.AddChild(_surround);
        }
        _surround.Size=MobileViewport;
        _surround.Texture=field;
        var material=(ShaderMaterial)_surround.Material;
        Vector2 art=Texture.GetSize()*Fit(Texture,MobileViewport)*Zoom;
        Vector2 origin=(MobileViewport-art)/2+_pan;
        material.SetShaderParameter("display_aspect",MobileViewport.X/MobileViewport.Y);
        material.SetShaderParameter("display_size",MobileViewport);
        material.SetShaderParameter("art_rect",new Vector4(origin.X,origin.Y,art.X,art.Y));
        bool winter=_backdropStyle==BackdropStyle.Winter;
        if(winter && _winterArt==null)_winterArt=Wa2PhoneTheme.Snowflake();
        material.SetShaderParameter("winter",winter && _winterArt!=null);
        if(winter && _winterArt!=null)material.SetShaderParameter("winter_texture",_winterArt);
        _surround.Show();
    }
    public Func<Vector2,bool> BypassTouch {get;set;}
    public Func<bool> InputAllowed {get;set;}
    public event Action DismissRequested;
    internal event Action ZoomModeChanged;
    public void ShowArtwork(Texture2D texture){Texture=texture;ResetMobileZoom();Show();}
    public void HideArtwork(){Hide();Texture=null;ResetMobileZoom();}
    protected virtual void AdvanceArtwork()=>DismissRequested?.Invoke();
    private bool CanHandleInput()
    {
        if(MobileViewport.X>0 && IsVisibleInTree() && (InputAllowed?.Invoke()??true))return true;
        // A modal or scene handoff can receive the release of a gesture which
        // began on this image. Never carry that finger into the next screen.
        ResetPointerOwnership();return false;
    }
    public override void _GuiInput(InputEvent input){if(CanHandleInput())HandleMobileInput(input);}
    public override void _Input(InputEvent input)
    {
        if(!CanHandleInput())return;
        if(input is InputEventScreenTouch release && !release.Pressed && !_touches.ContainsKey(release.Index))return;
        if(input is InputEventScreenTouch touch && touch.Pressed && _touches.Count==0 &&
            BypassTouch?.Invoke(touch.Position)==true)return;
        if(input is InputEventScreenTouch or InputEventScreenDrag or InputEventMagnifyGesture)HandleMobileInput(input,true);
    }
    protected void HandleMobileInput(InputEvent input,bool global=false)
    {
        if(input is InputEventScreenTouch touch)
        {
            _mousePressed=false;
            _lastTouch=Time.GetTicksMsec();Vector2 point=global ? touch.Position : GetGlobalTransform()*touch.Position;
            if(touch.Pressed)
            {
                if(_touches.Count==0){_press=point;_gesture=false;}
                _touches[touch.Index]=point;if(_touches.Count>1)_gesture=true;
            }
            else
            {
                bool tracked=_touches.Remove(touch.Index);
                if(touch.Canceled)_gesture=true;
                if(tracked && _touches.Count==0 && !_gesture && Zoom==1 && point.DistanceTo(_press)<8)AdvanceArtwork();
            }
            GetViewport().SetInputAsHandled();return;
        }
        if(input is InputEventScreenDrag drag && _touches.ContainsKey(drag.Index))
        {
            var before=_touches.Values.ToArray();Vector2 previous=_touches[drag.Index];
            Vector2 current=global ? drag.Position : GetGlobalTransform()*drag.Position;_touches[drag.Index]=current;
            if(_touches.Count>=2)
            {
                var after=_touches.Values.ToArray();float distance=before[0].DistanceTo(before[1]);
                if(distance>1)SetZoom(Zoom*after[0].DistanceTo(after[1])/distance,(after[0]+after[1])/2);
                _gesture=true;
            }
            else if(current.DistanceTo(_press)>8 || _gesture)
            {_gesture=true;if(Zoom>1){_pan+=current-previous;ApplyPan();}}
            GetViewport().SetInputAsHandled();return;
        }
        if(input is InputEventMagnifyGesture magnify){SetZoom(Zoom*magnify.Factor,global ? magnify.Position : GetGlobalTransform()*magnify.Position);GetViewport().SetInputAsHandled();return;}
        if(input is InputEventMouseButton mouse && Time.GetTicksMsec()>_lastTouch+500)
        {
            if(mouse.ButtonIndex==MouseButton.Left){
                Vector2 point=GetGlobalTransform()*mouse.Position;
                if(mouse.Pressed){_mousePressed=true;_press=point;_gesture=false;}
                else {bool tap=_mousePressed && !_gesture && Zoom==1 && point.DistanceTo(_press)<8;_mousePressed=false;if(tap)AdvanceArtwork();}
            }
            if(mouse.Pressed && mouse.ButtonIndex is MouseButton.WheelUp or MouseButton.WheelDown)
                SetZoom(Zoom*(mouse.ButtonIndex==MouseButton.WheelUp?1.2f:1/1.2f),GetGlobalTransform()*mouse.Position);
            AcceptEvent();
        }
        else if(input is InputEventMouseMotion motion && _mousePressed){
            Vector2 point=GetGlobalTransform()*motion.Position;
            if(point.DistanceTo(_press)>8)_gesture=true;
            if(_gesture && Zoom>1){_pan+=motion.Relative*Zoom;ApplyPan();}
            AcceptEvent();
        }
    }
}
