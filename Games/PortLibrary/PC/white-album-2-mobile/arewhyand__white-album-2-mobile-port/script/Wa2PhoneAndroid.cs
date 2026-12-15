// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using System.Linq;
using GArray = Godot.Collections.Array;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2PhoneUi
{
    private GodotObject _androidServices;
    private readonly ConfigFile _androidPreferences = new();
    private AcceptDialog _androidSetupDialog;
    private string _androidImportTarget;
    private string _androidBuildLabel = "";
#if DEBUG
    private bool _androidFrameQueued;
#endif
    private bool? _androidPreviousMute, _androidKeepScreenOn;
    private Vector2? _androidTapStart;
    private CanvasLayer _androidTapLayer;
    private const string AndroidPreferencesPath = "user://android-mobile.cfg";

    private void InitializeAndroid()
    {
        GetTree().SetQuitOnGoBack(false);
        if (Engine.HasSingleton("Wa2Android"))
        {
            _androidServices = Engine.GetSingleton("Wa2Android");
            _androidBuildLabel = _androidServices.Call("buildLabel").AsString();
        }
        _androidPreferences.Load(AndroidPreferencesPath);
        foreach (var preference in PhoneChoices)
        {
            int value = preference.action == "native_mix_audio" ? (_androidServices?.Call("mixesOtherAudio").AsBool() == true ? 1 : 0)
                : _androidPreferences.GetValue("mobile", preference.action, PhonePreference(preference.action)).AsInt32();
            if (value >= 0 && value < preference.labels.Length) _phonePreferences[preference.action] = value;
        }
        ApplyAndroidOrientation();
        _androidTapLayer=new CanvasLayer { Layer=80 };
        AddChild(_androidTapLayer);
    }

    public override void _Input(InputEvent input)
    {
        if (OS.GetName()!="Android" || _androidTapLayer==null || Wa2EngineMain.Engine==null || LowPowerActive ||
            PhonePreference("native_tap_feedback")==0) return;
        if (input is InputEventScreenTouch { Index: 0 } touch)
        {
            if (touch.Pressed) _androidTapStart=touch.Position;
            else
            {
                Vector2? start=_androidTapStart;
                _androidTapStart=null;
                if (!touch.Canceled && start is Vector2 point && point.DistanceSquaredTo(touch.Position)<100)
                    ShowAndroidTap(touch.Position);
            }
        }
    }

    private void ShowAndroidTap(Vector2 position)
    {
        if (Wa2PhoneTheme.Snowflake() is not Texture2D texture) return;
        float size=PhonePreference("native_tap_feedback")==2 ? 44 : 30;
        var flake=new TextureRect { Texture=texture, MouseFilter=Control.MouseFilterEnum.Ignore,
            ExpandMode=TextureRect.ExpandModeEnum.IgnoreSize, Modulate=new Color(1,1,1,.7f),
            Size=new Vector2(size,size), Position=position-new Vector2(size,size)/2 };
        _androidTapLayer.AddChild(flake);
        var fade=flake.CreateTween();
        fade.TweenProperty(flake,"modulate:a",0,.26);
        fade.TweenCallback(Callable.From(flake.QueueFree));
    }

    private void ApplyAndroidOrientation() => DisplayServer.ScreenSetOrientation(PhonePreference("native_orientation") switch
    {
        1 => DisplayServer.ScreenOrientation.Portrait,
        2 => DisplayServer.ScreenOrientation.SensorLandscape,
        _ => DisplayServer.ScreenOrientation.Sensor
    });

    private void ProcessAndroid(double delta)
    {
        ReadAndroidResult();
#if DEBUG
        Wa2ControllerSettings.RefreshPreviewControllerFamily();
#endif
        if (_reloading) return;
        _elapsed += delta;
        if (_elapsed < 1.0 / 60) return;
        double elapsed = _elapsed;
        _elapsed = 0;
        var game = Wa2EngineMain.Engine;
        UpdateAndroidAudio();
        Vector2 pixels = DisplayServer.WindowGetSize();
        if (pixels.X < 1 || pixels.Y < 1) return;
        float density = Math.Max(.5f, DisplayServer.ScreenGetDpi() / 160f);
        Vector2 logical = (pixels / density).Round();
        Rect2 safePixels = DisplayServer.GetDisplaySafeArea();
        Rect2 window = new(Vector2.Zero, pixels);
        safePixels = window.Intersection(safePixels);
        if (!safePixels.HasArea()) safePixels = window;
        Rect2 safe = new(safePixels.Position / density, safePixels.Size / density);
        bool portrait = logical.X < logical.Y;
        float artWidth = portrait ? logical.X : Math.Min(logical.X, logical.Y * 16 / 9);
        float artHeight = artWidth * 9 / 16;
        float artY = (logical.Y - artHeight) / 2;
        if (portrait && game?.IsMovieActive != true)
        {
            float dockTop = safe.End.Y - 116 + Wa2PhoneOptions.PortraitOffset(game?.Prefs, "portrait_dock_y", true, 18);
            float readerTop = dockTop - Math.Min(logical.Y * .31f, 237) - 10;
            float top = safe.Position.Y + 48;
            artY = Math.Max(top, (top + readerTop - artHeight) / 2);
        }
        if (_openSavedGameWhenReady)
        {
            ApplyViewportSize(logical);
            _openSavedGameWhenReady = false;
            Callable.From(_launcher.PhoneOpenSavedGame).CallDeferred();
            return;
        }
        game?.TickRecovery(elapsed);
        int motion = PhonePreference("native_animations");
        var metrics = new GDict
        {
            ["width"] = logical.X, ["height"] = logical.Y,
            ["safeLeft"] = safe.Position.X, ["safeTop"] = safe.Position.Y,
            ["safeRight"] = Math.Max(0, logical.X - safe.End.X),
            ["safeBottom"] = Math.Max(0, logical.Y - safe.End.Y),
            ["artWidth"] = artWidth, ["x"] = (logical.X - artWidth) / 2, ["y"] = artY,
            ["readerFont"] = PhonePreference("native_text_size") switch { 0 => 16, 2 => 22, _ => 19 },
            ["fullScreenText"] = PhonePreference("native_text_layout") == 1,
            ["portraitReflow"] = PhonePreference("native_scene_layout") == 1,
            ["softBackdrop"] = PhonePreference("native_backdrop") == 1,
            ["winterBackdrop"] = PhonePreference("native_backdrop") == 2,
            ["motionEnabled"] = motion > 0, ["motionScale"] = motion == 1 ? .5f : 1f,
            ["systemLowPower"] = _androidServices?.Call("isPowerSaveMode").AsBool() == true,
            ["buildLabel"] = _androidBuildLabel,
        };
        Layout(metrics, game);
#if DEBUG
        if (!_androidFrameQueued)
        {
            _androidFrameQueued = true;
            RenderingServer.Singleton.Connect(RenderingServer.SignalName.FramePostDraw,
                Callable.From(() => GD.Print("WA2_ANDROID_FRAME_READY")), (uint)GodotObject.ConnectFlags.OneShot);
        }
#endif
        bool keepScreenOn=_gameInstall!=null || game!=null && !LowPowerActive;
        if (_androidKeepScreenOn != keepScreenOn)
        {
            DisplayServer.ScreenSetKeepOn(keepScreenOn);
            _androidKeepScreenOn = keepScreenOn;
        }
        if (game == null) return;
        HideLegacyReader(game);
        bool title = game.State == Wa2EngineMain.GameState.TITLE;
        if (_returnReplayPage >= 0 && title && _modal == null)
        {
            game.UiMgr.SceneReplayMenu._pageNum = _returnReplayPage;
            _returnReplayPage = -1;
            game.UiMgr.TitleMenu.OnSceneReplayButtonDown();
        }
        if (game.PersistenceNotice != null && _modal == null && !game.IsMovieActive &&
            (title || game.State == Wa2EngineMain.GameState.GAME))
        {
            string notice = game.PersistenceNotice;
            game.PersistenceNotice = null;
            Present("Progress recovery", new GArray(), notice);
        }
    }

    private void UpdateAndroidAudio()
    {
        if (_androidServices?.Call("hasAudioFocus").AsBool() == false)
        {
            if (_androidPreviousMute != null) return;
            _androidPreviousMute = AudioServer.IsBusMute(0);
            AudioServer.SetBusMute(0, true);
        }
        else if (_androidPreviousMute is bool muted)
        {
            AudioServer.SetBusMute(0, muted);
            _androidPreviousMute = null;
        }
    }

    private void AndroidBack()
    {
        if (_launcher?.CloseSetupPage()==true) return;
        if (IsInstanceValid(_androidSetupDialog) && _androidSetupDialog.Visible) { _androidSetupDialog.Hide(); return; }
        var game = Wa2EngineMain.Engine;
        if (game == null || game.IsMovieActive || game.UiMgr.Transition.Busy) return;
        if (IsInstanceValid(_hudEditor)) { _hudEditor.Cancel(); return; }
        if (game.UiMgr.UiQueue.TryPeek(out var current) && current == game.AdvMain)
        {
            if (_hidden) _hidden = false;
            else ActSafely("menu");
            return;
        }
        Wa2RemoteNavigation.Back();
    }

    private void PresentAndroidSetup(string title, GArray rows, string message)
    {
        _androidSetupDialog?.QueueFree();
        var dialog = new AcceptDialog { Title = title, Exclusive = true, Transient = true, OkButtonText = "Close", Theme = Wa2UiMetrics.CreateTheme(16) };
        _androidSetupDialog = dialog;
        AddChild(dialog);
        var scroll = new ScrollContainer { HorizontalScrollMode = ScrollContainer.ScrollMode.Disabled };
        dialog.AddChild(scroll);
        scroll.SetAnchorsAndOffsetsPreset(Control.LayoutPreset.FullRect);
        var column = new VBoxContainer { SizeFlagsHorizontal = Control.SizeFlags.ExpandFill };
        scroll.AddChild(column);
        Wa2MenuColumn.BalanceNativeScrollbar(scroll,column);
        dialog.AddChild(new Wa2MobileTouchList {Scroll=scroll,Buttons=()=>column.GetChildren().OfType<BaseButton>().ToArray(),
            Active=dialog.IsVisible});
        if (message.Length > 0) column.AddChild(new Label { Text = message, AutowrapMode = TextServer.AutowrapMode.WordSmart });
        foreach (var value in rows)
        {
            var row = value.AsGodotDictionary();
            string action = row["action"].AsString();
            var button = new Button { Text = row["title"].AsString(), Disabled = !row["enabled"].AsBool(),
                TooltipText = row["detail"].AsString(), CustomMinimumSize = new Vector2(0, 44) };
            column.AddChild(button);
            button.Pressed += () => { dialog.Hide(); ActSafely(action); };
        }
        dialog.PopupCentered(new Vector2I(Math.Clamp((int)_screen.X - 32, 260, 560), Math.Clamp((int)_screen.Y - 48, 180, 420)));
    }

    private GodotObject AndroidServices() => _androidServices ?? throw new InvalidOperationException("The Android document service is unavailable in this build.");

    private void AndroidPlatformRequest(GDict request)
    {
        if (request.TryGetValue("platformSelection", out var selection))
        {
            var option = selection.AsGodotDictionary();
            string name = option["action"].AsString();
            int value = option["index"].AsInt32();
            if (name == "native_mix_audio")
            {
                AndroidServices().Call("setMixOtherAudio", value == 1);
                Act($"phone_applied:{name}:{value}");
                return;
            }
            _androidPreferences.SetValue("mobile", name, value);
            if (_androidPreferences.Save(AndroidPreferencesPath) != Error.Ok) throw new IOException("Could not save the mobile setting.");
            Act($"phone_applied:{name}:{value}");
            if (name == "native_orientation") ApplyAndroidOrientation();
            return;
        }
        switch (request["platformAction"].AsString())
        {
            case "native_restore_mobile_defaults":
                _androidPreferences.Clear();
                if (_androidPreferences.Save(AndroidPreferencesPath) != Error.Ok) throw new IOException("Could not save the mobile settings.");
                AndroidServices().Call("setMixOtherAudio", false);
                Act("phone_mobile_defaults_restored");
                ApplyAndroidOrientation();
                break;
            case "native_import_game_archive":
                AndroidServices().Call("openGameArchive");
                break;
            case "native_import_translation":
                string patch = Path.Combine(OS.GetCacheDir(), $"translation-{Guid.NewGuid():N}");
                AndroidServices().Call("openDocument", "patch", patch, 1_073_741_824L);
                break;
            case "native_import_save":
                AndroidServices().Call("openDocument", request["request"].AsString(), request["path"].AsString(), request["limit"].AsInt64());
                break;
            case "native_export_save":
                AndroidServices().Call("createDocument", request["request"].AsString(), request["path"].AsString());
                break;
            case "native_mao_release":
                OS.ShellOpen("https://github.com/MAO-TLs/white-album-2/releases/tag/v2.1.0");
                break;
        }
    }

    private void ImportAndroidGame()
    {
        if (_androidImportTarget != null || GameInstallBusy) return;
        string target = _launcher.PhoneResourceDirectory;
        RestoreAndroidEdition(target);
        string staged = target + ".importing";
        if (Directory.Exists(staged)) Directory.Delete(staged, true);
        var service = AndroidServices();
        _androidImportTarget = target;
        _launcher.SetAndroidImportBusy(true);
        service.Call("openTree", staged);
    }

    private bool ResetAndroidAppPreferences()
    {
        _androidPreferences.Clear();
        var services=_androidServices;
        if(services==null || !services.Call("resetProgressPreferences").AsBool())return false;
        _phonePreferences.Clear();
        ApplyAndroidOrientation();
        return true;
    }

    private void ReadAndroidResult()
    {
        if (_androidServices == null) return;
        string raw = _androidServices.Call("pollResult").AsString();
        if (raw.Length == 0) return;
        var result = Json.ParseString(raw).AsGodotDictionary();
        string request = result["request"].AsString();
        string status = result["status"].AsString();
        string path = result["path"].AsString();
        string message = result["message"].AsString();
        try
        {
            if (request == "game")
            {
                string target = _androidImportTarget;
                _androidImportTarget = null;
                _launcher.SetAndroidImportBusy(false);
                if (status == "done" && target != null && path == target + ".importing") FinishAndroidGameImport(path, target);
                else if (status == "error") Present("Game import failed", new GArray(), message);
            }
            else if(request=="game_archive")
            {
                if(status=="done" && int.TryParse(message,out int descriptor))ReceiveGameArchive(descriptor);
                else FinishGameArchivePicker(status=="error"?message:"");
            }
            else if (request == "patch")
            {
                if (status == "done") ActSafely("import_translation:" + path);
                else if (status == "error") ShowTranslations(message);
            }
            else ActSafely($"save_transfer:file:{status}:{request}");
        }
        catch (Exception error)
        {
            Present("Game import failed", new GArray(), error.Message);
        }
    }

    private void FinishAndroidGameImport(string staged, string target)
    {
        try
        {
            RestoreAndroidEdition(target);
            Wa2GameInstall.Publish(staged,target);
            _launcher.RecheckPhoneSetup(recheckArt: true);
        }
        finally
        {
            if (Directory.Exists(staged)) Directory.Delete(staged, true);
        }
    }

    internal static void RestoreAndroidEdition(string target)=>Wa2GameInstall.Restore(target);
}
