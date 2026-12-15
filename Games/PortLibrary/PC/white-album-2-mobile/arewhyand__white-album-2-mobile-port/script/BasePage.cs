
using System.Collections.Generic;
using Godot;
public partial class BasePage : Control
{
  // Original Options recording (17.8–18.133s): stationary frame, content
  // fade-out then fade-in. Shared by all four Options pages and their subpages.
  protected const double PageContentFadeSeconds=.15;
  [Export]
  public BgmPlayer BgmPlayer;
  [Export]
  public Wa2Button ExitBtn;
  [Export]
  public AnimationPlayer AnimationPlayer;
  public Wa2EngineMain _engine;
  private bool _closing;

  public virtual void Open()
  {
    _closing=false;
    DisabledAllButton();
    BgmPlayer.Show();
    PlayPageAnimation("open");
  }
  private void PlayPageAnimation(string name)
  {
    AnimationPlayer.Play(name);
    // Apply authored visibility and opacity before the next render.
    AnimationPlayer.Advance(0);
    ApplyMobilePageMotion();
  }
  private void ApplyMobilePageMotion()
  {
    if(!UsesSharedMobileLayout)return;
    bool animated=_engine.UiMgr.MobileMotionEnabled;
    AnimationPlayer.SpeedScale=animated?1/_engine.UiMgr.MobileMotionScale:1;
    if(!animated && AnimationPlayer.IsPlaying())AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
  }
  public override void _Ready()
  {
    _engine = Wa2EngineMain.Engine;
    ExitBtn.Pressed += OnExitBtnDown;
    AnimationPlayer.AnimationFinished += OnAnimationFinished;
  }
  public List<Wa2Button> GetAllButtons(Node node, List<Wa2Button> list = null)
  {
    list ??= new List<Wa2Button>();
    foreach (Node child in node.GetChildren())
    {
      if (child is Wa2Button btn)
        list.Add(btn);
      GetAllButtons(child, list);
    }
    return list;
  }
  public virtual void Close()
  {
    if(_closing || !IsVisibleInTree() || _engine.UiMgr.UiQueue.Count==0 ||
        _engine.UiMgr.UiQueue.Peek()!=this)return;
    _closing=true;
    DisabledAllButton();
    PlayPageAnimation("close");
    // The authored close animation hides the meter at its final frame. Keep
    // it under the page's opacity transform until then, like the other art.
    // _engine.UiMgr.UiQueue.Pop();
  }
  public virtual void FaseClose()
  {
    if(_engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    _closing=false;
    AnimationPlayer.Stop();
    _engine.UiMgr.ReturnScene();
  }
  // Apple port: list menus scroll by touch drag, mouse wheel and trackpad pan.
  private float _dragAccumulated, _panAccumulated;
  protected int ScrollStepsFor(InputEvent input)
  {
    if (_engine == null || !Visible || _engine.UiMgr.UiQueue.Count == 0 || _engine.UiMgr.UiQueue.Peek() != this) return 0;
    switch (input)
    {
      case InputEventScreenTouch { Pressed: true }:
        _dragAccumulated = 0;
        return 0;
      case InputEventScreenDrag drag:
        return Wa2TouchInput.DragSteps(ref _dragAccumulated, drag.Relative.Y);
      case InputEventMouseButton { Pressed: true, ButtonIndex: MouseButton.WheelUp }:
        return -1;
      case InputEventMouseButton { Pressed: true, ButtonIndex: MouseButton.WheelDown }:
        return 1;
      case InputEventPanGesture pan:
        return Wa2TouchInput.DragSteps(ref _panAccumulated, -pan.Delta.Y, 2f);
      default:
        return 0;
    }
  }
  protected void ScrollBy(ScrollBar bar, InputEvent input)
  {
    int steps = ScrollStepsFor(input);
    if (steps == 0) return;
    bar.Value = Mathf.Clamp(bar.Value + steps, bar.MinValue, bar.MaxValue);
    GetViewport().SetInputAsHandled();
  }
  public virtual void OnExitBtnDown()
  {
    if(!IsVisibleInTree() || AnimationPlayer.IsPlaying() || _engine.UiMgr.Transition.Busy ||
        _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    Close();

  }
  public virtual void OnAnimationFinished(StringName anime)
  {
    if (anime == "close")
    {
      if(!_closing)return;
      _closing=false;
      // A title/load handoff can retire a menu before its old animation's
      // completion is delivered. Never pop the replacement screen.
      if(_engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
      OnCloseAnimationFinished();
    }
    if (anime == "open")
    {
      OnOpenAnimationFinished();
    }
  }
  public virtual void OnCloseAnimationFinished()
  {
    _engine.UiMgr.ReturnScene();
  }
  public virtual void OnOpenAnimationFinished()
  {
    EnabledAllButton();
  }
  public void DisabledAllButton()
  {
    foreach (Wa2Button btn in GetAllButtons(this))
    {
      btn.MouseFilter = Control.MouseFilterEnum.Ignore;
    }

  }
  public void EnabledAllButton()
  {
    foreach (Wa2Button btn in GetAllButtons(this))
    {
      btn.MouseFilter = Control.MouseFilterEnum.Stop;
    }
  }
}
