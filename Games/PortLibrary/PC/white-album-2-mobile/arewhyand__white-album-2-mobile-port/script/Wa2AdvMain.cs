using Godot;
using System;
//对话框状态
public partial class Wa2AdvMain : Control
{

	// public bool NovelMode = false;
	[Export]
	public Wa2Button BackLogButton;
	[Export]
	public TextureRect IsReadTexture;
	[Export]
	public TextureRect AutoModeTexture;
	[Export]
	public TextureRect SkipModeTexture;
	[Export]
	public Wa2Button SaveButton;
	[Export]
	public Wa2Button LoadButton;
	[Export]
	public Wa2Button OptionButton;
	[Export]
	public Wa2Button AutoButton;
	[Export]
	public Wa2Button SkipButton;
	[Export]
	public Wa2Button OffButton;
	[Export]
	public VBoxContainer SelectMessageContainer;
	[Export]
	public Wa2Label NameLabel;
	[Export]
	public Wa2Label TextLabel;
	[Export]
	public AnimatedSprite2D WaitSprite;
	[Export]
	public TextureRect Window;
	[Export]
	public Control MessageBox;
	[Export]
	public ColorRect Mask;
	public int PageAnime = 2;
	public bool WaitKey;
	internal bool UseContinuousReading;
	internal Func<int, string, bool> FitsReadingPage;
	internal bool ContinuesDesktopWrap(TextParseResult result)
	{
		if (!UseContinuousReading || _engine.DemoMode || !result.ShortContinuation || !_engine.UsesVerifiedMaoScript ||
		    _engine.DialogueOrigins.Count != 1 || _engine.Script is not {} script) return false;
		var origin = _engine.DialogueOrigins[0];
		return origin.Script == script.ScriptName && origin.Slot > 0 && origin.Slot < script.Texts.Count &&
		    script.Texts[origin.Slot] == TextLabel.Text &&
		    Wa2GameData.Current?.OriginalTextHasNoWait(origin) == true;
	}

	private bool ContinuesSupplementalMessage(out string continuation)
	{
		continuation = null;
		if (!UseContinuousReading || _engine.DemoMode || !_engine.UsesVerifiedEnglishScript || _engine.CurMessageIdx <= 0 ||
		    _engine.DialogueOrigins.Count != 1 || _engine.Script is not {} script ||
		    string.IsNullOrEmpty(TextLabel.Text) || !script.TryPeekSupplementalMessage(out int nextSlot)) return false;
		var origin = _engine.DialogueOrigins[0];
		if (origin.Script != script.ScriptName || origin.Slot <= 0 || origin.Slot >= script.Texts.Count ||
		    script.Texts[origin.Slot] != TextLabel.Text || Wa2GameData.Current is not {} data ||
		    !data.OriginalTextHasNoWait(origin, out int originalSlots) || nextSlot < originalSlots) return false;

		// Tilde is the banks' encoding for a comma. Trim horizontal padding
		// only. A newline, trailing formatting command or closed quotation is
		// not evidence of a split sentence. The adjacent VM call inherits the
		// same speaker and voice, so this also works inside spoken dialogue.
		if (!IsSplitReadingSentence(TextLabel.Text, script.Texts[nextSlot])) return false;
		continuation = script.Texts[nextSlot];
		return true;
	}

	internal static bool IsSplitReadingSentence(string current, string next)
	{
		var before = current.AsSpan().TrimEnd(" ^\t".AsSpan());
		var after = next.AsSpan().TrimStart(" ^\t".AsSpan());
		if (before.IsEmpty || after.IsEmpty || !char.IsAsciiLetterLower(after[0])) return false;
		if (before.Length >= 2 && before[^2] == '\\') return false;
		return char.IsAsciiLetterOrDigit(before[^1]) || before[^1] is ',' or '~';
	}
	// [Export]
	// public Control DebugUi;
	// 	[Export]
	// public bool Debug;
	private Wa2EngineMain _engine;
	public Action<string> MobileCommand;
	public string OriginText = "";
	public string CurName = "";
	public int TextProgress = 0;
	public int ParseMode = 2;
	public enum AdvState
	{
		PARSE_TEXT = 0,
		FADE_IN = 1,
		FADE_OUT = 2,
		WAIT_CLICK = 3,
		END = 4,
		NONE = 5,
		HIDE = 6
	}
	public AdvState State = AdvState.END;
	public void UpdateWindowAlpha()
	{
		MessageBox.Visible=!_engine.NovelMode && _engine.Prefs.GetConfig("win_disp")!=0;
		if (_engine.BgInfo.Type == 1)
		{
			SetWindowAlpha(_engine.Prefs.GetConfig("win_alpha_vis"));
		}
		else
		{
			if (_engine.NovelMode)
			{
				Mask.SelfModulate = new Color(1, 1, 1, _engine.Prefs.GetConfig("win_alpha_novel") / 256f);
			}
			else
			{
				SetWindowAlpha(_engine.Prefs.GetConfig("win_alpha"));
			}
		}
	}
	// public bool Active;
	public void SetNovelMode(bool flag)
	{
		_engine.NovelMode = flag;
		if (flag)
		{
			MessageBox.Hide();
			TextLabel.Position = new Vector2(80, 40);
			Mask.Show();
			TextLabel.MaxChars = 39;
		}
		else
		{
			MessageBox.Visible = _engine.Prefs.GetConfig("win_disp") != 0;
			Mask.Hide();
			TextLabel.FontSize = 28;
			TextLabel.MaxChars = 28;
			TextLabel.Position = new Vector2(278, 562);
		}
	}
	public void Init(Wa2EngineMain e)
	{
		_engine = e;
		Visible = false;
		WaitSprite.Hide();
		Modulate = new Color(1, 1, 1, 0);
		LoadButton.Pressed += OnLoadButtonDown;
		SaveButton.Pressed += OnSaveButtonDown;
		AutoButton.Pressed += OnAutoButtonDown;
		SkipButton.Pressed += OnSkipButtonDown;
		OffButton.Pressed += OnOffButtonDown;
		OptionButton.Pressed += OnOptionButtonDown;
		BackLogButton.Pressed += OnBackLogButtonDown;
		// Touch devices have no Esc key; on the Mac it makes the menu discoverable.
		if (_engine.ShowTouchMenu && (OS.GetName() is "iOS" or "macOS")) AddTouchMenuButton();
		for (int i = 0; i < SelectMessageContainer.GetChildCount(); i++)
		{
			int idx = i;
			SelectMessageContainer.GetChild<SelectMessage>(i).Pressed += () => OnSelectMessageButtonDown(idx);
		}
	}
	// Apple port: touch devices have no Esc/Menu key and the original quick
	// menu has no title or pause entry, so add a 72 px (44 pt on iPhone) button.
	private void AddTouchMenuButton()
	{
		var style = new StyleBoxFlat { BgColor = new Color(0, 0, 0, 0.35f), CornerRadiusTopLeft = 36, CornerRadiusTopRight = 36,
			CornerRadiusBottomLeft = 36, CornerRadiusBottomRight = 36 };
		var button = new Button { Name = "TouchMenuButton", Text = "≡", Position = new Vector2(1196, 12), Size = new Vector2(72, 72),
			FocusMode = FocusModeEnum.None, Theme = new Theme { DefaultFont = ResourceLoader.Load<Font>("res://assets/ui_fonts/NotoSansCJKsc-Regular.otf"), DefaultFontSize = 44 } };
		foreach (string state in new[] { "normal", "hover", "pressed", "focus" }) button.AddThemeStyleboxOverride(state, style);
		button.Modulate = new Color(1, 1, 1, 0.8f);
		button.Pressed += Wa2RemoteNavigation.OpenPause;
		AddChild(button);
	}
	public void OnOptionButtonDown()
	{
		if(MobileCommand!=null) {MobileCommand("settings");return;}
		_engine.UiMgr.OpenOptionsMenu();
	}
	public void OnAutoButtonDown()
	{
		_engine.AutoMode = !_engine.AutoMode;
		if (_engine.AutoMode)
		{
			_engine.StopSkip();
			_engine.AutoModeStart();
		}
	}
	public void OnBackLogButtonDown()
	{
		if(MobileCommand!=null) {MobileCommand("history");return;}
		if (_engine.Backlogs.Count <= 0)
		{
			return;
		}
		if (_engine.NovelMode)
		{
			_engine.UiMgr.OpenNovelBackLog();
		}
		else
		{
			_engine.UiMgr.OpenBackLog();
		}

	}
	public void OnSkipButtonDown()
	{
		_engine.StopAutoMode();
		if (!_engine.HasReadMessage && !_engine.Prefs.AllowUnreadSkipping)
		{
			_engine.SkipMode = false;
		}
		else
		{
			_engine.SkipMode = !_engine.SkipMode;
		}
	}
	public bool CanSelectChoice(int idx) => Visible && SelectMessageContainer.Visible &&
		_engine.State==Wa2EngineMain.GameState.GAME && !_engine.IsMovieActive && !_engine.UiMgr.Transition.Busy &&
		_engine.UiMgr.UiQueue.TryPeek(out var top) && top==this &&
		idx >= 0 && idx < _engine.SelectItems.Count && idx < SelectMessageContainer.GetChildCount() &&
		_engine.Script?.Args.Count > 0 && !SelectMessageContainer.GetChild<SelectMessage>(idx).Disabled &&
		_engine.SelectItems[idx].V2 == _engine.ReadSysFlag(_engine.SelectItems[idx].V1);

	public bool WaitingForChoicePassage { get; internal set; }
	public void OnSelectMessageButtonDown(int idx)
	{
		// Native controls and gestures must obey the same route gates as the
		// original buttons. Recheck here, including stale/double-delivered input.
		if (!CanSelectChoice(idx)) return;
		for (int i = 0; i < SelectMessageContainer.GetChildCount(); i++)
		{
			SelectMessageContainer.GetChild<SelectMessage>(i).Hide();
		}
		_engine.Script.Args[^1].Set(idx);
		_engine.WirtSysFlag(_engine.SelectIdx, (1 << idx) | _engine.ReadSysFlag(_engine.SelectIdx));
		_engine.SelectItems.Clear();
		WaitingForChoicePassage = true;
		SelectMessageContainer.Hide();
		State = AdvState.END;
	}

	public void OnOffButtonDown()
	{
		if(MobileCommand!=null) {MobileCommand("hide");return;}
		if (State == AdvState.WAIT_CLICK)
		{
			HideAdv();
		}

	}
	public void HideAdv()
	{
		State = AdvState.HIDE;
		_engine.StopSkip();
		_engine.StopAutoMode();
		_engine.AdvMain.Hide();
	}
	public void ClearText()
	{
		TextLabel.SetText("");
		NameLabel.SetText("");
		TextProgress = 0;
		TextLabel.Segment = 0;
	}
	public void SetDemoMode(bool b)
	{
		if (MobileCommand != null) return;
		if (b)
		{
			LoadButton.Visible = false;
			SaveButton.Visible = false;
			AutoButton.Visible = false;
			OffButton.Visible = false;
			BackLogButton.Visible = false;
			OptionButton.Visible = false;
		}
		else
		{
			if (_engine.ReplayMode == 0)
			{
				LoadButton.Visible = true;
				SaveButton.Visible = true;
			}

			AutoButton.Visible = true;
			OffButton.Visible = true;
			BackLogButton.Visible = true;
			OptionButton.Visible = true;

		}
	}

	public void Update()
	{
		if (State == AdvState.WAIT_CLICK && !SelectMessageContainer.Visible && !_engine.CanSkip() && !_engine.AutoMode && !_engine.DemoMode)
		{
			WaitSprite.Show();
		}
		else
		{
			WaitSprite.Hide();
		}
		switch (State)
		{
			case AdvState.PARSE_TEXT:
				TextParseResult r;
				int magWait = _engine.Prefs.GetMsgWait();
				if (_engine.CanSkip() || _engine.ClickedInWait || magWait == 0)
				{
					r = TextLabel.Update(9999);
				}
				else
				{
					if (_engine.DemoMode)
					{
						TextProgress += 2;
					}
					else
					{
						TextProgress += magWait;
						// GD.Print(TextProgress);
					}
					r = TextLabel.Update(TextProgress);
				}
				if (r.ParseEnd)
				{
					if (r.WaitKey)
					{
						TextLabel.Segment++;
						TextProgress = 0;
						// Keep the original segment number for saves and reveal
						// timing, but pass through a verified desktop-only page boundary.
						WaitKey = !ContinuesDesktopWrap(r) || FitsReadingPage?.Invoke(TextLabel.Segment,null)!=true;
						if(WaitKey)State = AdvState.WAIT_CLICK;
					}
					else if (ParseMode == 2)
					{
						TextLabel.Segment++;
						TextProgress = 0;
						// Leave the next opcode to the normal script tick.
						// Its text, save address and read tracking stay intact.
						bool joinsNext=ContinuesSupplementalMessage(out string continuation) &&
						    FitsReadingPage?.Invoke(TextLabel.Segment-1,continuation)==true;
						if(joinsNext && _engine.Backlogs.Count>0)_engine.Backlogs[^1].JoinsNextInBook=true;
						State = joinsNext ? AdvState.END : AdvState.WAIT_CLICK;

						WaitKey = false;
					}
					else if (ParseMode == 1)
					{
						TextLabel.Segment++;
						TextProgress = 0;
						State = AdvState.END;
						WaitKey = false;
					}
					if (_engine.Backlogs.Count > 0)
					{
						_engine.Backlogs[^1].Segment = Math.Max(0, TextLabel.Segment - 1);
					}
				}

				break;
			case AdvState.FADE_IN:
				break;
			case AdvState.FADE_OUT:
				break;
			case AdvState.WAIT_CLICK:
				r = TextLabel.Update(0);
				WaitSprite.Position = TextLabel.Position + r.EndPosition;
				if (!WaitKey)
				{
					WaitSprite.Play("page2");
				}
				else
				{
					WaitSprite.Play("page1");
				}
				break;
			case AdvState.END:

				break;
			case AdvState.HIDE:
				break;
		}

		bool showSamples = _engine.Prefs.Placement.Editing;
		AutoModeTexture.Visible = showSamples || _engine.AutoMode;
		SkipModeTexture.Visible = showSamples || _engine.SkipMode;
		IsReadTexture.Visible = showSamples || _engine.HasReadMessage;
	}
	public void Clear()
	{
		ClearText();
		// TextLabel.Segment = 0;
		Modulate = new Color(1, 1, 1, 0);
	}
	public void AdvShow(bool fade = true)
	{

		if (!Visible || Modulate.A < 1)
		{
			// TextLabel.Clear();
			if (fade)
			{
				AdvFade(0.2f, true);
			}
			else
			{
				Visible = true;
				Modulate = new Color(1, 1, 1, 1);
				State = AdvState.WAIT_CLICK;
			}
		}
		else
		{
			State = AdvState.PARSE_TEXT;
			NameLabel.Update(-1);

		}
		// The mobile dock owns its reparented buttons, including the
		// collapsed state, while desktop still follows the original scene.
		if (MobileCommand == null)
		{
			SaveButton.Visible = LoadButton.Visible = _engine.ReplayMode == 0 && !_engine.DemoMode;
		}
	}
	public void AdvHide(float time = 0.2f)
	{
		AdvFade(time, false);
	}
	public void NeveHide(float time)
	{
		_engine.AnimatorMgr.AddFeadAnimation(Mask, time, 0.0f);
	}
	public void NeveShow(float time)
	{
		_engine.AnimatorMgr.AddFeadAnimation(Mask, time, 1.0f);
	}
	public void AdvFade(float time, bool fadein)
	{
		_engine.AnimatorMgr.AddAdvFeadAnimation(this, time, fadein);
	}
	public void NovelHide(float time)
	{
		_engine.AnimatorMgr.AddFeadAnimation(Mask, time, 0f);
		_engine.AnimatorMgr.AddFeadAnimation(TextLabel, time, 0f);
	}
	public void NovelShow(float time)
	{
		_engine.AnimatorMgr.AddFeadAnimation(Mask, time, 1f);
		_engine.AnimatorMgr.AddFeadAnimation(TextLabel, time, 1f);
	}
	public void ShowText(bool fade = true)
	{
		WaitingForChoicePassage = false;


		// ClearText();
		// TextLabel.Modulate=new Color(1, 1, 1, 1);
		// Mask.Modulate = new Color(1, 1, 1, 1);
		if (_engine.NovelMode && Mask.Modulate.A < 1)
		{
			NovelShow(0.2f);
		}
		if (!fade)
		{
			NameLabel.Update(-1);
		}
		AdvShow(fade);
		_engine.BeginReadMessage();
		if (!_engine.HasReadMessage)
		{
			if (!_engine.Prefs.AllowUnreadSkipping)
			{
				_engine.StopSkip();
			}
		}
		UpdateWindowAlpha();
	}
	public void OnSaveButtonDown()
	{
		if(MobileCommand!=null) {MobileCommand("saves");return;}
		if ((State != AdvState.WAIT_CLICK && !_engine.AdvMain.SelectMessageContainer.Visible) || _engine.WaitTimer.IsActive())
		{
			return;
		}
		_engine.UiMgr.OpenSaveMenu();
	}
	public void OnLoadButtonDown()
	{
		if(MobileCommand!=null) {MobileCommand("loads");return;}
		if ((State != AdvState.WAIT_CLICK && !_engine.AdvMain.SelectMessageContainer.Visible) || _engine.WaitTimer.IsActive())
		{
			return;
		}
		_engine.UiMgr.OpenLoadMenu();
	}
	public void SetWindowAlpha(int alpha)
	{
		Window.Modulate = new Color(1, 1, 1, alpha / 256f);
	}
}
