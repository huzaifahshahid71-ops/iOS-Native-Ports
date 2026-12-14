using System;
using Godot;
public partial class OptionsMenu : BasePage
{
  [Export]
  public HBoxContainer YesNoBtnList;
  [Export]
  public Container MsgWaitBtnList;
  [Export]
  public Wa2Button MsgCutOptinAllBtn;
  [Export]
  public Wa2Button MsgCutOptinReadBtn;
  [Export]
  public Wa2Button WaitFastBtn;
  [Export]
  public Wa2Button WaitNormalBtn;
  [Export]
  public HBoxContainer OptionButtonList;
  [Export]
  public Control PageList;
  [Export]
  public Control CharVoiceList;
  [Export]
  public TextureProgressBar AllVolumeBar;
  [Export]
  public TextureProgressBar BgmVolumeBar;
  [Export]
  public TextureProgressBar SeVolumeBar;
  [Export]
  public TextureProgressBar VoiceVolumeBar;
  [Export]
  public VBoxContainer VolumeBtnList;
  [Export]
  public TextureProgressBar WindowAlphaBar;
  [Export]
  public TextureProgressBar WindowAlphaVisBar;
  [Export]
  public TextureProgressBar WindowAlphaNovelBar;
  [Export]
  public TextureProgressBar AutoMaxBar;
  [Export]
  public HBoxContainer WindowAlphaBtnList;
  [Export]
  public HBoxContainer WindowAlphaVisBtnList;
  [Export]
  public HBoxContainer WindowAlphaNovelBtnList;
  [Export]
  public HBoxContainer AutoMaxBtnList;
  [Export]
  public Wa2Button DefaultBtn;
  [Export]
  public Wa2Button PageVoiceYesBtn;
  [Export]
  public Wa2Button PageVoiceNoBtn;
  [Export]
  public Wa2Button EroVoiceYesBtn;
  [Export]
  public Wa2Button EroVoiceNoBtn;
  [Export]
  public Wa2Button LongPressSkipYesBtn;
  [Export]
  public Wa2Button LongPressSkipNoBtn;
  private TextureProgressBar _dockAlphaBar;
  private Control _windowToggleRoot;
  public Wa2Button WindowOnButton {get;private set;}
  public Wa2Button WindowOffButton {get;private set;}
  private readonly Control[] _audioToggleRoots=new Control[4];
  public Wa2Button[] AudioOnButtons {get;}=new Wa2Button[4];
  public Wa2Button[] AudioOffButtons {get;}=new Wa2Button[4];
  public Wa2Button[] AudioPreviewButtons {get;}=new Wa2Button[2];
  private int _page;
  private int PageCount=>_optionsScroll==null?3:_mobileRows.Length;
  private Tween _pageTransition,_mobilePageFade;
  public bool PageTransitionBusy=>_pageTransition?.IsRunning()==true;

  public override void Close()
  {
    if(!IsVisibleInTree() || !_engine.UiMgr.UiQueue.TryPeek(out var top) || top!=this)return;
    _engine.SoundMgr.StopOptionsPreview();
    _pageTransition?.Kill();_mobilePageFade?.Kill();ClearPendingTab();SetPageContentOpacity(1);
    base.Close();
    _engine.Prefs.Save();
  }
  public override void _Ready()
  {
    base._Ready();
    VisibilityChanged+=()=>{if(!IsVisibleInTree())_engine.SoundMgr.StopOptionsPreview();};
    _voiceRows=System.Linq.Enumerable.ToArray(System.Linq.Enumerable.Cast<HBoxContainer>(CharVoiceList.GetChildren()));
    foreach(Control page in PageList.GetChildren()) page.Position=new Vector2(128,112);
    GetNode<Control>("TextureRect2").Position=new Vector2(528,64);
    GetNode<Control>("TextureRect3").Position=new Vector2(528,64);
    OptionButtonList.Position=new Vector2(688,72);
    var tabs=Wa2Resource.GetTgaImage("sys_03011.tga");
    for(int i=0;i<3;i++) OptionButtonList.GetChild<Wa2Button>(i).HoverArtwork=new AtlasTexture {Atlas=tabs,Region=new Rect2(i*192,32,192,32)};
    AddOriginalPageNavigation();
    AddWindowVisibilityControls();
    AddAudioVisibilityControls();
    // BasePage's default strip belongs to CG Mode. Use the actual Options
    // resource from the mounted installation/translation, not a text overlay.
    GetNode<TextureRect>("PageTop").Texture = Wa2Resource.GetTgaImage("sys_03000.tga");
    // The original reading page has cyan meters, not the audio page's warm ramp.
    Texture2D readingActive = Wa2Resource.GetTgaImage("sys_03201.tga");
    TextureProgressBar[] readingBars = { AutoMaxBar, WindowAlphaBar, WindowAlphaVisBar, WindowAlphaNovelBar };
    foreach (var bar in readingBars)
      bar.TextureProgress = new AtlasTexture { Atlas=readingActive, Region=new Rect2(545,bar.Position.Y,334,18) };
    _dockAlphaBar=GetNode<TextureProgressBar>("PageList/Option1/CmdAlpha");
    _dockAlphaBar.Show();
    _dockAlphaBar.TextureProgress=new AtlasTexture { Atlas=readingActive, Region=new Rect2(545,385,334,18) };
    _dockAlphaBar.ValueChanged += value => _engine.Prefs.SetConfig("win_alpha_command", (int)(value*256/21));
    var dockArrows=(HBoxContainer)WindowAlphaNovelBtnList.Duplicate((int)(DuplicateFlags.Groups|DuplicateFlags.Scripts|DuplicateFlags.UseInstantiation));
    dockArrows.Name="DockAlphaBtnList"; dockArrows.Position=new Vector2(482,382);
    PageList.GetChild(0).AddChild(dockArrows);
    BindMeterArrows(dockArrows,_dockAlphaBar);
    // Update only after the modal is gone, so cancel restores the real skip
    // selection instead of leaving the unapproved "All" button highlighted.
    _engine.UiMgr.UIConfirm.Closed += () => { if(IsVisibleInTree()) UpdateOption(); };
    DefaultBtn.Pressed += OnDefaultBtnDown;
    YesNoBtnList.GetChild<Wa2Button>(0).Pressed += () => _engine.Prefs.SetConfig("yes_no", 1);
    YesNoBtnList.GetChild<Wa2Button>(1).Pressed += () => _engine.Prefs.SetConfig("yes_no", 0);
    PageVoiceYesBtn.Pressed += () => _engine.Prefs.SetConfig("page_voice", 1);
    PageVoiceNoBtn.Pressed += () => _engine.Prefs.SetConfig("page_voice", 0);
    EroVoiceYesBtn.Pressed += () => _engine.Prefs.SetConfig("ero_voice", 1);
    EroVoiceNoBtn.Pressed += () => _engine.Prefs.SetConfig("ero_voice", 0);
    // These inherited fields are misnamed: their artwork is Full Screen and
    // Windowed. Display controls must never change hold-to-skip permission.
    LongPressSkipYesBtn.Pressed += () => DisplayServer.WindowSetMode(DisplayServer.WindowMode.Fullscreen);
    LongPressSkipNoBtn.Pressed += () => DisplayServer.WindowSetMode(DisplayServer.WindowMode.Windowed);
    BindMeterArrows(WindowAlphaBtnList,WindowAlphaBar);
    BindMeterArrows(WindowAlphaVisBtnList,WindowAlphaVisBar);
    BindMeterArrows(WindowAlphaNovelBtnList,WindowAlphaNovelBar);
    BindMeterArrows(AutoMaxBtnList,AutoMaxBar);
    WindowAlphaBar.ValueChanged += (double val) => _engine.Prefs.SetWindowAlpha((int)(val * 256 / 21));
    WindowAlphaVisBar.ValueChanged += (double val) => _engine.Prefs.SetWindowAlphaVis((int)(val * 256 / 21));
    WindowAlphaNovelBar.ValueChanged += (double val) => _engine.Prefs.SetWindowAlphaNovel((int)(val * 256 / 21));
    AutoMaxBar.ValueChanged += (double val) => _engine.Prefs.SetConfig("auto_max", 60 + (int)(val * 540 / 21));
    MsgCutOptinAllBtn.Pressed += () => {
      if (_engine.Prefs.AllowUnreadSkipping) return;
      SyncSkipPolicySelection();
      _engine.UiMgr.OpenConfirm("Skip unread dialogue?", "", true, () => {
        _engine.Prefs.SetUnreadSkipping(true);
        SyncSkipPolicySelection();
      });
    };
    MsgCutOptinReadBtn.Pressed += () => _engine.Prefs.SetUnreadSkipping(false);
    WaitFastBtn.Pressed += () => _engine.Prefs.SetConfig("wait", 1);
    WaitNormalBtn.Pressed += () => _engine.Prefs.SetConfig("wait", 0);
    for (int i = 0; i < 4; i++)
    {
      int idx = i;
      MsgWaitBtnList.GetChild<Wa2Button>(i).Pressed += () =>
      {
        _engine.Prefs.SetConfig("msg_wait", _engine.Prefs.GetMsgWaitValue(idx));
      };
    }
    BindMeterArrows(VolumeBtnList.GetChild<HBoxContainer>(0),AllVolumeBar);
    BindMeterArrows(VolumeBtnList.GetChild<HBoxContainer>(1),BgmVolumeBar);
    BindMeterArrows(VolumeBtnList.GetChild<HBoxContainer>(2),SeVolumeBar);
    BindMeterArrows(VolumeBtnList.GetChild<HBoxContainer>(3),VoiceVolumeBar);
    AllVolumeBar.ValueChanged += (double val) => _engine.Prefs.SetVolume(0, (int)(val * 256 / 21));
    BgmVolumeBar.ValueChanged += (double val) => _engine.Prefs.SetVolume(1, (int)(val * 256 / 21));
    SeVolumeBar.ValueChanged += (double val) => _engine.Prefs.SetVolume(2, (int)(val * 256 / 21));
    VoiceVolumeBar.ValueChanged += (double val) => _engine.Prefs.SetVolume(3, (int)(val * 256 / 21));

    for (int i = 0; i < 10; i++)
    {
      int idx = i;
      _voiceRows[i].GetChild<Wa2Button>(0).Pressed += () =>
      {
        _engine.Prefs.SetConfig("char_voice" + idx, 1);
      };
      _voiceRows[i].GetChild<Wa2Button>(1).Pressed += () =>
    {
      _engine.Prefs.SetConfig("char_voice" + idx, 0);
    };
    }
    for (int i = 0; i < 3; i++)
    {
      int idx = i;
      OptionButtonList.GetChild<Wa2Button>(i).Pressed += () =>
      {

        ChangePage(idx);
      };
    }
  }
  public void UpdatePage(int idx)
  {
    _engine.SoundMgr.StopOptionsPreview();
    RememberMobileScroll();
    _page=Math.Clamp(idx,0,PageCount-1);
    if(_optionDetailText!=null)_optionDetailText.Text="";
    LayoutMobilePage();
    OptionButtonList.GetChild<Wa2Button>(_page).ButtonPressed=true;
    for (int i = 0; i < PageCount; i++)
    {
      OptionButtonList.GetChild<Wa2Button>(i).GetNodeOrNull<Wa2OptionTabArt>("TabArtwork")?.SetSelected(i==_page);
      if (i == _page)
      {
        PageList.GetChild<Control>(i).Show();
      }
      else
      {
        PageList.GetChild<Control>(i).Hide();
      }

    }

  }
  private void ChangePage(int idx)
  {
    if(idx==_page || PageTransitionBusy)return;
    if(UsesSharedMobileLayout)
    {
      _mobilePageFade?.Kill();
      UpdatePage(idx);
      if(!_engine.UiMgr.MobileMotionEnabled)SetPageContentOpacity(1);
      else
      {
        SetPageContentOpacity(.82f);
        _mobilePageFade=CreateTween();
        _mobilePageFade.TweenMethod(Callable.From<float>(SetPageContentOpacity),.82f,1f,.09*_engine.UiMgr.MobileMotionScale);
      }
      return;
    }
    FadePageContent(()=>UpdatePage(idx),idx);
  }
  private Wa2OptionTabArt _pendingTab;
  private void ClearPendingTab()
  {
    _pendingTab?.SetPending(false);
    _pendingTab=null;
  }
  private void FadePageContent(System.Action replace,int targetTab)
  {
    if(PageTransitionBusy)return;
    if(UsesSharedMobileLayout && !_engine.UiMgr.MobileMotionEnabled){replace();return;}
    _pendingTab=OptionButtonList.GetChild<Wa2Button>(targetTab).GetNodeOrNull<Wa2OptionTabArt>("TabArtwork");
    _pendingTab?.SetPending(true);
    DisabledAllButton();
    double speed=UsesSharedMobileLayout?_engine.UiMgr.MobileMotionScale:1;
    _pageTransition=CreateTween();
    _pageTransition.TweenMethod(Callable.From<float>(SetPageContentOpacity),PageList.Modulate.A,0f,PageContentFadeSeconds*speed);
    _pageTransition.TweenCallback(Callable.From(()=>{ClearPendingTab();replace();}));
    _pageTransition.TweenMethod(Callable.From<float>(SetPageContentOpacity),0f,1f,PageContentFadeSeconds*speed);
    _pageTransition.TweenCallback(Callable.From(EnabledAllButton));
  }
  private void SetPageContentOpacity(float alpha)
  {
    PageList.Modulate=new Color(1,1,1,alpha);
    if(_optionsTrack!=null)_optionsTrack.Modulate=PageList.Modulate;
    if(_optionDetails!=null)_optionDetails.Modulate=PageList.Modulate;
  }
  private void AddOriginalPageNavigation()
  {
    var atlas=Wa2Resource.GetTgaImage("sys_03020.tga");
    AtlasTexture Region(int x,int y,int w,int h)=>new(){Atlas=atlas,Region=new Rect2(x,y,w,h)};
    AddChild(new TextureRect {Name="OriginalPageCaption",Texture=Region(144,0,288,40),Position=new Vector2(496,608),MouseFilter=MouseFilterEnum.Ignore});
    for(int i=0;i<2;i++)
    {
      int direction=i==0 ? -1 : 1;
      var button=new Wa2Button {Name=i==0 ? "PreviousPage" : "NextPage",Position=new Vector2(i==0 ? 440 : 792,600),
        TextureNormal=Region(0,i*64,48,64),HoverArtwork=Region(48,i*64,48,64),TexturePressed=Region(96,i*64,48,64),ClickStream=Wa2Resource.GetSeStream(9212)};
      AddChild(button);button.Pressed+=()=>{
        ChangePage((_page+direction+PageCount)%PageCount);
      };
    }
  }
  public void OnDefaultBtnDown()
  {
    _engine.UiMgr.OpenConfirm("Restore the default settings?", "", true, SetDefault);

  }
  private void SyncSkipPolicySelection()
  {
    bool allowUnread=_engine.Prefs.AllowUnreadSkipping;
    MsgCutOptinAllBtn.SetPressedNoSignal(allowUnread);
    MsgCutOptinReadBtn.SetPressedNoSignal(!allowUnread);
  }
  public void SetDefault()
  {
    if(_page==3 && PhoneSettings!=null)PhoneSettings.RestoreSystemPageDefaults();
    else
    {
      _engine.Prefs.SetDefault();
      PhoneSettings?.RestoreRelocatedPhoneDefaults();
    }
    UpdateOption();
    _engine.AdvMain.UpdateWindowAlpha();
    _engine.UiMgr.UIConfirm.Close();
  }
  public void UpdateOption()
  {
    RefreshRelocatedOptions();
    WindowOnButton.ButtonPressed = _engine.Prefs.GetConfig("win_disp") != 0;
    WindowOffButton.ButtonPressed = !WindowOnButton.ButtonPressed;
    for(int bus=0;bus<4;bus++){
      AudioOnButtons[bus].ButtonPressed=_engine.Prefs.AudioEnabled(bus);
      AudioOffButtons[bus].ButtonPressed=!AudioOnButtons[bus].ButtonPressed;
    }
    YesNoBtnList.GetChild<Wa2Button>(0).ButtonPressed = _engine.Prefs.GetConfig("yes_no") == 1;
    YesNoBtnList.GetChild<Wa2Button>(1).ButtonPressed = _engine.Prefs.GetConfig("yes_no") == 0;
    // Inspection is read-only. Setting Range.Value here emitted ValueChanged,
    // quantizing and rewriting stored levels whenever Options opened.
    AllVolumeBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("all_vol") * 21 / 256.0));
    BgmVolumeBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("bgm_vol") * 21 / 256.0));
    SeVolumeBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("se_vol") * 21 / 256.0));
    VoiceVolumeBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("voice_vol") * 21 / 256.0));
    AutoMaxBar.SetValueNoSignal(Math.Round((_engine.Prefs.GetConfig("auto_max")-60) * 21 / 540.0));
    WindowAlphaBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("win_alpha") * 21 / 256.0));
    WindowAlphaVisBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("win_alpha_vis") * 21 / 256.0));
    WindowAlphaNovelBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("win_alpha_novel") * 21 / 256.0));
    _dockAlphaBar.SetValueNoSignal(Math.Round(_engine.Prefs.GetConfig("win_alpha_command") * 21 / 256.0));
    MsgWaitBtnList.GetChild<Wa2Button>(_engine.Prefs.GetMsgWaitIdx()).ButtonPressed = true;
    for (int i = 0; i < 10; i++)
    {
      if (_engine.Prefs.GetConfig("char_voice" + i) == 1)
      {
        _voiceRows[i].GetChild<Wa2Button>(0).ButtonPressed = true;
      }
      else
      {
        _voiceRows[i].GetChild<Wa2Button>(1).ButtonPressed = true;
      }
    }
    SyncSkipPolicySelection();
    if (_engine.Prefs.GetConfig("wait") == 1)
    {
      WaitFastBtn.ButtonPressed = true;
    }
    else
    {
      WaitNormalBtn.ButtonPressed = true;
    }
    if (_engine.Prefs.GetConfig("page_voice") == 1)
    {
      PageVoiceYesBtn.ButtonPressed = true;
    }
    else
    {
      PageVoiceNoBtn.ButtonPressed = true;

    }
    if (_engine.Prefs.GetConfig("ero_voice") == 1)
    {
       EroVoiceYesBtn.ButtonPressed = true;
    }
    else
    {
      EroVoiceNoBtn.ButtonPressed =  true;
    }
    if (DisplayServer.WindowGetMode() is DisplayServer.WindowMode.Fullscreen or DisplayServer.WindowMode.ExclusiveFullscreen)
    {
      LongPressSkipYesBtn.ButtonPressed = true;
    }
    else
    {
      LongPressSkipNoBtn.ButtonPressed = true;
    }
  }

  public override void Open()
  {
    base.Open();
    if(UsesSharedMobileLayout && PhoneSettings!=null)
      Callable.From(PhoneSettings.WarmSharedExtras).CallDeferred();
    OptionButtonList.GetChild<Wa2Button>(0).ButtonPressed = true;
    UpdateOption();
    UpdatePage(0);
  }
}
