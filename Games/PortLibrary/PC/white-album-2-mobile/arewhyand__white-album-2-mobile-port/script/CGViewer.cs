using System.Collections.Generic;
using Godot;

public partial class CGViewer : Wa2ArtworkView
{
  public List<int> CgList = new();
  public int CurIdx;
  public void Open(List<int> list)
  {
    CgList = list;
    CurIdx = 0;
    ShowArtwork(Wa2Resource.GetCgImage(CgList[CurIdx]));
  }
  public override void _GuiInput(InputEvent @event)
  {
    if(MobileViewport.X>0){base._GuiInput(@event);return;}
    if (@event is InputEventMouseButton && (@event as InputEventMouseButton).ButtonIndex == MouseButton.Left && @event.IsPressed())
    {
      if (CurIdx >= CgList.Count - 1)
      {
        Close();
      }
      else
      {
        CurIdx++;
       Texture=Wa2Resource.GetCgImage(CgList[CurIdx]);
      }
    }
  }
  protected override void AdvanceArtwork()
  {
    if(CurIdx>=CgList.Count-1){Close();return;}
    CurIdx++;Texture=Wa2Resource.GetCgImage(CgList[CurIdx]);ResetMobileZoom();
  }
  internal void ControllerAdvance()
  {
    if(Visible && InputAllowed?.Invoke()==true)AdvanceArtwork();
  }
  public void Close()
  {
    HideArtwork();
  }
}
