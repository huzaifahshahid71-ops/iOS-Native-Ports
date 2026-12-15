// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.Collections.Generic;
using System.Text;

// Shared search controls for both mobile history views. Results identify
// entries in the existing history. They never alter progression or saves.
public partial class Wa2HistorySearchBar : Control
{
    public const float Height = 64;
    private LineEdit _query;
    private Wa2Button _clear;
    private Wa2Button _done;
    private Label _status;
    private Func<bool> _active;
    private IReadOnlyList<BacklogEntry> _entries;
    private List<(int Index, string Text)> _searchText;
    private int _first, _end;
    private string _applied = "";
    private string _normalizedQuery = "";
    public IReadOnlyList<int> Matches { get; private set; }
    public event Action FilterChanged;

    public void Initialize(Func<bool> active)
    {
        _active = active;
        MouseFilter = MouseFilterEnum.Ignore;
        _query = new LineEdit {
            Name = "HistorySearchField", PlaceholderText = Wa2MenuText.Display("Search dialogue or speaker"),
            AccessibilityName = Wa2MenuText.Display("Search dialogue or speaker"), MaxLength = 96, VirtualKeyboardEnabled = true
        };
        Wa2MenuTypography.StyleTextField(_query,17);
        _query.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Body,_query.PlaceholderText,Wa2MenuText.Japanese));
        AddChild(_query);
        _clear = new Wa2Button {
            Name="ClearHistorySearch",AccessibilityName="Clear history search",IgnoreTextureSize=true,
            ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=Wa2Resource.GetSeStream(9212)
        };
        AddChild(_clear);
        Wa2MobileSettingsButtonArt.AddCaption(_clear,"Clear",14,24);
        _done = new Wa2Button {
            Name="FinishHistorySearch",AccessibilityName="Dismiss search keyboard",IgnoreTextureSize=true,
            Visible=false,ActionMode=BaseButton.ActionModeEnum.Release,ClickStream=_clear.ClickStream
        };
        AddChild(_done);
        Wa2MobileSettingsButtonArt.AddCaption(_done,"Done",14,24);
        _done.Pressed+=()=>{
            if(!_active())return;
            _query.ReleaseFocus();
            if(DisplayServer.HasFeature(DisplayServer.Feature.VirtualKeyboard))DisplayServer.VirtualKeyboardHide();
        };
        _status = new Label {
            Name = "HistorySearchStatus", MouseFilter = MouseFilterEnum.Ignore,
            ClipText = true, Modulate = new Color(.72f,.86f,.90f)
        };
        _status.AddThemeFontOverride("font",Wa2MenuTypography.ForText(Wa2MenuTypography.Body,Wa2MenuText.Display("No matches"),Wa2MenuText.Japanese));
        _status.AddThemeFontSizeOverride("font_size", 13);
        AddChild(_status);
        _query.TextChanged += Apply;
        _query.TextSubmitted += _ => _query.ReleaseFocus();
        _query.FocusEntered += () => SetProcess(true);
        _query.FocusExited += () => SetProcess(false);
        _clear.Pressed += () => {
            if (!_active()) return;
            _query.Text = "";
            Apply("");
            _query.ReleaseFocus();
        };
        VisibilityChanged += () => { if (!IsVisibleInTree()) _query?.ReleaseFocus(); };
        SetProcess(false);
    }

    private void SetClearEnabled(bool enabled)
    {
        _clear.Disabled=!enabled;
        _clear.Modulate=enabled?Colors.White:new Color(1,1,1,.48f);
    }

    public void Layout(Rect2 bounds,bool keyboardOpen)
    {
        if(Position!=bounds.Position || Size!=bounds.Size || _done.Visible!=keyboardOpen)
        {
            _clear.CancelHeldPhonePress();
            _done.CancelHeldPhonePress();
        }
        Position = bounds.Position;
        Size = bounds.Size;
        _query.Position = Vector2.Zero;
        float doneWidth=keyboardOpen?70:0;
        _query.Size = new Vector2(Size.X - 70 - doneWidth, 44);
        _clear.Position = new Vector2(Size.X - 64 - doneWidth, 0);
        _clear.Size = new Vector2(64, 44);
        _done.Visible=keyboardOpen;
        _done.Position=new Vector2(Size.X-64,0);
        _done.Size=new Vector2(64,44);
        _status.Position = new Vector2(2, 45);
        _status.Size = new Vector2(Size.X - 4, 17);
    }

    public void Reset(IReadOnlyList<BacklogEntry> entries, int first, bool inProgress)
    {
        _entries = entries;
        _first = first;
        _end = Math.Max(first, entries.Count - (inProgress ? 1 : 0));
        _searchText = null;
        _applied = "";
        _normalizedQuery = "";
        Matches = null;
        _query.Text = "";
        _query.ReleaseFocus();
        SetClearEnabled(false);
        _status.Text = "";
    }

    public void SetInteractive(bool enabled)
    {
        _query.Editable = enabled;
        _query.MouseFilter = enabled ? MouseFilterEnum.Stop : MouseFilterEnum.Ignore;
        _clear.MouseFilter = enabled ? MouseFilterEnum.Stop : MouseFilterEnum.Ignore;
        _done.MouseFilter = _clear.MouseFilter;
        _query.FocusMode = _clear.FocusMode = _done.FocusMode = enabled ? FocusModeEnum.All : FocusModeEnum.None;
        if (!enabled) _query.ReleaseFocus();
    }

    public override void _Process(double delta)
    {
        if (!_active()) _query.ReleaseFocus();
    }

    private void Apply(string input)
    {
        if (!_active())
        {
            _query.Text = _applied;
            return;
        }
        _applied = input;
        SetClearEnabled(input.Length>0);
        string query = Normalize(input);
        if (string.Equals(_normalizedQuery, query, StringComparison.OrdinalIgnoreCase)) return;
        _normalizedQuery = query;
        if (query.Length == 0)
        {
            Matches = null;
            _status.Text = "";
        }
        else
        {
            if (_searchText == null)
            {
                _searchText = new();
                for (int index = _first; index < Math.Min(_end, _entries.Count); index++)
                {
                    var entry = _entries[index];
                    string name = Wa2PhoneUi.Clean(entry.Name);
                    string dialogue = Wa2PhoneUi.Clean(ReachedText(entry));
                    _searchText.Add((index, Normalize(name + " " + dialogue)));
                }
            }
            var matches = new List<int>();
            foreach (var (index, text) in _searchText)
                if (text.Contains(query, StringComparison.OrdinalIgnoreCase)) matches.Add(index);
            Matches = matches;
            _status.Text=Wa2MenuText.Local(matches.Count switch {0=>"No matches",1=>"1 match",_=>$"{matches.Count} matches"},
                matches.Count==0?"該当なし":$"{matches.Count} 件");
        }
        FilterChanged?.Invoke();
    }

    private static string Normalize(string text)
    {
        try { text = text.Normalize(NormalizationForm.FormKC); }
        catch (ArgumentException) { /* Some legacy saves contain unpaired UTF-16. */ }
        var normalized = new StringBuilder(text.Length);
        bool space = false;
        foreach (char character in text)
        {
            if (char.IsWhiteSpace(character)) { space = normalized.Length > 0; continue; }
            if (space) normalized.Append(' ');
            normalized.Append(character);
            space = false;
        }
        return normalized.ToString();
    }

    public static string ReachedText(BacklogEntry entry)
    {
        string text = entry.Text ?? "";
        if (entry.Segment < 0) return text;
        int segment = 0;
        for (int at = 0; at + 1 < text.Length; at++)
        {
            if (text[at] != '\\') continue;
            int control = at++;
            if (text[at] == 'k' && segment++ == entry.Segment) return text[..control];
        }
        return text;
    }

    public static bool LiveEntryInProgress(Wa2AdvMain reader) =>
        reader.State is Wa2AdvMain.AdvState.PARSE_TEXT or Wa2AdvMain.AdvState.FADE_IN;
}
