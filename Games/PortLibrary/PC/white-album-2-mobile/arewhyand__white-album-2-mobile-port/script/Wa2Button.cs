using Godot;
using System;
using System.Collections.Generic;
[GlobalClass]
public partial class Wa2Button : TextureButton
{
	[Export]
	public AudioStream HoverStream;
	[Export]
	public AudioStream ClickStream;
	private Wa2EngineMain _engine;
	private bool _phonePressHeld;
	private bool _phoneGestureCuePlayed;
	private bool _physicalMousePress;
	private Vector2 _phonePressPosition;
	private int _holdSoundRevision;
	internal event Action<bool> AuthoredHoverChanged;
	internal Action DescribeHover;
	internal bool ControllerPressHeld { get; set; }
	internal bool VisuallyPressed => ControllerPressHeld || IsPressed();
	internal bool HasAuthoredHoverFeedback => AuthoredHoverChanged!=null;
	internal bool AuthoredHover => _mouseHovering || _touchHovering || _controllerHovering;
	private static Wa2Button _pointerHover;
	private bool _mouseHovering,_controllerHovering,_usesTouchHover;
	private Texture2D _hoverArtwork;
	private Texture2D _touchPressedArtwork;
	private bool _touchHovering;
	// Keep Godot's emulated mouse hover from painting a touch tap as a hold.
	internal Texture2D HoverArtwork
	{
		get=>_usesTouchHover?_hoverArtwork:TextureHover;
		set
		{
			if(_usesTouchHover)_hoverArtwork=value;
			if(!_usesTouchHover || _mouseHovering)TextureHover=value;
		}
	}
	internal Texture2D ControllerHoverArtwork;
	internal Texture2D ActiveControllerHover { get; private set; }
	private Texture2D _previousFocusArtwork;

	internal bool BeginControllerHover()
	{
		if(_controllerHovering)return ActiveControllerHover!=null || HasAuthoredHoverFeedback;
		ClearPointerHover();
		SetHover(ref _controllerHovering,true);
		var artwork=ControllerHoverArtwork??HoverArtwork;
		if(!DifferentArtwork(artwork,TextureNormal))artwork=TextureFocused;
		if(!DifferentArtwork(artwork,TextureNormal))return AuthoredHoverChanged!=null;
		_previousFocusArtwork=TextureFocused;
		ActiveControllerHover=TextureFocused=artwork;
		return true;
	}

	internal void EndControllerHover()
	{
		SetHover(ref _controllerHovering,false);
		if(ActiveControllerHover!=null && TextureFocused==ActiveControllerHover)
			TextureFocused=_previousFocusArtwork;
		ActiveControllerHover=_previousFocusArtwork=null;
	}

	private static bool DifferentArtwork(Texture2D artwork,Texture2D original) =>
		artwork!=null && artwork!=original &&
		!(artwork is AtlasTexture a && original is AtlasTexture b && a.Atlas==b.Atlas && a.Region==b.Region && a.Margin==b.Margin);

	// Apple port: touch targets are enlarged on iOS/iPadOS/visionOS without
	// changing artwork. Registered buttons let a margin yield to neighbours.
	private static bool TouchTargets => Wa2PhoneUi.IsNativeMobile ||
		(Wa2UiInspection.Enabled && Wa2UiInspection.Plan()["mobile"].AsBool());
	private static readonly HashSet<Wa2Button> Registered = new();
	public override void _EnterTree()
	{
		if (TouchTargets) Registered.Add(this);
	}
	public override void _ExitTree()
	{
		if(_pointerHover==this)ClearPointerHover();
		Registered.Remove(this);
	}
	public override void _Ready()
	{
		_engine=Wa2EngineMain.Engine;
		if(TouchTargets)
		{
			_hoverArtwork=TextureHover;
			_usesTouchHover=true;
			TextureHover=null;
			Pressed+=OnClick;
			ButtonDown+=BeginMobileHold;
			ButtonUp+=EndMobileHold;
			GuiInput+=HandleHoverInput;
			MouseExited+=()=>{
				if(_pointerHover==this)ClearPointerHover();
				if(_phonePressHeld)CancelHeldPhonePress();
			};
		}
		else
		{
			ButtonDown+=OnClick;
			MouseEntered+=OnHover;
		}

	}
	private void SetHover(ref bool source,bool value)
	{
		if(source==value)return;
		bool previous=AuthoredHover;
		source=value;
		if(previous==AuthoredHover)return;
		AuthoredHoverChanged?.Invoke(AuthoredHover);
		if(AuthoredHover)DescribeHover?.Invoke();
	}
	internal static void ClearPointerHover()
	{
		var previous=_pointerHover;
		_pointerHover=null;
		if(!IsInstanceValid(previous))return;
		previous.TextureHover=null;
		previous.SetHover(ref previous._mouseHovering,false);
	}
	private void HandleHoverInput(InputEvent input)
	{
		if(input is InputEventMouseButton {ButtonIndex:MouseButton.Left,Pressed:true} press)
		{
			_physicalMousePress=press.Device!=-1;
			if(!_physicalMousePress)ClearPointerHover();
			return;
		}
		if(_phonePressHeld && input is InputEventMouseMotion {Device:-1} &&
		   GetGlobalMousePosition().DistanceTo(_phonePressPosition)>Wa2Haptics.HoldSlop)
		{
			CancelHeldPhonePress();
			return;
		}
		if(input is not InputEventMouseMotion {Device:not -1,ButtonMask:0} ||
		   _pointerHover==this || Disabled || !BelongsToActiveHoldSurface())return;
		ClearPointerHover();
		_pointerHover=this;
		TextureHover=ControllerHoverArtwork??HoverArtwork;
		SetHover(ref _mouseHovering,true);
		PlayHoverCue();
	}
	private async void BeginMobileHold()
	{
		if(_physicalMousePress)return;
		_phonePressHeld=true;
		_phonePressPosition=GetGlobalMousePosition();
		_phoneGestureCuePlayed=false;
		int revision=++_holdSoundRevision;
		if(Wa2ControllerSettings.ActiveDevice.HasValue || !BelongsToActiveHoldSurface())return;
		await ToSignal(GetTree().CreateTimer(Wa2Haptics.HoldDelaySeconds,ignoreTimeScale:true),SceneTreeTimer.SignalName.Timeout);
		if(GodotObject.IsInstanceValid(this) && !Wa2ControllerSettings.ActiveDevice.HasValue &&
		   revision==_holdSoundRevision && _phonePressHeld && !_phoneGestureCuePlayed &&
		   !Disabled && IsVisibleInTree() && BelongsToActiveHoldSurface() && _HasPoint(GetLocalMousePosition()) &&
		   GetGlobalMousePosition().DistanceTo(_phonePressPosition)<=Wa2Haptics.HoldSlop)
		{
			Wa2Haptics.Hold();
			_phoneGestureCuePlayed=PlayHoverCue();
			var artwork=ControllerHoverArtwork??HoverArtwork;
			if(!ToggleMode && DifferentArtwork(artwork,TextureNormal))
			{
				_touchPressedArtwork=TexturePressed;
				TexturePressed=artwork;
				_touchArtworkApplied=true;
			}
			SetHover(ref _touchHovering,true);
		}
	}

	private bool _touchArtworkApplied;
	private void EndMobileHold()
	{
		if(_touchArtworkApplied)
		{
			_touchArtworkApplied=false;
			TexturePressed=_touchPressedArtwork;
			_touchPressedArtwork=null;
		}
		SetHover(ref _touchHovering,false);
		_phonePressHeld=false;
		_physicalMousePress=false;
		int revision=++_holdSoundRevision;
		// ButtonUp can precede Pressed on release. Keep the cue state through
		// both signals so a held press still activates without a second sound.
		Callable.From(()=>{
			if(GodotObject.IsInstanceValid(this) && revision==_holdSoundRevision)
				_phoneGestureCuePlayed=false;
		}).CallDeferred();
	}

	private bool BelongsToActiveMenu() => _engine?.UiMgr.UiQueue.TryPeek(out var menu)==true &&
		menu!=_engine.AdvMain && menu.IsAncestorOf(this);

	private bool BelongsToActiveHoldSurface()
	{
		if(BelongsToActiveMenu())return true;
		var ui=_engine?.UiMgr;
		if(ui==null || !ui.UiQueue.TryPeek(out var menu))return false;
		// The dock, choice overlay and layout editor live alongside the menu
		// stack. They can own a press even though they are outside its top page.
		for(Node parent=GetParent();parent!=null && parent!=ui;parent=parent.GetParent())
		{
			if(parent is Wa2MobileDock or Wa2MobileChoices)
				return menu==_engine.AdvMain && !_engine.Prefs.Placement.Editing;
			if(parent is Wa2HudEditor)return menu is OptionsMenu or Wa2MobileExtrasMenu;
		}
		return false;
	}
	public override void _Notification(int what)
	{
		if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused ||
		   what==NotificationVisibilityChanged && !IsVisibleInTree())
		{
			if(_pointerHover==this)ClearPointerHover();
			CancelHeldPhonePress();
		}
	}
	internal void CancelHeldPhonePress()
	{
		if(!_phonePressHeld)return;
		if(Disabled){EndMobileHold();return;}
		// Cancel BaseButton's held press without changing its selected state.
		// A release delivered after foregrounding must not activate this button.
		Disabled=true;
		if(_phonePressHeld)EmitSignal(BaseButton.SignalName.ButtonUp);
		Disabled=false;
	}
	public override bool _HasPoint(Vector2 point)
	{
		var own = new Wa2FocusRect(0, 0, Size.X, Size.Y);
		bool inside = Wa2TouchInput.Contains(own, point.X, point.Y);
		if (inside || !TouchTargets) return inside;
		if (!Wa2TouchInput.Contains(Wa2TouchInput.Expanded(own), point.X, point.Y)) return false;
		Vector2 global = GetGlobalTransform() * point;
		return Wa2TouchInput.Hit(ToRect(GetGlobalRect()), global.X, global.Y, Neighbours());
	}
	private IEnumerable<Wa2FocusRect> Neighbours()
	{
		foreach (Wa2Button button in Registered)
		{
			if (button == this || !GodotObject.IsInstanceValid(button) || !button.IsVisibleInTree() ||
				button.MouseFilter == MouseFilterEnum.Ignore) continue;
			yield return ToRect(button.GetGlobalRect());
		}
	}
	private static Wa2FocusRect ToRect(Rect2 rect) => new(rect.Position.X, rect.Position.Y, rect.Size.X, rect.Size.Y);
	public void OnClick(){
		if(_engine==null)return;
		var stream=ClickStream??(Wa2ControllerSettings.ControllerPresent?Wa2Resource.GetSeStream(9212):null);
		if(stream==null)return;
		if(TouchTargets && !Wa2ControllerSettings.ActiveDevice.HasValue)
		{
			if(_phoneGestureCuePlayed)return;
			if(_phonePressHeld)_phoneGestureCuePlayed=true;
		}
		_engine.SoundMgr.PlayMenuCue(stream);
	}
	private void OnHover(){
		if(BelongsToActiveMenu())PlayHoverCue();
	}
	internal bool PlayHoverCue()
	{
		if(_engine==null || Disabled || !IsVisibleInTree())return false;
		var stream=HoverStream??Wa2Resource.GetSeStream(9211);
		if(stream==null)return false;
		_engine.SoundMgr.PlayMenuCue(stream);
		return true;
	}
}
