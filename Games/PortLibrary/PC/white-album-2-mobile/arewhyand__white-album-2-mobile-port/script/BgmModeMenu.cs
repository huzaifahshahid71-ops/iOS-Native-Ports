using System;
using System.Collections.Generic;
using Godot;
public partial class BgmModeMenu : BasePage
{
  [Export]
  public HBoxContainer BgmBtnContainer;
  [Export]
  public TextureRect BgmName;
  [Export]
  public TextureRect BgmAuthor;
  [Export]
  public Wa2Button PreBtn;
  [Export]
  public Wa2Button NextBtn;
  private  int _pageNum;
  private int _highlightedTrack=-2;
  private bool CanInteract=>IsVisibleInTree() && !AnimationPlayer.IsPlaying() && !_engine.UiMgr.Transition.Busy &&
    _engine.UiMgr.UiQueue.Count>0 && _engine.UiMgr.UiQueue.Peek()==this;
  public int PageNumber=>_pageNum;
  public Wa2Button[] TrackButtons {get;private set;}
  public override void _Ready()
  {
    base._Ready();
    PreBtn.Pressed += () => ChangePage(-1);
    NextBtn.Pressed += () => ChangePage(1);
    TrackButtons=new Wa2Button[32];
    for (int i = 0; i < 32; i++)
    {
      Wa2Button btn = BgmBtnContainer.GetChild<VBoxContainer>(i / 13).GetChild<Wa2Button>(i % 13);
      TrackButtons[i]=btn;
      int idx = i;
      btn.Pressed += () => PlayTrack(idx);
    }
  }
  public void PlayTrack(int index)
  {
    if(!CanInteract)return;
    int start=_pageNum==0 ? 0 : 31,count=_pageNum==0 ? 31 : 32;
    int pos=_mobileTracks==null?start+index:index;
    if(index<0 || (_mobileTracks==null && index>=count) || pos>=Wa2Def.BgmSlot.Length ||
       _engine.GetBgmFlag(Wa2Def.BgmSlot[pos])!=1)return;
    _engine.SoundMgr.PlayBgm(Wa2Def.BgmSlot[pos]);
    RefreshPlayingTrack();
  }
  public override void _Process(double delta)
  {
    if(IsVisibleInTree() && TrackButtons!=null){
      int current=_engine.SoundMgr.MenuMusicTrack;
      if(current!=_highlightedTrack)RefreshPlayingTrack();
    }
  }
  private void RefreshPlayingTrack()
  {
    int current=_engine.SoundMgr.MenuMusicTrack;
    _highlightedTrack=current;
    int start=_pageNum==0?0:31,count=_pageNum==0?31:32;
    var buttons=_mobileTracks??TrackButtons;
    for(int i=0;i<buttons.Length;i++)
    {
      int trackPosition=_mobileTracks==null?start+i:i;
      buttons[i].SetPressedNoSignal((_mobileTracks!=null || i<count) && !buttons[i].Disabled && Wa2Def.BgmSlot[trackPosition]==current);
    }
    int pos=current<0?-1:Array.IndexOf(Wa2Def.BgmSlot,current);
    BgmName.Visible=BgmAuthor.Visible=pos>=0;
    if(pos>=0){
      (BgmName.Texture as AtlasTexture).Region=new Rect2(0,24*pos,344,24);
      (BgmAuthor.Texture as AtlasTexture).Region=new Rect2(0,24*pos,512,24);
    }
  }
  public override void Open()
  {
   
    if (_engine.ReadSysFlag(0x68) == 1 && _engine.ReadSysFlag(0xa3) == 1)
    {
      _engine.SetBgmFlag(0x22);
    }
    base.Open();
    _engine.SoundMgr.StopBgm();
    UpdatePage();
    ResetMobileScroll();
    BgmName.Hide();
    BgmAuthor.Hide();
  }
  public override void OnCloseAnimationFinished()
  {
    base.OnCloseAnimationFinished();
      _engine.SoundMgr.PlayBgm(31);
  }
  public void ChangePage(int val)
  {
    if(!CanInteract)return;
    if(_mobileTracks!=null){StepTrackPage(val);return;}
    _pageNum += val;
   
    if (_pageNum < 0)
    {
      _pageNum = 1;
    }
    else if (_pageNum > 1)
    {
      _pageNum = 0;
    }
    //  GD.Print(_pageNum);
    UpdatePage();
  }
  public void UpdatePage()
  {
    // Release the previous page's controls before assigning new tracks and
    // unlock states to these same buttons.
    CancelHeldTrackControls();
    int count=_pageNum==0?31:32,start=_pageNum==0?0:31;
    if(_mobileTracks==null)TrackButtons[31].Visible=count==32;
    else {count=_mobileTracks.Length;start=0;}
    var buttons=_mobileTracks??TrackButtons;
    for(int i=0;i<count;i++)
    {
      var button=buttons[i];
      int pos=start+i;
      button.Disabled=_engine.GetBgmFlag(Wa2Def.BgmSlot[pos])!=1;
      var label=button.GetChild<TextureRect>(0);
      label.Visible=!button.Disabled;
      if(!button.Disabled)
        ((AtlasTexture)label.Texture).Region=new Rect2(0,24*pos,344,24);
    }
    RefreshPlayingTrack();
  }
}
