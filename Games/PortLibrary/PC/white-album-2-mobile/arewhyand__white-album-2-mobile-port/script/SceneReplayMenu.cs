using Godot;

public partial class SceneReplayMenu : BasePage
{
  [Export] public HBoxContainer Tabs;
  [Export] public GridContainer SceneSlots;
  public int _pageNum;
  private (Control item,float fraction)? _replayAnchor;
  private int _departedReplay;
  private bool _returningToReplay;

  private bool CanBrowse()=>IsVisibleInTree() && !AnimationPlayer.IsPlaying() &&
    !_engine.UiMgr.Transition.Busy && _engine.UiMgr.UiQueue.TryPeek(out var page) && page==this;

  public override void _Ready()
  {
    base._Ready();
    for(int i=0;i<Tabs.GetChildCount();i++)
    {
      int page=i;
      Tabs.GetChild<Wa2Button>(i).Pressed+=()=>{
        if(!CanBrowse())return;
        if(GalleryLayout!=null)GalleryLayout.JumpToPage(page);
        else { _pageNum=page; UpdatePage(); }
      };
    }
    for(int i=0;i<SceneSlots.GetChildCount();i++)
    {
      int tile=i;
      SceneSlots.GetChild<Wa2Button>(i).Pressed+=()=>
        OnSelectScene(tile+1+(GalleryLayout==null?_pageNum*SceneSlots.GetChildCount():0));
    }
  }

  public override void OnCloseAnimationFinished()
  {
    base.OnCloseAnimationFinished();
    _engine.SoundMgr.PlayBgm(31);
  }

  public override void Open()
  {
    _engine.SoundMgr.PlayBgm(15);
    base.Open();
    _engine.ReplayMode=0;
    UpdatePage();
    if(_returningToReplay && GalleryLayout!=null)
    {
      // Retain the original position, revealing the same tile if a rotation
      // changed which rows fit on screen during playback.
      var selected=GalleryLayout.TileAt(_departedReplay-1);
      GalleryLayout.RestoreScrollAnchor(_replayAnchor,selected);
    }
    _returningToReplay=false;
    _replayAnchor=null;
    _departedReplay=0;
  }

  internal void PrepareReplayReturn(int replay)
  {
    _pageNum=Mathf.Clamp((replay-1)/SceneSlots.GetChildCount(),0,Tabs.GetChildCount()-1);
    _returningToReplay=_departedReplay==replay;
  }

  public async void OnSelectScene(int idx)
  {
    if(!CanBrowse() || idx<1 || idx>Wa2Def.SceneSlots.Length || _engine.ReadSysFlag(Wa2Def.SceneSlots[idx-1].Item5)!=1)return;
    _departedReplay=idx;
    _replayAnchor=GalleryLayout?.CaptureScrollAnchor();
    await _engine.UiMgr.Transition.Run(()=>{
      _engine.ReplayMode=idx;_engine.StartScript("9999");_engine.UiMgr.OpenGame();
    });
  }

  private Wa2GalleryEntry DescribeReplay(int index)
  {
    var slot=Wa2Def.SceneSlots[index];
    int preview=_engine.ReadSysFlag(slot.Item5)==1?slot.Item1:0;
    return new(true,preview,slot.Item2,$"Scene {index+1}");
  }

  public void UpdatePage()
  {
    _pageNum=Mathf.Clamp(_pageNum,0,Tabs.GetChildCount()-1);
    if(GalleryLayout!=null){GalleryLayout.RefreshTiles();return;}
    Tabs.GetChild<Wa2Button>(_pageNum).ButtonPressed=true;
    for(int i=0;i<SceneSlots.GetChildCount();i++)
    {
      var button=SceneSlots.GetChild<Wa2Button>(i);
      DescribeReplay(_pageNum*SceneSlots.GetChildCount()+i).Apply(button,button.GetChild<TextureRect>(0),showPreview:true);
    }
  }
}
