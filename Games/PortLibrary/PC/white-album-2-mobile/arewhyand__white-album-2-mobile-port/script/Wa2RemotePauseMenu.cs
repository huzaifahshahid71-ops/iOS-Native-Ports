// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

public partial class Wa2RemotePauseMenu : PanelContainer
{
    private Control _column;
    internal Wa2PhoneUi Phone;
    private MarginContainer _safePadding;
    private GridContainer _grid;
    private Control _titleButton;
    internal BaseButton ResumeButton {get;private set;}

    public override void _Ready()
    {
        Name = "RemotePauseMenu";
        Theme = Wa2UiMetrics.CreateTheme(Wa2UiMetrics.Embedded ? 26 : 22);
        AddThemeStyleboxOverride("panel", new StyleBoxFlat { BgColor = new Color(0, 0, 0, 0.72f) });
        SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        var center = new CenterContainer { MouseFilter = MouseFilterEnum.Pass };
        if(Phone!=null)
        {
            _safePadding=new MarginContainer {MouseFilter=MouseFilterEnum.Pass};
            AddChild(_safePadding);_safePadding.AddChild(center);
        }
        else AddChild(center);
        var column = new VBoxContainer();
        column.AddThemeConstantOverride("separation", Phone==null?20:7);
        center.AddChild(column);
        _column = column;
        if(Phone!=null)column.AddChild(new Wa2MenuSmallCaps {Text="Pause",FontSize=22,Centered=true,CustomMinimumSize=new Vector2(0,34)});
        else column.AddChild(new Label { Text = "Pause / 暂停 / 一時停止", HorizontalAlignment = HorizontalAlignment.Center });
        // Two columns keep every action on one 720p screen with 64 px targets.
        var grid = new GridContainer { Columns = 2 };
        _grid=grid;
        grid.AddThemeConstantOverride("h_separation", Phone==null?20:8);
        grid.AddThemeConstantOverride("v_separation", Phone==null?14:4);
        column.AddChild(grid);
        var game = Wa2EngineMain.Engine;
        ResumeButton=AddButton(grid, "Resume / 继续 / 再開", Close);
        AddButton(grid, "Backlog / 历史 / バックログ", () => { Close(); game.AdvMain.OnBackLogButtonDown(); });
        if(Phone==null || game.ReplayMode==0)
        {
            AddButton(grid, "Save / 存档 / セーブ", () => { Close(); game.UiMgr.OpenSaveMenu(); });
            AddButton(grid, "Load / 读档 / ロード", () => { Close(); game.UiMgr.OpenLoadMenu(); });
        }
        // Open() stops auto and skip, so these toggles always switch them on.
        AddButton(grid, "Auto / 自动 / オート", () => { Close(); game.AdvMain.OnAutoButtonDown(); });
        AddButton(grid, "Skip / 快进 / スキップ", () => { Close(); game.AdvMain.OnSkipButtonDown(); });
        AddButton(grid, "Options / 设置 / 設定", () => { Close(); if(Phone!=null)Phone.OpenSharedOptions();else game.UiMgr.OpenOptionsMenu(); });
        AddButton(grid, "Hide text / 隐藏文字 / 非表示", () => { Close(); game.AdvMain.OnOffButtonDown(); });
        if (Wa2TvStorage.IsEnabled) AddButton(grid, "Local saves / 本地存档", () => {
            Close();
            var menu = new Wa2LocalSaveMenu();
            game.UiMgr.AddChild(menu);
            menu.Open();
        });
        Container titleRow=grid;
        if(Phone!=null)
        {
            var title=new CenterContainer {MouseFilter=MouseFilterEnum.Pass};
            var spaced=new MarginContainer {MouseFilter=MouseFilterEnum.Pass};
            spaced.AddThemeConstantOverride("margin_top",5);
            column.AddChild(spaced);spaced.AddChild(title);
            titleRow=title;
        }
        _titleButton=AddButton(titleRow, "Title / 标题 / タイトル", () => {
            Close();
            if(Phone!=null){Phone.ControllerReturnToTitle();return;}
            game.UiMgr.OpenConfirm("返回标题？ / Return to title?", "", true, () => {
                game.UiMgr.UIConfirm.Close();
                game.SoundMgr.StopAll();
                game.UiMgr.OpenTitleMenu();
            });
        });
        string hint = Wa2TvStorage.IsEnabled ? "↑ ↓ ← → 选择 · Select 确认 · Menu 返回" : "点按空白处继续 · Tap outside to resume";
        if(Phone==null)column.AddChild(new Label { Text = hint, HorizontalAlignment = HorizontalAlignment.Center, Modulate = new Color(1, 1, 1, 0.7f) });
        Hide();
    }

    private BaseButton AddButton(Container parent, string text, Action action)
    {
        if(Phone!=null)
        {
            string caption=text.Split(" / ")[0];
            var original=new Wa2Button {IgnoreTextureSize=true,AccessibilityName=caption,
                ClickStream=Wa2Resource.GetSeStream(9212),CustomMinimumSize=new Vector2(0,44)};
            parent.AddChild(original);
            Wa2MobileSettingsButtonArt.AddCaption(original,caption,16,32);
            original.Pressed+=action;
            return original;
        }
        var button = new Button { Text = text, CustomMinimumSize = new Vector2(380, 64) };
        button.Pressed += action;
        parent.AddChild(button);
        return button;
    }

    public override void _GuiInput(InputEvent input)
    {
        // Touch users have no Menu key: a tap on the dimmed area resumes.
        if (input is InputEventMouseButton { Pressed: true, ButtonIndex: MouseButton.Left } click &&
            !_column.GetGlobalRect().HasPoint(GetGlobalTransform() * click.Position))
        {
            Close();
            AcceptEvent();
        }
    }

    internal void ConfigurePhone()
    {
        if(Phone==null)return;
        var screen=Phone.ControllerViewport;
        var safe=Phone.ControllerSafeArea;
        if(!safe.HasArea() || screen.X<=0)return;
        TopLevel=true;SetAnchorsAndOffsetsPreset(LayoutPreset.TopLeft);
        Position=Vector2.Zero;Size=screen;Scale=Vector2.One;
        _safePadding.AddThemeConstantOverride("margin_left",(int)safe.Position.X);
        _safePadding.AddThemeConstantOverride("margin_top",(int)safe.Position.Y);
        _safePadding.AddThemeConstantOverride("margin_right",(int)(screen.X-safe.End.X));
        _safePadding.AddThemeConstantOverride("margin_bottom",(int)(screen.Y-safe.End.Y));
        int columns=safe.Size.Y<300 && safe.Size.X>=440?3:2;
        _grid.Columns=columns;
        float width=Math.Min(200,(safe.Size.X-22-(columns-1)*8)/columns);
        foreach(Control button in _grid.GetChildren())button.CustomMinimumSize=new Vector2(width,44);
        _titleButton.CustomMinimumSize=new Vector2(width,44);
    }

    public void Open()
    {
        var game = Wa2EngineMain.Engine;
        game.StopAutoMode();
        game.StopSkip();
        game.UiMgr.UiQueue.Push(this);
        ConfigurePhone();
        Show();
    }

    public void Close() => Wa2EngineMain.Engine.UiMgr.ReturnScene();
}
