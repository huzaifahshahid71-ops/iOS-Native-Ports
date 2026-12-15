using System.Collections.Generic;
using System.Linq;
using Godot;

public partial class CGModeMenu : BasePage
{
  [Export] public HBoxContainer Tabs;
  [Export] public GridContainer CGSlots;
  [Export] public CGViewer CGViewer;
  public List<int> CurCgList = new();
  public int _pageNum;

  public override void Open()
  {
    CGViewer.Close();
    _engine.SoundMgr.PlayBgm(41);
    base.Open();
    UpdatePage();
    if(GalleryLayout==null)Tabs.GetChild<Wa2Button>(_pageNum).GrabFocus();
  }

  public override void Close()
  {
    if(CGViewer.Visible)CGViewer.Close();
    else base.Close();
  }

  private bool CanBrowse()=>IsVisibleInTree() && !AnimationPlayer.IsPlaying() &&
    !_engine.UiMgr.Transition.Busy && _engine.UiMgr.UiQueue.TryPeek(out var page) && page==this && !CGViewer.Visible;

  public override void _Ready()
  {
    base._Ready();
    Tabs.GetChild<Wa2Button>(_pageNum).ButtonPressed=true;
    for(int i=0;i<CGSlots.GetChildCount();i++)
    {
      int tile=i;
      CGSlots.GetChild<Wa2Button>(i).Pressed+=()=>OpenCgSlot(tile+(GalleryLayout==null?_pageNum*CGSlots.GetChildCount():0));
    }
    for(int i=0;i<Tabs.GetChildCount();i++)
    {
      int page=i;
      Tabs.GetChild<Wa2Button>(i).Pressed+=()=>{
        if(!CanBrowse())return;
        if(GalleryLayout!=null)GalleryLayout.JumpToPage(page);
        else { _pageNum=page; UpdatePage(); }
      };
    }
  }

  private void OpenCgSlot(int slot)
  {
    if(!CanBrowse())return;
    var images=Wa2Def.CgSlot[slot].Where(id=>_engine.GetCgFlag(id)==1).ToList();
    if(images.Count==0)return;
    CurCgList=images;
    CGViewer.Open(images);
  }

  private Wa2GalleryEntry DescribeCg(int slot)
  {
    var images=Wa2Def.CgSlot[slot];
    int preview=images.FirstOrDefault(id=>_engine.GetCgFlag(id)==1);
    int page=slot/CGSlots.GetChildCount();
    return new(images.Length>0,preview,images.Length==0?3:page<3?0:page<10?1:2,$"CG {slot+1}");
  }

  public void UpdatePage()
  {
    _pageNum=Mathf.Clamp(_pageNum,0,Tabs.GetChildCount()-1);
    if(GalleryLayout!=null){GalleryLayout.RefreshTiles();return;}
    Tabs.GetChild<Wa2Button>(_pageNum).ButtonPressed=true;
    for(int i=0;i<CGSlots.GetChildCount();i++)
    {
      var button=CGSlots.GetChild<Wa2Button>(i);
      DescribeCg(_pageNum*CGSlots.GetChildCount()+i).Apply(button,button.GetChild<TextureRect>(0),showPreview:true);
    }
  }

  public override void OnCloseAnimationFinished()
  {
    base.OnCloseAnimationFinished();
    _engine.SoundMgr.PlayBgm(31);
  }
}
