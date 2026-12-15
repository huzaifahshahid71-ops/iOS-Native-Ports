using Godot;
using System;

public partial class UICalender : Control
{
	[Export]
	public AnimationPlayer AnimationPlayer;
	[Export]
	public TextureRect BgImage;
	[Export]
	public TextureRect WeekDay;
	[Export]
	public TextureRect Num1;
	[Export]
	public TextureRect Num2;
	[Export]
	public TextureRect Num3;
	[Export]
	public TextureRect Num4;
	public Wa2EngineMain _engine;
	private Control _date;
	private TextureRect _horizontalRule;
	private TextureRect _verticalRule;
	private Vector2 _weekdayHome;
	private bool _mobile;
	private bool _portrait;
	public override void _Ready()
	{
		_engine = Wa2EngineMain.Engine;
		_date = Num1.GetParent<Control>();
		_horizontalRule = GetNode<TextureRect>("H");
		_verticalRule = GetNode<TextureRect>("V");
		_weekdayHome = WeekDay.Position;
		_date.PivotOffset = new Vector2(Num1.Position.X, Num1.Position.Y + Num1.Size.Y);
		AnimationPlayer.AnimationFinished += anime =>
		{
			if (anime == "open") Close();
		};
	}

	public void ConfigureMobileViewport(Vector2 viewport)
	{
		_mobile = true;
		_portrait = viewport.Y > viewport.X;
		LayoutCalendar();
	}

	private void LayoutCalendar()
	{
		// Keep the original moving date row just above the horizontal rule.
		// On a narrow portrait canvas, enlarge the glyphs independently of
		// the fixed-aspect artwork and keep a one-digit day with its weekday.
		const float minimumNumberHeight = 29;
		float artScale = GetGlobalTransform().X.Length();
		float scale = _portrait && artScale > 0
			? Mathf.Max(1, minimumNumberHeight / (Num1.Size.Y * artScale)) : 1;
		_date.Scale = Vector2.One * scale;
		WeekDay.Position = _weekdayHome - new Vector2(_portrait && !Num4.Visible ? Num4.Size.X : 0, 0);

		// Keep the existing thin textures visible as they cross the scaled
		// card. The animation still controls each rule's position.
		float ruleThickness = _mobile && artScale > 0 ? Mathf.Max(1, 1 / artScale) : 1;
		_horizontalRule.Size = new Vector2(_horizontalRule.Size.X, ruleThickness);
		_verticalRule.Size = new Vector2(ruleThickness, _verticalRule.Size.Y);
	}
  public override void _Process(double delta)
  {
    // AnimationMixer may briefly apply RESET visibility while opening. Only
    // cancel a hidden animation after navigation has actually removed it.
    if (!Visible && !_engine.UiMgr.UiQueue.Contains(this)) {
        if (AnimationPlayer.IsPlaying()) AnimationPlayer.Stop(true);
        return;
    }
    if(AnimationPlayer.IsPlaying()){
			if(_engine.CanSkip()){
				AnimationPlayer.SpeedScale=8;
			}else{
				AnimationPlayer.SpeedScale=1;
			}
		}
  }

	public void Close()
	{
		AnimationPlayer.Stop(true);
		Hide();
		// A title/load transition may already have replaced this overlay. A
		// delayed animation completion must never pop that newer screen.
		if (_engine.UiMgr.UiQueue.Count > 0 && _engine.UiMgr.UiQueue.Peek() == this)
			_engine.UiMgr.ReturnScene();
	}
	public void Open()
	{
		AnimationPlayer.Stop();
		AnimationPlayer.SpeedScale=1;
		if (_engine.GameFlags[0] == 2)
		{
			BgImage.Texture = ResourceLoader.Load<Texture2D>("res://assets/grp/calender_01.png");
		}
		else
		{
			BgImage.Texture = ResourceLoader.Load<Texture2D>("res://assets/grp/calender_00.png");
		}
		(WeekDay.Texture as AtlasTexture).Region = new Rect2(104 * _engine.Calender.DayOfWeek, 0, 104, 32);
		if (_engine.Calender.Month >= 10)
		{
			Num1.Show();
			(Num1.Texture as AtlasTexture).Region = new Rect2(40 * (_engine.Calender.Month / 10), 0, 40, 48);
			(Num2.Texture as AtlasTexture).Region = new Rect2(40 * (_engine.Calender.Month % 10), 0, 40, 48);
		}
		else
		{
			Num1.Hide();
			(Num2.Texture as AtlasTexture).Region = new Rect2(40 * _engine.Calender.Month, 0, 40, 48);
		}
		if (_engine.Calender.Day >= 10)
		{
			Num4.Show();
			(Num3.Texture as AtlasTexture).Region = new Rect2(40 * (_engine.Calender.Day / 10), 0, 40, 48);
			(Num4.Texture as AtlasTexture).Region = new Rect2(40 * (_engine.Calender.Day % 10), 0, 40, 48);
		}
		else
		{
			Num4.Hide();
			(Num3.Texture as AtlasTexture).Region = new Rect2(40 * _engine.Calender.Day, 0, 40, 48);
		}
		LayoutCalendar();
		AnimationPlayer.Play("open");
		AnimationPlayer.Advance(0);
	}
}
