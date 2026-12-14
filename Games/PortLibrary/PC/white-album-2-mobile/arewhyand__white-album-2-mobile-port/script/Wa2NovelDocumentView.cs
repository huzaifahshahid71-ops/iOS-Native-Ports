// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

// A text view over the imported companion document. Safe-area changes resize
// the open page in place, so navigating back keeps the catalog's scroll position.
internal partial class Wa2NovelDocumentView : ColorRect
{
    private VBoxContainer _page;
    private Rect2 _safe;

    internal void Open(string title, string text, bool excerpt, Texture2D glows, AudioStream sound, Action close)
    {
        Name = "LocalNovel";
        Color = new Color(.035f, .074f, .09f, .94f);
        MouseFilter = MouseFilterEnum.Stop;
        SetAnchorsAndOffsetsPreset(LayoutPreset.FullRect);
        _page = new VBoxContainer();
        _page.AddThemeConstantOverride("separation", 10);
        _page.MinimumSizeChanged += () => {
            if (_safe.HasArea()) Callable.From(() => Layout(_safe)).CallDeferred();
        };
        AddChild(_page);

        Label Caption(string value, int size)
        {
            var label = new Label { Text = value, AutowrapMode = TextServer.AutowrapMode.WordSmart,
                TextureFilter = TextureFilterEnum.Linear, MouseFilter = MouseFilterEnum.Ignore };
            label.AddThemeFontOverride("font", Wa2EditionTypeface.Current);
            label.AddThemeFontSizeOverride("font_size", size);
            label.AddThemeConstantOverride("line_spacing", 4);
            return label;
        }
        var heading = Caption(title, 22);
        heading.HorizontalAlignment = HorizontalAlignment.Center;
        heading.SelfModulate = new Color(.75f, .94f, .96f);
        _page.AddChild(heading);
        var body = new Control { SizeFlagsVertical = SizeFlags.ExpandFill };
        _page.AddChild(body);
        var scroll = new ScrollContainer { Name = "ArticleScroll", SizeFlagsHorizontal = SizeFlags.ExpandFill,
            HorizontalScrollMode = ScrollContainer.ScrollMode.Disabled, VerticalScrollMode = ScrollContainer.ScrollMode.ShowNever };
        body.AddChild(scroll);
        var paragraphs = Caption(text, 20);
        paragraphs.Name = "Article";
        paragraphs.SizeFlagsHorizontal = SizeFlags.ExpandFill;
        scroll.AddChild(paragraphs);
        var track = new Wa2MobileBacklogTrack { Bar = scroll.GetVScrollBar(), Atlas = Wa2Resource.GetTgaImage("sys_00030.tga"),
            Active = IsVisibleInTree };
        body.AddChild(track);
        void FitTextColumn()
        {
            var column=Wa2MenuColumn.Fit(new Rect2(Vector2.Zero,body.Size),body.Size.X-60,36);
            scroll.Position=new Vector2(column.Left,0);
            scroll.Size=new Vector2(column.Width,body.Size.Y);
            column.PlaceTrack(track,0,body.Size.Y);
        }
        body.Resized+=FitTextColumn;
        FitTextColumn();
        track.Bar.Changed += () => track.Visible = track.Bar.MaxValue > track.Bar.Page + 1;
        track.Bar.ValueChanged += _ => track.QueueRedraw();
        var input=new Wa2MobileTouchList {Scroll=scroll,Buttons=Array.Empty<Wa2Button>,Active=IsVisibleInTree,
            ScrollGestureChanged=track.SetScrollInteraction,ScrollAttempt=track.FlashScrollIndicator};
        body.AddChild(input);
        track.UserInteraction=input.CancelLayoutRestore;
        if (excerpt)
        {
            var note = Caption("The remaining parts are outside this imported edition.", 16);
            note.HorizontalAlignment = HorizontalAlignment.Center;
            note.SelfModulate = new Color(.73f, .85f, .86f);
            _page.AddChild(note);
        }
        var nav = new HBoxContainer { Alignment = BoxContainer.AlignmentMode.Center };
        _page.AddChild(nav);
        var back = Wa2SpecialMenu.AddContentButton(nav, glows, sound, "Back", "BackDocument", close);
        back.CustomMinimumSize = new Vector2(160, 44);
    }

    internal void Layout(Rect2 safe)
    {
        _safe = safe;
        float margin = Math.Min(26, safe.Size.X * .045f);
        float width = Math.Min(720, safe.Size.X - margin * 2);
        _page.Position = new Vector2(safe.GetCenter().X - width / 2, safe.Position.Y + 10);
        _page.Size = new Vector2(width, Math.Max(1, safe.Size.Y - 20));
    }
}
