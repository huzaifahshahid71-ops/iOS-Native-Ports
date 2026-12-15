
using System.Threading.Tasks;
using Godot;
public enum DataMode
{
  Save,
  Load
}

public partial class LoadSaveMenu : BasePage
{
  // [Export]
  // public Wa2Button ConfirmBtn;
  // [Export]
  // public Wa2Button CancelBtn;
  // [Export]

  // public Label ConfirmLabel;
  // [Export]
  // public Control ConfirmMessage;
  // [Export]
  // public Control TipMessage;

  // [Export]
  // public ColorRect Mask;
  // [Export]
  // public Label TipLabel;
  public TextureRect PageBottom;
  [Export]
  public TextureRect PageTop;
  [Export]
  public GridContainer DataSlots;
  [Export]
  public HBoxContainer Tabs;
  [Export]
  public TextureRect NewDataTexture;

  public int _pageNum = 0;

  private DataMode _mode;
  private Wa2SaveTransfer.Draft _importDraft;
  internal bool InImportSession {get;private set;}
  private bool _exitImport;
  private System.Action _leaveImportForStory;
  private bool Importing => _importDraft != null;
  private DataSlot[] _slots;
  public DataSlot GetSlot(int index)=>_mobileSlots==null?_slots[index]:_mobileSlots[_pageNum*_slots.Length+index];
  private int _newDataIdx;
  public bool OperationInProgress {get;private set;}
  // public void OnCancelBtnDown()
  // {
  //   Mask.Hide();
  //   ConfirmMessage.Hide();
  // }
  // public void OnConfirmBtnDown()
  // {
  //   if (_mode == DataMode.Save)
  //   {

  //   }
  //   if (_mode == DataMode.Load && _engine.State == Wa2EngineMain.GameState.TITLE)
  //   {
  //     _engine.SoundMgr.StopBgm();
  //   }
  //   ShowTipMessage();
  //   ConfirmMessage.Hide();
  // }
  public override void _Ready()
  {
    // CancelBtn.Pressed += OnCancelBtnDown;
    // ConfirmBtn.Pressed += OnConfirmBtnDown;
    base._Ready();
    _slots=System.Linq.Enumerable.ToArray(System.Linq.Enumerable.Cast<DataSlot>(DataSlots.GetChildren()));
    var slotGroup=new ButtonGroup();
    _engine.UiMgr.UIConfirm.Closed+=ClearSlotSelection;
    foreach(var slot in _slots)
    {
      slot.ButtonGroup=slotGroup;
      slot.Pressed+=()=>OnDataSlotPressed(slot);
    }
    for (int i = 0; i < 10; i++)
    {
      int idx = i;
      Tabs.GetChild<Wa2Button>(i).Pressed += () =>
      {
        if(!CanInteractWithSlots())return;
        if(_mobileSlots!=null){JumpToSavePage(idx);return;}
        _pageNum = idx;

        UpdatePage();
      };
    }
  }
  private void ClearSlotSelection()
  {
    _quickCard?.SetSelected(false);
    foreach (var slot in _mobileSlots??_slots)
    {
      if(slot.ButtonPressed)slot.SetPressedNoSignal(false);
      slot.ClearMobileSlotState();
    }
  }
  private bool CanInteractWithSlots() =>
    IsVisibleInTree() && !OperationInProgress && !AnimationPlayer.IsPlaying() &&
    !_engine.UiMgr.Transition.Busy && _engine.UiMgr.UiQueue.TryPeek(out var top) && top == this;

  private async void SaveData(int? selectedSlot)
  {

    if (OperationInProgress)return;
    if (!_engine.CanSavePassage)
    {
      _engine.UiMgr.UIConfirm.Close();return;
    }
    OperationInProgress=true;DisabledAllButton();
    try
    {
      if(selectedSlot is int slot)
      {
        _engine.GameSav.SaveData(slot);
        _newDataIdx=slot;
      }
      else _engine.GameSav.SaveRecovery(_engine.SavPath+"quick.sav");
      if(_mobileSlots==null)UpdatePage();
      else
      {
        if(selectedSlot is int index)_mobileSlots[index].Update(index);
        RefreshMobileSavePage();
      }
      _engine.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9015));
    }
    catch (System.Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or System.UnauthorizedAccessException)
    {
      GD.PrintErr("WA2 save failed: " + ex);
      _engine.UiMgr.UIConfirm.Close();
      _engine.UiMgr.OpenNotice("Unable to save.\n"+ex.Message);
      OperationInProgress=false;EnabledAllButton();
      return;
    }
    bool dismissed=await _engine.UiMgr.UIConfirm.DismissTipAfter(1);
    OperationInProgress=false;
    if(dismissed)Close();
    else if(IsVisibleInTree())EnabledAllButton();
  }
  public void OnDataSlotDown(int idx)
  {
    if(idx>=0 && idx<_slots.Length)OnDataSlotPressed(GetSlot(idx));
  }
  private void OnDataSlotPressed(DataSlot slot)
  {
    if(!CanInteractWithSlots() || !slot.Visible)return;
    int selectedSlot=slot.SlotIndex;
    if(_mobileSlots!=null)LoadMobileSavePage(selectedSlot/_slots.Length);
    if (_importDraft is { } draft)
    {
      SelectImportSlot(slot, draft);
      return;
    }
    if (_mode == DataMode.Save)
    {

      if(!_engine.CanSavePassage){ClearSlotSelection();return;}
      slot.SetMobileSlotSelected(true);
      _engine.UiMgr.OpenConfirm("Overwrite this save?", "File Saved",
        IsValidSaveData(selectedSlot) && _engine.Prefs.GetConfig("yes_no") == 1, () => SaveData(selectedSlot));

    }
    else if (_mode == DataMode.Load && IsValidSaveData(selectedSlot))
    {
      slot.SetMobileSlotSelected(true);
      _engine.UiMgr.OpenConfirm("Load file from this slot?", "", _engine.Prefs.GetConfig("yes_no") == 1,
        () => LoadSelected(() => _engine.GameSav.LoadData(selectedSlot)));
    }
    else ClearSlotSelection();

  }
  private void ConfirmDelete(DataSlot slot)
  {
    if(Importing || !CanInteractWithSlots() || !slot.HasMobileSave)return;
    int selectedSlot=slot.SlotIndex;
    slot.SetMobileSlotSelected(true);
    slot.OnClick();
    ConfirmDelete(Wa2MenuText.Local($"Delete save {selectedSlot+1:00}?",$"セーブデータ {selectedSlot+1:00} を削除しますか？"),()=>{
      _engine.GameSav.DeleteNumberedSave(selectedSlot);
      _newDataIdx=GetNewDataIdx();
      slot.Update(selectedSlot);
    });
  }

  private void ConfirmDeleteQuickSave()
  {
    if(!CanInteractWithSlots() || !_quickCard.Visible || _quickCard.Disabled)return;
    _quickCard.SetSelected(true);
    _quickCard.OnClick();
    ConfirmDelete("Delete quick save?",_engine.GameSav.DeleteQuickSave);
  }

  private void ConfirmDelete(string prompt,System.Action delete)
  {
    _engine.UiMgr.OpenConfirm(prompt,"",true,()=>{
      try
      {
        delete();
        RefreshMobileSavePage();
      }
      catch(System.Exception ex) when(ex is System.IO.IOException or System.UnauthorizedAccessException)
      {
        GD.PrintErr("WA2 delete save failed: "+ex.Message);
        _engine.UiMgr.UIConfirm.Close();
        _engine.UiMgr.OpenNotice("Unable to delete this save.");
      }
    });
  }
  // All load entry points share the same cover and validation order. Keep the
  // current menu/story alive until the save has validated beneath full black.
  public async void LoadSelected(System.Action loadAction)
  {
    if(OperationInProgress || _engine.UiMgr.Transition.Busy)return;
    OperationInProgress=true;DisabledAllButton();
    try
    {
      if (_engine.State is Wa2EngineMain.GameState.TITLE or Wa2EngineMain.GameState.GAME)
      {
        await _engine.UiMgr.Transition.Run(() => {
          // Validate/load before retiring menus; failed saves keep the load UI.
          loadAction();
          _engine.UiMgr.OpenGame();
          _leaveImportForStory?.Invoke();
          _leaveImportForStory = null;
          InImportSession = false;
          _engine.AdvMain.Show();
        });
      }
      if(_engine.UnmappedTranslationPassages>0 && _engine.Prefs.GetConfig("translation_notices")!=0)
        _engine.PersistenceNotice="Some older saved passages could not be matched safely and retain their saved wording. Story position and route progress were preserved; newly read dialogue uses the selected translation.";
    }
    catch (System.Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or System.UnauthorizedAccessException)
    {
      GD.PrintErr("WA2 load failed: " + ex.Message);
      _engine.UiMgr.UIConfirm.Close();
      _engine.UiMgr.OpenNotice("Unable to load this save.\n"+ex.Message);
    }
    finally
    {
      OperationInProgress=false;
      ClearSlotSelection();
      if(IsVisibleInTree() && !AnimationPlayer.IsPlaying())EnabledAllButton();
    }
  }

  public void Open(DataMode mode)
    => Open(mode, null);

  internal void OpenImport(Wa2SaveTransfer.Draft draft, System.Action leaveForStory)
    => Open(DataMode.Load, draft, leaveForStory);

  private void Open(DataMode mode, Wa2SaveTransfer.Draft draft, System.Action leaveForStory=null)
  {
    _mode = mode;
    _importDraft = draft;
    InImportSession = draft != null;
    _leaveImportForStory = leaveForStory;
    _exitImport = false;
    base.Open();
    if (_mode == DataMode.Save)
    {
      PageTop.Texture = ResourceLoader.Load<Texture2D>("res://assets/grp/sys_01000.png");
    }
    else
    {
      PageTop.Texture = ResourceLoader.Load<Texture2D>("res://assets/grp/sys_02000.png");
    }
    _newDataIdx = GetNewDataIdx();
    if(MobileFrame!=null) {MobileFrame.Header=PageTop.Texture;MobileFrame.QueueRedraw();}
    UpdatePage();
  }

  public override void OnCloseAnimationFinished()
  {
    bool returningFromImport = InImportSession;
    _importDraft = null;
    _leaveImportForStory = null;
    InImportSession = false;
    base.OnCloseAnimationFinished();
    if (returningFromImport && _engine.UiMgr.UiQueue.TryPeek(out var parent) && parent is Wa2MobileExtrasMenu transfer)
    {
      transfer.Show();
      if (_exitImport) transfer.ExitSettings();
    }
    _exitImport = false;
  }

  public override void OnExitBtnDown()
  {
    if (!CanInteractWithSlots()) return;
    _exitImport = InImportSession && !Wa2ControllerSettings.ControllerPresent;
    base.OnExitBtnDown();
  }

  private void SelectImportSlot(DataSlot slot, Wa2SaveTransfer.Draft draft)
  {
    int index = slot.SlotIndex;
    string destination = _engine.GameSav.GetSlotPath(index);
    try
    {
      string fingerprint = Wa2SaveTransfer.Fingerprint(destination);
      if (fingerprint.Length == 0)
      {
        PlaceImportedSave(draft, index, destination, fingerprint);
        return;
      }
      slot.SetMobileSlotSelected(true);
      _engine.UiMgr.OpenConfirm(
        Wa2MenuText.Local($"Replace save in slot {index + 1:00}?", $"スロット {index + 1:00} を上書きしますか？"),
        "", true, () => PlaceImportedSave(draft, index, destination, fingerprint));
    }
    catch (System.Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or System.UnauthorizedAccessException)
    {
      ShowImportFailure(ex);
    }
  }

  private void PlaceImportedSave(Wa2SaveTransfer.Draft draft, int index, string destination, string fingerprint)
  {
    if (!ReferenceEquals(_importDraft, draft)) return;
    try
    {
      Wa2SaveTransfer.Place(destination, draft, fingerprint);
    }
    catch (System.Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or System.UnauthorizedAccessException)
    {
      ShowImportFailure(ex);
      return;
    }
    _importDraft = null;
    _newDataIdx = GetNewDataIdx();
    UpdatePage();
    _engine.SoundMgr.PlaySysSe(Wa2Resource.GetSeStream(9015));
    _engine.UiMgr.OpenNotice(Wa2MenuText.Local($"Save imported into slot {index + 1:00}.", $"スロット {index + 1:00} に取り込みました。"));
  }

  private void ShowImportFailure(System.Exception error)
  {
    ClearSlotSelection();
    _engine.UiMgr.OpenNotice(error is System.IO.InvalidDataException ? error.Message :
      Wa2MenuText.Local("The save could not be imported. Try another slot.", "セーブデータを取り込めませんでした。別のスロットを選んでください。"));
  }

  public void UpdatePage()
  {
    CancelMobilePageInput();
    _pageNum=System.Math.Clamp(_pageNum,0,9);
    if(_mobileSlots!=null)
    {
      System.Array.Clear(_loadedSavePages);
      ClearSlotSelection();
      RefreshMobileSavePage();
      SyncSaveScroll();
      return;
    }
    Tabs.GetChild<Wa2Button>(_pageNum).ButtonPressed=true;
    for (int i = 0; i < 10; i++)
    {
      _slots[i].ButtonPressed=false;
      _slots[i].ClearMobileSlotState();
      int position=_pageNum*10+i;
      _slots[i].Update(position);
    }
    if (_newDataIdx >= 0 && _newDataIdx / 10 == _pageNum)
    {
      NewDataTexture.Show();
      int posIdx = _newDataIdx % 10;
      if (posIdx % 2 == 1)
      {
        NewDataTexture.Position = new Vector2(190 + 632, 174 + 96 * (posIdx / 2));
      }
      else
      {
        NewDataTexture.Position = new Vector2(190, 174 + 96 * (posIdx / 2));
      }
    }
    else
    {
      NewDataTexture.Hide();
    }
  }
  public int GetNewDataIdx()
  {
    var newest=(Year:0u,Month:0u,Day:0u,Hour:0u,Minute:0u,Second:0u,Millisecond:0u);
    int newestSlot=-1;
    for (int i = 0; i < 100; i++)
    {
      string readablePath=_engine.GameSav.GetReadablePath(i);
      if(readablePath==null)continue;
      using var file=FileAccess.Open(readablePath,FileAccess.ModeFlags.Read);
      if(file==null || file.GetLength()<8*sizeof(uint))continue;

      uint year=file.Get32(),month=file.Get32();
      file.Get32(); // Weekday does not affect chronological order.
      var timestamp=(year,month,file.Get32(),file.Get32(),file.Get32(),file.Get32(),file.Get32());
      if(timestamp.CompareTo(newest)<=0)continue;
      newest=timestamp;
      newestSlot=i;
    }
    return newestSlot;
  }

  public bool IsValidSaveData(int idx) => idx >= 0 && idx < 100 && _engine.GameSav.GetReadablePath(idx) != null;
}
