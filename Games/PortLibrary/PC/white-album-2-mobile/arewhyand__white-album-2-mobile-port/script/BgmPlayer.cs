using System;
using Godot;

public partial class BgmPlayer : Control
{
  internal const float FooterWidth = 264;
  [Export]
  public TextureRect BgmName;
  [Export]
  public TextureProgressBar BgmVolume;
  private AudioEffectSpectrumAnalyzerInstance _spectrum;
  [Export]
  public int ListenType=0;
  // Voice keeps its frequency meter. Music reads the existing mixer peak.
  private static int _visibleVoiceMeters;
  private bool _metering;
  private int _displayedBgm=int.MinValue;
  private bool _rightAlignedFooter;
  private int Bus => ListenType + 1;

  internal void SetFooterAlignment(bool alignRight)
  {
    if (_rightAlignedFooter == alignRight) return;
    _rightAlignedFooter = alignRight;
    ClipContents = alignRight;
    BgmVolume.FillMode = (int)(alignRight ? TextureProgressBar.FillModeEnum.RightToLeft : TextureProgressBar.FillModeEnum.LeftToRight);
    BgmVolume.Position = new Vector2(alignRight ? FooterWidth - BgmVolume.Size.X : 0, BgmVolume.Position.Y);
    if (!alignRight) BgmName.Position = new Vector2(0, BgmName.Position.Y);
    _displayedBgm = int.MinValue;
  }

  private void SetMetering(bool want)
  {
    if (want == _metering) return;
    _metering = want;
    SetProcess(want);
    if (want) _displayedBgm = int.MinValue;
    if (ListenType == 0 || AudioServer.GetBusEffectCount(Bus) == 0) return;
    _visibleVoiceMeters += want ? 1 : -1;
    AudioServer.SetBusEffectEnabled(Bus, 0, _visibleVoiceMeters > 0);
  }

  public override void _Notification(int what)
  {
    if (what == NotificationVisibilityChanged || what == NotificationEnterTree)
      SetMetering(IsInsideTree() && IsVisibleInTree());
    else if (what == NotificationExitTree) SetMetering(false);
  }

  public override void _Ready()
  {
    SetProcess(_metering);
    if (ListenType != 0)
    {
      if (AudioServer.GetBusEffectCount(Bus) > 0)
        _spectrum = AudioServer.GetBusEffectInstance(Bus, 0) as AudioEffectSpectrumAnalyzerInstance;
      BgmName.Hide();
    }
  }

  public override void _Process(double delta)
  {
    if (ListenType != 0)
    {
      float magnitude = _spectrum != null && Wa2SoundMgr.IsMenuAudioBusAudible(Bus)
        ? _spectrum.GetMagnitudeForFrequencyRange(0, 3200, AudioEffectSpectrumAnalyzerInstance.MagnitudeMode.Average).Length()
        : 0;
      BgmVolume.Value = Math.Clamp((60 + Mathf.LinearToDb(magnitude)) / 60, 0.0f, 1.0f);
      return;
    }
    var game = Wa2EngineMain.Engine;
    var sound = game?.SoundMgr;
    BgmVolume.Value = game?.UiMgr?.MobileLowPowerActive == true ? 0 : sound?.MenuMusicLevel() ?? 0;
    int bgm = sound?.MenuMusicTrack ?? -1;
    if(bgm==_displayedBgm)return;
    _displayedBgm=bgm;
    int pos = Array.IndexOf(Wa2Def.BgmSlot, bgm);
    if (pos >= 0)
    {
      BgmName.Show();
      var name = (AtlasTexture)BgmName.Texture;
      name.Region = new Rect2(0, 16 * pos, FooterWidth, 16);
      if (_rightAlignedFooter)
      {
        using var texture = name.GetImage();
        BgmName.Position = new Vector2(FooterWidth - texture.GetUsedRect().End.X, BgmName.Position.Y);
      }
    }
    else
    {
      BgmName.Hide();
    }

  }
}
