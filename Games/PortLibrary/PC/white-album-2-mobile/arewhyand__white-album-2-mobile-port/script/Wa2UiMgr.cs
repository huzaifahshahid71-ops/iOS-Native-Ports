// Apple port: use a separate content catalog for the Special Contents edition.
using Godot;
using System;
using System.Collections.Generic;
[GlobalClass]
public partial class Wa2UiMgr : Control
{
	public Stack<Control> UiQueue = new();
	[Export]
	public UICalender UICalender;
	[Export]
	public UIConfirm UIConfirm;
	[Export]
	public OptionsMenu OptionsMenu;
	[Export]
	public BgmModeMenu BgmModeMenu;
	[Export]
	public Wa2AdvMain AdvMain;
	[Export]
	public TitleMenu TitleMenu;
	[Export]
	public LoadSaveMenu LoadSaveMenu;
	[Export]
	public CGModeMenu CGModeMenu;
	[Export]
	public BackLogMenu BackLogMenu;
	[Export]
	public NovelBackLogMenu NovelBackLogMenu;
	[Export]
	public SceneReplayMenu SceneReplayMenu;
	[Export]
	public VoiceMessageMenu VoiceMessageMenu;
	private Wa2EngineMain _engine;
	public Wa2SpecialMenu SpecialCatalog {get;private set;}
	public Wa2SceneTransition Transition {get;private set;}
	public bool MobileMotionEnabled {get;set;}=true;
	public bool MobileLowPowerActive {get;set;}
	public float MobileMotionScale {get;set;}=1;
	internal int MobileReaderFontSize {get;private set;}=19;
	// Logical viewport Y of the docked keyboard, supplied by the phone bridge.
	internal float? MobileKeyboardTop {get;set;}
	internal int MobileHistoryLineSpacing =>
		_engine.Prefs.ReaderLineSpacing(MobileReaderFontSize,(int)Math.Round(MobileReaderFontSize*.42f));
	internal void SetMobileReaderFont(float size) => MobileReaderFontSize=(int)Math.Round(Mathf.Clamp(size,16,36));
	internal void SetArtworkBackdrop(bool soft, bool winter)
	{
		var style = winter ? Wa2ArtworkView.BackdropStyle.Winter :
			soft ? Wa2ArtworkView.BackdropStyle.Soft : Wa2ArtworkView.BackdropStyle.Plain;
		CGModeMenu?.CGViewer?.SetMobileBackdrop(style);
		VoiceMessageMenu?.VoiceTexture?.SetMobileBackdrop(style);
	}
	private void PushOverlay(Control menu)
	{
		// Runtime catalogs and drama players are added after the legacy pages.
		// Keep the stack's active page above them for drawing and pointer input.
		MoveChild(menu, -1);
		UiQueue.Push(menu);
	}
	public override void _Ready()
	{

		TitleMenu.Visible = false;
		_engine = Wa2EngineMain.Engine;
		Transition=new Wa2SceneTransition {Name="SceneTransition"};AddChild(Transition);
		if (Wa2GameData.Current?.IsSpecialContents == true)
		{
			SpecialCatalog = new Wa2SpecialMenu { Name = "SpecialContentsMenu" };
			AddChild(SpecialCatalog);
		}
	}

	// Called every frame. 'delta' is the elapsed time since the previous frame.
	// public override void _Process(double delta)
	// {
	// }
	public void OpenNovelBackLog()
	{
		if(UiQueue.Contains(NovelBackLogMenu))return;
		NovelBackLogMenu.Open();
		PushOverlay(NovelBackLogMenu);
	}
	public void OpenBackLog()
	{
		if(UiQueue.Contains(BackLogMenu))return;
		BackLogMenu.Open();
		PushOverlay(BackLogMenu);
	}
	public void OpenGame()
	{
		_engine.HideVideo();
		TitleMenu.CancelOpening();
		_engine.SubViewport.Show();
		_engine.State = Wa2EngineMain.GameState.GAME;
		JumpScene(AdvMain);
		AdvMain.Hide();
	}
	public void ReturnScene()
	{
		if (UiQueue.Count > 0)
		{
			Control ui = UiQueue.Pop();
			ui.Hide();
			if (UiQueue.TryPeek(out var underlying))
			{
				if (underlying == TitleMenu) TitleMenu.ReturnFromCoveredPage();
				if (underlying is Wa2SpecialMenu catalog) catalog.ReturnFromCoveredPage();
			}
		}
	}
	public void OpenOptionsMenu()
	{
		if(UiQueue.Contains(OptionsMenu))return;
		OptionsMenu.Open();
		PushOverlay(OptionsMenu);
	}
	public void OpenVoiceMessageMenu()
	{
		if(UiQueue.Contains(VoiceMessageMenu))return;
		VoiceMessageMenu.Open();
		PushOverlay(VoiceMessageMenu);
	}
	public void OpenSaveMenu()
	{
		if(UiQueue.Contains(LoadSaveMenu))return;
		LoadSaveMenu.Open(DataMode.Save);
		PushOverlay(LoadSaveMenu);
	}
	public void OpenCGModeMenu()
	{
		if(UiQueue.Contains(CGModeMenu))return;
		CGModeMenu.Open();
		PushOverlay(CGModeMenu);
	}
	public void OpenSceneReplayMenu()
	{
		if(UiQueue.Contains(SceneReplayMenu))return;
		SceneReplayMenu.Open();
		PushOverlay(SceneReplayMenu);
	}
	public void OpenBgmModeMenu()
	{
		if(UiQueue.Contains(BgmModeMenu))return;
		BgmModeMenu.Open();
		PushOverlay(BgmModeMenu);
	}
	public void OpenLoadMenu()
	{
		if(UiQueue.Contains(LoadSaveMenu))return;
		LoadSaveMenu.Open(DataMode.Load);
		PushOverlay(LoadSaveMenu);
	}
	internal void OpenImportMenu(Wa2SaveTransfer.Draft draft, Action leaveForStory)
	{
		if(UiQueue.Contains(LoadSaveMenu))return;
		LoadSaveMenu.OpenImport(draft, leaveForStory);
		PushOverlay(LoadSaveMenu);
	}
	public void OpenConfirm(string text1, string text2, bool confirm, Action action)
	{
		if (!confirm && string.IsNullOrEmpty(text2))
		{
			action?.Invoke();
			return;
		}
		if(UiQueue.Count==0 || UiQueue.Peek()!=UIConfirm) PushOverlay(UIConfirm);
		UIConfirm.Open(text1, text2, confirm, action);

	}
	public void OpenNotice(string text, Action suppress=null)
	{
		if(UiQueue.Count==0 || UiQueue.Peek()!=UIConfirm)PushOverlay(UIConfirm);
		UIConfirm.OpenNotice(text,suppress);
	}
	public void OpenTimedTip(string text)
	{
		if(UiQueue.Count==0 || UiQueue.Peek()!=UIConfirm)PushOverlay(UIConfirm);
		UIConfirm.OpenTimedTip(text);
	}
	public void ReturnToTitleOpening()
	{
        if(SpecialCatalog!=null) { OpenTitleMenu(); return; }
		_engine.HideVideo();TitleMenu.CancelOpening();
		_engine.ScriptStack.Clear();_engine.Script=null;_engine.Reset();
		_engine.SubViewport.Hide();JumpScene(TitleMenu);TitleMenu.Hide();
		_engine.State=Wa2EngineMain.GameState.LOGO;
	}
	public void OpenTitleMenu()
	{
		_engine.HideVideo();
		_engine.State = Wa2EngineMain.GameState.TITLE;
		// _engine.ReplayMode = 0;
		_engine.ScriptStack.Clear();
		_engine.Script = null;
		_engine.Reset();
		_engine.SubViewport.Hide();

		if (SpecialCatalog != null)
		{
			SpecialCatalog.ShowTitle();
			JumpScene(SpecialCatalog);
			_engine.SoundMgr.SetSpecialMenuMusic(true);
		}
		else if (_engine.ReplayMode > 0 && TitleMenu.UsesSharedMobileLayout)
		{
			SceneReplayMenu.PrepareReplayReturn(_engine.ReplayMode);
			JumpScene(TitleMenu);
			// Prepare the destination before a caller reveals its black cover.
			TitleMenu.OpenReplayParent(SceneReplayMenu);
			OpenSceneReplayMenu();
		}
		else
		{
			TitleMenu.Open();
			JumpScene(TitleMenu);
		}
	}
	public void OpenUICalender()
	{
		if (UiQueue.Contains(UICalender)) return;
		PushOverlay(UICalender);
		UICalender.Open();
	}
	public void JumpScene(Control scene)
	{
		while (UiQueue.Count > 0)
		{
			Control ui = UiQueue.Pop();
			ui.Hide();
		}
		scene.Show();
		UiQueue.Push(scene);
	}
}
