using System;
using System.Threading.Tasks;
using Godot;
public partial class UIConfirm : Control
{
  [Export]
  public Wa2Button ConfirmBtn;
  [Export]
  public Wa2Button CancelBtn;
  [Export]

  public Label ConfirmLabel;
  [Export]
  public Control ConfirmMessage;
  [Export]
  public Control TipMessage;
  [Export]
  public Label TipLabel;
  public Action ConfirmAction;
  public event Action Closed;
  private int _generation;
  private bool _accepted;
  private Tween _tipFade;
  private Tween _confirmationFade;
  public bool ConfirmationClosing {get;private set;}
  public bool ConfirmationTransitioning=>ConfirmationClosing || (_confirmationFade?.IsRunning()??false);
  private Wa2Label _messageText, _tipText;
  public Wa2EngineMain _engine;
  public override void _Ready()
  {
    _engine = Wa2EngineMain.Engine;
    ConfirmBtn.Pressed += OnConfirmBtnDown;
    CancelBtn.Pressed += OnCancelBtnDown;
    _messageText=new Wa2Label {FontSize=24,MaxChars=19,MaxLines=20,ParagraphSpacing=6};
    _tipText=new Wa2Label {FontSize=24,MaxChars=17,MaxLines=20};
    ConfirmMessage.AddChild(_messageText);TipMessage.AddChild(_tipText);
    ConfirmLabel.Hide();TipLabel.Hide();
    // Original confirmation buttons sit below the message, not inside its band.
    ConfirmBtn.GetParent<Control>().Position=new Vector2(104,128);
  }
  public void ConfigureMobileViewport(Vector2 viewport,Rect2 safe)
  {
    if(_messageScroll!=null && _mobileSafe==safe && Size==viewport)return;
    ZIndex=20;TopLevel=true;SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);Position=Vector2.Zero;Size=viewport;Scale=Vector2.One;
    LayoutMobileConfirmation(safe);
  }
  public void Open(string text1, string text2, bool confirm, Action action)
  {
    text1=AuthoredLineBreaks(Wa2MenuText.Message(text1,Wa2MenuText.Japanese));
    text2=AuthoredLineBreaks(Wa2MenuText.Message(text2,Wa2MenuText.Japanese));
    ResetNoticePresentation();
    ResetTipFade();
    _generation++; _accepted=false;
    ConfirmMessage.Hide(); TipMessage.Hide();
    Show();
    ConfirmLabel.Text = text1;
    TipLabel.Text = text2;
    CenterText(_messageText,text1,544,48);
    CenterText(_tipText,text2,480,38);
    if(_mobileSafe.Size.X>0)LayoutMobileConfirmation(_mobileSafe,true);
    ConfirmAction = action;
    if (confirm)
    {
      ConfirmMessage.Show();
      FadeConfirmationIn();
    }
    else
    {
      ShowTip();
      ConfirmAction();
    }

  }
  private static string AuthoredLineBreaks(string text) =>
    text?.Replace("\r\n","\n").Replace("\r","\n").Replace("\n","\\n");

  public void OpenNotice(string text, Action suppress = null)
  {
    Open(text,"",true,()=>{if(_noticeToggle?.ButtonPressed==true)suppress?.Invoke();});
    ConfigureNoticePresentation(suppress!=null);
    if(_mobileSafe.Size.X>0)LayoutMobileConfirmation(_mobileSafe,true);
  }
  public async void OpenTimedTip(string text)
  {
    Open("",text,false,()=>{});
    await DismissTipAfter(1);
  }
  public async Task<bool> DismissTipAfter(double holdSeconds)
  {
    int generation=_generation;
    await ToSignal(GetTree().CreateTimer(holdSeconds),SceneTreeTimer.SignalName.Timeout);
    bool OwnsTip()=>generation==_generation && Visible && TipMessage.Visible &&
      _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
    if(!OwnsTip())return false;
    if(_engine.UiMgr.MobileMotionEnabled){
      _tipFade?.Kill();
      var fade=CreateTween();_tipFade=fade;
      fade.TweenProperty(TipMessage,"modulate:a",0f,.16*_engine.UiMgr.MobileMotionScale);
      fade.Parallel().TweenProperty(GetNode<CanvasItem>("Mask"),"modulate:a",0f,.16*_engine.UiMgr.MobileMotionScale);
      // A replacement dialog kills this tween. Do not await its Finished
      // signal, which is never emitted when a tween is killed.
      while(OwnsTip() && fade.IsRunning())await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
    }
    if(!OwnsTip())return false;
    Close();return true;
  }
  public void OnConfirmBtnDown()
  {
    if(_accepted || !Visible || !ConfirmMessage.Visible)return;
    _accepted=true;
    int generation=_generation;
    ConfirmAction?.Invoke();
    // Callbacks may close this modal or replace it with another one. Never
    // hide the replacement or show an obsolete success notice afterwards.
    if(generation!=_generation || !Visible)return;
    if (TipLabel.Text != "")
    {
      _confirmationFade?.Kill();
      ShowTip();
      ConfirmMessage.Hide();
    }
    else FadeConfirmationOut();
  }
  private static void CenterText(Wa2Label label,string text,float width,float y)
  {
    label.SetText(text,-1);
    label.Position=new Vector2((width-label.TextBounds.Size.X)/2-label.TextBounds.Position.X,y);
  }
  private void ResetTipFade()
  {
    _tipFade?.Kill();_tipFade=null;
    _confirmationFade?.Kill();_confirmationFade=null;ConfirmationClosing=false;
    ConfirmMessage.Modulate=Colors.White;
    TipMessage.Modulate=Colors.White;
    GetNode<CanvasItem>("Mask").Modulate=Colors.White;
  }
  private async void ShowTip()
  {
    ResetTipFade();TipMessage.Show();
    if(!_engine.UiMgr.MobileMotionEnabled)return;
    // Original success notice fades in, holds, then disappears. Modal
    // ownership and the existing timer still decide when it is dismissed.
    TipMessage.Modulate=new Color(1,1,1,0);
    // An accepted confirmation already has a dimmed backdrop. Preserve it;
    // only a fresh success notice brings the dimming in with the panel.
    if(!ConfirmMessage.Visible)GetNode<CanvasItem>("Mask").Modulate=new Color(1,1,1,0);
    int generation=_generation;
    // Save I/O may have consumed most of this frame. Begin after it is drawn
    // so that a long save frame cannot consume the entire entrance fade.
    await ToSignal(RenderingServer.Singleton,RenderingServer.SignalName.FramePostDraw);
    if(generation!=_generation || !IsInstanceValid(TipMessage) || !TipMessage.IsVisibleInTree())return;
    _tipFade=CreateTween();
    _tipFade.TweenProperty(TipMessage,"modulate:a",1f,.16*_engine.UiMgr.MobileMotionScale);
    _tipFade.Parallel().TweenProperty(GetNode<CanvasItem>("Mask"),"modulate:a",1f,.16*_engine.UiMgr.MobileMotionScale);
  }
  public void OnCancelBtnDown()
  {
    if(_accepted || !Visible || !ConfirmMessage.Visible)return;
    _accepted=true;FadeConfirmationOut();
  }
  private async void FadeConfirmationIn()
  {
    if(!_engine.UiMgr.MobileMotionEnabled)return;
    int generation=_generation;
    ConfirmMessage.Modulate=new Color(1,1,1,0);
    GetNode<CanvasItem>("Mask").Modulate=new Color(1,1,1,0);
    await ToSignal(RenderingServer.Singleton,RenderingServer.SignalName.FramePostDraw);
    if(generation!=_generation || _accepted || !Visible || !ConfirmMessage.Visible)return;
    _confirmationFade=CreateTween();
    _confirmationFade.TweenProperty(ConfirmMessage,"modulate:a",1f,.16*_engine.UiMgr.MobileMotionScale);
    _confirmationFade.Parallel().TweenProperty(GetNode<CanvasItem>("Mask"),"modulate:a",1f,.16*_engine.UiMgr.MobileMotionScale);
  }
  private async void FadeConfirmationOut()
  {
    int generation=_generation;ConfirmationClosing=true;
    _confirmationFade?.Kill();
    bool OwnsPrompt()=>generation==_generation && Visible && ConfirmMessage.Visible &&
      _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
    if(_engine.UiMgr.MobileMotionEnabled && OwnsPrompt()){
      var fade=CreateTween();_confirmationFade=fade;
      fade.TweenProperty(ConfirmMessage,"modulate:a",0f,.16*_engine.UiMgr.MobileMotionScale);
      fade.Parallel().TweenProperty(GetNode<CanvasItem>("Mask"),"modulate:a",0f,.16*_engine.UiMgr.MobileMotionScale);
      while(OwnsPrompt() && fade.IsRunning())await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
    }
    // Opening a replacement kills the old fade. It must never close the new
    // prompt, pop its parent or apply an old confirmation a second time.
    if(OwnsPrompt())Close();
    if(generation==_generation)ConfirmationClosing=false;
  }
  public void Close()
  {
    if(!Visible || _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    CancelMobileConfirmationInput();
    ClearMessageAnchor();
    _generation++;
    ResetTipFade();
    ConfirmMessage.Hide();
    TipMessage.Hide();
    Hide();
    _engine.UiMgr.ReturnScene();
    Closed?.Invoke();
  }
}
