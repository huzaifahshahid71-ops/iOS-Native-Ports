// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Linq;

public partial class Wa2RemoteNavigation : Control
{
#if GODOT_TVOS
    // Exported by the patched tvOS engine; resolved through Wa2TvStorage's
    // __Internal resolver, which is installed before the launcher builds UI.
    [System.Runtime.InteropServices.DllImport("__Internal")] private static extern void wa2_set_menu_passthrough(int enabled);
#endif
    private Control _scope;
    private BaseButton _focused;
    // The Siri Remote is the only input on tvOS, so show focus from launch.
    private bool _remoteActive = Wa2TvStorage.IsEnabled;
    private bool? _menuPassthrough;
    private static Wa2RemotePauseMenu _pause;
    private double _searchCooldown;
    private Rect2? _ring;
    private Wa2PhoneUi _phone;
    private Wa2MobileDock _controllerDock;
    private (int Device,ulong Started)? _recoveryHold;
    private (int Device,JoyButton Button)? _recoveryChoice;

    private Wa2ControllerAssignment Assignment=>ActiveScope() as Wa2ControllerAssignment;
    private Wa2Button _lastDockButton;
    private BaseButton _heldConfirm;
    private Wa2Button _heldChoice;
    private Action _clearConfirmVisual;
    private CGViewer _heldGalleryArtwork;
    private (int Device,JoyButton Button)? _confirmInput;
    private Vector2I _stick;
    private (Control Scope,string Page,int Device,JoyButton? Button,Vector2I Direction)? _heldNavigation;
    private double _verticalHoldTime,_nextVerticalStep;
    private Control _lightScope;
    private BaseButton _visualTarget;
    private BaseButton _borrowedVisualFocus;
    private Wa2ControllerFocusLight _focusLight;
    private Wa2ControllerFocusLight _fadingLight;
    private Wa2ControllerFocusLight _rowLight,_fadingRowLight;
    private readonly HashSet<int> _touchContacts=new();
    private readonly Dictionary<Control,string> _titleFocus=new();
    private readonly Dictionary<BasePage,BaseButton> _extrasFocus=new();
    private Control _clearedTitle;
    private ulong _lastBacklogInput;
    private readonly HashSet<(int Device,JoyAxis Axis)> _heldTriggers=new();

    public override void _Ready()
    {
        MouseFilter = MouseFilterEnum.Ignore;
        SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        Input.JoyConnectionChanged+=OnJoyConnection;
        Wa2ControllerSettings.RefreshConnectedControllers();
    }
    public override void _ExitTree()
    {
        Input.JoyConnectionChanged-=OnJoyConnection;
        ResetTouchContacts();
        EndConfirm(false);
        ClearFocusLight();
    }
    internal void UsePhoneUi(Wa2PhoneUi phone)
    {
        _phone=phone;
        if(GodotObject.IsInstanceValid(_pause) && _pause.IsVisibleInTree())_pause.ConfigurePhone();
    }
    private Wa2PhoneUi Phone=>GodotObject.IsInstanceValid(_phone)?_phone:GetTree().Root.GetNodeOrNull<Wa2PhoneUi>("PhoneUi");

    private void OnJoyConnection(long device,bool connected)
    {
        if(!connected)_heldTriggers.RemoveWhere(trigger=>trigger.Device==device);
        if(!connected && _recoveryHold?.Device==device)_recoveryHold=null;
        if(!connected && _recoveryChoice?.Device==device)_recoveryChoice=null;
        if(!connected && Assignment is { } assignment && assignment.Device==device)assignment.Cancel();
        if(!connected && Wa2ControllerSettings.ActiveDevice==device)StopControllerInput();
        Wa2ControllerSettings.RefreshConnectedControllers();
    }

    public override void _Notification(int what)
    {
        if(what==NotificationApplicationFocusIn || what==NotificationApplicationResumed)
            Wa2ControllerSettings.RefreshConnectedControllers();
        if(what==NotificationApplicationFocusOut || what==NotificationApplicationPaused)
        {
            ResetTouchContacts();
            EndConfirm(false);
            _heldSetting=null;
            _heldNavigation=null;
            _recoveryHold=null;
            _recoveryChoice=null;
            _heldTriggers.Clear();
            Assignment?.Cancel();
            _stick=Vector2I.Zero;
            _historyStick=0;
            Phone?.ControllerHudEditor?.EndControllerAdjustment(cancel:true);
        }
    }

    public static void Ensure(Window root)
    {
        if (root.GetNodeOrNull("RemoteNavigationLayer") != null) return;
        var layer = new CanvasLayer { Name = "RemoteNavigationLayer", Layer = 100 };
        root.AddChild(layer);
        layer.AddChild(new Wa2RemoteNavigation { Name = "RemoteNavigation" });
    }

    private Control ActiveScope()
    {
        var game = Wa2EngineMain.Engine;
        if (game == null) return Phone?.ControllerSetupScope??GetTree().CurrentScene as Control;
        if (game.UiMgr.UiQueue.Count == 0) return null;
        var menu = game.UiMgr.UiQueue.Peek();
        if(menu is Wa2SpecialMenu { ControllerDocument:{ } document })return document;
        if(menu is Wa2MobileExtrasMenu { Assignment:{ } assignment })return assignment;
        if (menu is not UIConfirm && Phone?.ControllerHudEditor is { } editor) return editor;
        if (menu == game.AdvMain)
        {
            if(GodotObject.IsInstanceValid(_controllerDock) && _controllerDock.IsVisibleInTree())return _controllerDock;
            if(Phone?.SharedChoices is { } choices && choices.IsVisibleInTree())return choices;
            return game.AdvMain.SelectMessageContainer.IsVisibleInTree() ? game.AdvMain.SelectMessageContainer : null;
        }
        return menu;
    }

    private static bool Available(BaseButton button, Control scope)
    {
        if(scope==null)return false;
        var setting=button as Wa2SettingFocus;
        if (!GodotObject.IsInstanceValid(button) || button.IsQueuedForDeletion() || !button.IsVisibleInTree() || button.Disabled ||
            (setting==null && button.MouseFilter==MouseFilterEnum.Ignore) ||
            !scope.IsAncestorOf(button) || setting?.CanFocus()==false)return false;
        if(scope is Wa2MobileDock dock && button is Wa2Button dockButton &&
            dockButton!=dock.RecoveryButton && !dock.ControllerButtonInView(dockButton))return false;
        if(scope is CGModeMenu {UsesExtrasController:true,CGViewer.Visible:true} ||
            scope is VoiceMessageMenu {UsesExtrasController:true,VoiceTexture.Visible:true} voice && button!=voice.ControllerZoom)
            return false;
        for (Node node = button; node != null; node = node.GetParent())
        {
            if (node is CanvasItem item && item.Modulate.A < 0.1f) return false;
            if (node == scope) break;
        }
        return button.GetGlobalRect().Size.X > 0 && button.GetGlobalRect().Size.Y > 0;
    }

    private List<BaseButton> Buttons(Control scope)
    {
        if(scope==null || scope is Wa2ControllerAssignment or Wa2HudEditor { InPreview:true })return new();
        if(UseConfigurationNavigation(scope))return ConfigurationButtons(scope);
        if(Wa2ControllerSettings.ControllerPresent && IsMobileHistory(scope))return BacklogVoices(scope);
        if(Wa2ControllerSettings.ActiveDevice.HasValue && scope is BasePage {UsesExtrasController:true} extras)
        {
            if(extras.AnimationPlayer.IsPlaying())return new();
            IEnumerable<Wa2Button> content=extras switch {
                CGModeMenu {CGViewer.Visible:true}=>Array.Empty<Wa2Button>(),
                BasePage {MobileGallery:{ } gallery}=>gallery.VisibleTiles,
                CGModeMenu cg=>cg.CGSlots.GetChildren().OfType<Wa2Button>(),
                SceneReplayMenu replay=>replay.SceneSlots.GetChildren().OfType<Wa2Button>(),
                BgmModeMenu music=>music.NavigationTracks(0),
                VoiceMessageMenu {VoiceTexture.Visible:true} voice=>new[]{voice.ControllerZoom},
                VoiceMessageMenu voice=>voice.CharacterButtons,
                _=>Array.Empty<Wa2Button>()
            };
            return content.Where(button=>Available(button,scope)).Cast<BaseButton>().ToList();
        }
        if(scope is Wa2MobileDock dock)
        {
            var buttons=dock.ControllerButtons.Where(button=>Available(button,dock)).Cast<BaseButton>().ToList();
            if(buttons.Count==0 && Available(dock.RecoveryButton,dock))buttons.Add(dock.RecoveryButton);
            return buttons;
        }
        return scope.FindChildren("*", "BaseButton", true, false).OfType<BaseButton>().Where(button=>
            button is not Wa2SettingFocus && Available(button,scope) &&
            (!Wa2ControllerSettings.ActiveDevice.HasValue || !IsSettingsFooter(scope,button))).ToList();
    }

    private void Focus(BaseButton button,bool playHover=false)
    {
        bool changed=_focused!=button;
        if(changed)
        {
            ReleaseCurrentFocus();
            _heldSetting=null;
        }
        _focused = button;
        if(_scope is BasePage {UsesExtrasController:true} extras &&
            (extras is not VoiceMessageMenu voice || button!=voice.ControllerZoom))_extrasFocus[extras]=button;
        if(IsTitleScope(_scope))_titleFocus[_scope]=SettingKey(button);
        if(_scope is Wa2HudEditor editor)editor.LastControllerTool=button;
        if(_scope is BackLogMenu {UsesSharedMobileLayout:true} history)history.RevealControllerVoice(button);
        if(UseConfigurationNavigation(_scope))_settingsPositions[SettingsPage(_scope)]=SettingKey(button);
        if(button is Wa2SettingFocus group)group.Fit();
        if(_scope is Wa2MobileDock && button is Wa2Button dockButton)_lastDockButton=dockButton;
        button.FocusMode = FocusModeEnum.All;
        button.GrabFocus();
        if(_scope is TitleMenu title)title.CommitReturnedFocus();
        if(_scope is Wa2SpecialMenu catalog)catalog.CommitReturnedFocus();
        RevealControllerFocus(button);
        if(button is Wa2SettingFocus catalogGroup && _scope is Wa2SpecialMenu &&
            _resumeCatalogList==(_scope,_activeSettingsPage))
        {
            _resumeCatalogList=null;
            EnterSetting(catalogGroup);
        }
        if(changed && playHover)((button as Wa2SettingFocus)?.CurrentChoice()??button as Wa2Button)?.PlayHoverCue();
    }

    private static Wa2FocusRect ControllerBounds(Control button)
    {
        var r=button.GetGlobalRect();
        return new Wa2FocusRect(r.Position.X,r.Position.Y,r.Size.X,r.Size.Y);
    }

    private static ScrollContainer ControllerScroll(Control button)
    {
        for(Node node=button?.GetParent();node!=null;node=node.GetParent())
            if(node is ScrollContainer scroll)return scroll;
        return null;
    }

    private static void RevealControllerFocus(Control button)
    {
        if(!IsInstanceValid(button))return;
        for (Node node = button.GetParent(); node != null; node = node.GetParent())
        {
            if(node is not ScrollContainer scroll)continue;
            scroll.EnsureControlVisible(button);
            if(button is Wa2SettingFocus { ScrollAnchor:{ } heading } &&
                button.GetGlobalRect().End.Y-heading.GetGlobalRect().Position.Y<=scroll.GetGlobalRect().Size.Y &&
                heading.GetGlobalRect().Position.Y<scroll.GetGlobalRect().Position.Y)
                scroll.EnsureControlVisible(heading);
            break;
        }
    }

    public override void _Process(double delta)
    {
        if(GodotObject.IsInstanceValid(_controllerDock) && (!_controllerDock.AcceptsInput || Phone?.ControllerOwnsCanvas==false))
            CloseControllerDock();
        var scope = ActiveScope();
        if(scope!=_scope)
        {
            _historyStick=0;
            _historyFreeScroll=false;
            if(IsMobileHistory(scope))_lastBacklogInput=Time.GetTicksMsec();
        }
        if(IsMobileHistory(scope) && _historyStick!=0)
            ScrollControllerHistory(scope,_historyStick*Math.Min(delta,.05)*1.6);
        var settingsPage=UseConfigurationNavigation(scope)?SettingsPage(scope):null;
        if(settingsPage!=null && _editingSetting is { } editing && editing.Page!=settingsPage)LeaveSetting();
        if(scope is LoadSaveMenu {ControllerSaveBusy:false} saveMenu && _editingSetting?.Row=="quick" &&
            !Available(saveMenu.ControllerQuick,saveMenu))LeaveSetting();
        if (_scope != scope || _activeSettingsPage!=settingsPage || (_focused != null && !Available(_focused,scope)))
        {
            EndConfirm(false);
            ReleaseCurrentFocus();
            _focused = null;
            _scope = scope;
            _activeSettingsPage=settingsPage;
            _searchCooldown = 0;
        }
        _searchCooldown -= delta;
        if (_remoteActive && _focused == null && _searchCooldown <= 0 && (scope==null || scope!=_clearedTitle) &&
            (!IsMobileHistory(scope) || !_historyFreeScroll))
        {
            // Menus fade in over several frames; a 0.1 s retry avoids walking
            // the whole tree every frame while nothing is focusable yet.
            _searchCooldown = 0.1;
            var buttons = Buttons(scope);
            if (scope is LoadSaveMenu saves && !UseConfigurationNavigation(scope))
                // Slot panels fade in after other controls. Wait for the slots
                // rather than letting a transient Back/page button take focus.
                buttons = buttons.Where(b => saves.DataSlots.IsAncestorOf(b)).ToList();
            if (buttons.Count > 0) { Focus(FirstControllerButton(scope,buttons)); _searchCooldown = 0; }
        }
        if(_focused is Wa2SettingFocus selection)selection.Fit();
        RepeatSetting(delta,scope);
        RepeatNavigation(delta,scope);
        UpdateMenuPassthrough(scope);
        var target = _remoteActive && _scope != null && _focused != null && Available(_focused, _scope) ? _focused : null;
        bool controller = Wa2ControllerSettings.ActiveDevice.HasValue;
        bool animate = Wa2EngineMain.Engine?.UiMgr.MobileMotionEnabled != false;
        BaseButton visual=target is Wa2SettingFocus setting && EditingSetting(setting)?EditedChoice(setting)??target:target;
        bool show=controller && Phone?.ControllerOwnsCanvas!=false;
        float elapsed=animate?(float)delta:1;
        bool showAura=!IsMobileHistory(scope) || !_historyFreeScroll && Time.GetTicksMsec()-_lastBacklogInput<850;
        if(scope is LoadSaveMenu && target is Wa2SettingFocus saveGroup && EditingSetting(saveGroup))
            showAura=false;
        UpdateFocusLight(show?visual:null,elapsed,showAura);
        UpdateRowFocusLight(show?target as Wa2SettingFocus:null,elapsed,showAura);
        Rect2? ring = controller ? null : target?.GetGlobalRect().Grow(5);
        if (ring != _ring)
        {
            _ring = ring;
            QueueRedraw();
        }
    }

    private void UpdateFocusLight(BaseButton target,float elapsed,bool visible)
    {
        if (_lightScope != _scope || target == null)
        {
            ClearFocusLight();
            _lightScope = _scope;
        }
        if (target == null) return;
        if (_visualTarget != target)
        {
            EndAuthoredHover();
            _fadingLight?.Remove();
            _fadingLight = _focusLight;
            _fadingLight?.RestoreFocusStyle();
            _visualTarget = target;
            if(_focused is Wa2SettingFocus setting && EditingSetting(setting) && target!=setting)
            {
                _borrowedVisualFocus=target;
                target.FocusMode=FocusModeEnum.All;
                target.GrabFocus();
            }
            else if(_focused==target && !target.HasFocus())target.GrabFocus();
            bool authored=target is Wa2Button button && button.BeginControllerHover();
            bool needsAura=_scope is Wa2HudEditor or UIConfirm or Wa2MobileExtrasMenu or Wa2Launcher ||
                IsMobileHistory(_scope);
            _focusLight=target is Wa2SettingFocus || authored && !needsAura?null:
                new Wa2ControllerFocusLight(target,preserveFocusStyle:authored);
        }
        _focusLight?.Step(elapsed,visible);
        if (_fadingLight != null && !_fadingLight.Step(elapsed, false))
        {
            _fadingLight.Remove();
            _fadingLight = null;
        }
    }

    private void UpdateRowFocusLight(Wa2SettingFocus target,float elapsed,bool visible)
    {
        if(_rowLight?.Target!=target)
        {
            _fadingRowLight?.Remove();
            _fadingRowLight=_rowLight;
            _rowLight=target==null?null:new Wa2ControllerFocusLight(target);
        }
        _rowLight?.Step(elapsed,visible);
        if(_fadingRowLight!=null && !_fadingRowLight.Step(elapsed,false))
        {
            _fadingRowLight.Remove();
            _fadingRowLight=null;
        }
    }

    private void ClearFocusLight()
    {
        EndAuthoredHover();
        _focusLight?.Remove();
        _fadingLight?.Remove();
        _focusLight = _fadingLight = null;
        _rowLight?.Remove();_fadingRowLight?.Remove();
        _rowLight=_fadingRowLight=null;
    }

    private void EndAuthoredHover()
    {
        if (GodotObject.IsInstanceValid(_visualTarget) && _visualTarget is Wa2Button button)
            button.EndControllerHover();
        if(IsInstanceValid(_borrowedVisualFocus))
        {
            _borrowedVisualFocus.ReleaseFocus();
            _borrowedVisualFocus.FocusMode=FocusModeEnum.None;
        }
        _borrowedVisualFocus=null;
        _visualTarget = null;
    }

    // tvOS HIG: Menu on the app's root screen returns to the Home screen.
    private void UpdateMenuPassthrough(Control scope)
    {
        if (!Wa2TvStorage.IsEnabled) return;
        bool root = scope is Wa2Launcher || scope is Wa2SpecialMenu { AtTitle:true } ||
            (scope is TitleMenu title && title.MenuBttons.IsVisibleInTree());
        if (_menuPassthrough == root) return;
        _menuPassthrough = root;
#if GODOT_TVOS
        wa2_set_menu_passthrough(root ? 1 : 0);
#endif
    }

    public override void _Draw()
    {
        if (_ring is not Rect2 rect) return;
        DrawRect(rect.Grow(2),new Color(.025f,.10f,.15f,.9f),false,7);
        DrawRect(rect,new Color(.2f,.85f,1),false,4);
    }

    public override void _Input(InputEvent input)
    {
        if(ActiveScope() is OptionsMenu options)
        {
            if(options.SliderAdjusting && input is (InputEventJoypadButton or InputEventJoypadMotion))
            {
                GetViewport().SetInputAsHandled();
                return;
            }
            if(ControllerSliderAdjusting(options) && input is (InputEventMouseMotion or InputEventMouseButton or InputEventScreenTouch))
                return;
        }
        if((Phone!=null || Wa2PhoneUi.IsNativeMobile) &&
            input is InputEventJoypadMotion trigger && trigger.Axis is JoyAxis.TriggerLeft or JoyAxis.TriggerRight)
        {
            var key=(trigger.Device,trigger.Axis);
            bool held=_heldTriggers.Contains(key);
            // Android mappings can report a neutral trigger near .5.
            // Separate press and release thresholds keep a pull from repeating.
            if(!held && trigger.AxisValue>=.70f || held && trigger.AxisValue<=.55f)
            {
                if(held)_heldTriggers.Remove(key);else _heldTriggers.Add(key);
                var button=trigger.Axis==JoyAxis.TriggerLeft?Wa2ControllerSettings.LeftTrigger:Wa2ControllerSettings.RightTrigger;
                DispatchMobileController(new ControllerPress(trigger.Device,button,!held));
            }
            GetViewport().SetInputAsHandled();
            return;
        }
        if(Assignment is { } assignment && input is (InputEventJoypadButton or InputEventJoypadMotion))
        {
            if(input is InputEventJoypadButton button)DispatchMobileController(new ControllerPress(button.Device,button.ButtonIndex,button.Pressed));
            GetViewport().SetInputAsHandled();
            return;
        }
        if(input is InputEventScreenTouch touch && !Wa2TvStorage.IsEnabled)
        {
            if(touch.Pressed && !touch.Canceled)
            {
                Wa2Button.ClearPointerHover();
                _touchContacts.Add(touch.Index);
                if(Wa2ControllerSettings.ControllerPresent)Wa2ControllerSettings.KeepControllerFooterForTouch=true;
                StopControllerInput();
            }
            else
            {
                _touchContacts.Remove(touch.Index);
                if(_touchContacts.Count==0 && Wa2ControllerSettings.KeepControllerFooterForTouch)
                {
                    Wa2ControllerSettings.KeepControllerFooterForTouch=false;
                    if(Phone is { } phone)Callable.From(phone.RefreshControllerMenuLayout).CallDeferred();
                }
            }
            return;
        }
        if (input is InputEventMouseMotion or InputEventMouseButton)
        {
            if (!Wa2TvStorage.IsEnabled) StopControllerInput();
            return;
        }
        if((Phone!=null || Wa2PhoneUi.IsNativeMobile) && input is (InputEventJoypadButton or InputEventJoypadMotion))
        {
            if(input is InputEventJoypadButton button)
                DispatchMobileController(new ControllerPress(button.Device,button.ButtonIndex,button.Pressed));
            else HandleControllerAxis((InputEventJoypadMotion)input);
            return;
        }
        // Popup windows (e.g. the language selector) use Godot's own focus/input.
        var owner = GetViewport().GuiGetFocusOwner();
        if (owner is LineEdit && !_remoteActive) return;
        // Read-only text (licenses) scrolls with the arrows; Menu closes its panel.
        if (owner is TextEdit && owner.IsVisibleInTree()) return;
        if (owner is OptionButton option && option.GetPopup().Visible) return;
        if (owner != null && owner.GetWindow() != GetWindow()) return;
        if (input is InputEventKey { Pressed: true, Echo: false, Keycode: Key.P } && ActiveScope() is Wa2DramaPlayer drama)
        {
            drama.TogglePause();
            GetViewport().SetInputAsHandled();
            return;
        }
        // Play/Pause toggles auto-advance while reading; elsewhere it acts as Menu.
        if (input is InputEventKey { Pressed: true, Echo: false, Keycode: Key.P } && ActiveScope() == null &&
            Wa2EngineMain.Engine is { State: Wa2EngineMain.GameState.GAME } reading && !reading.VideoPlayer.IsPlaying)
        {
            _remoteActive = true;
            reading.AdvMain.OnAutoButtonDown();
            GetViewport().SetInputAsHandled();
            return;
        }
        if (input.IsActionPressed("ui_cancel") || input is InputEventKey { Pressed: true, Echo: false, Keycode: Key.P } ||
            input is InputEventJoypadButton { Pressed: true, ButtonIndex: JoyButton.Start })
        {
            _remoteActive = true;
            Back();
            GetViewport().SetInputAsHandled();
            return;
        }
        int dx = input.IsActionPressed("ui_right", true) ? 1 : input.IsActionPressed("ui_left", true) ? -1 : 0;
        int dy = input.IsActionPressed("ui_down", true) ? 1 : input.IsActionPressed("ui_up", true) ? -1 : 0;
        bool accept = input.IsActionPressed("ui_accept");
        if (dx == 0 && dy == 0 && !accept) return;
        _remoteActive = true;
        var game = Wa2EngineMain.Engine;
        var scope = ActiveScope();
        // Up/down scroll the backlog list; left/right still move between buttons.
        if (dy != 0 && scope is BackLogMenu or NovelBackLogMenu)
        {
            var bar = scope is BackLogMenu log ? log.ScrollBar : ((NovelBackLogMenu)scope).ScrollBar;
            bar.Value = Mathf.Clamp(bar.Value + dy, bar.MinValue, bar.MaxValue);
            GetViewport().SetInputAsHandled();
            return;
        }
        if (accept && scope == null && game != null)
        {
            Advance(game);
            GetViewport().SetInputAsHandled();
            return;
        }
        var buttons = Buttons(scope);
        if (buttons.Count == 0) { GetViewport().SetInputAsHandled(); return; }
        if (owner is BaseButton focused && buttons.Contains(focused)) _focused = focused;
        int index = buttons.IndexOf(_focused);
        var bounds = buttons.Select(ControllerBounds).ToArray();
        Focus(buttons[Wa2FocusNavigation.Next(bounds, index, dx, dy)]);
        _scope = scope;
        // Let BaseButton process ui_accept normally, including toggle groups,
        // button_down/pressed timing and release events.
        if (!accept) GetViewport().SetInputAsHandled();
    }
    private void ResetTouchContacts()
    {
        _touchContacts.Clear();
        Wa2ControllerSettings.KeepControllerFooterForTouch=false;
    }

    private void HandleControllerAxis(InputEventJoypadMotion axis)
    {
        if(ControllerInputCovered()){EndConfirm(false);return;}
        var game=Wa2EngineMain.Engine;
        if(game?.UiMgr.Transition.Busy==true || Phone?.HandleControllerMovie(game,axis.Device)==true)return;
        var axisScope=ActiveScope();
        if(IsMobileHistory(axisScope) && axis.Axis==JoyAxis.RightY)
        {
            float magnitude=Mathf.Abs(axis.AxisValue);
            if(magnitude>.28f)
            {
                ControllerUsed(axis.Device);
                _historyStick=Mathf.Sign(axis.AxisValue)*Mathf.InverseLerp(.28f,1,magnitude);
                ScrollControllerHistory(axisScope,_historyStick*.02);
            }
            else if(Wa2ControllerSettings.ActiveDevice==axis.Device)_historyStick=0;
            GetViewport().SetInputAsHandled();
            return;
        }
        if(axisScope is Wa2HudEditor hud &&
            (axis.Axis is JoyAxis.RightX or JoyAxis.RightY ||
             hud.ControllerAdjusting && axis.Axis is JoyAxis.LeftX or JoyAxis.LeftY))
        {
            if(Wa2ControllerSettings.ActiveDevice!=axis.Device && Mathf.Abs(axis.AxisValue)>.30f)ControllerUsed(axis.Device);
            if(Wa2ControllerSettings.ActiveDevice==axis.Device)hud.SetControllerStick(axis.Axis,axis.AxisValue);
            GetViewport().SetInputAsHandled();
            return;
        }
        var step=axis.AxisValue>.55f?1:axis.AxisValue<-.55f?-1:0;
        var old=_stick;
        if(axis.Axis==JoyAxis.LeftX)
        {
            if(_stick.X!=step && _heldSetting is { Button:null })_heldSetting=null;
            if(_stick.X!=step && _heldNavigation is { Button:null,Direction.X:not 0 })_heldNavigation=null;
            _stick.X=step;
        }
        else if(axis.Axis==JoyAxis.LeftY)
        {
            if(_stick.Y!=step && _heldNavigation is { Button:null } vertical && vertical.Device==axis.Device && vertical.Direction.Y!=0)_heldNavigation=null;
            _stick.Y=step;
        }
        else return;
        if(old!=_stick && step!=0)
        {
            ControllerUsed(axis.Device);
            var direction=new Vector2I(axis.Axis==JoyAxis.LeftX?step:0,axis.Axis==JoyAxis.LeftY?step:0);
            MoveControllerFocus(direction.X,direction.Y);
            if(direction.X!=0 && axisScope is not (Wa2HudEditor or BasePage {UsesExtrasController:true}))BeginSettingRepeat(axis.Device,null,step);
            else BeginNavigationRepeat(axis.Device,null,direction);
        }
        GetViewport().SetInputAsHandled();
        return;
    }

    private readonly record struct ControllerPress(int Device,JoyButton ButtonIndex,bool Pressed);

    private bool ControllerInputCovered()=>Phone?.ControllerOwnsCanvas==false ||
        GetViewport().GuiGetFocusOwner() is OptionButton popup && popup.GetPopup().Visible;

    private void DispatchMobileController(ControllerPress button)
    {
        if(Assignment is { } assignment)
        {
            if(assignment.Device!=null && assignment.Device!=button.Device)return;
            ControllerUsed(button.Device);
            assignment.Handle(button.Device,button.ButtonIndex,button.Pressed);
            return;
        }
        if(ControllerInputCovered())return;
        var game=Wa2EngineMain.Engine;
        if(button.Pressed && button.ButtonIndex==Wa2ControllerSettings.Button(Wa2ControllerAction.Confirm) &&
            ActiveScope() is TitleMenu titleMenu && titleMenu.SkipMobileOpening())
        {
            ControllerUsed(button.Device);
            GetViewport().SetInputAsHandled();
            return;
        }
        if(Phone?.HandleControllerMovie(game,button.Device,button.ButtonIndex,button.Pressed)==true ||
            HandleBindingRecovery(button))
        {
            GetViewport().SetInputAsHandled();
            return;
        }
        if(!button.Pressed)
        {
            if(ActiveScope() is Wa2HudEditor editor)editor.ReleaseControllerDirection(button.ButtonIndex);
            if(_heldSetting is { } held && held.Device==button.Device && held.Button==button.ButtonIndex)_heldSetting=null;
            if(_heldNavigation is { } vertical && vertical.Device==button.Device && vertical.Button==button.ButtonIndex)_heldNavigation=null;
            if(_confirmInput is { } pending && pending==(button.Device,button.ButtonIndex))
                EndConfirm(game?.UiMgr.Transition.Busy!=true);
            GetViewport().SetInputAsHandled();
            return;
        }
        if(game?.UiMgr.Transition.Busy==true){_heldSetting=null;return;}
        GetViewport().SetInputAsHandled();
        ControllerUsed(button.Device);
        _heldNavigation=null;
        var scope=ActiveScope();
        bool settings=UseConfigurationNavigation(scope);
        if(settings && ConfigurationBusy(scope))return;
        if(scope is Wa2HudEditor hudEditor)
        {
            var confirm=Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Confirm);
            if(button.ButtonIndex==Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Back))ControllerBack();
            else if(button.ButtonIndex==confirm){if(_confirmInput==null)BeginConfirm(game,button);}
            else if(button.ButtonIndex is JoyButton.LeftShoulder or JoyButton.RightShoulder)
            {
                EndConfirm(false);
                if(hudEditor.StepControllerTab(button.ButtonIndex==JoyButton.LeftShoulder?-1:1) is { } tab)
                {
                    _scope=hudEditor;
                    Focus(tab,playHover:true);
                }
            }
            else if(button.ButtonIndex==Wa2ControllerSettings.OptionsButton(Wa2ControllerAction.Dock))hudEditor.ControllerRestore();
            else if(!hudEditor.InPreview)
            {
                var direction=DpadDirection(button.ButtonIndex);
                if(direction!=Vector2I.Zero)
                {
                    MoveControllerFocus(direction.X,direction.Y);
                    if(hudEditor.ControllerAdjusting)hudEditor.HoldControllerDirection(button.ButtonIndex,direction);
                    else BeginNavigationRepeat(button.Device,button.ButtonIndex,direction);
                }
            }
            return;
        }
        if(ControllerSliderAdjusting(scope) && button.ButtonIndex is (JoyButton.LeftShoulder or JoyButton.RightShoulder))return;
        var tabs=settings?PrimarySettingsTabs(scope):null;
        bool savePages=scope is LoadSaveMenu { HasControllerSaveGroups:true };
        bool history=IsMobileHistory(scope);
        bool extras=scope is BasePage {UsesExtrasController:true};
        bool pageShortcuts=tabs!=null || savePages || history || extras || scope is Wa2MobileExtrasMenu { IsControllerBindings:true };
        JoyButton Key(Wa2ControllerAction action)=>pageShortcuts?Wa2ControllerSettings.OptionsButton(action):Wa2ControllerSettings.Button(action);
        if((tabs!=null || savePages || history || extras) && button.ButtonIndex is JoyButton.LeftShoulder or JoyButton.RightShoulder)
        {
            EndConfirm(false);
            LeaveSetting();
            int direction=button.ButtonIndex==JoyButton.LeftShoulder?-1:1;
            if(history)ScrollControllerHistory(scope,direction,pageTurn:true);
            else if(tabs!=null)tabs.Adjust(direction);
            else if(savePages)((LoadSaveMenu)scope).StepControllerPage(direction);
            else StepExtrasControllerPage((BasePage)scope,direction);
        }
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Confirm))
        {
            if(_confirmInput==null)BeginConfirm(game,button);
        }
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Dock))
        {
            if(scope is LoadSaveMenu saves && _focused is Wa2SettingFocus group && EditingSetting(group))
            {
                EndConfirm(false);
                saves.DeleteControllerSelection(EditedChoice(group));
            }
            else if(settings && RestoreDefaultsAvailable(scope,out var restore))
            {
                EndConfirm(false);
                _heldSetting=null;
                restore.EmitSignal(BaseButton.SignalName.Pressed);
            }
            else if(!settings)ToggleControllerDock(game);
        }
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Pause))
        {
            CloseControllerDock();
            if(ActiveScope() is Wa2DramaPlayer drama)drama.TogglePause();
            else if(game!=null && game.UiMgr.UiQueue.TryPeek(out var top) && top==game.AdvMain && !game.DemoMode)
                OpenPauseFor(Phone);
            else ControllerBack();
        }
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Back))ControllerBack();
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Skip) && game!=null && scope is null or Wa2MobileDock &&
            game.State==Wa2EngineMain.GameState.GAME && !game.IsMovieActive && !game.Prefs.Placement.Editing &&
            !game.AdvMain.SelectMessageContainer.Visible && game.UiMgr.UiQueue.TryPeek(out var reading) && reading==game.AdvMain)
        {
            CloseControllerDock();
            if(Phone!=null)Phone.ControllerSkip();
            else game.AdvMain.OnSkipButtonDown();
        }
        else if(button.ButtonIndex==Key(Wa2ControllerAction.Title))
        {
            if(scope is BasePage title && title.ControllerTitleButton is { } shortcut && Available(shortcut,title))
                shortcut.EmitSignal(BaseButton.SignalName.Pressed);
            else if(Phone!=null && game?.State==Wa2EngineMain.GameState.GAME && scope is null or Wa2MobileDock &&
                !game.IsMovieActive && game.UiMgr.UiQueue.TryPeek(out var story) && story==game.AdvMain)
            {
                CloseControllerDock();
                Phone.ControllerReturnToTitle();
            }
        }
        else
        {
            var direction=DpadDirection(button.ButtonIndex);
            if(direction!=Vector2I.Zero)
            {
                if(direction.X!=0)_heldSetting=null;
                MoveControllerFocus(direction.X,direction.Y);
                if(direction.X!=0 && !extras)BeginSettingRepeat(button.Device,button.ButtonIndex,direction.X);
                else BeginNavigationRepeat(button.Device,button.ButtonIndex,direction);
            }
        }
    }

    private static Vector2I DpadDirection(JoyButton button)=>button switch {
        JoyButton.DpadLeft=>Vector2I.Left,JoyButton.DpadRight=>Vector2I.Right,
        JoyButton.DpadUp=>Vector2I.Up,JoyButton.DpadDown=>Vector2I.Down,_=>Vector2I.Zero};

    private void BeginNavigationRepeat(int device,JoyButton? button,Vector2I direction)
    {
        var scope=ActiveScope();
        if(scope==null || scope is UIConfirm or Wa2ControllerAssignment or Wa2HudEditor { ControllerAdjusting:true } ||
            direction.Y!=0 && ControllerSliderAdjusting(scope))return;
        _heldNavigation=(scope,SettingsPage(scope),device,button,direction);
        _verticalHoldTime=0;
        _nextVerticalStep=Wa2SettingFocus.RepeatDelay;
    }

    private void RepeatNavigation(double delta,Control scope)
    {
        if(_heldNavigation is not { } held)return;
        // A held direction belongs to the list where it began. Never carry
        // it into another page, modal, or input mode.
        if(scope!=held.Scope || SettingsPage(scope)!=held.Page || Wa2ControllerSettings.ActiveDevice!=held.Device ||
            ConfigurationBusy(scope) || Phone?.ControllerOwnsCanvas==false ||
            Wa2EngineMain.Engine?.UiMgr.Transition.Busy==true)
        {
            _heldNavigation=null;
            return;
        }
        _verticalHoldTime+=delta;
        if(_verticalHoldTime<_nextVerticalStep)return;
        MoveControllerFocus(held.Direction.X,held.Direction.Y);
        _nextVerticalStep=_verticalHoldTime+System.Math.Max(.08,Wa2SettingFocus.RepeatInterval(_verticalHoldTime));
    }

    private bool HandleBindingRecovery(ControllerPress input)
    {
        if(ActiveScope() is UIConfirm prompt && prompt.HasMeta("controller_recovery"))
        {
            if(input.ButtonIndex is not (JoyButton.A or JoyButton.B))return true;
            var choice=(input.Device,input.ButtonIndex);
            if(input.Pressed)_recoveryChoice=choice;
            else if(_recoveryChoice==choice)
            {
                _recoveryChoice=null;
                if(input.ButtonIndex==JoyButton.A)prompt.OnConfirmBtnDown();
                else prompt.OnCancelBtnDown();
            }
            return true;
        }
        _recoveryChoice=null;
        if(input.ButtonIndex!=JoyButton.DpadRight || ActiveScope() is not Wa2MobileExtrasMenu { IsControllerBindings:true } settings)
        {
            if(input.Pressed)_recoveryHold=null;
            return false;
        }
        if(input.Pressed)
        {
            ControllerUsed(input.Device);
            _recoveryHold??=(input.Device,Time.GetTicksMsec());
        }
        else
        {
            var held=_recoveryHold;
            _recoveryHold=null;
            if(held is { } press && press.Device==input.Device && Time.GetTicksMsec()-press.Started>=700)
            {
                Wa2Haptics.Hold();
                settings.RestoreControllerBindings?.Invoke();
            }
        }
        return true;
    }

    private void ControllerUsed(int device)
    {
        if(IsMobileHistory(ActiveScope()))_lastBacklogInput=Time.GetTicksMsec();
        Wa2Button.ClearPointerHover();
        if(ActiveScope() is OptionsMenu options)options.ClearPointerMeter();
        if(Wa2ControllerSettings.ActiveDevice!=device){EndConfirm(false);_heldSetting=null;_heldNavigation=null;Phone?.ControllerHudEditor?.ClearControllerSticks();}
        bool entering=!Wa2ControllerSettings.ControllerPresent;
        Wa2ControllerSettings.ActiveDevice=device;
        _remoteActive=true;
        // Let the input reach the current menu before its footer reflows and
        // temporarily marks the save and music page controls as unavailable.
        if(entering && Phone is { } phone)Callable.From(phone.RefreshControllerMenuLayout).CallDeferred();
    }

    private void StopControllerInput()
    {
        if(ActiveScope() is TitleMenu title)title.CommitReturnedFocus();
        if(ActiveScope() is Wa2SpecialMenu catalog)catalog.CommitReturnedFocus();
        _historyStick=0;
        _historyFreeScroll=false;
        Phone?.ControllerHudEditor?.EndControllerAdjustment(cancel:true);
        _recoveryHold=null;
        _recoveryChoice=null;
        EndConfirm(false);
        _heldSetting=null;
        _heldNavigation=null;
        LeaveSetting();
        if(Wa2ControllerSettings.ActiveDevice.HasValue)
        {
            Wa2ControllerSettings.ActiveDevice=null;
            CloseControllerDock();
            ReleaseCurrentFocus();
            _focused=null;
            Phone?.RefreshControllerMenuLayout();
        }
        _remoteActive=false;
        _stick=Vector2I.Zero;
    }

    private void BeginConfirm(Wa2EngineMain game,ControllerPress input)
    {
        var scope=ActiveScope();
        if(scope!=null && scope==_clearedTitle)
        {
            _clearedTitle=null;
            var titleButtons=Buttons(scope);
            if(titleButtons.Count>0){_scope=scope;Focus(FirstControllerButton(scope,titleButtons));}
            return;
        }
        if(scope is Wa2HudEditor { ControllerAdjusting:true } editor)
        {
            editor.EndControllerAdjustment();
            return;
        }
        if(scope is Wa2HudEditor { InPreview:true })return;
        if(scope==null && game!=null)
        {
            if(Phone!=null)Phone.ControllerAdvance(game);
            else Advance(game);
            return;
        }
        if(scope is CGModeMenu {CGViewer.Visible:true} gallery)
        {
            _heldGalleryArtwork=gallery.CGViewer;
            _confirmInput=(input.Device,input.ButtonIndex);
            return;
        }
        if(IsMobileHistory(scope) && !CanReplayControllerVoice(scope,_focused))return;
        var buttons=Buttons(scope);
        if(buttons.Count==0)return;
        if(!buttons.Contains(_focused)){_scope=scope;Focus(FirstControllerButton(scope,buttons));}
        _heldConfirm=_focused;
        _confirmInput=(input.Device,input.ButtonIndex);
        if(_heldConfirm is Wa2SettingFocus setting)
        {
            if(EditingSetting(setting) && setting.Meter==null)
            {
                _heldChoice=EditedChoice(setting);
                if(_heldChoice!=null)BeginConfirmVisual(_heldChoice);
            }
        }
        else BeginConfirmVisual(_heldConfirm);
    }

    private void BeginConfirmVisual(BaseButton button)
    {
        // Install the hover artwork before borrowing the pressed variant.
        if(_visualTarget!=button && Phone?.ControllerOwnsCanvas!=false)
            UpdateFocusLight(button,0,true);
        if(button is Wa2Button wa2)wa2.ControllerPressHeld=true;
        if(button is TextureButton { TexturePressed:{ } pressed } texture)
        {
            var normal=texture.TextureNormal;
            var focus=texture.TextureFocused;
            texture.TextureNormal=pressed;
            texture.TextureFocused=null;
            _clearConfirmVisual=()=>{
                if(!IsInstanceValid(texture))return;
                if(texture.TextureNormal==pressed)texture.TextureNormal=normal;
                if(texture.TextureFocused==null)texture.TextureFocused=focus;
            };
        }
        else if(button is Button textButton)
        {
            // The setup screen uses native Godot styles instead of atlas artwork.
            var normal=textButton.HasThemeStyleboxOverride("normal")?textButton.GetThemeStylebox("normal"):null;
            var pressedStyle=textButton.GetThemeStylebox("pressed");
            textButton.AddThemeStyleboxOverride("normal",pressedStyle);
            _clearConfirmVisual=()=>{
                if(!IsInstanceValid(textButton) || textButton.GetThemeStylebox("normal")!=pressedStyle)return;
                if(normal!=null)textButton.AddThemeStyleboxOverride("normal",normal);
                else textButton.RemoveThemeStyleboxOverride("normal");
            };
        }
        button.EmitSignal(BaseButton.SignalName.ButtonDown);
    }

    private void EndConfirm(bool commit)
    {
        var button=_heldConfirm;
        _heldConfirm=null;_confirmInput=null;
        var artwork=_heldGalleryArtwork;
        _heldGalleryArtwork=null;
        if(commit && IsInstanceValid(artwork) && ActiveScope() is CGModeMenu gallery && gallery.CGViewer==artwork)
            artwork.ControllerAdvance();
        var heldChoice=_heldChoice;
        _heldChoice=null;
        var actual=heldChoice??button as Wa2Button;
        if(IsInstanceValid(actual))actual.ControllerPressHeld=false;
        var restore=_clearConfirmVisual;
        _clearConfirmVisual=null;
        restore?.Invoke();
        if(IsInstanceValid(heldChoice))heldChoice.EmitSignal(BaseButton.SignalName.ButtonUp);
        if(!GodotObject.IsInstanceValid(button))return;
        var scope=ActiveScope();
        bool activate=commit && scope!=null && _scope==scope && _focused==button && Available(button,scope) &&
            (!IsMobileHistory(scope) || CanReplayControllerVoice(scope,button));
        if(button is Wa2SettingFocus setting)
        {
            if(activate && !ConfigurationBusy(scope))
            {
                ConfirmSetting(setting);
            }
            return;
        }
        if(activate && button.ToggleMode && (!button.ButtonPressed || button.ButtonGroup?.AllowUnpress!=false))
            button.ButtonPressed=!button.ButtonPressed;
        button.EmitSignal(BaseButton.SignalName.ButtonUp);
        if(activate)
        {
            button.EmitSignal(BaseButton.SignalName.Pressed);
            if(scope is Wa2HudEditor editor)editor.BeginControllerAdjustment(button);
        }
    }

    private void MoveControllerFocus(int dx,int dy)
    {
        EndConfirm(false);
        var scope=ActiveScope();
        if(scope!=null && scope==_clearedTitle)
        {
            _clearedTitle=null;
            var initial=Buttons(scope);
            if(initial.Count>0){_scope=scope;Focus(FirstControllerButton(scope,initial),playHover:true);}
            return;
        }
        if(scope is Wa2HudEditor { ControllerAdjusting:true } editor)
        {
            editor.Nudge(new Vector2(dx,dy));
            return;
        }
        if(IsMobileHistory(scope))
        {
            if(dy!=0)MoveThroughBacklog(scope,dy);
            return;
        }
        if(dy!=0 && scope is Wa2SetupPage setup && setup.ScrollDocument(dy))return;
        if(dy!=0 && scope is Wa2MobileExtrasMenu document && document.ScrollControllerDocument(dy))return;
        if(dy!=0 && scope is BackLogMenu or NovelBackLogMenu)
        {
            var bar=scope is BackLogMenu log?log.ScrollBar:((NovelBackLogMenu)scope).ScrollBar;
            bar.Value+=dy*Mathf.Max(1,(float)bar.Page*.16f);
            return;
        }
        var gallery=scope is CGModeMenu {CGViewer.Visible:true}?null:(scope as BasePage)?.MobileGallery;
        var music=scope as BgmModeMenu;
        var extrasButtons=gallery?.NavigationTiles(dy)??music?.NavigationTracks(dy);
        var buttons=extrasButtons!=null && _focused!=null?
            extrasButtons.Where(button=>Available(button,scope)).Cast<BaseButton>().ToList():Buttons(scope);
        if(buttons.Count==0)
        {
            if(dy!=0)
            {
                gallery?.ScrollController(dy);
                music?.ScrollControllerTracks(dy);
            }
            return;
        }
        if(UseConfigurationNavigation(scope))
        {
            if(dy!=0)
            {
                if(ControllerSliderAdjusting(scope))return;
                _heldSetting=null;
            }
            MoveThroughSettings(scope,buttons,dx,dy);
            return;
        }
        int index=buttons.IndexOf(_focused);
        var bounds=buttons.Select(ControllerBounds).ToArray();
        _scope=scope;
        bool extras=scope is BasePage {UsesExtrasController:true};
        bool spatial=extras || scope is Wa2MobileDock or Wa2HudEditor or TitleMenu {Special.Visible:true};
        int next=spatial?Wa2FocusNavigation.NextInRows(bounds,index,dx,dy):Wa2FocusNavigation.Next(bounds,index,dx,dy);
        if(extras && dy!=0 && next==index)
        {
            if(gallery!=null)
            {
                gallery.ScrollController(dy);
                if(!gallery.TileInView((Wa2Button)buttons[index])){ReleaseCurrentFocus();_focused=null;}
                return;
            }
            if(music!=null)
            {
                music.ScrollControllerTracks(dy);
                if(!music.TrackInView((Wa2Button)buttons[index])){ReleaseCurrentFocus();_focused=null;}
                return;
            }
        }
        Focus(buttons[next],playHover:true);
    }

    private void StepExtrasControllerPage(BasePage page,int direction)
    {
        if(page.AnimationPlayer.IsPlaying() || page is CGModeMenu {CGViewer.Visible:true})return;
        var gallery=page.MobileGallery;
        if(gallery!=null)
        {
            if(!gallery.StepPage(direction))return;
        }
        else if(page is BgmModeMenu music)
        {
            int previous=music.PageNumber;
            (direction<0?music.PreBtn:music.NextBtn).EmitSignal(BaseButton.SignalName.Pressed);
            if(music.PageNumber==previous)return;
        }
        else return;
        ReleaseCurrentFocus();
        _focused=null;
        var buttons=gallery==null?Buttons(page):gallery.CurrentPageTiles
            .Where(button=>gallery.TileInView(button) && Available(button,page)).Cast<BaseButton>().ToList();
        if(buttons.Count>0)Focus(buttons[0]);
    }

    private void ToggleControllerDock(Wa2EngineMain game)
    {
        if(GodotObject.IsInstanceValid(_controllerDock)){CloseControllerDock(collapseDrawer:true);return;}
        if(game==null || !game.UiMgr.UiQueue.TryPeek(out var top) || top!=game.AdvMain || game.Prefs.Placement.Editing ||
            Phone?.SharedDock is not { } dock || !dock.IsVisibleInTree())return;
        EndConfirm(false);
        dock.RevealForController(true);
        _controllerDock=dock;
        _scope=dock;
        var buttons=Buttons(dock);
        if(buttons.Count==0){CloseControllerDock();return;}
        Focus(buttons.Contains(_lastDockButton)?_lastDockButton:buttons.Contains(dock.ControllerDefault)?dock.ControllerDefault:buttons[0],playHover:true);
    }

    private void CloseControllerDock(bool collapseDrawer=false)
    {
        EndConfirm(false);
        if(!GodotObject.IsInstanceValid(_controllerDock)){_controllerDock=null;return;}
        var dock=_controllerDock;
        _controllerDock=null;
        dock.RevealForController(false,collapseDrawer);
        if(GodotObject.IsInstanceValid(_focused))_focused.ReleaseFocus();
        _focused=null;_scope=null;
    }

    private void ControllerBack()
    {
        if(GodotObject.IsInstanceValid(_controllerDock))
        {
            bool closesDock=_controllerDock.AcceptsInput;
            CloseControllerDock();
            if(closesDock)return;
        }
        EndConfirm(false);
        var scope=ActiveScope();
        if(scope is Wa2SetupPage setup){setup.Close();return;}
        if(IsMobileHistory(scope))
        {
            _historyStick=0;
            ((BasePage)scope).Close();
            return;
        }
        if(IsTitleScope(scope))
        {
            _clearedTitle=scope;
            (scope as TitleMenu)?.ClearCoveredSelection();
            ReleaseCurrentFocus();_focused=null;
            ClearFocusLight();
            return;
        }
        if(scope is LoadSaveMenu {InImportSession:true} import)
        {
            LeaveSetting();
            if(!import.ControllerSaveBusy)import.Close();
            return;
        }
        if(UseConfigurationNavigation(scope) && _editingSetting!=null)
        {
            if(scope is Wa2SpecialMenu)_resumeCatalogList=null;
            LeaveSetting(playBackCue:true);
            return;
        }
        if(scope is LoadSaveMenu saves && _focused==saves.ControllerNumbered && Available(saves.ControllerQuick,saves))
        {
            Focus(saves.ControllerQuick,playHover:true);
            return;
        }
        if(scope is Wa2HudEditor editor){editor.ControllerBack();return;}
        if(scope is UIConfirm { Visible:true } prompt){prompt.OnCancelBtnDown();return;}
        if(scope is Wa2MobileExtrasMenu extras){extras.Close();return;}
        if(scope is BasePage {UsesExtrasController:true} extrasPage)
        {
            Wa2EngineMain.Engine?.SoundMgr.PlayMenuCue(extrasPage.ExitBtn.ClickStream??Wa2Resource.GetSeStream(9213));
            extrasPage.Close();
            return;
        }
        if(scope is BasePage page && Available(page.ExitBtn,page)){page.ExitBtn.EmitSignal(BaseButton.SignalName.Pressed);return;}
        if(Phone!=null && Wa2EngineMain.Engine is { } game && game.UiMgr.UiQueue.TryPeek(out var top) && top==game.AdvMain)return;
        Back();
    }

    private static void Advance(Wa2EngineMain game)
    {
        if (game.State is Wa2EngineMain.GameState.LOGO or Wa2EngineMain.GameState.OP)
        {
            if (game.VideoPlayer.IsPlaying) game.HideVideo();
            if (game.State == Wa2EngineMain.GameState.LOGO) game.State = Wa2EngineMain.GameState.OP;
            else game.UiMgr.OpenTitleMenu();
            return;
        }
        if (game.SkipMode) { game.StopSkip(); return; }
        if (game.AdvMain.State == Wa2AdvMain.AdvState.HIDE)
        {
            game.AdvMain.Show();
            game.AdvMain.State = Wa2AdvMain.AdvState.WAIT_CLICK;
            return;
        }
        game.ClickAdv(true);
    }

    internal static void Back()
    {
        var game = Wa2EngineMain.Engine;
        if (game == null || game.UiMgr.UiQueue.Count == 0) return;
        var menu = game.UiMgr.UiQueue.Peek();
        if (menu is Wa2RemotePauseMenu pause) pause.Close();
        else if (menu is Wa2DramaPlayer drama) drama.Close();
        else if(menu is Wa2SpecialMenu { AtTitle:false } catalog)catalog.ReturnToParent();
        else if (menu is Wa2LocalSaveMenu localSaves) localSaves.Close();
        else if (menu is UIConfirm confirm) confirm.Close();
        else if (menu is TitleMenu title) title.RemoteBack();
        else if (menu == game.AdvMain && !game.VideoPlayer.IsPlaying) OpenPause();
        else game.Back();
    }

    // Shared by the Menu key, Esc and the on-screen touch menu button.
    public static void OpenPause()
    {
        var game=Wa2EngineMain.Engine;
        OpenPauseFor(game?.GetTree().Root.GetNodeOrNull<Wa2PhoneUi>("PhoneUi"));
    }

    private static void OpenPauseFor(Wa2PhoneUi phone)
    {
        var game = Wa2EngineMain.Engine;
        if (game == null || game.UiMgr.UiQueue.Count == 0 || game.UiMgr.UiQueue.Peek() != game.AdvMain || game.VideoPlayer.IsPlaying) return;
        if (_pause == null || !GodotObject.IsInstanceValid(_pause))
        {
            _pause = new Wa2RemotePauseMenu {Phone=phone};
            game.UiMgr.AddChild(_pause);
        }
        _pause.Open();
    }
}
