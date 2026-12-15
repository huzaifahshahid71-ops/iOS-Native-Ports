using Godot;



public partial class TitleMenu : Control
{
	[Export]
	public Wa2Button CgModeButton;
	[Export]
	public Wa2Button BgmModeButton;
	[Export]
	public Control MenuBttons;
	[Export]
	public Control InitalStart;
	[Export]
	public AnimationPlayer AnimationPlayer;
	[Export]
	public Wa2Button StartButton;
	[Export]
	public Wa2Button LoadtButton;
	[Export]
	public Wa2Button OptionsButton;
	[Export]
	public Wa2Button QuitButton;
	[Export]
	public Wa2Button ICButton;
	[Export]
	public Wa2Button CcButton;
	[Export]
	public Wa2Button CodeaButton;
	[Export]
	public Wa2Button StartBackButton;
	[Export]
	public Wa2Button SpecialBackButton;
	[Export]
	public Wa2Button SpecialButton;
	[Export]
	public Control Special;
	[Export]
	public Control DigitalNovel;
	[Export]
	public Wa2Button DigitalNovelButton;
	[Export]
	public Wa2Button DigitalNovelBackButton;
	[Export]
	public Wa2Button DigitalNovel1Button;
	[Export]
	public Wa2Button DigitalNovel2Button;
	[Export]
	public Wa2Button SceneReplayButton;
	[Export]
	public Wa2Button VoiceMessageButton;
	private Wa2EngineMain _engine;
	private int _openingGeneration;
	public void CancelOpening()
	{
		_openingGeneration++;
		_skipOpeningAfterReset=false;
		_openingTouch=null;_openingMouse=false;
		ClearCoveredSelection();
		ResetSectionTransition();
		AnimationPlayer.Stop(true);
	}


	public override void _Ready()
	{
		_engine = Wa2EngineMain.Engine;
		StartButton.Pressed += OnStartButtonDown;
		StartBackButton.Pressed += OnStartBackButtonDown;
		QuitButton.Pressed += OnQuitButtonDown;
		// Apple platforms leave apps through the system, never a Quit button.
		if (OS.GetName() is "iOS" or "tvOS") QuitButton.Hide();
		ICButton.Pressed += OnIcButtonDown;
		CcButton.Pressed += OnCCButtonDown;
		SpecialButton.Hide();
		SpecialButton.Pressed += OnSpecialButtonDown;
		SpecialBackButton.Pressed += OnSpecialBackButtonDown;
		// As1Button.Pressed += OnAs1ButtonDown;
		// As2Button.Pressed += OnAs2ButtonDown;
		DigitalNovel1Button.Pressed += OnDigitalNovel1ButtonDown;
		DigitalNovel2Button.Pressed += OnDigitalNovel2ButtonDown;
		DigitalNovelButton.Pressed += OnDigitalNovelButtonDown;
		DigitalNovelBackButton.Pressed += OnDigitalNovelBackButtonDown;
		OptionsButton.Pressed += OnOptionsButtonDown;
		BgmModeButton.Pressed += OnBgmModeButtonDown;
		CodeaButton.Pressed += OnCodeaButtonDown;
		LoadtButton.Pressed += OnLoadButtonDown;
		CgModeButton.Pressed += OnCgModeButtonDown;
		SceneReplayButton.Pressed += OnSceneReplayButtonDown;
		VoiceMessageButton.Pressed+=OnVoiceMessageButtonDown;
	}
	public void OnSceneReplayButtonDown()
	{
		OpenMobilePage(SceneReplayButton,_engine.UiMgr.SceneReplayMenu,_engine.UiMgr.OpenSceneReplayMenu);
	}
	public void OnVoiceMessageButtonDown()
	{
		OpenMobilePage(VoiceMessageButton,_engine.UiMgr.VoiceMessageMenu,_engine.UiMgr.OpenVoiceMessageMenu);
	}
	public void OnDigitalNovelButtonDown()
	{
		ShowSection(DigitalNovelButton, DigitalNovel);
	}
	public void OnDigitalNovelBackButtonDown()
	{
		ShowSection(DigitalNovelBackButton, Special);

	}
	public void OnOptionsButtonDown()
	{
		OpenMobilePage(OptionsButton,_engine.UiMgr.OptionsMenu,_engine.UiMgr.OpenOptionsMenu);
	}
	public void OnCgModeButtonDown()
	{
		OpenMobilePage(CgModeButton,_engine.UiMgr.CGModeMenu,_engine.UiMgr.OpenCGModeMenu);
	}
	public void OnBgmModeButtonDown()
	{
		OpenMobilePage(BgmModeButton,_engine.UiMgr.BgmModeMenu,_engine.UiMgr.OpenBgmModeMenu);
	}
	public void OnLoadButtonDown()
	{
		OpenMobilePage(LoadtButton,_engine.UiMgr.LoadSaveMenu,_engine.UiMgr.OpenLoadMenu);
	}
	public void OnSpecialButtonDown()
	{
		if (_engine.SpecialsUnlocked) ShowSection(SpecialButton, Special);
	}
	public void OnCodeaButtonDown() => StartVisibleEntry(CodeaButton, "3001");
	public void OnCCButtonDown() => StartVisibleEntry(CcButton, "2001");
	public void OnDigitalNovel1ButtonDown() => StartVisibleEntry(DigitalNovel1Button, "5000");
	public void OnDigitalNovel2ButtonDown() => StartVisibleEntry(DigitalNovel2Button, "5100");
	public void OnIcButtonDown() => StartVisibleEntry(ICButton, "1001");
	private void StartVisibleEntry(Wa2Button button, string script)
	{
		if (button.IsVisibleInTree() && !button.Disabled) StartEntry(script, button);
	}
	public void StartChapter(string script) => StartEntry(script, null);
	private async void StartEntry(string script, Wa2Button selected)
	{
		if (!CanNavigateTitle) return;
		if (script is not ("1001" or "2001" or "3001" or "5000" or "5100")) return;
		if (script is "2001" or "3001" && !CanStart(script)) return;
		if (!Wa2Resource.HasScriptPair(script)) return;
		CancelOpening();
		if (UsesSharedMobileLayout && selected != null) RetainCoveredSelection(selected);
		_engine.SoundMgr.StopAll();
		await _engine.UiMgr.Transition.Run(() => {
			_engine.StartScript(script);
			_engine.UiMgr.OpenGame();
		});
	}
	// public async void OnAs1ButtonDown()
	// {
	// 	_engine.SoundMgr.StopBgm();
	// 	AnimationPlayer.Play("close");
	// 	await ToSignal(AnimationPlayer, AnimationPlayer.SignalName.AnimationFinished);
	// 	_engine.StartScript("6001");
	// 	_engine.UiMgr.OpenGame();

	// }
	// public async void OnAs2ButtonDown()
	// {
	// 	_engine.SoundMgr.StopBgm();
	// 	AnimationPlayer.Play("close");
	// 	await ToSignal(AnimationPlayer, AnimationPlayer.SignalName.AnimationFinished);
	// 	_engine.StartScript("6101");
	// 	_engine.UiMgr.OpenGame();

	// }
	public void OnQuitButtonDown()
	{
		GetTree().Quit();
	}
	public void OnStartBackButtonDown()
	{
		ShowSection(StartBackButton, MenuBttons);
	}
	public void RemoteBack()
	{
		if (DigitalNovel.Visible) OnDigitalNovelBackButtonDown();
		else if (Special.Visible) OnSpecialBackButtonDown();
		else if (InitalStart.Visible) OnStartBackButtonDown();
	}
	public void OnSpecialBackButtonDown()
	{
		ShowSection(SpecialBackButton, MenuBttons);
	}
	public void OnStartButtonDown()
	{
		if (CanChooseChapter) ShowSection(StartButton, InitalStart);
		else StartVisibleEntry(StartButton, "1001");
	}
	public async void Open()
	{
		_skipOpeningAfterReset=false;
		ClearCoveredSelection();
		ResetSectionTransition();
		int generation = ++_openingGeneration;
		RefreshProgression();
		Show();
		AnimationPlayer.Play("RESET");
		// Apply the hidden initial state before the first rendered frame.
		AnimationPlayer.Advance(0);
		await ToSignal(AnimationPlayer, AnimationPlayer.SignalName.AnimationFinished);
		if (generation != _openingGeneration || _engine.State != Wa2EngineMain.GameState.TITLE) return;
		_engine.SoundMgr.StopBgm();
		if (_engine.ReplayMode > 0)
		{
			int replay = _engine.ReplayMode;
			_engine.ReplayMode = 0;
			AnimationPlayer.Play("open");
			AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
			MenuBttons.Hide();
			Special.Show();
			if (Wa2PhoneUi.IsEnabled && GetTree().Root.GetNodeOrNull<Wa2PhoneUi>("PhoneUi") is { } phone)
				phone.ReturnFromSceneReplay(replay);
			else OpenMobilePage(SceneReplayButton,_engine.UiMgr.SceneReplayMenu,_engine.UiMgr.OpenSceneReplayMenu);
		}
		else
		{
			// AnimationPlayer.Play("logo");
			// await ToSignal(AnimationPlayer, AnimationPlayer.SignalName.AnimationFinished);
			// Start the title cue as the title opens. Menu navigation or a
			// reduced-motion finish must not be able to cancel the cue.
			_engine.SoundMgr.PlayBgm(31);
			AnimationPlayer.Play("open");
			if(_skipOpeningAfterReset)
			{
				_skipOpeningAfterReset=false;
				AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength+.001);
			}
		}
		
		_engine.ReplayMode = 0;
	}
	private bool CanStart(string script) => _engine.SysSav != null &&
		Wa2Progression.CanStart(script, _engine.ReadSysFlag);
	internal bool CanChooseChapter => CanStart("2001");

	internal void RefreshProgression()
	{
		bool specials = _engine.SpecialsUnlocked;
		SpecialButton.Visible = specials;

		SetChapterAvailability(ICButton, true, "");
		SetChapterAvailability(CcButton, CanStart("2001"), "Complete Introductory Chapter to unlock.");
		SetChapterAvailability(CodeaButton, CanStart("3001"), "Complete the required Closing Chapter ending to unlock.");
	}

	private void RefreshNovelAvailability()
	{
		const string missing = "The imported game data is missing this Digital Novel.";
		SetChapterAvailability(DigitalNovel1Button, Wa2Resource.HasScriptPair("5000"), missing);
		SetChapterAvailability(DigitalNovel2Button, Wa2Resource.HasScriptPair("5100"), missing);
	}

	private static void SetChapterAvailability(Wa2Button button, bool available, string reason)
	{
		button.Disabled = !available;
		button.Modulate = available ? Colors.White : new Color(0.4f, 0.4f, 0.4f);
		button.TooltipText = available ? "" : reason;
		button.AccessibilityDescription = button.TooltipText;
	}
	
	// Called every frame. 'delta' is the elapsed time since the previous frame.
	// public override void _Process(double delta)
	// {
	// }
	public override void _GuiInput(InputEvent @event)
	{
		if (!OwnsTitleInput) return;

		if (@event is InputEventMouseButton && (@event as InputEventMouseButton).ButtonIndex == MouseButton.Left && @event.IsPressed())
		{
			if (AnimationPlayer.IsPlaying() && AnimationPlayer.CurrentAnimation != "close" && !_engine.UiMgr.Transition.Busy)
			{
				AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
			}

		}

	}
}
