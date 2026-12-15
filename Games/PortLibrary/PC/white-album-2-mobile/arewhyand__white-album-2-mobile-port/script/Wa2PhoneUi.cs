// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Linq;
using System.Runtime.InteropServices;
using System.Text;
using GDict = Godot.Collections.Dictionary;
using GArray = Godot.Collections.Array;

// Godot supplies shared reading/choice/menu scenes; UIKit retains accessibility,
// remaining mobile extras and platform services. Story/save commands
// remain in the existing engine; native callbacks drain on the Godot thread.
public partial class Wa2PhoneUi : Node
{
    // The debug-only mode exercises the actual launcher lifecycle without UIKit.
    internal static bool IsNativeMobile => OS.GetName() is "iOS" or "Android";
    public static bool IsEnabled => IsNativeMobile ||
        (OS.IsDebugBuild() && OS.GetEnvironment("WA2_NATIVE_UI_TEST") == "1");
    [DllImport("__Internal")] private static extern void wa2_phone_start();
    [DllImport("__Internal")] private static extern void wa2_phone_update([MarshalAs(UnmanagedType.LPUTF8Str)] string state);
    [DllImport("__Internal")] private static extern void wa2_phone_present([MarshalAs(UnmanagedType.LPUTF8Str)] string state);
    [DllImport("__Internal")] private static extern IntPtr wa2_phone_poll();
    [DllImport("__Internal")] private static extern IntPtr wa2_phone_metrics(ref ulong revision);
    [DllImport("__Internal")] private static extern void wa2_phone_free(IntPtr pointer);
    private Wa2Launcher _launcher;
    private Control _modal;
    private string _last = "";
    private bool _hidden;
    private bool _legacyUi;
    private bool _noticeActive, _noticeOwnsPause;
    private double _elapsed;
    private ulong _metricsRevision;
    private GDict _latestLayout;
    private Action<string> _setupActions;
    private Vector2 _screen;
    private Rect2 _safeArea;
    private Wa2PhoneStage _stage;
    public Wa2MobileDock SharedDock {get;private set;}
    public Wa2MobileReader SharedReader {get;private set;}
    public Wa2MobileChoices SharedChoices {get;private set;}
    public Wa2MobileCaption SharedCaption {get;private set;}
    internal Wa2Button SharedMovieSkip {get;private set;}
    private Vector2? _moviePressOrigin;
    private (Vector2 Point, ulong Time)? _firstMovieTap;
    private (int Device,ulong Time,(Wa2EngineMain.GameState State,int Request) Media)? _controllerMoviePress,_firstControllerMovieTap;
    private ulong _moviePressStarted;
    private const ulong MovieTapInterval=450;
    private Rect2 _movieSkipLayout;
    private (Wa2EngineMain.GameState State,int Request) _movieSkipMedia;
    private GDict _theme;
    private bool _fullPhoneTheme;
    private bool _reloading;
    private bool _factoryResetRequested;
    private bool _openSavedGameWhenReady;
    private ulong _nextUiBootstrap;
    private double _musicElapsed;
    private float _musicLevel;
    private ulong _layoutGameId;

    public static void Ensure(Window root, Wa2Launcher launcher,bool openSavedGameWhenReady=false)
    {
        if (root.GetNodeOrNull("PhoneUi") != null) return;
        if (OS.GetName() == "iOS") NativeLibrary.SetDllImportResolver(typeof(Wa2PhoneUi).Assembly,
            (name, assembly, path) => name == "__Internal" ? NativeLibrary.GetMainProgramHandle() : IntPtr.Zero);
        root.AddChild(new Wa2PhoneUi { Name = "PhoneUi", _launcher = launcher, ProcessPriority = 1000,
            _openSavedGameWhenReady=openSavedGameWhenReady });
    }

    public override void _Ready()
    {
        if (OS.GetName() == "Android") { InitializeAndroid(); CompleteFactoryReset(); return; }
        if (OS.GetName() != "iOS") { CompleteFactoryReset(); return; }
        DisplayServer.ScreenSetOrientation(DisplayServer.ScreenOrientation.Sensor);
        wa2_phone_start();
    }

    private static string ReadNative(IntPtr pointer)
    {
        if (pointer == IntPtr.Zero) return "";
        try { return Marshal.PtrToStringUTF8(pointer) ?? ""; }
        finally { wa2_phone_free(pointer); }
    }

    public override void _Process(double delta)
    {
        if(GameInstallBusy)UpdateGameInstall();
        if (OS.GetName() == "Android") { ProcessAndroid(delta); return; }
        if (OS.GetName() != "iOS") return;
        // Never access UIKit objects directly from the game thread.
        for (int n = 0; n < 16; n++)
        {
            string action = ReadNative(wa2_phone_poll());
            if (action.Length == 0) break;
            ActSafely(action);
        }
        if (_reloading) return;
        _elapsed += delta;
        if (_elapsed < 1.0 / 60) return;
        double frameElapsed = _elapsed;
        _elapsed = 0;
        string metrics = ReadNative(wa2_phone_metrics(ref _metricsRevision));
        if (metrics.Length > 0) _latestLayout = Json.ParseString(metrics).AsGodotDictionary();
        if (_latestLayout == null)
        {
            ulong now=Time.GetTicksMsec();
            if (now>=_nextUiBootstrap) { _nextUiBootstrap=now+250; wa2_phone_start(); }
            return;
        }
        CompleteFactoryReset();
        var game = Wa2EngineMain.Engine;
        game?.TickRecovery(frameElapsed);
        GDict layout = _latestLayout;
        if(_openSavedGameWhenReady)
        {
            if (layout.TryGetValue("width",out var initialWidth) && initialWidth.AsDouble()>0 &&
                layout.TryGetValue("height",out var initialHeight) && initialHeight.AsDouble()>0)
            {
                ApplyViewportSize(new Vector2(initialWidth.AsSingle(),initialHeight.AsSingle()));
                _openSavedGameWhenReady=false;
                Callable.From(_launcher.PhoneOpenSavedGame).CallDeferred();
            }
            return;
        }
        _voiceOver=layout.TryGetValue("voiceOver",out var accessibility)&&accessibility.AsBool();
        if (layout.Count > 0) Layout(layout, game);
        _musicElapsed += frameElapsed;
        bool meterVisible = _modal != null && layout.TryGetValue("musicMeter", out var meter) && meter.AsBool();
        if (!meterVisible) _musicLevel = 0;
        else if (_musicElapsed >= 1.0 / 12) {
            _musicElapsed = 0;
            _musicLevel = MathF.Round((game?.SoundMgr.MenuMusicLevel() ?? 0) * 32) / 32;
        }
        bool title = game?.State == Wa2EngineMain.GameState.TITLE;
        if (_returnReplayPage >= 0 && title && _modal == null) {
            int page = _returnReplayPage; _returnReplayPage = -1;
            game.UiMgr.SceneReplayMenu._pageNum=page;
            game.UiMgr.TitleMenu.OnSceneReplayButtonDown();
        }
        if (_legacyUi && game?.UiMgr.UiQueue.Count > 0 && (game.UiMgr.UiQueue.Peek() == game.UiMgr.TitleMenu || game.UiMgr.UiQueue.Peek() == game.AdvMain)) _legacyUi = false;
        bool movie = game?.IsMovieActive == true;
        bool story = game?.State == Wa2EngineMain.GameState.GAME && !movie;
        if(game!=null && game.UiMgr.Transition.Opacity<=0 && !movie)
            EnsurePhoneTheme(_voiceOver || title && !UsesSharedTitle(game));
        if (game?.PersistenceNotice != null && _modal == null && (story || title))
        {
            string notice = game.PersistenceNotice; game.PersistenceNotice = null;
            Present("Progress recovery", new GArray(), notice);
        }
        if (game != null) HideLegacyReader(game);
        var choices = new GArray();
        if (story && game.AdvMain.SelectMessageContainer.Visible)
            for (int i = 0; i < game.SelectItems.Count; i++)
                choices.Add(Row(Clean(game.SelectItems[i].Text), "choice:" + i, enabled: game.AdvMain.CanSelectChoice(i)));
        var marker = new GArray();
        if (story && game.AdvMain.WaitSprite.SpriteFrames.GetFrameTexture(game.AdvMain.WaitSprite.Animation,
            game.AdvMain.WaitSprite.Frame) is AtlasTexture atlas)
            marker = new GArray { atlas.Region.Position.X, atlas.Region.Position.Y, atlas.Region.Size.X, atlas.Region.Size.Y };
        var dockTouchRect=SharedDock?.AcceptsInput==true?SharedDock.TouchRect:default;
        bool nativeReader=story && (_voiceOver || SharedReader?.Visible!=true && !_legacyUi);
        bool nativeBook=nativeReader && !game.NovelMode && layout.TryGetValue("fullScreenText",out var book) && book.AsBool();
        var displayedText=nativeBook?SharedReader?.Body??game.AdvMain.TextLabel:game?.AdvMain.TextLabel;
        var nativeBookRect=nativeBook && SharedReader?.FullPage==true ? SharedReader.InputRect : default;
        var state = new GDict {
            ["mode"] = game==null ? (_launcher.SharedPhoneSetupVisible?"legacy":"launcher") :
                (_legacyUi || game.UiMgr.Transition.Busy || title && UsesSharedTitle(game)) ? "legacy" :
                movie ? "movie" : title ? "title" : story ? "story" : "opening",
            ["opening"] = IsOpening(game),
            ["movieState"] = (int)(game?.State ?? Wa2EngineMain.GameState.NONE),
            ["movieRevision"] = game?.MovieRequestRevision ?? 0,
            ["nativeBookRect"] = nativeBookRect.HasArea() ? new GArray {nativeBookRect.Position.X,nativeBookRect.Position.Y,nativeBookRect.Size.X,nativeBookRect.Size.Y} : new GArray(),
            ["specialsUnlocked"] = game?.SpecialsUnlocked == true,
            ["skippableVideo"] = CanUseMovieSkip(game),
            ["sharedMovieSkipRect"] = SurfaceRect(SharedMovieSkip),
            ["theme"] = _theme ?? new GDict(),
            ["sharedDock"] = SharedDock?.Visible == true,
            ["scriptedSequence"] = game?.DemoMode == true,
            ["sharedReader"] = SharedReader?.Visible == true,
            ["tapAnywhere"] = game?.Prefs.GetConfig("reader_tap_anywhere")==1,
            ["sharedChoices"] = SharedChoices?.Visible == true,
            ["sharedCaption"] = !_voiceOver && SharedCaption!=null,
            ["sharedChoiceRect"] = SharedChoices?.Visible == true ? new GArray {SharedChoices.InputRect.Position.X,SharedChoices.InputRect.Position.Y,SharedChoices.InputRect.Size.X,SharedChoices.InputRect.Size.Y} : new GArray(),
            ["sharedReaderRect"] = SharedReader?.AcceptsInput == true ? new GArray {SharedReader.TouchRect.Position.X,SharedReader.TouchRect.Position.Y,SharedReader.TouchRect.Size.X,SharedReader.TouchRect.Size.Y} : new GArray(),
            ["sharedDockRect"] = SharedDock?.Visible == true ? new GArray {SharedDock.InputRect.Position.X,SharedDock.InputRect.Position.Y,SharedDock.InputRect.Size.X,SharedDock.InputRect.Size.Y} : new GArray(),
            ["sharedDockTouchRect"] = dockTouchRect.HasArea() ? new GArray {dockTouchRect.Position.X,dockTouchRect.Position.Y,dockTouchRect.Size.X,dockTouchRect.Size.Y} : new GArray(),
            ["sharedDockRecoveryRect"] = SharedDock?.RecoveryRect is Rect2 recovery && recovery.HasArea()
                ? new GArray {recovery.Position.X,recovery.Position.Y,recovery.Size.X,recovery.Size.Y} : new GArray(),
            ["read"] = game?.HasReadMessage ?? false,
            ["novel"] = game?.NovelMode ?? false,
            ["fullPageCaptionClearance"] = Wa2MobileReader.FullPageCaptionClearance,
            ["portraitDockOffset"] = Wa2PhoneOptions.PortraitOffset(game?.Prefs,"portrait_dock_y",true,18),
            ["portraitReaderOffset"] = Wa2PhoneOptions.PortraitOffset(game?.Prefs,"portrait_reader_y",true,36),
            ["windowOpacity"] = game == null ? 0.8f : game.Prefs.GetConfig(game.BgInfo.Type == 1 ? "win_alpha_vis" : "win_alpha") / 256f,
            ["novelOpacity"] = game == null ? 0.5f :
                game.NovelMode ? game.Prefs.GetConfig("win_alpha_novel") / 256f : game.Prefs.FullPageTint,
            ["dockOpacity"] = game == null ? 1f : game.Prefs.GetConfig("win_alpha_command") / 256f,
            ["readerHold"] = story && !game.IsMovieActive && !game.DemoMode,
            ["readerSpacing"] = game?.Prefs.GetConfig("reader_spacing") ?? 1,
            ["confirmDialogs"] = game?.Prefs.GetConfig("yes_no") != 0,
            ["marker"] = marker, ["markerPage"] = game?.AdvMain.WaitSprite.Animation == "page2" ? "page_02" : "page_01",
            ["opacity"] = story ? game.AdvMain.Modulate.A * (game.NovelMode ? game.AdvMain.TextLabel.Modulate.A : 1f) : 1f,
            ["text"] = nativeReader ? displayedText.VisiblePlainText : "",
            ["glyphAlpha"] = nativeReader ? new GArray(displayedText.VisibleGlyphAlpha.Select(a => Variant.From(a))) : new GArray(),
            ["markerOpacity"] = story && game.AdvMain.WaitSprite.Visible ? game.AdvMain.WaitSprite.Modulate.A : 0,
            ["bookPrefix"] = nativeBook ? SharedReader?.BookPrefix ?? "" : "",
            ["speaker"] = nativeReader ? (nativeBook ? SharedReader?.BookSpeaker ?? "" : game.AdvMain.NameLabel.VisiblePlainText) : "",
            ["caption"] = game?.SubtitleMgr.TextLabel.Text ?? "",
            ["visible"] = story && !game.AdvMain.WaitingForChoicePassage && !game.AdvMain.SelectMessageContainer.Visible && game.AdvMain.Visible && game.AdvMain.Modulate.A > 0.1f && !_hidden,
            ["choices"] = choices, ["auto"] = game?.AutoMode ?? false, ["skipping"] = game != null && (game.SkipMode || game.Skipping),
            ["readerHidden"] = _hidden, ["recomposed"] = _stage?.Recomposed ?? false,
            ["readerTop"] = _stage?.ReaderTop ?? 0,
            ["waiting"] = game?.AdvMain.State == Wa2AdvMain.AdvState.WAIT_CLICK,
            ["status"] = game==null ? _launcher.NativeInstallStatus(_launcher.PhoneStatus) : "",
            ["installBusy"] = game==null && GameInstallBusy,
            ["canCancelInstall"] = game==null && _gameInstall!=null && !VolatileInstallChecking,
            ["canSave"] = CanSave(game), ["canQuickLoad"] = game != null && ReaderSaveStore.HasCandidate(ProjectSettings.GlobalizePath(game.SavPath + "quick.sav"))
        };
        state["replay"]=(game?.ReplayMode??0)>0;
        state["music"] = new GDict { ["index"] = Array.IndexOf(Wa2Def.BgmSlot, game?.SoundMgr.MenuMusicTrack ?? -1),
            ["level"] = _musicLevel };
        string json = Json.Stringify(state);
        if (json != _last) { _last = json; wa2_phone_update(json); }
    }

    private void EnsurePhoneTheme(bool full)
    {
        if(_theme!=null && (!full || _fullPhoneTheme))return;
        _fullPhoneTheme=full;
        try { _theme=Wa2PhoneTheme.Export(tapOnly:!full); }
        catch(Exception ex) { GD.PushWarning("Phone theme unavailable: "+ex.Message); _theme??=new GDict(); }
    }

    internal static bool StartsBookSpeakerRun(string speaker,ref string previous)
    {
        speaker=speaker.Trim();
        bool begins=speaker.Length>0 && !string.Equals(speaker,previous,StringComparison.Ordinal);
        previous=speaker;
        return begins;
    }

    public static string BuildReadingPrefix(System.Collections.Generic.IReadOnlyList<BacklogEntry> entries,int first=-1,int firstSegment=0)
    {
        var text = new StringBuilder();
        string previousSpeaker="";
        bool joinsPrevious=false;
        for (int n = first<0?Math.Max(0,entries.Count-51):first; n < entries.Count - 1; n++)
        {
            string line = Clean(entries[n].Text ?? "", entries[n].Segment, n==first?firstSegment:0);
            if (line.Length == 0) continue;
            string speaker = Clean(entries[n].Name ?? "");
            if (StartsBookSpeakerRun(speaker,ref previousSpeaker)) text.Append(speaker).Append(":\n");
            text.Append(joinsPrevious?line.Trim():line.TrimEnd());
            joinsPrevious=entries[n].JoinsNextInBook;
            text.Append(joinsPrevious?" ":"\n\n");
        }
        return text.ToString();
    }

    internal static Rect2 ResolvePhoneSafeArea(Vector2 size,Rect2 reported,bool phone)
    {
        var window=new Rect2(Vector2.Zero,size);
        var safe=window.Intersection(reported);
        if(!safe.HasArea())safe=window;
        if(!phone || size.X<=size.Y)return safe;
        // Window and child insets can briefly disagree during rotation. Reserve
        // both ends of a wide iPhone in either direction, including when the
        // first landscape frame reports only the smaller side inset.
        float side=Math.Max(safe.Position.X,size.X-safe.End.X);
        if(size.X>=size.Y*2)side=Math.Max(side,64);
        float width=size.X-2*side;
        return width>0?new Rect2(side,safe.Position.Y,width,safe.Size.Y):safe;
    }

    private void ApplyViewportSize(Vector2 size)
    {
        if (_screen == size) return;
        _screen = size;
        GetTree().Root.ContentScaleSize = new Vector2I((int)size.X, (int)size.Y);
        GetTree().Root.ContentScaleMode = Window.ContentScaleModeEnum.CanvasItems;
        GetTree().Root.ContentScaleAspect = Window.ContentScaleAspectEnum.Ignore;
    }

    private void Layout(GDict metrics, Wa2EngineMain game)
    {
        var size = new Vector2((float)metrics["width"].AsDouble(), (float)metrics["height"].AsDouble());
        if (size.X <= 0 || size.Y <= 0) return;
        if(metrics.TryGetValue("phonePreferences",out var phonePrefs))_phonePreferences=phonePrefs.AsGodotDictionary();
        _systemLowPower=metrics.TryGetValue("systemLowPower",out var systemPower) && systemPower.AsBool();
        bool lowPower=LowPowerActive;
        ApplyViewportSize(size);
        float Edge(string key) => metrics.TryGetValue(key,out var edge) ? (float)edge.AsDouble() : 0;
        float left=Edge("safeLeft"),right=Edge("safeRight"),topInset=Edge("safeTop"),bottom=Edge("safeBottom");
        var reportedSafe = new Rect2(left,topInset,size.X-left-right,size.Y-topInset-bottom);
        var safe=ResolvePhoneSafeArea(size,reportedSafe,
            metrics.TryGetValue("phone",out var phone) && phone.AsBool());
        if (game == null)
        {
            _screen=size;_safeArea=safe;
            _setupActions??=ActSafely;
            string buildLabel = metrics.TryGetValue("buildLabel",out var build) ? build.AsString() : "";
            _launcher.ConfigurePhoneSetup(size,safe,!_voiceOver,_setupActions,buildLabel);
            return;
        }
        int keyboardPixels=DisplayServer.HasFeature(DisplayServer.Feature.VirtualKeyboard)
            ? DisplayServer.VirtualKeyboardGetHeight() : 0;
        int windowPixels=keyboardPixels>0 ? DisplayServer.WindowGetSize().Y : 0;
        game.UiMgr.MobileKeyboardTop=keyboardPixels>0 && windowPixels>0
            ? Math.Max(0,size.Y*(1-keyboardPixels/(float)windowPixels)) : null;
        bool settingsOpen=game.UiMgr.UiQueue.Contains(game.UiMgr.OptionsMenu) ||
            metrics.TryGetValue("settingsMenu",out var settingsMenu) && settingsMenu.AsBool();
        if(settingsOpen && game.UiMgr.MobileLowPowerActive!=lowPower)_refreshPowerSettings=true;
        game.UiMgr.MobileLowPowerActive=lowPower;
        game.SetMobileIdleRendering(lowPower && !game.IsMovieActive);
        game.UiMgr.MobileMotionEnabled=!lowPower && (!metrics.TryGetValue("motionEnabled",out var motion) || motion.AsBool());
        game.UiMgr.MobileMotionScale=metrics.TryGetValue("motionScale",out var strength) ? Mathf.Clamp(strength.AsSingle(),.5f,2f) : 1;
        game.UiMgr.TitleMenu.ApplyMobileMotion();
        if(_layoutGameId!=game.GetInstanceId())
        {
            _layoutGameId=game.GetInstanceId();
            game.SetAnchorsAndOffsetsPreset(Control.LayoutPreset.TopLeft);
        }
        game.Size = new Vector2(1280, 720);
        game.Position = new Vector2((float)metrics["x"].AsDouble(), (float)metrics["y"].AsDouble());
        game.Scale = Vector2.One * ((float)metrics["artWidth"].AsDouble() / 1280f);
        if (size.Y > size.X && game.State == Wa2EngineMain.GameState.LOGO)
            game.Position = (size - game.Size * game.Scale) / 2;
        if(game.State==Wa2EngineMain.GameState.GAME && !game.IsMovieActive && size.Y>size.X)
        {
            float offset=Wa2PhoneOptions.PortraitOffset(game.Prefs,"portrait_scene_y",true,44);
            if(offset!=0)
                game.Position=new Vector2(game.Position.X,Mathf.Clamp(game.Position.Y+offset,safe.Position.Y,
                    Math.Max(safe.Position.Y,safe.End.Y-720*game.Scale.Y)));
        }
        bool layeredScene=game.State==Wa2EngineMain.GameState.GAME && !game.IsMovieActive && game.BgInfo.Type!=1 && !game.UiMgr.UICalender.Visible && !Wa2PhoneStage.HasIllustration(game);
        bool experimental=size.Y>size.X && metrics.TryGetValue("portraitReflow",out var composition) && composition.AsBool();
        var hudArt=new Rect2(game.Position,game.Size*game.Scale);
        if(layeredScene && !experimental) {
            var scene=game.Prefs.Placement.Transform(hudArt,safe,size,"scene");
            game.Position=scene.Position;
            game.Scale=scene.Size/game.Size;
        }
        game.UiMgr.UICalender.ConfigureMobileViewport(size);
        if (_stage == null) { _stage = new Wa2PhoneStage(); AddChild(_stage); }
        if(LayoutSample!=null){
            experimental=size.Y>size.X && (LayoutSample.PreviewPortraits??experimental);
            LayoutSample.Arrange(game,size,safe,hudArt,experimental);
            layeredScene=true;
        }
        bool softBackdrop=metrics.TryGetValue("softBackdrop", out var backdrop) && backdrop.AsBool();
        bool winterBackdrop=metrics.TryGetValue("winterBackdrop", out var winter) && winter.AsBool();
        _stage.Configure(game, size,topInset,
            experimental:metrics.TryGetValue("portraitReflow", out var reflow) && reflow.AsBool(),
            softBackdrop:softBackdrop,winterBackdrop:winterBackdrop);
        game.UiMgr.SetArtworkBackdrop(softBackdrop,winterBackdrop);
        game.UiMgr.OptionsMenu.PhoneSettings=this;
        UpdateMenuViewport(size,safe);
        // VoiceOver owns the accessible native dock along with the reader.
        // Its buttons must not lose their hit area to the canvas controls.
        bool accessible=metrics.TryGetValue("voiceOver",out var voiceOver) && voiceOver.AsBool();
        bool sheetCoversDock=_modal!=null && !(_modal==SharedExtras && game.UiMgr.UiQueue.Contains(game.UiMgr.OptionsMenu));
        ConfigureSharedDock(game,size,safe,hudArt,_hidden || sheetCoversDock && !game.Prefs.Placement.Editing || accessible);
        bool bookMode=metrics.TryGetValue("fullScreenText",out var fullText) && fullText.AsBool();
        float readerFont=metrics.TryGetValue("readerFont",out var font) ? font.AsSingle() : 19;
        ConfigureSharedReader(game,size,safe,hudArt,readerFont,_hidden || accessible,bookMode);
        ConfigureSharedChoices(game,size,safe,_hidden || _modal!=null || accessible,readerFont);
        GetTree().Root.GetNodeOrNull<Wa2RemoteNavigation>("RemoteNavigationLayer/RemoteNavigation")?.UsePhoneUi(this);
        ConfigureSharedMovieSkip(game,size,accessible);
        _hudEditor?.Arrange(size,safe,experimental,layeredScene && (!experimental || LayoutSample!=null || _stage.MovableCast),SharedReader.ReaderLayout);
        _hudEditor?.ArrangeChoicePreview(LayoutSample?.SceneFrame??ChoiceArtwork(game,safe),SharedDock.DefaultTop,readerFont);
        game.UiMgr.Transition.RevealStartup();
        game.UiMgr.OptionsMenu.MobileTitleRequested-=RequestReturnToTitle;
        game.UiMgr.OptionsMenu.MobileTitleRequested+=RequestReturnToTitle;
        if(!settingsOpen)_refreshPowerSettings=false;
        else if(_refreshPowerSettings && (SharedExtras==null ||
                !SharedExtras.PageTransitionBusy && !SharedExtras.AnimationPlayer.IsPlaying() &&
                game.UiMgr.UiQueue.TryPeek(out var top) && top==SharedExtras))
        {
            _refreshPowerSettings=false;
            ShowSettings();
        }
    }

    internal Vector2 ControllerViewport=>_screen;
    internal Rect2 ControllerSafeArea=>_safeArea;
    internal bool ControllerOwnsCanvas=>!_voiceOver && !_noticeActive && (_modal==null || _modal==SharedExtras);
    internal Control ControllerSetupScope=>_launcher?.SharedPhoneSetupVisible==true?_launcher.SetupControllerScope:null;
    internal Wa2HudEditor ControllerHudEditor=>_hudEditor?.IsVisibleInTree()==true?_hudEditor:null;
    internal bool HasHudEditor=>_hudEditor!=null;
    internal void ControllerReturnToTitle()=>RequestReturnToTitle();
    internal void ControllerSkip()=>Act("skip",false);
    internal void ControllerAdvance(Wa2EngineMain game)
    {
        Act("advance",false);
    }

    internal bool HandleControllerMovie(Wa2EngineMain game,int device,JoyButton? button=null,bool pressed=false)
    {
        if(game==null || !IsOpening(game) && !game.IsMovieActive)
        {
            _controllerMoviePress=_firstControllerMovieTap=null;
            return false;
        }
        if(button!=Wa2ControllerSettings.Button(Wa2ControllerAction.Confirm))return true;
        if(!CanUseMovieSkip(game))
        {
            _controllerMoviePress=_firstControllerMovieTap=null;
            return true;
        }
        var media=MovieSkipMedia(game);
        ulong now=Time.GetTicksMsec();
        if(pressed){_controllerMoviePress=(device,now,media);return true;}
        var press=_controllerMoviePress;
        _controllerMoviePress=null;
        if(press is not { } start || start.Device!=device || start.Media!=media || now-start.Time>MovieTapInterval)
        {
            _firstControllerMovieTap=null;
            return true;
        }
        if(_firstControllerMovieTap is { } first && first.Media==media && first.Device==device && now-first.Time<=MovieTapInterval)
        {
            _firstControllerMovieTap=null;
            Act("skip_movie",false);
        }
        else _firstControllerMovieTap=(device,now,media);
        return true;
    }

#if DEBUG
    internal Wa2PhoneStage InspectSceneLayout(Wa2EngineMain game,GDict metrics)
    {
        // On iPhone the acknowledged setting is also published in UIKit's
        // layout metrics. Supply that field from the inspection preference.
        metrics["portraitReflow"]=PhonePreference("native_scene_layout")==1;
        Layout(metrics,game);
        return _stage;
    }
#endif

    public void ConfigureSharedDock(Wa2EngineMain game,Vector2 size,Rect2 safe,Rect2 art,bool hidden=false)
    {
        if(SharedDock==null || !GodotObject.IsInstanceValid(SharedDock)) {SharedDock=new Wa2MobileDock{Name="MobileReadingDock"};game.UiMgr.AddChild(SharedDock);SharedDock.Initialize(game,command=>Act(command,false));}
        float left=Math.Max(art.Position.X,safe.Position.X),right=Math.Min(art.End.X,safe.End.X);
        SharedDock.Configure(size,safe,new Rect2(left,0,right-left,size.Y),new Vector2(art.Position.X,art.End.X),hidden);
    }

    public void ConfigureSharedReader(Wa2EngineMain game,Vector2 size,Rect2 safe,Rect2 art,float font=19,bool hidden=false,bool book=false)
    {
        game.UiMgr.SetMobileReaderFont(font);
        game.AdvMain.UseContinuousReading=book && !game.NovelMode;
        if(SharedReader==null || !GodotObject.IsInstanceValid(SharedReader))
        {
            SharedReader=new Wa2MobileReader{Name="MobileDialogue"};
            game.UiMgr.AddChild(SharedReader);
            SharedReader.Initialize(game,()=>Act("advance",false),()=>Act("history",false),StartReaderHold);
            // Full-page shading belongs below the dock, not over its icons.
            if(SharedDock!=null)game.UiMgr.MoveChild(SharedReader,SharedDock.GetIndex());
        }
        if(SharedCaption==null || !GodotObject.IsInstanceValid(SharedCaption))
        {SharedCaption=new Wa2MobileCaption{Name="MobileCaption"};game.UiMgr.AddChild(SharedCaption);SharedCaption.Initialize(game);}
        bool choosing=!game.IsMovieActive && game.AdvMain.SelectMessageContainer.Visible;
        var readerLayout=_hudEditor?.ReaderPreview??(game.NovelMode?Wa2ReaderLayout.Scripted:
            book?Wa2ReaderLayout.Book:Wa2ReaderLayout.Dialogue);
        bool fullPage=!choosing && !game.IsMovieActive && readerLayout!=Wa2ReaderLayout.Dialogue;
        // Hiding the reading HUD must not discard supplementary spoken text.
        // VoiceOver retains the native caption; menus suppress both paths.
        bool nativeSheet=_modal!=null && SharedExtras==null;
        bool captionHidden=_voiceOver || nativeSheet;
        float dockTop=SharedDock?.DefaultTop ?? safe.End.Y-80;
        SharedReader.Configure(size,safe,art,dockTop,readerLayout,font,hidden || nativeSheet,SharedDock?.ReaderAnchorTop,SharedDock?.DialogueDockTop);
        Rect2? choiceBand=choosing?Wa2MobileCaption.ChoiceBand(size,safe,ChoiceArtwork(game,safe),dockTop):null;
        SharedCaption.Configure(safe,art,dockTop,SharedReader,fullPage,captionHidden,choiceBand);
    }

    public void ConfigureSharedChoices(Wa2EngineMain game,Vector2 size,Rect2 safe,bool hidden=false,float readerFont=19)
    {
        if(SharedChoices==null || !GodotObject.IsInstanceValid(SharedChoices))
        {SharedChoices=new Wa2MobileChoices{Name="MobileChoices"};game.UiMgr.AddChild(SharedChoices);SharedChoices.Initialize(game);}
        var scene=ChoiceArtwork(game,safe);
        float dockTop=SharedDock?.DefaultTop??safe.End.Y-80;
        SharedChoices.Configure(size,safe,dockTop,hidden,scene,readerFont,
            Wa2MobileCaption.ChoiceBand(size,safe,scene,dockTop),SharedCaption?.OccupiesChoiceBand==true);
    }
    private Rect2 ChoiceArtwork(Wa2EngineMain game,Rect2 safe)
    {
        if(_stage?.Recomposed==true)return safe;
        var scene=new Rect2(game.Position,game.Size*game.Scale);
        var visibleScene=safe.Intersection(scene);
        // A customized scene can be moved or shrunk out of the usable area.
        // Keep route choices reachable without moving the player's artwork.
        const float minimumChoiceWidth=160,minimumChoiceHeight=64;
        return visibleScene.Size.X>=Math.Min(safe.Size.X,minimumChoiceWidth) &&
            visibleScene.Size.Y>=Math.Min(safe.Size.Y,minimumChoiceHeight)?scene:safe;
    }

    private static bool IsOpening(Wa2EngineMain game) =>
        game?.State is Wa2EngineMain.GameState.LOGO or Wa2EngineMain.GameState.OP;

    private bool CanUseMovieSkip(Wa2EngineMain game) =>
        game!=null && _modal==null && !game.UiMgr.Transition.Busy &&
        (IsOpening(game) || game.State==Wa2EngineMain.GameState.GAME && game.IsMovieActive);

    private static GArray SurfaceRect(Control control)
    {
        if(!GodotObject.IsInstanceValid(control) || !control.IsVisibleInTree())return new GArray();
        var rectangle=control.GetGlobalRect();
        return new GArray {rectangle.Position.X,rectangle.Position.Y,rectangle.Size.X,rectangle.Size.Y};
    }

    private static (Wa2EngineMain.GameState State,int Request) MovieSkipMedia(Wa2EngineMain game)
        => (game.State,game.MovieRequestRevision);

    private void ResetMovieTaps()
    {
        _firstMovieTap=null;
        _moviePressOrigin=null;
        if(IsInstanceValid(SharedMovieSkip))SharedMovieSkip.CancelHeldPhonePress();
    }

    public override void _Notification(int what)
    {
        if(what==NotificationApplicationPaused || what==NotificationApplicationFocusOut)
        {
            ResetMovieTaps();_controllerMoviePress=_firstControllerMovieTap=null;_androidTapStart=null;
        }
        if(what==NotificationWMGoBackRequest && OS.GetName()=="Android") AndroidBack();
    }

    internal void ConfigureSharedMovieSkip(Wa2EngineMain game,Vector2 viewport,bool accessible=false)
    {
        if(accessible || !CanUseMovieSkip(game))
        {
            if(GodotObject.IsInstanceValid(SharedMovieSkip))
            {
                ResetMovieTaps();
                SharedMovieSkip.Hide();
            }
            return;
        }
        var media=MovieSkipMedia(game);
        var bounds=new Rect2(Vector2.Zero,viewport);
        if(GodotObject.IsInstanceValid(SharedMovieSkip) && (_movieSkipLayout!=bounds || _movieSkipMedia!=media))
        {
            ResetMovieTaps();
        }
        _movieSkipLayout=bounds;
        _movieSkipMedia=media;
        if(!GodotObject.IsInstanceValid(SharedMovieSkip))
        {
            SharedMovieSkip=new Wa2Button {
                Name="MobileMovieSkip",TopLevel=true,IgnoreTextureSize=true,FocusMode=Control.FocusModeEnum.None,
                ActionMode=BaseButton.ActionModeEnum.Release
            };
            game.UiMgr.AddChild(SharedMovieSkip);
            SharedMovieSkip.GuiInput+=TrackMoviePress;
            SharedMovieSkip.Pressed+=()=>
            {
                if(Wa2EngineMain.Engine!=game || !CanUseMovieSkip(game) ||
                    _movieSkipMedia!=MovieSkipMedia(game) || _moviePressOrigin is not Vector2 point)return;
                ulong now=Time.GetTicksMsec();
                _moviePressOrigin=null;
                if(now-_moviePressStarted>MovieTapInterval){_firstMovieTap=null;return;}
                if(_firstMovieTap is {} first && now-first.Time<=MovieTapInterval &&
                   point.DistanceSquaredTo(first.Point)<=44*44)
                {
                    _firstMovieTap=null;
                    Act("skip_movie",false);
                }
                else _firstMovieTap=(point,now);
            };
        }
        SharedMovieSkip.AccessibilityName=IsOpening(game)?"Skip opening":"Skip video";
        SharedMovieSkip.Position=bounds.Position;
        SharedMovieSkip.Size=bounds.Size;
        SharedMovieSkip.Show();
    }

    private void TrackMoviePress(InputEvent input)
    {
        if(input is InputEventMouseButton {ButtonIndex:MouseButton.Left,Pressed:true} button)
        {
            _moviePressOrigin=button.Position;
            _moviePressStarted=Time.GetTicksMsec();
        }
        else if(input is InputEventMouseMotion motion && _moviePressOrigin is {} origin &&
            motion.Position.DistanceSquaredTo(origin)>10*10)
        {
            ResetMovieTaps();
        }
    }

    public static void HideLegacyReader(Wa2EngineMain game)
    {
        // Visibility still drives the VM. Hide only drawing/input surfaces,
        // leaving its reveal state and choices intact for the native reader.
        void IgnoreInput(Node node)
        {
            // Modulate is script animation state (including NovelHide/Show).
            // Suppress only each drawable's own paint, never those state values.
            if (node != game.AdvMain && node is CanvasItem item) item.SelfModulate = Colors.Transparent;
            if (node is Control control) { control.MouseFilter = Control.MouseFilterEnum.Ignore; control.FocusMode = Control.FocusModeEnum.None; }
            foreach (var child in node.GetChildren()) IgnoreInput(child);
        }
        IgnoreInput(game.AdvMain);
        game.SubtitleMgr.TextLabel.SelfModulate = Colors.Transparent;
    }

    private static bool CanSave(Wa2EngineMain game) => game?.CanSavePassage == true;

    private void Pause()
    {
        var game = Wa2EngineMain.Engine;
        if (game == null || _modal != null) return;
        game.StopAutoMode(); game.StopSkip();
        _modal = new Control { Name = "NativeSheet", MouseFilter = Control.MouseFilterEnum.Ignore };
        game.UiMgr.AddChild(_modal);
        game.UiMgr.UiQueue.Push(_modal);
    }

    private void Resume()
    {
        var game = Wa2EngineMain.Engine;
        if (_modal == null || game == null) return;
        game.UiMgr.BackLogMenu.EndReplay(_modal);
        if (game.UiMgr.UiQueue.Count > 0 && game.UiMgr.UiQueue.Peek() == _modal) game.UiMgr.UiQueue.Pop();
        _modal.QueueFree(); _modal = null; SharedExtras=null;
        _incomingProgress=null;_pendingProgressReset=null;_pendingFactoryReset=null;
    }

    public static string Clean(string text, int segment = -1, int firstSegment = 0)
    {
        // A temporary Node outside the scene tree still owns a CanvasItem.
        // Free it explicitly after extracting the managed string.
        var label = new Wa2Label { Segment = segment, FirstPresentationSegment=firstSegment };
        try
        {
            label.SetText(text ?? "");
            return label.VisiblePlainText;
        }
        finally { label.Free(); }
    }
    private static GDict Row(string title, string action, string detail = "", bool enabled = true) =>
        new() { ["title"] = title, ["action"] = action, ["detail"] = detail, ["enabled"] = enabled };
    private bool UseJapaneseMenu => Wa2EngineMain.Engine != null
        ? Wa2MenuText.Japanese : _launcher?.PhoneLanguage == "ja";

    private void Present(string title, GArray rows, string message = "", string warning = "",bool animateRefresh=false,bool setupPage=false)
    {
        var game = Wa2EngineMain.Engine;
        if (warning == "translation" && game?.Prefs.GetConfig("translation_notices") == 0) return;
        if(rows.Count>0 && PresentSharedExtras(new GDict {["title"]=title,["rows"]=rows,["message"]=message,["animateRefresh"]=animateRefresh}))return;
        bool notice = !setupPage && message.Length > 0 && rows.Count == 0;
        if(notice && game!=null && _screen.X>0 && !_voiceOver){
            game.StopAutoMode();game.StopSkip();_legacyUi=true;
            game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
            game.UiMgr.OpenNotice(title+"\n\n"+message,warning=="translation"?()=>{game.Prefs.SetConfig("translation_notices",0);game.Prefs.Save();}:null);
            game.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9015));return;
        }
        bool japanese=UseJapaneseMenu;
        title=Wa2MenuText.Display(title,japanese);
        message=Wa2MenuText.Message(message,japanese);
        if(japanese)
        {
            // Native fallback consumes these as display strings. The shared
            // menus keep their model keys and action values in their original form.
            var localized=new GArray();
            foreach(var item in rows)
            {
                var row=item.AsGodotDictionary().Duplicate();
                foreach(string key in new[]{"title","displayTitle","buttonCaption","subtitle","detail","group"})
                    if(row.TryGetValue(key,out var value))row[key]=Wa2MenuText.Message(value.AsString(),true);
                localized.Add(row);
            }
            rows=localized;
        }
        if (setupPage && game==null && !_voiceOver && _launcher?.PresentSetupPage(title,rows,message,ActSafely)==true)return;
        if (OS.GetName() == "Android") { PresentAndroidSetup(title, rows, message); return; }
        if (OS.GetName() != "iOS") return;
        if (notice && !_noticeActive) { _noticeOwnsPause = _modal == null; _noticeActive = true; }
        Pause();
        if (notice) game?.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9015));
        wa2_phone_present(Json.Stringify(new GDict { ["title"] = title, ["rows"] = rows, ["message"] = message, ["notice"] = notice, ["warning"] = warning, ["setupPage"]=setupPage }));
    }

    private void ActSafely(string command)
    {
        try { Act(command); }
        catch(Exception ex) { Present("Notice",new GArray(),ex.Message); }
    }

    private void Act(string command, bool playClick = true)
    {
        if (_reloading) return;
        var game = Wa2EngineMain.Engine;
        if(_hudEditor!=null){if(command is "back" or "close" or "dismiss")_hudEditor.Cancel();return;}
        if(ActOnGameInstall(command) || ActOnSaveTransfer(command,game))return;
        if (OS.GetName()=="Android")
        {
            if(command=="android_import_game") { ImportAndroidGame(); return; }
        }
        if((OS.GetName()=="Android" || OS.GetName()=="iOS" && game==null) &&
            command is "native_import_translation" or "phone_files" or "native_mao_release")
        {
            PlatformRequest(new GDict { ["platformAction"] = command=="phone_files" ? "native_import_translation" : command });
            return;
        }
        if(command=="edition_pdf_unavailable") { game?.UiMgr.OpenNotice("This PDF could not be opened."); return; }
        if(command=="phone_audio_unavailable") { game?.UiMgr.OpenNotice("iOS could not change audio playback. Try again after the interruption ends."); return; }
        if(command=="phone_audio_reset_failed") { game?.UiMgr.OpenNotice("Game settings were reset. iOS could not reset the device settings during the audio interruption."); return; }
        if (command is "notice_close" or "notice_suppress:translation")
        {
            if (command == "notice_suppress:translation" && game != null) { game.Prefs.SetConfig("translation_notices", 0); game.Prefs.Save(); }
            _noticeActive = false;
            if (_noticeOwnsPause) Resume();
            _noticeOwnsPause = false;
            game?.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9213));
            return;
        }
        if(command=="phone_factory_reset_done")
        {
            _phonePreferences.Clear();
            _launcher.ReportFactoryReset(true);
            return;
        }
        if(command=="phone_mobile_defaults_restored")
        {
            _phonePreferences.Clear();
            ShowSettings();
            return;
        }
        if(command.StartsWith("phone_applied:")) {
            var fields=command.Split(':');
            if(fields.Length==3 && int.TryParse(fields[2],out int index))
            {
                _phonePreferences[fields[1]]=index;
                game?.UiMgr.OptionsMenu.RefreshRelocatedOptions();
                if(_voiceOver)ShowSettings();
            }
            return;
        }
        if(command.StartsWith("phone_import_error:")){ShowTranslationImportError(command[19..]);return;}
        if(command=="phone_import_cancelled")return;
        if(command=="edit_hud_layout"){OpenHudEditor();return;}
        if(command=="controller:open" && game!=null){ActivateControllerOption(command,game);return;}
        if (command == "translations") { ShowTranslations(); return; }
        if (command == "languages") { ShowLanguages(); return; }
        if (command == "resource_diagnostics" && game!=null) { ShowResourceDiagnostics(game); return; }
        if (command.StartsWith("language:")) { ApplyLanguage(command[9..]); return; }
        if (command.StartsWith("translation:"))
        {
            string directory = game == null ? _launcher.PhoneResourceDirectory : Wa2GameData.Current.Directory;
            Wa2TranslationProfiles.Select(directory, command[12..]);
            if(game==null)_launcher.RecheckPhoneSetup();
            ShowTranslations();
            return;
        }
        if (command == "apply_translation") { ApplyTranslation(); return; }
        if (command.StartsWith("import_translation:"))
        {
            string directory = game == null ? _launcher.PhoneResourceDirectory : Wa2GameData.Current.Directory;
            string source = command[19..];
            // Only remove the disposable copy made by our Files picker.
            string parent = System.IO.Path.GetDirectoryName(System.IO.Path.GetFullPath(source));
            bool temporary = parent == System.IO.Path.GetFullPath(OS.GetCacheDir()) &&
                System.IO.Path.GetFileName(source).StartsWith("translation-", StringComparison.Ordinal);
            try
            {
                var profile = Wa2TranslationProfiles.Import(directory, source);
                if(game==null)_launcher.RecheckPhoneSetup();
                ShowTranslations(UseJapaneseMenu
                    ? $"{profile.Label} を取り込み、確認しました。ゲームファイルとセーブデータはそのままです。"
                    : $"{profile.Label} imported and verified. Your installed game and saves were not replaced.");
            }
            catch (Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or UnauthorizedAccessException)
            {
                ShowTranslationImportError(ex.Message);
            }
            finally { if (temporary) System.IO.File.Delete(source); }
            return;
        }
        if (command == "launch") { if (game == null && !_openSavedGameWhenReady && !GameInstallBusy && _androidImportTarget==null) _launcher.PhonePlay(); return; }
        if (command == "game_setup" && game!=null && _launcher!=null) { RequestGameSetup(game); return; }
        if (command == "resume") { Resume(); RestoreSharedMenu(); return; }
        if (command == "dismiss") { if(game==null && _launcher?.CloseSetupPage()==true)return; EndSpecials(); game?.SoundMgr.PlayMenuCue(Wa2Resource.GetSeStream(9213)); Resume(); Dismiss(); RestoreSharedMenu(); return; }
        if (command == "licenses")
        {
            string platform=OS.GetName()=="Android"?"Android":"iOS";
            string intro=UseJapaneseMenu
                ? $"WHITE ALBUM 2 · {platform} 版\ngalhack/WhiteAlbum2_iOS と Godot を使用しています。"
                : $"WHITE ALBUM 2 for {platform}\nBuilt on galhack/WhiteAlbum2_iOS and Godot.";
            var document=new GDict { ["title"]="About & licenses",["rows"]=new GArray(),
                ["body"]=intro+"\n\n"+FileAccess.GetFileAsString(Wa2LicensePanel.NoticePath)};
            if(game==null)Present("About & licenses",new GArray(),document["body"].AsString(),setupPage:true);
            else if(!PresentSharedExtras(document))PresentDocumentFallback(document);
            return;
        }
        if (command.StartsWith("orientation:"))
        {
            DisplayServer.ScreenSetOrientation(command[12..] switch {
                "portrait" => DisplayServer.ScreenOrientation.Portrait,
                "landscape" => DisplayServer.ScreenOrientation.SensorLandscape,
                _ => DisplayServer.ScreenOrientation.Sensor });
            return;
        }
        if (command == "hold_action:stop") { game?.EndPhoneHoldSkip(this); return; }
        if (game == null || game.UiMgr.Transition.Busy) return;
        if ((command=="specials" || command.StartsWith("extras:",StringComparison.Ordinal)) &&
            (game.State!=Wa2EngineMain.GameState.TITLE || !game.SpecialsUnlocked)) return;
        if (playClick && command is "ui_click" or "menu" or "settings" or "saves" or "loads" or "history" or "auto" or "skip" or "hide" or "chapters" or "continue" or "specials")
            game.SoundMgr.PlayMenuCue(Wa2Resource.GetSeStream(9212));
        if (command == "advance")
        {
            if (_modal != null || IsOpening(game) || game.IsMovieActive || game.DemoMode) return;
            if (_hidden) { _hidden = false; return; }
            if (game.SkipMode || game.Skipping) { game.StopSkip(); return; }
            if (SharedReader?.PageForward()==true) return;
            if (game.SelectItems.Count == 0) game.ClickAdv(true);
        }
        else if (command == "skip_movie" && CanUseMovieSkip(game)) game.SkipCurrentMovie();
        else if (command == "quick_save") {
            if (!CanSave(game) || game.UiMgr.UiQueue.Count==0 || game.UiMgr.UiQueue.Peek()!=game.AdvMain) return;
            if(_screen.X>0)game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
            try
            {
                game.GameSav.SaveRecovery(game.SavPath + "quick.sav");
            }
            catch (Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or UnauthorizedAccessException)
            {
                GD.PushWarning("WA2 quick save failed: " + ex.Message);
                game.UiMgr.OpenNotice("Unable to write the quick save.");
                return;
            }
            game.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9015));
            game.UiMgr.OpenTimedTip("File Saved");
        }
        else if (command == "confirm_quick_load") {
            if(game.ReplayMode>0)return;
            Resume();Dismiss();_legacyUi=true;
            game.UiMgr.OpenConfirm("Load Quicksave?","",game.Prefs.GetConfig("yes_no")==1,()=>{
                Act("quick_load",false);
            });
        }
        else if (command == "quick_load") {
            if(game.ReplayMode>0)return;
            if (game.GameSav.GetReadableQuickSavePath() == null)
            {
                game.UiMgr.OpenNotice("No valid quick save is available.");
                return;
            }
            _hidden = false; Resume(); Dismiss();
            game.UiMgr.LoadSaveMenu.LoadSelected(game.GameSav.LoadQuickSave);
        }
        else if (command == "specials") ShowSpecials();
        else if (command.StartsWith("extras:")) ActSpecials(command);
        else if (command.StartsWith("legacy:"))
        {
            (BasePage Page, Action Open) extra = command[7..] switch {
                "cg" => (game.UiMgr.CGModeMenu, game.UiMgr.OpenCGModeMenu),
                "scenes" => (game.UiMgr.SceneReplayMenu, game.UiMgr.OpenSceneReplayMenu),
                "music" => (game.UiMgr.BgmModeMenu, game.UiMgr.OpenBgmModeMenu),
                "voices" => (game.UiMgr.VoiceMessageMenu, game.UiMgr.OpenVoiceMessageMenu),
                _ => default
            };
            if(extra.Page!=null)
            {
                Resume(); Dismiss(); _legacyUi = true;
                if(_screen.X>0)extra.Page.ConfigureMobileViewport(_screen,_safeArea);
                extra.Open();
            }
        }
        else if (command == "menu") OpenSharedOptions();
        else if (command == "saves" || command == "loads") OpenSharedSaves(command=="saves");
        else if (command.StartsWith("save:"))
        {
            int slot = int.Parse(command[5..]);
            if (!CanSave(game) || slot < 0 || slot >= 100) throw new InvalidOperationException("Wait for the current line to finish before saving.");
            game.GameSav.SaveData(slot);
            Present("Saved", new GArray { Row("Back to game", "dismiss") },
                OS.GetName() == "Android" ? "Your progress is saved on this device." : "Your progress is saved on this iPhone.");
        }
        else if (command.StartsWith("load:"))
        {
            if(game.ReplayMode>0)return;
            int slot = int.Parse(command[5..]);
            if (!game.UiMgr.LoadSaveMenu.IsValidSaveData(slot)) throw new InvalidOperationException("This save is unavailable.");
            _hidden = false; Resume(); Dismiss();
            game.UiMgr.LoadSaveMenu.LoadSelected(()=>game.GameSav.LoadData(slot));
        }
        else if (command == "continue")
        {
            // Original title behavior. Automatic recovery remains a separate
            // launch preference; Continue lets the reader choose a save.
            OpenSharedSaves(false);
        }
        else if (command == "chapters" || command.StartsWith("chapter:", StringComparison.Ordinal))
        {
            var title = game.UiMgr.TitleMenu;
            if (game.State != Wa2EngineMain.GameState.TITLE || game.UiMgr.SpecialCatalog != null) return;
            if (command == "chapters" && title.CanChooseChapter)
            {
                Present("New game", new GArray {
                    Row("Introductory Chapter", "chapter:1001"),
                    Row("Closing Chapter", "chapter:2001"),
                    Row("Coda", "chapter:3001", "Complete the required Closing Chapter ending", Wa2Progression.CanStart("3001", game.ReadSysFlag)) });
                return;
            }
            string chapter = command == "chapters" ? "1001" : command[8..];
            if (!Wa2Progression.CanStart(chapter, game.ReadSysFlag)) return;
            _hidden = false; Resume(); Dismiss(); title.StartChapter(chapter);
        }
        else if (command == "history")
        {
            OpenSharedBacklog();
        }
        else if (command.StartsWith("voice:") && _modal != null)
        {
            int index = int.Parse(command[6..]);
            if (index >= 0 && index < game.Backlogs.Count) game.UiMgr.BackLogMenu.Replay(game.Backlogs[index].VoiceInfos, _modal);
        }
        else if (command == "auto") { Resume(); game.AdvMain.OnAutoButtonDown(); Dismiss(); }
        else if (command == "skip") { Resume(); game.StopAutoMode(); game.AdvMain.OnSkipButtonDown(); Dismiss(); }
        else if (command == "skip_policy:read") { game.Prefs.SetUnreadSkipping(false); ShowSettings(); }
        else if (command == "skip_policy:unread") { game.Prefs.SetUnreadSkipping(true); ShowSettings(); }
        else if (command == "hide") { _hidden = true; Resume(); Dismiss(); }
        else if (command.StartsWith("choice:"))
        {
            int choice = int.Parse(command[7..]);
            if (_modal == null && game.AdvMain.SelectMessageContainer.Visible && choice >= 0 && choice < game.SelectItems.Count)
                game.AdvMain.OnSelectMessageButtonDown(choice);
        }
        else if (command == "confirm_title" && game.State==Wa2EngineMain.GameState.GAME)
        {
            RequestReturnToTitle();
        }
        else if (command == "title") ReturnToTitle();
        else if (command == "settings") OpenSharedOptions();
        else if (command.StartsWith("setting:"))
        {
            var parts = command.Split(':');
            if (parts.Length != 3 || !int.TryParse(parts[2], out int value)) return;
            if (Wa2PhoneOptions.HasSwipeConflict(game.Prefs,parts[1],value))
            {
                if(_screen.X>0)game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
                game.UiMgr.OpenNotice("That swipe is already assigned. Choose the other direction or clear its current assignment.");
                return;
            }
            if (!Wa2PhoneOptions.TrySet(game.Prefs, parts[1], value)) return;
            // Direct voice switches do not pass through the option picker's
            // ui_click event. Match the original character settings buttons.
            if (parts[1].StartsWith("char_voice")) game.SoundMgr.PlayMenuCue(Wa2Resource.GetSeStream(9212));
            if (parts[1] == "read_per_translation") { game.StopSkip(); game.RefreshReadPolicy(); }
            game.Prefs.Save();
            if (Wa2PhoneOptions.RefreshesSelection(parts[1])) ShowSettings();
        }
        else if (command is "restore_notices" or "restore_notices:1")
        {
            void RestoreNotices()
            {
                game.Prefs.SetConfig("translation_notices",1);
                game.Prefs.Save();
                ShowSettings();
            }
            if(command=="restore_notices:1") RestoreNotices();
            else {
                game.UiMgr.OpenConfirm("Restore dismissed notices?","",true,RestoreNotices);
                if(_screen.X>0)game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
            }
        }
        else if (command == "restore_settings:1")
        {
            game.Prefs.SetDefault();
            string[] keys = { "all_vol", "bgm_vol", "se_vol", "voice_vol" };
            for (int n = 0; n < keys.Length; n++) game.Prefs.SetVolume(n, game.Prefs.GetConfig(keys[n]));
            ShowSettings();
        }
        else if (command == "hold_action:start") StartReaderHold(this);
        else if (command.StartsWith("volume:"))
        {
            var fields = command.Split(':'); game.Prefs.SetVolume(int.Parse(fields[1]), int.Parse(fields[2])); game.Prefs.Save();
        }
        else if (command.StartsWith("speed:")) { game.Prefs.SetConfig("msg_wait", int.Parse(command[6..])); game.Prefs.Save(); }
    }

    public async void ApplyTranslation()
    {
        if (_reloading) return;
        var game = Wa2EngineMain.Engine;
        if (game == null) return;
        bool resume = game.State == Wa2EngineMain.GameState.GAME;
        if (resume && Wa2GameData.Current.IsSpecialContents && Wa2GameData.Current.TranslationId!=Wa2TranslationProfiles.SelectedId(Wa2GameData.Current.Directory))
        {
            Present("Return to the catalog first",new GArray(),"Save your place, then apply the translation from the Special Contents title. Each English edition keeps its own reading positions.");
            return;
        }
        if (resume && Wa2GameData.Current.Language != "en")
        {
            Present("Return to the title first", new GArray(), "Japanese and English keep separate saves. Return to the title before changing game language; your existing saves remain available in their original language.");
            return;
        }
        if (resume && !CanSave(game))
        {
            Present("Wait for the current scene", new GArray(), "Finish this line, choice or movie before applying a translation. Your selection is saved; your current game is unchanged.");
            return;
        }
        _reloading = true;
        try
        {
            Resume(); Dismiss();
            if (_stage != null) { RemoveChild(_stage); _stage.QueueFree(); _stage = null; }
            _theme = null; _last = ""; _hidden = false;
            await _launcher.ReloadTranslation(resume);
            if (Wa2EngineMain.Engine?.UnmappedTranslationPassages > 0)
                Present("Translation applied", new GArray(), "Some older history entries could not be matched safely and retain their saved wording. Your story position is preserved.", "translation");
        }
        catch (Exception ex) { Present("Translation could not be applied", new GArray(), ex.Message + "\nYour saves and original game resources were kept."); }
        finally { _reloading = false; }
    }

    private void RequestReturnToTitle()
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || game.State!=Wa2EngineMain.GameState.GAME || game.UiMgr.Transition.Busy)return;
        game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
        game.UiMgr.OpenConfirm(game.ReplayMode>0?"Leave this replay?":"Leave unsaved progress?","",true,ReturnToTitle);
    }

    private async void ReturnToTitle()
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || game.UiMgr.Transition.Busy)return;
        game.TickRecovery(0,true);game.StopAutoMode();game.StopSkip();
        await game.UiMgr.Transition.Run(()=>{
            Resume();Dismiss();
            if(game.ReplayMode>0)game.UiMgr.OpenTitleMenu();
            else game.UiMgr.ReturnToTitleOpening();
        });
    }
    private void RequestGameSetup(Wa2EngineMain game)
    {
        if(_reloading || game.UiMgr.Transition.Busy || game.UiMgr.UIConfirm.Visible)return;
        game.UiMgr.OpenConfirm(
            "Return to game setup? Save your place before leaving the game.", "", true,
            () => Callable.From(() => { _ = ReturnToGameSetup(game); }).CallDeferred());
        if(_screen.X>0)game.UiMgr.UIConfirm.ConfigureMobileViewport(_screen,_safeArea);
    }

    private async System.Threading.Tasks.Task ReturnToGameSetup(Wa2EngineMain game,bool factoryReset=false)
    {
        if(_reloading)return;
        _reloading=true;
        try
        {
            if(factoryReset)
            {
                Wa2FactoryReset.Begin(_launcher.FactoryResetRoot);
                _factoryResetRequested=false;
            }
            else
            {
                game.TickRecovery(0,true);
                game.Prefs.Save();
            }
            Resume();Dismiss();
            if(_stage!=null){RemoveChild(_stage);_stage.QueueFree();_stage=null;}
            _theme=null;_hidden=false;_legacyUi=false;
            SharedDock=null;SharedReader=null;SharedCaption=null;SharedChoices=null;SharedMovieSkip=null;
            await _launcher.ReturnToPhoneSetup(game,factoryReset);
            if(factoryReset)CompleteFactoryReset();
        }
        catch(Exception ex) { Present("Game setup",new GArray(),ex.Message); }
        finally { _reloading=false; }
    }

    private void CompleteFactoryReset()
    {
        if(_factoryResetRequested || _launcher?.FactoryResetReady!=true ||
            !Wa2FactoryReset.Pending(_launcher.FactoryResetRoot))return;
        _factoryResetRequested=true;
        if(OS.GetName()=="iOS")
        {
            PlatformRequest(new GDict {["platformAction"]="native_factory_reset"});
            return;
        }
        bool done=OS.GetName()!="Android" || ResetAndroidAppPreferences();
        if(done)_phonePreferences.Clear();
        _launcher.ReportFactoryReset(done);
    }

    internal static void PreviewLocalDocument(string path,string title)
    {
        if (OS.GetName()=="Android")
        {
            if (Engine.HasSingleton("Wa2Android")) Engine.GetSingleton("Wa2Android").Call("previewPdf", path, title);
            else Wa2EngineMain.Engine?.UiMgr.OpenNotice("The Android PDF viewer is unavailable in this build.");
            return;
        }
        using var arrows=Wa2Resource.GetTgaImage("sys_01022.tga").GetImage();
        string Arrow(int x)
        {
            using var image=arrows.GetRegion(new Rect2I(x,0,48,64));
            return Convert.ToBase64String(image.SavePngToBuffer());
        }
        wa2_phone_present(Json.Stringify(new GDict { ["editionPdf"]=path,["title"]=title,
            ["backArt"]=Arrow(0),["pressedBackArt"]=Arrow(96) }));
    }
    private void Dismiss() { _last = ""; if (OS.GetName()=="iOS") wa2_phone_present("{\"dismiss\":true,\"deferState\":true}"); }
    internal static bool UsesSharedTitle(Wa2EngineMain game) =>
        game.UiMgr.SpecialCatalog!=null || game.UiMgr.TitleMenu.UsesSharedMobileLayout;

    internal void RefreshControllerMenuLayout()
    {
        if(_screen.X>0)UpdateMenuViewport(_screen,_safeArea);
    }

    public void UpdateMenuViewport(Vector2 size,Rect2 safe)
    {
        _screen=size;_safeArea=safe;
        var game=Wa2EngineMain.Engine;
        var ui=game?.UiMgr;
        // Prepare the hidden title too. A replay can reopen its gallery under
        // the transition cover before the bridge receives its next frame.
        if(ui?.SpecialCatalog is {} catalog)catalog.ConfigureMobileViewport(size,safe);
        else ui?.TitleMenu.ConfigureMobileViewport(size,safe);
        if(ui!=null && ui.UiQueue.TryPeek(out var top) && top is Wa2DramaPlayer drama)
            drama.ConfigureMobileViewport(size,safe);
        if(ui==null || ui.UiQueue.Count==0)return;
        foreach(var entry in ui.UiQueue)
        {
            if(entry is BasePage { UsesSharedMobileLayout:true } mobile)mobile.ConfigureMobileViewport(size,safe);
            else if((_legacyUi || game.State==Wa2EngineMain.GameState.TITLE) &&
                entry is OptionsMenu or LoadSaveMenu or CGModeMenu or SceneReplayMenu or BgmModeMenu or VoiceMessageMenu)
                ((BasePage)entry).ConfigureMobileViewport(size,safe);
        }
        if(ui.UiQueue.Peek()==ui.UIConfirm && (_legacyUi || _hudEditor!=null || game.State==Wa2EngineMain.GameState.TITLE))
            ui.UIConfirm.ConfigureMobileViewport(size,safe);
    }
    public void OpenSharedSaves(bool saving) => OpenSharedSaves(saving, null);

    private void OpenSharedSaves(bool saving, Wa2SaveTransfer.Draft import)
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || game.ReplayMode>0 || game.UiMgr.LoadSaveMenu.OperationInProgress || saving && !CanSave(game) || game.UiMgr.UiQueue.Count>0 && game.UiMgr.UiQueue.Peek()==game.UiMgr.LoadSaveMenu)return;
        game.StopAutoMode();game.StopSkip();
        // A slot-picker opened from Save Transfers is a child of that page.
        // Keep its owner in the stack until Back or Exit resolves the flow.
        bool fromTransfer=import!=null && SharedExtras!=null &&
            game.UiMgr.UiQueue.TryPeek(out var owner) && owner==SharedExtras;
        if(fromTransfer)SharedExtras.Hide();
        else Resume();
        Dismiss();_legacyUi=true;
        if(_screen.X>0)game.UiMgr.LoadSaveMenu.ConfigureMobileViewport(_screen,_safeArea);
        if(import!=null)game.UiMgr.OpenImportMenu(import, fromTransfer?Resume:null);
        else if(saving)game.UiMgr.OpenSaveMenu();
        else game.UiMgr.OpenLoadMenu();
    }
    private void StartReaderHold(Node owner)
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || _modal!=null || _hidden || game.IsMovieActive || game.DemoMode ||
            game.Prefs.Placement.Editing || game.UiMgr.Transition.Busy ||
            !game.AdvMain.IsVisibleInTree() || game.AdvMain.SelectMessageContainer.Visible ||
            !game.UiMgr.UiQueue.TryPeek(out var top) || top!=game.AdvMain)return;
        switch(game.Prefs.HoldAction)
        {
            case Wa2HoldAction.HideMessage:Act("hide",false);break;
            case Wa2HoldAction.ShowOptions:OpenSharedOptions();break;
            case Wa2HoldAction.ShowSaveMenu:
                if(game.ReplayMode>0 || !CanSave(game))return;
                OpenSharedSaves(true);
                break;
            case Wa2HoldAction.Skip:
                if(!game.TryStartPhoneHoldSkip(owner))return;
                break;
        }
        Wa2Haptics.Hold();
    }

    public void OpenSharedOptions()
    {
        var game=Wa2EngineMain.Engine;
        if(game==null || game.UiMgr.UiQueue.Count>0 && game.UiMgr.UiQueue.Peek()==game.UiMgr.OptionsMenu)return;
        game.StopAutoMode();game.StopSkip();Resume();Dismiss();_legacyUi=true;
        game.UiMgr.OptionsMenu.PhoneSettings=this;
        game.UiMgr.OptionsMenu.MobileTitleRequested-=RequestReturnToTitle;
        game.UiMgr.OptionsMenu.MobileTitleRequested+=RequestReturnToTitle;
        // Layout is supplied by UIKit metrics on device, the same method that
        // the Windows production inspection calls with simulated safe areas.
        if(_screen.X>0)game.UiMgr.OptionsMenu.ConfigureMobileViewport(_screen,_safeArea);
        game.UiMgr.OpenOptionsMenu();
    }
    private void RestoreSharedMenu()
    {
        var game=Wa2EngineMain.Engine;
        if(game?.UiMgr.UiQueue.Count>0 && game.UiMgr.UiQueue.Peek() is BasePage {UsesSharedMobileLayout:true} page)
        {
            _legacyUi=true;
            if(page is OptionsMenu options){options.Show();options.UpdateOption();}
        }
    }
    public void OpenSharedBacklog()
    {
        var game=Wa2EngineMain.Engine;
        if(game==null)return;
        BasePage history=game.NovelMode?game.UiMgr.NovelBackLogMenu:game.UiMgr.BackLogMenu;
        if(game.UiMgr.UiQueue.Count>0 && game.UiMgr.UiQueue.Peek()==history)return;
        game.StopAutoMode();game.StopSkip();
        Resume(); Dismiss(); _legacyUi=true;
        if(_screen.X>0)history.ConfigureMobileViewport(_screen,_safeArea);
        if(game.NovelMode)game.UiMgr.OpenNovelBackLog();else game.UiMgr.OpenBackLog();
        if(game.UiMgr.UiQueue.TryPeek(out var top) && top==history)
        {
            SharedReader?.Hide();
            SharedDock?.Hide();
            SharedCaption?.Hide();
        }
    }
    private void ShowLanguages()
    {
        bool setup=Wa2EngineMain.Engine==null;
        string active = setup ? _launcher.PhoneLanguage : Wa2GameData.Current.Language;
        bool atTitle = Wa2EngineMain.Engine == null || Wa2EngineMain.Engine.State == Wa2EngineMain.GameState.TITLE;
        var rows = new GArray();
        foreach (var (id, name) in new[] { ("ja", "Japanese · Original"), ("en", "English · Installed patch"), ("zh-Hans", "Simplified Chinese"), ("zh-Hant", "Traditional Chinese") })
        {
            string detail; bool available;
            try { new Wa2GameData(Wa2EngineMain.Engine==null ? _launcher.PhoneResourceDirectory : Wa2GameData.Current.Directory, id).ValidateArchives(); detail = id == active ? "Selected" : Wa2EngineMain.Engine==null?"Installed · Available when you play":"Installed · Opens the title screen"; available = true; }
            catch (Exception ex)
            {
                detail=active!="ja"?ex.Message:ex is System.IO.FileNotFoundException missing && !string.IsNullOrEmpty(missing.FileName)
                    ? $"必要なファイル: {System.IO.Path.GetFileName(missing.FileName)}"
                    : $"対応する翻訳パック（{id}）が必要です。";
                available=false;
            }
            string label=setup?name.Split(" · ")[0]:name;
            if(setup)detail=available?"":_launcher.PhoneLanguage=="ja"?"言語ファイルがありません。":"Language files required";
            var row=Row(label,"language:"+id,detail,available && atTitle && id!=active);
            if(id==active)
            {
                row["badge"]="Active";
                row["buttonCaption"]="Current";
            }
            rows.Add(row);
        }
        bool companion = Wa2EngineMain.Engine == null ? Wa2TranslationProfiles.IsSpecialFolder(_launcher.PhoneResourceDirectory) : Wa2GameData.Current.IsSpecialContents;
        string profiles = companion ? "Japanese, Todokanai and MAO use separate Special Contents saves and reading positions." :
            "Each language keeps its own saves and progress. Todokanai and MAO share the English profile.";
        string message=setup?"":atTitle?profiles:"Return to the title before changing game language. Your saves and progress stay in their current language.";
        Present("Game language",rows,message,setupPage:setup);
    }
    private async void ApplyLanguage(string language)
    {
        if (_reloading) return;
        var game = Wa2EngineMain.Engine;
        if(game==null)
        {
            _launcher.SetSetupLanguage(language);
            if(_launcher.CloseSetupPage())return;
            Resume();Dismiss();
            return;
        }
        if (game != null && game.State != Wa2EngineMain.GameState.TITLE) { ShowLanguages(); return; }
        _reloading = true;
        try
        {
            Resume(); Dismiss();
            if (_stage != null) { RemoveChild(_stage); _stage.QueueFree(); _stage = null; }
            _theme = null; _last = ""; _hidden = false;
            await _launcher.ReloadLanguage(language);
        }
        catch (Exception ex) { Present("Language could not be opened", new GArray(), ex.Message + "\nYour original resources and saves were kept."); }
        finally { _reloading = false; }
    }
    private GArray BuildSettingsRows()
    {
        var game = Wa2EngineMain.Engine;
        var rows = new GArray();
        string[] names = { "Master volume", "Music", "Sound effects", "Voices" };
        string[] keys = { "all_vol", "bgm_vol", "se_vol", "voice_vol" };
        for (int i = 0; i < 4; i++)
        {
            var row = Row(names[i], "volume:" + i); row["value"] = game.Prefs.GetConfig(keys[i]); row["kind"] = "slider"; rows.Add(row);
        }
        rows.Add(Row("Text speed", "native_speed", "Dialogue reveal speed"));
        rows.Add(Row("Text size", "native_text_size", "Set the size of dialogue and backlog text"));
        rows.Add(Row("Text layout", "native_text_layout", "Dialogue window or full-screen reading"));
        rows.Add(Row("Orientation", "native_orientation", "Automatic, portrait or landscape"));
        rows.Add(Row("Scene layout", "native_scene_layout", "Compose layered scenes for portrait. Keep the original framing for CGs, movies and overlapping casts."));
        rows.Add(Row("Backdrop", "native_backdrop", "Plain, soft scene colors or winter ornaments"));
        string powerInfo="Avoids redrawing still scenes and turns off menu effects.";
        if(_voiceOver)
        {
            string choice=PhonePreference("native_low_power") switch {1=>"On",2=>"Off",_=>"Follow System"};
            powerInfo=$"{choice} · {(LowPowerActive?"Active":"Inactive")}. {powerInfo}";
        }
        rows.Add(Row("Low Power Mode", "native_low_power", powerInfo));
        rows.Add(Row("Allow other audio", "native_mix_audio", "Let music and podcasts from other apps play alongside the game."));
        var animations = Row("Menu animations", "native_animations", IsPowerLocked("native_animations") ?
            "Off while Low Power Mode is active" : "Controls menu motion and falling snow on menus. Follows Reduce Motion.", !IsPowerLocked("native_animations")); animations["page"] = 3;
        rows.Add(Row("Skipping", "native_skip_policy", game.Prefs.AllowUnreadSkipping ? "Unread skipping enabled" : "Read text only"));
        rows.Add(Row("Translation", "translations", Wa2GameData.Current.TranslationLabel));
        foreach (GDict row in rows)
        {
            string action = row["action"].AsString();
            row["page"] = action.StartsWith("volume:") ? 1 : action is "native_orientation" or "native_scene_layout" or "native_backdrop" or "native_low_power" or "native_mix_audio" or "licenses" or "translations" ? 3 : 0;
        }
        Wa2PhoneOptions.Add(rows, game.Prefs);
        rows.Add(animations);
        var feedback = Row("Touch feedback", "native_tap_feedback", IsPowerLocked("native_tap_feedback") ?
            "Off while Low Power Mode is active" : "An optional snowflake at the point you tap", !IsPowerLocked("native_tap_feedback")); feedback["page"] = 3;
        rows.Add(feedback);
        rows.Add(Row("Controller configuration","controller:open","Choose controller icons and set reading and menu hotkeys."));
        rows.Add(Row("Customize layout",LayoutOption,"Drag to move or pinch to resize the reading HUD.",CanOpenHudEditor));
        var languageRow = Row("Game language", "languages", "Original Japanese or an installed language pack"); languageRow["page"] = 3;
        rows.Add(languageRow);
        var notices = Row("Restore dismissed notices", "restore_notices", "Show previously dismissed translation and content notices again."); notices["page"] = 3;
        rows.Add(notices);
        var transfer=Row("Save transfers","save_transfers","Move numbered saves, gallery unlocks and ending progress using Files.");transfer["page"]=3;
        rows.Add(transfer);
        var setup=Row("Game setup","game_setup","Return to the launcher to select a translation, edition or game folder.");setup["page"]=3;
        rows.Add(setup);
        var diagnostics=Row("Game files","resource_diagnostics","Check the mounted edition, patch, and required archives.");diagnostics["page"]=3;
        rows.Add(diagnostics);
        if(game.State==Wa2EngineMain.GameState.GAME) {
            var titleRow=Row(game.ReplayMode>0?"Return to Scene Replay":"Return to title","confirm_title");titleRow["page"]=3;rows.Add(titleRow);
        }
        var about = Row("About & licenses", "licenses", "View the app version, credits, and third-party licenses."); about["page"] = 3;
        rows.Add(about);
        // Put related controls together rather than exposing construction order.
        string[] order = {
            "native_text_layout", "native_text_size", "setting:"+Wa2Prefs.PageTintPercentKey, "native_speed", "setting:auto_max",
            "native_skip_policy", "setting:read_per_translation",
            "setting:win_alpha", "setting:win_alpha_vis", "setting:win_alpha_novel",
            HoldActionOption, "volume:0", "volume:1", "volume:3", "volume:2", "setting:page_voice", "setting:ero_voice",
            "native_orientation", "native_scene_layout", "native_backdrop", "setting:hide_character_portraits", "setting:"+Wa2Prefs.SceneDimPercentKey, "native_low_power",
            "setting:portrait_scene_y","setting:portrait_reader_y","setting:portrait_dock_y","setting:win_alpha_command",
            "setting:dock_style", "setting:dock_left_handed", "setting:dock_quick_shortcuts", "setting:reader_tap_anywhere", "setting:reader_next_swipe", "setting:reader_backlog_swipe",
            "setting:"+Wa2StoryHaptics.Preference, "setting:"+Wa2Haptics.ControlPreference,
            "native_animations", "native_tap_feedback", "languages", "translations",
            "setting:auto_resume", "setting:yes_no", "save_transfers", "setting:translation_notices", "restore_notices", "restore_settings", "confirm_title", "game_setup", "resource_diagnostics", "licenses"
        };
        rows = new GArray(rows.Select(r => r.AsGodotDictionary()).OrderBy(r => {
            int index = Array.IndexOf(order, r["action"].AsString()); return index < 0 ? 0 : index;
        }).Select(r => Variant.From(r)));
        foreach(GDict row in rows)
        {
            string action=row["action"].AsString();
            if(TextOptions.Contains(action) || FullPageOptions.Contains(action) || VisualOptions.Contains(action) ||
                ScreenOptions.Contains(action) || DockOptions.Contains(action) || action==LayoutOption ||
                action is "setting:win_alpha_command" or "setting:portrait_scene_y" or "setting:portrait_reader_y" or "setting:portrait_dock_y")
                row["page"]=0;
            if(action==AudioMixOption || action=="setting:yes_no")row["page"]=1;
            foreach(var group in SystemOptionGroups)
                if(group.actions.Contains(action)){row["page"]=3;break;}
        }
        return rows;
    }
    private void ShowSettings()
    {
        if(!_voiceOver && _screen.X>0)
        {
            var options=Wa2EngineMain.Engine.UiMgr.OptionsMenu;
            options.RefreshRelocatedOptions();
            return;
        }
        Present("Settings",BuildSettingsRows());
    }

    private GArray BuildTranslationRows(out string explanation)
    {
        string directory = Wa2EngineMain.Engine == null ? _launcher.PhoneResourceDirectory : Wa2GameData.Current.Directory;
        var profiles = Wa2TranslationProfiles.List(directory);
        string selected = Wa2TranslationProfiles.SelectedId(directory);
        var game = Wa2EngineMain.Engine;
        string active = game == null || Wa2GameData.Current.Language != "en" ? "" : Wa2GameData.Current.TranslationId;
        bool special=Wa2TranslationProfiles.IsSpecialFolder(directory);
        bool canSelectAlternate = Wa2TranslationProfiles.CanSelectAlternate(directory, profiles.Find(p => p.Id == "installed"));
        bool customProfile = System.IO.File.Exists(System.IO.Path.Combine(directory, "languages", "en.cfg"));
        const string installed = "Installed on this device. ";
        var rows = new GArray();
        foreach (var profile in profiles)
        {
            var row = Row(profile.Label, "translation:" + profile.Id,
                (profile.Id == active ? "In use now. " : profile.Id == selected ?
                    game==null ? "Selected for English. " : "Ready to apply. " : installed) +
                (profile.Id == "installed" ? "Included with your game import. " : "Additional patch. ") +
                (profile.Verified ? (special ? "Separate edition saves." : "Shared saves verified.") : "Revision not verified for switching."),
                !customProfile && (profile.Id == "installed" || canSelectAlternate && profile.Verified));
            if(UseJapaneseMenu)
            {
                string status=profile.Id==active?"使用中。":profile.Id==selected?"選択中。":"インストール済み。";
                string origin=profile.Id=="installed"?"ゲームと一緒に取り込んだパッチ。":"追加パッチ。";
                string saves=profile.Verified?(special?"セーブはパッチごとに保存。":"セーブの互換性を確認済み。"):"切り替えの互換性は未確認。";
                row["detail"]=status+origin+saves;
            }
            row["badge"] = profile.Id == active ? "Active" : profile.Id == selected ? "Selected" : "Installed";
            row["offerKeepCurrent"] = profile.Id==active && selected!=active && !customProfile;
            if(row["offerKeepCurrent"].AsBool())
            {
                row["buttonCaption"]="Keep current";
                row["detail"]="Clear the pending selection and keep the current translation.";
            }
            row["displayTitle"]=profile.Hash is Wa2TranslationProfiles.MaoHash or Wa2TranslationProfiles.SpecialMaoHash?"MAO TL":profile.Label;
            row["subtitle"]=profile.Hash is Wa2TranslationProfiles.MaoHash or Wa2TranslationProfiles.SpecialMaoHash?"Version 2.1.0":profile.Verified?"":"Unverified revision";
            rows.Add(row);
        }
        if (game==null && !customProfile && profiles.Count>0 && _launcher.PhoneLanguage!="en")
        {
            var useEnglish=Row("Use English", "language:en", "Sets the language for the next time you tap Play.");
            useEnglish["primary"]=true;
            rows.Insert(0,useEnglish);
        }
        else if (game!=null && !customProfile && profiles.Any(p => p.Id == selected) && selected != active)
        {
            bool reading = game.State == Wa2EngineMain.GameState.GAME;
            bool canResume = !special && Wa2GameData.Current.Language == "en" && CanSave(game);
            string detail = !reading ? "Reloads the game in English. Your existing saves remain available." :
                special ? "Save your place and return to the catalog to switch editions." :
                Wa2GameData.Current.Language != "en" ? "Save your place and return to the title to change language." :
                "Keeps this passage and history in a separate recovery save. Your numbered saves stay unchanged.";
            var apply = Row("Apply translation and reload", "apply_translation", detail, !reading || canResume);
            apply["primary"] = true; rows.Insert(0,apply);
        }
        rows.Add(Row("Import English patch", "native_import_translation", "Open en.pak or a ZIP with optional subtitles."));
        rows.Add(Row("MAO release page", "native_mao_release", "Opens the project's download page"));
        explanation=customProfile ?
            "This installation uses a custom English language profile. It remains in control; switching needs a compatibility review before it can be enabled." :
            game==null ? "Choose which patch to use when you play in English." :
                special ? "Apply the translation from the catalog. Each patch keeps its own story saves and radio captions." : "Select a translation, then apply it to reload. Your saves are shared. Movie subtitles stay with your imported movie files.";
        return rows;
    }
    private void ShowTranslationImportError(string detail)
    {
        string summary = "The translation patch could not be imported.";
        ShowTranslations(summary + "\n" + detail);
    }

    private void ShowTranslations(string message = "")
    {
        var rows=BuildTranslationRows(out string explanation);
        bool setup=Wa2EngineMain.Engine==null;
        if(setup)
        {
            bool ja=_launcher.PhoneLanguage=="ja";
            foreach(var item in rows)
            {
                var row=item.AsGodotDictionary();
                string action=row["action"].AsString();
                if(action.StartsWith("translation:",StringComparison.Ordinal))
                {
                    row["title"]=row["displayTitle"];
                    if(row["title"].AsString()=="MAO TL")row["title"]="MAO TL 2.1.0";
                    row["detail"]=row["enabled"].AsBool()?"":ja?"このインストールでは切り替えできません。":"Unavailable for this installation";
                }
                else row["detail"]=action=="native_import_translation"?"en.pak / ZIP":"";
            }
            if(explanation.StartsWith("This installation uses a custom English",StringComparison.Ordinal))
                explanation=ja?"カスタム英語設定を使用しています。":"This installation uses a custom English profile.";
            else explanation=ja?"英語で使うパッチを選択します。":"Choose the patch used in English.";
        }
        Present(setup?"Translations":"Translation",rows,message.Length>0?message:explanation,setupPage:setup);
    }

    private void ShowResourceDiagnostics(Wa2EngineMain game)
    {
        var data=Wa2GameData.Current;
        string archiveStatus;
        try
        {
            var missing=data.MissingArchives();
            archiveStatus=missing.Length==0?"All required archives are present.":"Missing archives\n"+string.Join("\n",missing);
        }
        catch(Exception ex) when(ex is System.IO.IOException or System.IO.InvalidDataException or UnauthorizedAccessException)
        {
            archiveStatus="Could not check the archive folder.\n"+ex.Message;
        }
        string language=data.Language switch {"en"=>"English","ja"=>"Japanese","zh-Hans"=>"Simplified Chinese",_=>"Traditional Chinese"};
        string edition=data.IsSpecialContents?"Special Contents":"Main game";
        string patch=string.IsNullOrEmpty(data.TranslationLabel)?"":"  ·  "+data.TranslationLabel;
        string captions=game.SubtitleMgr.EnglishTrackFileRejected?"Could not read the optional English caption file.":
            $"Supplementary English tracks loaded   {game.SubtitleMgr.English.Count}";
        string body=$"{Wa2MenuText.Display(edition)}  ·  {Wa2MenuText.Display(language)}{patch}\n\n"+
            Wa2MenuText.Message(archiveStatus,Wa2MenuText.Japanese)+"\n\n"+
            Wa2MenuText.Local($"Script archive   {data.ScriptArchive}\nFont archive   {data.FontArchive}\n\n{captions}",
                $"スクリプト   {data.ScriptArchive}\nフォント   {data.FontArchive}");
        if(data.IsSpecialContents && data.Language=="en")
            body+=$"\nEnglish radio caption chapters loaded   {game.SubtitleMgr.EnglishDramaChapterCount}";
        var document=new GDict {["title"]="Game files",["rows"]=new GArray(),["body"]=body};
        if(!PresentSharedExtras(document))PresentDocumentFallback(document);
    }

    private void PresentDocumentFallback(GDict document)
    {
        string title=Wa2MenuText.Display(document["title"].AsString(),UseJapaneseMenu);
        if(OS.GetName()=="Android")PresentAndroidSetup(title,new GArray(),document["body"].AsString());
        else if(OS.GetName()=="iOS"){document["title"]=title;Pause();wa2_phone_present(Json.Stringify(document));}
    }
}
