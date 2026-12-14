// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using System.Threading.Tasks;

public partial class Wa2Launcher : Control
{
    private LineEdit _directory;
    private OptionButton _language;
    private CheckButton _showTouchMenu;
    private Label _status;
    private Wa2AssetLoader _loader;
    private Wa2LaunchOptions _options;
    private bool _starting, _hasLanguageChoice, _loadedGameResources;
    private static bool UsesDocumentsEditions => OS.GetName() is "iOS" or "tvOS" or "Android";
    private readonly string[] _languages = { "ja", "zh-Hans", "en", "zh-Hant" };
    public string PhoneStatus => _status?.Text ?? "";
    public string PhoneResourceDirectory => _directory?.Text ?? "";
    public string PhoneLanguage => _language == null ? "en" : _languages[_language.Selected];
    private string InstalledLanguage =>
        System.IO.File.Exists(Path.Combine(PhoneResourceDirectory,"en.pak")) ||
        Wa2TranslationProfiles.IsSpecialFolder(PhoneResourceDirectory) && Wa2TranslationProfiles.List(PhoneResourceDirectory).Count > 0 ? "en" : "ja";
    public void PhonePlay() => Play();
    internal void PhoneOpenSavedGame() => PlayGame(directToTitle:true);
    public bool IsReloading { get; private set; }

    // Keep the app process and its native settings, but retire every old game
    // node before mounting a different script/font set. Never mutate live banks.
    public Task ReloadTranslation(bool resumePassage) => ReloadGame("en", resumePassage);
    public Task ReloadLanguage(string language) => ReloadGame(Wa2LaunchOptions.NormalizeLanguage(language), false);
    private async Task ReloadGame(string language, bool resumePassage)
    {
        if (IsReloading || _starting) return;
        IsReloading = true;
        var old = Wa2EngineMain.Engine;
        string previousLanguage = old == null ? PhoneLanguage : Wa2GameData.Current.Language;
        string previous = old == null ? "installed" : Wa2GameData.Current.TranslationId;
        int progressMode = old?.Prefs?.GetConfig(Wa2ChapterProgress.Preference) ?? 0;
        bool retired = false;
        try
        {
            var requested = new Wa2GameData(PhoneResourceDirectory, language);
            requested.ValidateArchives();
            if (language == "en" && requested.TranslationId != Wa2TranslationProfiles.SelectedId(PhoneResourceDirectory))
                throw new IOException("The selected patch is missing or changed. Import it again or select the installed patch.");
            if (resumePassage && (old == null || requested.SaveProfile != Wa2GameData.Current.SaveProfile))
                throw new InvalidDataException("This translation uses a separate save profile. Save your place and switch from the title screen.");
            if (resumePassage) old.GameSav.SaveTranslationResume();
            old?.Prefs?.Save();
            retired = true;
            await RetireGame(old);
            _language.Selected = Array.IndexOf(_languages, language);
            Play();
            var fresh = Wa2EngineMain.Engine ?? throw new IOException(PhoneStatus);
            // Initialize before the process loop can schedule a new opening.
            if (fresh.State == Wa2EngineMain.GameState.NONE) fresh.InitGame();
            if (previousLanguage != language && fresh.Prefs.GetConfig(Wa2ChapterProgress.Preference) != progressMode)
            {
                fresh.Prefs.SetConfig(Wa2ChapterProgress.Preference, progressMode);
                fresh.Prefs.Save();
            }
            if (resumePassage) { fresh.UiMgr.OpenGame(); fresh.GameSav.LoadTranslationResume(); }
            else fresh.SkipOpening();
        }
        catch (Exception failure)
        {
            GD.PrintErr("Translation reload failed: " + failure);
            // A checkpoint failure must leave the current scene alive.
            if (!retired) throw;
            // Keep a playable base and the atomic checkpoint if loading fails.
            await RetireGame(Wa2EngineMain.Engine);
            if (previousLanguage == "en") Wa2TranslationProfiles.Select(PhoneResourceDirectory, previous);
            _language.Selected = Array.IndexOf(_languages, previousLanguage);
            Play();
            var recovered = Wa2EngineMain.Engine;
            if (recovered != null)
            {
                if (recovered.State == Wa2EngineMain.GameState.NONE) recovered.InitGame();
                recovered.SkipOpening();
                if (resumePassage) { recovered.UiMgr.OpenGame(); recovered.GameSav.LoadTranslationResume(); }
            }
            throw;
        }
        finally { IsReloading = false; }
    }

    internal string FactoryResetRoot => Wa2UiInspection.Enabled
        ? Path.GetDirectoryName(Wa2UiInspection.LauncherConfig) : ProjectSettings.GlobalizePath("user://");
    internal bool FactoryResetReady { get; private set; }

    public async Task ReturnToPhoneSetup(Wa2EngineMain game,bool factoryReset=false)
    {
        await RetireGame(game);
        if(ReferenceEquals(Wa2EngineMain.Engine,game))Wa2EngineMain.Engine=null;
        Show();
        if(factoryReset)
        {
            PrepareFactoryReset();
            if(UsesDocumentsEditions)_directory.Text=Path.Combine(FactoryResetRoot,"Wa2Res");
            _hasLanguageChoice=false;
            _language.Selected=Array.IndexOf(_languages,InstalledLanguage);
            if(_showTouchMenu!=null)_showTouchMenu.ButtonPressed=true;
        }
        RefreshPhoneSetup();
    }

    private void PrepareFactoryReset()
    {
        try
        {
            Wa2FactoryReset.ClearShared(FactoryResetRoot);
            Wa2ControllerSettings.Forget();
            FactoryResetReady=true;
        }
        catch(Exception ex) when(ex is IOException or UnauthorizedAccessException)
        {
            FactoryResetReady=false;
            _phoneStorageWarning="Reset was interrupted. Close and reopen the app to finish.";
            GD.PushError("Could not finish clearing WA2 data: "+ex.Message);
        }
    }

    internal void ReportFactoryReset(bool done)
    {
        if(done)
        {
            Wa2FactoryReset.Finish(FactoryResetRoot);
            _phoneStorageWarning="App data reset. Your imported game files are still available.";
        }
        else _phoneStorageWarning="Reset was interrupted. Close and reopen the app to finish.";
        RefreshPhoneSetup();
    }

    private async Task RetireGame(Wa2EngineMain game)
    {
        if (!GodotObject.IsInstanceValid(game)) return;
        game.SetProcess(false);
        game.HideVideo();
        game.UiMgr.TitleMenu.CancelOpening();
        game.SoundMgr.StopAll();
        GetTree().CurrentScene = Wa2UiInspection.Enabled && GetParent() is SubViewport capture ? capture : this;
        game.GetParent()?.RemoveChild(game);
        game.QueueFree();
        await ToSignal(GetTree(), SceneTree.SignalName.ProcessFrame);
    }

    public override void _Ready()
    {
        string storageWarning = Wa2TvStorage.Restore();
        Callable.From(() => { Wa2RemoteNavigation.Ensure(GetTree().Root); Wa2TvStorage.Ensure(GetTree().Root); }).CallDeferred();
        bool embedded = Wa2UiMetrics.Embedded;
        int fontSize = Wa2UiMetrics.FontSize;
        var buttonSize = Wa2UiMetrics.ButtonSize;
        Theme = Wa2UiMetrics.CreateTheme();
        var margin = new MarginContainer();
        margin.SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        foreach (string edge in new[] { "left", "top", "right", "bottom" }) margin.AddThemeConstantOverride("margin_" + edge, 40);
        AddChild(margin);
        var box = new VBoxContainer { Alignment = BoxContainer.AlignmentMode.Center };
        box.AddThemeConstantOverride("separation", 16);
        margin.AddChild(box);
        var title = new Label { Text = "WHITE ALBUM 2", HorizontalAlignment = HorizontalAlignment.Center };
        title.AddThemeFontSizeOverride("font_size", fontSize + 12);
        box.AddChild(title);
        box.AddChild(new Label { Text = "Game data" });
        // On iOS the data lives in the app's Documents folder; typing a path only
        // raises a keyboard that covers half of a landscape iPhone.
        _directory = new LineEdit { Editable = !embedded };
        box.AddChild(_directory);
        if (embedded)
        {
            var editions = new HBoxContainer();
            box.AddChild(editions);
            foreach (var edition in new[] { ("Main game", "Wa2Res"), ("Special Contents", "Wa2SC") })
            {
                var button = new Button { Text = edition.Item1, SizeFlagsHorizontal = SizeFlags.ExpandFill,
                    CustomMinimumSize = buttonSize };
                button.Pressed += () => _directory.Text = Path.Combine(ProjectSettings.GlobalizePath("user://"), edition.Item2);
                editions.AddChild(button);
            }
        }
        var browse = new Button { Text = "Choose folder", CustomMinimumSize = buttonSize };
        browse.Pressed += Browse;
        box.AddChild(browse);
        // Sandboxed apps cannot read folders picked outside their container.
        if (embedded) browse.Hide();
        if (Wa2TvStorage.IsEnabled) _directory.Hide();
        _language = new OptionButton { CustomMinimumSize = buttonSize };
        foreach (string name in new[] { "日本語", "简体中文 · CK-GAL", "English · Installed patch", "繁體中文 · 需语言包" }) _language.AddItem(name);
        box.AddChild(_language);
        if (OS.GetName() is "iOS" or "macOS" || embedded)
        {
            _showTouchMenu = new CheckButton { Name = "ShowTouchMenu", Text = "Show corner menu",
                ButtonPressed = true, CustomMinimumSize = buttonSize };
            box.AddChild(_showTouchMenu);
        }
        // Play and the licence viewer share a row so the launcher fits 720 px at phone font sizes.
        var actions = new HBoxContainer();
        actions.AddThemeConstantOverride("separation", 16);
        box.AddChild(actions);
        var play = new Button { Text = "Play", CustomMinimumSize = buttonSize, SizeFlagsHorizontal = SizeFlags.ExpandFill };
        play.Pressed += Play;
        actions.AddChild(play);
        var licenses = new Button { Text = "Licenses", CustomMinimumSize = buttonSize };
        actions.AddChild(licenses);
        var licensePanel = new Wa2LicensePanel();
        licenses.Pressed += () => licensePanel.Open(licenses);
        _status = new Label { AutowrapMode = TextServer.AutowrapMode.WordSmart };
        _status.AddThemeFontSizeOverride("font_size", Wa2UiMetrics.SmallFontSize);
        box.AddChild(_status);
        AddChild(licensePanel);
        string documents = OS.GetName() is "iOS" or "tvOS" or "Android" ? ProjectSettings.GlobalizePath("user://") : OS.GetSystemDir(OS.SystemDir.Documents);
        string defaultDirectory = Path.Combine(documents, "Wa2Res");
        bool installRecoveryFailed=false;
        if (Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled)
        {
            foreach(string edition in new[]{"Wa2Res","Wa2SC"})
            {
                try { Wa2GameInstall.Restore(Path.Combine(PhoneInstallRoot,edition)); }
                catch(Exception ex) when(ex is IOException or UnauthorizedAccessException)
                {
                    installRecoveryFailed=true;
                    GD.PushWarning($"Could not recover {edition}: {ex.Message}");
                }
            }
        }
        bool pendingReset=(Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled) && Wa2FactoryReset.Pending(FactoryResetRoot);
        if(pendingReset)PrepareFactoryReset();
        var config = new ConfigFile();
        bool hasLauncherConfig = !pendingReset && config.Load(Wa2UiInspection.LauncherConfig) == Error.Ok;
        if (hasLauncherConfig)
        {
            defaultDirectory = config.GetValue("game", "directory", defaultDirectory).AsString();
            if (UsesDocumentsEditions)
                defaultDirectory = Path.Combine(documents, Path.GetFileName(Path.TrimEndingDirectorySeparator(defaultDirectory)));
        }
        if (_showTouchMenu != null) _showTouchMenu.ButtonPressed = config.GetValue("game", "show_touch_menu", true).AsBool();
        try
        {
            _options = Wa2LaunchOptions.Parse(OS.GetCmdlineUserArgs(), defaultDirectory);
            _directory.Text = _options.ResourceDirectory;
            _hasLanguageChoice = config.HasSectionKey("game", "language") || _options.HasLanguageOverride;
            string language = config.GetValue("game", "language", InstalledLanguage).AsString();
            if (_options.HasLanguageOverride) language = _options.Language;
            _language.Selected = Math.Max(0, Array.IndexOf(_languages, language));
            _language.ItemSelected += _ => _hasLanguageChoice = true;
            _status.Text = embedded
                ? "Add your game files to Wa2Res in this app’s Documents folder. Keep the IC and todokanai folders inside it.\nTap to advance • Swipe down for history • Use the corner menu for saves and settings"
                : "Choose your WHITE ALBUM 2 folder, including IC and todokanai. Your original game files stay unchanged.";
            if (Wa2TvStorage.IsEnabled) _status.Text += "\n使用 Mac 导入 Wa2Res／Wa2SC。方向键选择，Select 确认，Menu 打开游戏菜单。";
            if(installRecoveryFailed)
            {
                const string recoveryWarning="Could not restore a previous game installation. The backup was kept.";
                storageWarning=string.IsNullOrEmpty(storageWarning)?recoveryWarning:storageWarning+"\n"+recoveryWarning;
            }
            if (storageWarning.Length > 0) _status.Text += "\n" + Wa2MenuText.Message(storageWarning,PhoneLanguage=="ja");
            if(!pendingReset)_phoneStorageWarning=storageWarning;
            if (_options.AutoStart && !pendingReset) Callable.From(Play).CallDeferred();
        }
        catch (Exception ex) { _status.Text = ex.Message; }
        if (Wa2PhoneUi.IsEnabled)
        {
            // Older releases wrote both keys when Play was used. Revalidate
            // that saved installation, including its selected language, on launch.
            bool openSavedGame = (Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled) &&
                _options is { AutoStart: false } && hasLauncherConfig &&
                config.HasSectionKey("game", "directory") && config.HasSectionKey("game", "language");
            Hide();
            // The root is still adding this launcher while _Ready runs.
            // Wait until it is unlocked before attaching a sibling interface.
            Callable.From(() => {
                bool waitForPhoneLayout=openSavedGame && Wa2PhoneUi.IsNativeMobile;
                Wa2PhoneUi.Ensure(GetTree().Root,this,waitForPhoneLayout);
                if(openSavedGame && !waitForPhoneLayout)PhoneOpenSavedGame();
            }).CallDeferred();
        }
    }

    private void Browse()
    {
        var dialog = new FileDialog { FileMode = FileDialog.FileModeEnum.OpenDir, Access = FileDialog.AccessEnum.Filesystem,
            UseNativeDialog = true, Title = "Choose WHITE ALBUM 2 data" };
        AddChild(dialog);
        dialog.DirSelected += path => { _directory.Text = path; dialog.QueueFree(); };
        dialog.Canceled += dialog.QueueFree;
        dialog.PopupCenteredRatio(0.8f);
    }

    private void Play() => PlayGame(directToTitle: false);

    private void PlayGame(bool directToTitle)
    {
        // Multiple taps can be queued while the archives/scene are loading.
        // A second scene would retain the first singleton and play its own movie.
        if (_starting || GodotObject.IsInstanceValid(Wa2EngineMain.Engine) ||
            (Wa2PhoneUi.IsNativeMobile || Wa2UiInspection.Enabled) && Wa2FactoryReset.Pending(FactoryResetRoot)) return;
        _starting = true;
        _phoneLaunchError="";
        Wa2EngineMain game = null;
        try
        {
            if (_options?.SaveProbePhase != null && !OS.IsDebugBuild())
                throw new InvalidOperationException("--verify-save requires a debug build.");
            var data = new Wa2GameData(_directory.Text, _languages[_language.Selected]);
            data.Mount();
            if (_loader == null)
            {
                _loader = new Wa2AssetLoader();
                ResourceLoader.AddResourceFormatLoader(_loader, true);
            }
            // A remount refreshes fonts and other dependencies. The first
            // mount can follow Godot's normal shared dependency loading.
            var cacheMode=_loadedGameResources?ResourceLoader.CacheMode.IgnoreDeep:ResourceLoader.CacheMode.Reuse;
            _loadedGameResources=true;
            var scene = ResourceLoader.Load<PackedScene>("res://main.tscn", cacheMode:cacheMode);
            if (scene == null) throw new InvalidDataException("Cannot load game scene. Check the engine log.");
            game = scene.Instantiate<Wa2EngineMain>();
            game.ShowTouchMenu = _showTouchMenu?.ButtonPressed ?? true;
            Wa2UiInspection.AttachGame(GetTree(),game);
            GetTree().CurrentScene = Wa2UiInspection.Enabled ? game.GetParent() : game;
            // Only remember setup after the resources and progress have opened.
            game.InitGame();
            if (!directToTitle) SaveVerifiedSetup(data, game.ShowTouchMenu);
            _hasLanguageChoice = true;
            if (!string.IsNullOrEmpty(_options?.StartScript))
            {
                game.StartScript(_options.StartScript);
                game.UiMgr.OpenGame();
                GD.Print($"WA2 smoke: mounted {data.Language}, starting {_options.StartScript}, {Wa2Resource.FileDic.Count} resources.");
#if DEBUG
                if (_options.SaveProbePhase != null)
                    game.AddChild(new Wa2SavePersistenceProbe { Game = game, Phase = _options.SaveProbePhase });
#endif
            }
            bool resumed=false, resumeFailed=false;
            if (Wa2PhoneUi.IsEnabled && !IsReloading && string.IsNullOrEmpty(_options?.StartScript) && game.Prefs.GetConfig("auto_resume") == 1)
            {
                try { resumed=game.ResumeRecovery(); }
                catch(Exception ex) when(ex is IOException or InvalidDataException or UnauthorizedAccessException)
                {
                    GD.PushWarning("WA2 could not restore the launch checkpoint: "+ex.Message);
                    resumeFailed=true;
                    game.PersistenceNotice="Your last reading point could not be restored. You can continue from a numbered save.";
                }
            }
            bool mobileLaunch = (Wa2PhoneUi.IsEnabled || Wa2UiInspection.Enabled) && !IsReloading &&
                string.IsNullOrEmpty(_options?.StartScript);
            if (!resumed && (resumeFailed || (!mobileLaunch && (data.IsSpecialContents || directToTitle))))
                game.UiMgr.OpenTitleMenu();
            if(directToTitle && Wa2PhoneUi.IsNativeMobile)game.UiMgr.Transition.CoverStartup(resumed);
            Hide();
        }
        catch (Exception ex)
        {
            if (game != null)
            {
                GetTree().CurrentScene = Wa2UiInspection.Enabled && GetParent() is SubViewport capture ? capture : this;
                if (ReferenceEquals(Wa2EngineMain.Engine, game)) Wa2EngineMain.Engine = null;
                game.QueueFree();
            }
            if (!Wa2PhoneUi.IsEnabled) Show();
            _status.Text = ex.Message;
            string folder=Path.TrimEndingDirectorySeparator(PhoneResourceDirectory);
            _phoneLaunchError=folder.Length==0?ex.Message:ex.Message.Replace(folder+Path.DirectorySeparatorChar,"",StringComparison.OrdinalIgnoreCase);
            RefreshPhoneSetup();
            GD.PrintErr("WA2 launch failed: " + _phoneLaunchError);
            if (_loader != null) { ResourceLoader.RemoveResourceFormatLoader(_loader); _loader.Dispose(); _loader = null; }
        }
        finally { _starting = false; }
    }

    private void SaveVerifiedSetup(Wa2GameData data, bool showTouchMenu)
    {
        var config = new ConfigFile();
        // An update may move the app's container. Persist the edition name on
        // Apple mobile platforms so the next launch resolves it in Documents.
        config.SetValue("game", "directory", UsesDocumentsEditions
            ? Path.GetFileName(Path.TrimEndingDirectorySeparator(data.Directory)) : data.Directory);
        config.SetValue("game", "language", data.Language);
        if (_showTouchMenu != null) config.SetValue("game", "show_touch_menu", showTouchMenu);
        string path=ProjectSettings.GlobalizePath(Wa2UiInspection.LauncherConfig);
        string pending=path+".pending";
        Error saveError=config.Save(pending);
        if (saveError != Error.Ok) throw new IOException($"Cannot save launcher settings: {saveError}");
        System.IO.File.Move(pending,path,true);
    }
}
