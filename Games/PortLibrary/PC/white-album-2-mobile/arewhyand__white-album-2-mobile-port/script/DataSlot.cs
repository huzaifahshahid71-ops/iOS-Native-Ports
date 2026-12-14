using Godot;
using System;
using System.Text;
public partial class DataSlot : Wa2Button
{
  [Export]
  public TextureRect NoData;
  [Export]
  public TextureRect ExistData;
  [Export]
  public TextureRect SaveTexture;
  [Export]
  public Label IdxLabel;
  [Export]
  public Label DateLabel;
  [Export]
  public TextureRect Category;
  [Export]
  public Label DayLabel;
  [Export]
  public TextureRect Month;
  [Export]
  public Wa2Label FirstSentenceLabel;
  private bool _hasStoryDate;

  internal void SetSlotIndex(int index)
  {
    SlotIndex=index;
    IdxLabel.Text=string.Format("{0:D2}",index+1);
  }

  public void Update(int idx)
  {
    SetSlotIndex(idx);
    var game=Wa2EngineMain.Engine;
    var saves=game.GameSav;
    string readablePath = saves.GetReadablePath(idx);
    if (readablePath != null)
    {

      using FileAccess file = FileAccess.Open(readablePath, FileAccess.ModeFlags.Read);
      if (file == null || file.GetLength() < 0x1B438)
      {
        Clear();
        return;
      }
      int year = (int)file.Get32();
      int month = (int)file.Get32();
      int dayOfWeek = (int)file.Get32();
      int day = (int)file.Get32();
      int hour = (int)file.Get32();
      int minute = (int)file.Get32();
      int second = (int)file.Get32();
      int millisecond = (int)file.Get32();
      DateLabel.Text = string.Format("{0:D4} {1:D2}/{2:D2} {3:D2}:{4:D2}", year, month, day, hour, minute);
      if(!ReadStoryPreview(file))
      {
        Clear();
        return;
      }
      AccessibilityName=$"Save slot {IdxLabel.Text}, {DateLabel.Text}";
      _mobilePercentage=Wa2ChapterProgress.DescribeSave(game, readablePath);
      if(_mobilePercentage is {} progress)AccessibilityName+=", "+progress.Label;
      NoData.Hide();
      DateLabel.Show();
      ExistData.Show();
      if(_mobileCardWidth>0)ConfigureMobile(_mobileCardWidth);
    }
    else
    {
      Clear();
    }
  }

  private bool ReadStoryPreview(FileAccess file)
  {
      SaveTexture.Texture=Wa2GameSav.DecodePreview(file.GetBuffer(0x1b000));
      SaveTexture.Show();
      string scriptName = file.GetBuffer(8).GetStringFromUtf8().Replace("\0", "");
      if (string.IsNullOrEmpty(scriptName))return false;
      Category.Show();
      AtlasTexture texture = (AtlasTexture)Category.Texture;
      if (scriptName[0] == '1')
      {
        texture.Region = new Rect2(0, 0, 248, 24);
      }
      else if (scriptName[0] == '2')
      {
        texture.Region = new Rect2(0, 24, 248, 24);
      }
      else if (scriptName[0] == '3')
      {
        texture.Region = new Rect2(0, 48, 248, 24);
      }
      else if (scriptName == "5000")
      {
        texture.Region = new Rect2(0, 144, 248, 24);
      }
      else if (scriptName == "5001")
      {
        texture.Region = new Rect2(0, 168, 248, 24);
      }
      else if (scriptName == "5002")
      {
        texture.Region = new Rect2(0, 192, 248, 24);
      }
      else if (scriptName == "5003")
      {
        texture.Region = new Rect2(0, 216, 248, 24);
      }
      else if (scriptName == "5004")
      {
        texture.Region = new Rect2(0, 240, 248, 24);
      }
      else if (scriptName == "5100")
      {
        texture.Region = new Rect2(0, 264, 248, 24);
      }
      else if (scriptName == "5101")
      {
        texture.Region = new Rect2(0, 288, 248, 24);
      }
      else if (scriptName == "5102")
      {
        texture.Region = new Rect2(0, 312, 248, 24);
      }
      else if (scriptName == "5103")
      {
        texture.Region = new Rect2(0, 336, 248, 24);
      }
      else if (scriptName == "5104")
      {
        texture.Region = new Rect2(0, 360, 248, 24);
      }

      if (scriptName[0] == '2' || scriptName[0] == '3')
      {
        AtlasTexture texture2 = (AtlasTexture)Month.Texture;
        file.Get32();
        int m = (int)file.Get32() - 1;
        int storyDay=(int)file.Get32();
        _hasStoryDate=m>=0 && m<12 && storyDay>=1 && storyDay<=31;
        Month.Visible=DayLabel.Visible=_hasStoryDate;
        if(_hasStoryDate){
          texture2.Region = new Rect2(m / 4 * 40, m % 4 * 24, 40, 24);
          DayLabel.Text = string.Format("{0:D2}", storyDay);
        }
        file.Get32();
      }
      else
      {
        _hasStoryDate=false;
        Month.Hide();
        DayLabel.Hide();
        file.Seek(file.GetPosition() + 16);

      }
      string text = Encoding.Unicode.GetString(file.GetBuffer(1024)).Replace("\n", "").Replace("\\n", "").Replace("\0", "");
      _previewText=text;
      if (text.Length >= 14)
      {
        text = text.Substring(0, 13) + "…";
      }
      FirstSentenceLabel.SetText(text);
      return true;
  }
  private void ClearStoryPreview()
  {
    _hasStoryDate=false;
    _mobileStoryDay?.Hide();
    _previewText="";
    FirstSentenceLabel.SetText("");
    FirstSentenceLabel.Clear();
    Category.Hide();
    SaveTexture.Texture = null;
    SaveTexture.Hide();
    Month.Hide();
    DayLabel.Hide();
  }
  public void Clear()
  {
    _mobilePercentage=null;
    _mobileProgressInk?.Hide();
    FirstSentenceLabel.Show();
    ClearStoryPreview();
    bool gutterChanged=_mobileIndex!=null && _mobileIndex.Text.Length!=IdxLabel.Text.Length;
    if(_mobileDate!=null){_mobileDate.Hide();_mobileIndex.Text=IdxLabel.Text;_mobileNew.Hide();}
    NoData.Show();
    ExistData.Hide();
    DateLabel.Hide();
    AccessibilityName=$"Save slot {IdxLabel.Text}, empty";
    if(gutterChanged)ConfigureMobile(_mobileCardWidth);
  }
}
