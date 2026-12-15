using System;
using System.Collections.Generic;
using Godot;
public partial class BackLogMenu : BasePage
{
  [Export]
  public VBoxContainer BackLogItems;
  [Export]
  public VScrollBar ScrollBar;
  public List<VoiceInfo> VoiceInfos;
  public int VoiceIdx = 0;
  private Control _replayOwner;
  private Wa2VoiceAudio _replayPlayer;
  private Wa2Button _replayButton;
  private Texture2D _replayButtonNormal;
  private string _replayButtonName;
  private readonly Dictionary<Wa2VoiceAudio, AudioStream> _pausedStoryVoices = new();
  internal Wa2VoiceAudio ReplayPlayer => _replayPlayer;
  internal bool CanReplay(List<VoiceInfo> voices) => voices?.Exists(CanReplayClip) == true;

  private int ReplayLabel(VoiceInfo voice) => voice.Label == -1 ? _engine.Label : voice.Label;
  private bool CanReplayClip(VoiceInfo voice) => _engine.Prefs.CanPlayCharVoice(voice.Chr) &&
    (!_engine.EroMode || _engine.Prefs.GetConfig("ero_voice") != 1 || Array.IndexOf(Wa2Def.EroChar, voice.Chr) >= 0) &&
    Wa2Resource.HasVoiceStream(ReplayLabel(voice), voice.Id, voice.Chr);

  public void Replay(List<VoiceInfo> voices, Control owner) => StartReplay(voices, owner, null);

  internal void ToggleReplay(List<VoiceInfo> voices, Control owner, Wa2Button button)
  {
    if (_replayOwner == owner && _replayButton == button && VoiceInfos == voices)
    {
      EndReplay(owner);
      return;
    }
    StartReplay(voices, owner, button);
  }

  private void StartReplay(List<VoiceInfo> voices, Control owner, Wa2Button button)
  {
    if (owner == null || !CanReplay(voices)) return;
    if (_replayOwner!=null && _replayOwner!=owner) EndReplay(_replayOwner);
    ClearReplayButton();
    if (button != null)
    {
      _replayButton = button;
      _replayButtonNormal = button.TextureNormal;
      _replayButtonName = button.AccessibilityName;
      button.TextureNormal = button.TexturePressed;
      button.AccessibilityName = "Stop voice replay";
    }
    VoiceInfos = voices; VoiceIdx = -1; _replayOwner = owner;
    PlayNextReplayClip();
  }

  private void ClearReplayButton()
  {
    if (IsInstanceValid(_replayButton))
    {
      // A press to stop that outlives the clip cannot restart it on release.
      _replayButton.CancelHeldPhonePress();
      _replayButton.TextureNormal = _replayButtonNormal;
      _replayButton.AccessibilityName = _replayButtonName;
    }
    _replayButton = null;
    _replayButtonNormal = null;
    _replayButtonName = null;
  }

  public void EndReplay(Control owner)
  {
    if (owner==null || _replayOwner != owner) return;
    VoiceInfos = null; _replayOwner = null;
    ClearReplayButton();
    _replayPlayer?.StopStream(0);
    foreach (var (story, stream) in _pausedStoryVoices)
      if (story.Stream == stream && story.StreamPaused) story.StreamPaused = false;
    _pausedStoryVoices.Clear();
  }
  internal void StopReplay() => EndReplay(_replayOwner);

  private void PlayNextReplayClip()
  {
    while (++VoiceIdx<VoiceInfos.Count)
    {
      var voice=VoiceInfos[VoiceIdx];
      if (!CanReplayClip(voice)) continue;
      var stream=Wa2Resource.GetVoiceStream(ReplayLabel(voice),voice.Id,voice.Chr);
      if (stream==null) continue;
      if (_replayPlayer==null)
      {
        _replayPlayer=new Wa2VoiceAudio { Name="HistoryReplayAudio", Bus="VOICE" };
        _engine.SoundMgr.AddChild(_replayPlayer);
        _replayPlayer.Finished+=() =>
        {
          if (_replayOwner==null) return;
          if (_engine.UiMgr.UiQueue.TryPeek(out var top) && top==_replayOwner) PlayNextReplayClip();
          else StopReplay();
        };
      }
      foreach (var story in _engine.SoundMgr.StoryVoicePlayers)
      {
        if (!story.Playing || story.StreamPaused || story.Stream == null) continue;
        _pausedStoryVoices[story] = story.Stream;
        story.StreamPaused = true;
      }
      _replayPlayer.Chr=voice.Chr;
      _replayPlayer.PlaySound(stream,false,voice.Volume);
      return;
    }
    StopReplay();
  }
  public override void _Ready()
  {
    base._Ready();
    Modulate = new Color(1, 1, 1, 1);
    Scale = new Vector2(1, 1);
    ScrollBar.ValueChanged += OnScrollBarValChanged;
    _engine.SoundMgr.GetVoicePlayer(0).Finished += OnVoiceFinished;
    VisibilityChanged+=() => { if (!IsVisibleInTree()) EndReplay(this); };
    for (int i = 0; i < 4; i++)
    {
      BackLogItem item = BackLogItems.GetChild<BackLogItem>(i);
      WireReplayControl(item);
    }

  }
  private void WireReplayControl(BackLogItem item)
  {
    item.VoiceBtn.AccessibilityName = "Replay voice";
    item.VoiceBtn.ButtonDown += () => {
      if (!UsesSharedMobileLayout) { VoiceIdx=0; VoiceInfos=item.VoiceInfos; }
    };
    // Mobile starts on release, after shared swipe arbitration has had a
    // chance to cancel the button. A scrolling finger must not replay a line.
    item.VoiceBtn.Pressed += () => {
      if (UsesSharedMobileLayout && IsVisibleInTree() && !AnimationPlayer.IsPlaying() &&
          !_engine.UiMgr.Transition.Busy && _engine.UiMgr.UiQueue.TryPeek(out var top) && top==this)
        ToggleReplay(item.VoiceInfos,this,item.VoiceBtn);
    };
  }
  public void OnVoiceFinished()
  {
    if (UsesSharedMobileLayout || _replayOwner!=null) return;
    if (VoiceInfos!=null && VoiceIdx < (VoiceInfos.Count-1) && _engine.UiMgr.UiQueue.Count > 0 && _engine.UiMgr.UiQueue.Peek()==this)
    {
      VoiceIdx++;
      _engine.SoundMgr.PlayVoice(VoiceInfos[VoiceIdx].Label, VoiceInfos[VoiceIdx].Id, VoiceInfos[VoiceIdx].Chr, VoiceInfos[VoiceIdx].Volume, recordHistory:false);
    }
  }
  public override void _Input(InputEvent input) { if (!UsesSharedMobileLayout) ScrollBy(ScrollBar, input); }
  public override void Open()
  {
    StopReplay();
    Show();
    BgmPlayer.Show();
    _engine.AdvMain.Hide();
    if (UsesSharedMobileLayout) {
      _filtering=false;
      _layoutAnchor=null;
      _search?.Reset(_engine.Backlogs,Math.Max(0,_engine.Backlogs.Count-200),Wa2HistorySearchBar.LiveEntryInProgress(_engine.AdvMain));
      PopulateMobileHistory(); ScrollBar.Value=ScrollBar.MaxValue-ScrollBar.Page;
      _scrollTouch.MouseFilter=MouseFilterEnum.Ignore; base.Open(); return;
    }
    ScrollBar.MaxValue = Math.Max(0, _engine.Backlogs.Count - 4);
    ScrollBar.Value = ScrollBar.MaxValue;
    OnScrollBarValChanged(ScrollBar.Value);
  }
  public override void Close()
  {
    if(!Visible || _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    if (UsesSharedMobileLayout) {
      if(AnimationPlayer.IsPlaying())return;
      EndReplay(this);VoiceInfos=null;_scrollTouch.MouseFilter=MouseFilterEnum.Ignore;
      _search?.SetInteractive(false);
      base.Close();return;
    }
    Hide();
    BgmPlayer.Hide();
    _engine.UiMgr.ReturnScene();
    _engine.AdvMain.Show();
    VoiceInfos=null;
  }

  public override void OnOpenAnimationFinished()
  {
    base.OnOpenAnimationFinished();
    if(UsesSharedMobileLayout){_scrollTouch.MouseFilter=MouseFilterEnum.Stop;_search?.SetInteractive(true);}
  }
  public override void OnCloseAnimationFinished()
  {
    if(_engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    base.OnCloseAnimationFinished();_engine.AdvMain.Show();
  }


  public void OnScrollBarValChanged(double val)
  {
    if (UsesSharedMobileLayout) { if (_mobileClip!=null) ScrollMobileHistory(); return; }
    int pos = (int)val;
    for (int i = 0; i < 4; i++)
    {
      BackLogItem item = BackLogItems.GetChild<BackLogItem>(i);
      if (pos + i >= _engine.Backlogs.Count)
      {
        item.Hide();
      }
      else
      {
        item.Show();
        item.SetInfo(_engine.Backlogs[pos + i]);
      }

    }
  }
}
