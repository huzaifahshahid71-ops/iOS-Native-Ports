using Godot;
using System;

public partial class NovelBackLogMenu : BasePage
{
	[Export]
	public VScrollBar ScrollBar;
	[Export]
	public Wa2Label TextLabel;
	public override void _Ready()
	{
		base._Ready();
		Modulate = new Color(1, 1, 1, 1);
		Scale = new Vector2(1, 1);
		ScrollBar.ValueChanged += OnScrollBarValChanged;
		VisibilityChanged += () => { if (!IsVisibleInTree()) _engine.UiMgr.BackLogMenu.EndReplay(this); };
	}
	public override void _Input(InputEvent input) {if(!UsesSharedMobileLayout)ScrollBy(ScrollBar,input);}
	public override void Open()
	{
		Show();
		BgmPlayer.Show();
		_engine.AdvMain.Hide();
		if(UsesSharedMobileLayout){
			_filtering=false;
			_search?.Reset(_engine.Backlogs,0,Wa2HistorySearchBar.LiveEntryInProgress(_engine.AdvMain));
		}
		ScrollBar.MaxValue = Math.Max(0, _engine.Backlogs.Count-1);
		ScrollBar.Page=0;
		ScrollBar.Value = ScrollBar.MaxValue;
		OnScrollBarValChanged(ScrollBar.Value);
		if(UsesSharedMobileLayout){_contentTrack.MouseFilter=MouseFilterEnum.Ignore;base.Open();}
	}
	public override void Close()
	{
		if(!Visible || _engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
		if(UsesSharedMobileLayout){
			if(AnimationPlayer.IsPlaying())return;
			_engine.UiMgr.BackLogMenu.EndReplay(this);
			_contentTrack.MouseFilter=MouseFilterEnum.Ignore;_search?.SetInteractive(false);base.Close();return;
		}
		Hide();
		BgmPlayer.Hide();
		_engine.UiMgr.ReturnScene();
		_engine.AdvMain.Show();
	}
	public override void OnOpenAnimationFinished()
	{
		base.OnOpenAnimationFinished();
		if(UsesSharedMobileLayout){_contentTrack.MouseFilter=MouseFilterEnum.Stop;_search?.SetInteractive(true);}
	}
	public override void OnCloseAnimationFinished()
	{
		if(_engine.UiMgr.UiQueue.Count==0 || _engine.UiMgr.UiQueue.Peek()!=this)return;
		base.OnCloseAnimationFinished();_engine.AdvMain.Show();
	}


	public void OnScrollBarValChanged(double val)
	{
		var entry=EntryAt(val);
		TextLabel.Segment=entry?.Segment??0;
		TextLabel.SetText(entry==null?"":_search?.Matches==null?entry.Text:Wa2HistorySearchBar.ReachedText(entry));
		if(UsesSharedMobileLayout){
			_engine.UiMgr.BackLogMenu.EndReplay(this);
			RefreshMobilePage(true,entry);
		}
	}

	private BacklogEntry EntryAt(double value)
	{
		int count=DisplayedPageCount;
		int pos = Math.Clamp((int)value,0,Math.Max(0,count-1));
		var matches=_search?.Matches;
		return count==0?null:_engine.Backlogs[matches==null?pos:matches[pos]];
	}
}
