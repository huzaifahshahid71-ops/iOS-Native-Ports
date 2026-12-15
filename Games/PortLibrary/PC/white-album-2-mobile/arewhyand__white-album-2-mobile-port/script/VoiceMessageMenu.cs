using Godot;
using System;

public partial class VoiceMessageMenu : BasePage
{
  public bool ProfileClosing {get;private set;}
  private int _profileGeneration;
  private int _profileIndex;
  private bool _listeningForVoice;
  private void ListenForVoice(bool enabled)
  {
    if(enabled==_listeningForVoice)return;
    _listeningForVoice=enabled;
    if(enabled)_engine.SoundMgr.GetVoicePlayer(0).Finished+=OnBackButtonDown;
    else _engine.SoundMgr.GetVoicePlayer(0).Finished-=OnBackButtonDown;
  }
  [Export]
  public HBoxContainer VoiceButtonContainer;
  [Export]
  public Wa2ArtworkView VoiceTexture;
  [Export]
  public Wa2Button BackButton;
  public override void Open()
  {
    _profileGeneration++;ProfileClosing=false;
    base.Open();
    _engine.SoundMgr.StopBgm();
    ListenForVoice(true);
  }
  public override void Close()
  {
    if (VoiceTexture.Visible)
    {
      OnBackButtonDown();
    }
    else
    {
      base.Close();
      ListenForVoice(false);
    }

  }

  public override void _Ready()
  {
    base._Ready();
    AnimationPlayer.MixerApplied+=SyncMobileProfileFade;
    VoiceTexture.VisibilityChanged+=SyncMobileProfileFade;
    VisibilityChanged+=()=>{
      if(IsVisibleInTree())return;
      _profileGeneration++;ProfileClosing=false;
      ListenForVoice(false);
      if(AnimationPlayer.IsPlaying() && AnimationPlayer.CurrentAnimation=="select_char")AnimationPlayer.Stop();
      VoiceTexture.HideArtwork();
      SyncMobileProfileFade();
    };
    VoiceTexture.DismissRequested+=OnBackButtonDown;
    VoiceButtonContainer.GetChild<Wa2Button>(0).Pressed += () => PlayVoiceMessage(3);
    VoiceButtonContainer.GetChild<Wa2Button>(1).Pressed += () => PlayVoiceMessage(1);
    VoiceButtonContainer.GetChild<Wa2Button>(2).Pressed += () => PlayVoiceMessage(0);
    VoiceButtonContainer.GetChild<Wa2Button>(3).Pressed += () => PlayVoiceMessage(2);
    VoiceButtonContainer.GetChild<Wa2Button>(4).Pressed += () => PlayVoiceMessage(4);
    BackButton.Pressed += OnBackButtonDown;
  }
  public void PlayVoiceMessage(int idx)
  {
    if(idx<0 || idx>4 || !IsVisibleInTree())return;
    if(UsesSharedMobileLayout && (ProfileClosing || AnimationPlayer.IsPlaying() || VoiceTexture.Visible ||
       _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this))return;
    _profileIndex=idx;
    VoiceTexture.ShowArtwork(Wa2Resource.GetTgaImage("sys_0720" + idx + ".tga"));
    _engine.SoundMgr.PlayVoiceMessage(idx);
    AnimationPlayer.Play("select_char");
    AnimationPlayer.Advance(0);
    if(UsesSharedMobileLayout && !_engine.UiMgr.MobileMotionEnabled)AnimationPlayer.Advance(AnimationPlayer.CurrentAnimationLength);
  }
  public override void OnCloseAnimationFinished()
  {
    base.OnCloseAnimationFinished();
    _engine.SoundMgr.StopVoice(0);
    _engine.SoundMgr.PlayBgm(31);


  }
  public async void OnBackButtonDown()
  {
    if(ProfileClosing || !IsVisibleInTree() || !VoiceTexture.Visible ||
       _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
    int generation=++_profileGeneration;
    ProfileClosing=true;
    _engine.SoundMgr.StopVoice(0);
    if(UsesSharedMobileLayout && _engine.UiMgr.MobileMotionEnabled){
      // Reuse the existing 0.2-second profile reveal in reverse. Keep the
      // selector inert until the original artwork has faded away.
      double from=AnimationPlayer.IsPlaying() && AnimationPlayer.CurrentAnimation=="select_char"
        ? AnimationPlayer.CurrentAnimationPosition : AnimationPlayer.GetAnimation("select_char").Length;
      AnimationPlayer.PlayBackwards("select_char");AnimationPlayer.Seek(from,true);AnimationPlayer.Advance(0);
      while(generation==_profileGeneration && IsInsideTree() && VoiceTexture.Visible && AnimationPlayer.IsPlaying())
        await ToSignal(GetTree(),SceneTree.SignalName.ProcessFrame);
    }else if(AnimationPlayer.IsPlaying() && AnimationPlayer.CurrentAnimation=="select_char")AnimationPlayer.Stop();
    if(generation==_profileGeneration){
      if(IsInsideTree())VoiceTexture.HideArtwork();
      ProfileClosing=false;
    }
  }
}
