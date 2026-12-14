// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;

internal partial class Wa2SaveProgressInk : Control
{
    private Wa2ChapterPercentage _percentage;
    private int _fontSize;
    private float _trackWidth;
    private float _labelWidth;
    private const float TrackHeight = 4;
    private const float TrackGap = 1;
    private static readonly Color Ink = Color.Color8(191, 235, 244);

    public Wa2SaveProgressInk() => MouseFilter = MouseFilterEnum.Ignore;

    internal static float RequiredHeight(int fontSize, bool showBar) =>
        Mathf.Ceil(Wa2MenuTypography.Tab.GetHeight(fontSize)) + (showBar ? TrackGap + TrackHeight : 0);

    public bool Place(Wa2ChapterPercentage? progress, Rect2 row, int fontSize, bool allowBar)
    {
        if (progress is not {} value || row.Size.X <= 0)
        {
            Hide();
            return false;
        }
        _percentage = value;
        _fontSize = fontSize;
        _labelWidth = Mathf.Ceil(Wa2MenuTypography.Tab.GetStringSize(value.Label, fontSize:fontSize).X) + 2;
        float height = RequiredHeight(fontSize, allowBar);
        if (_labelWidth > row.Size.X || height > row.Size.Y)
        {
            Hide();
            return false;
        }
        _trackWidth = allowBar ? Math.Min(row.Size.X, Math.Max(38, _labelWidth + 8)) : 0;
        float width = Math.Max(_labelWidth, _trackWidth);
        Position = new Vector2(row.End.X - width, row.Position.Y + (row.Size.Y - height) / 2);
        Size = new Vector2(width, height);
        Show();
        QueueRedraw();
        return true;
    }

    public override void _Draw()
    {
        if (_trackWidth > 0)
        {
            var track = new Rect2((Size.X - _trackWidth) / 2, Size.Y - TrackHeight, _trackWidth, TrackHeight);
            DrawRect(track, Color.Color8(11, 46, 59, 218));
            float filled = (_trackWidth - 2) * _percentage.Percent / 100f;
            if (filled > 0) DrawRect(new Rect2(track.Position + Vector2.One, new Vector2(filled, TrackHeight - 2)), Color.Color8(127, 225, 241));
            DrawRect(track, Color.Color8(95, 168, 180, 162), false);
        }
        var font = Wa2MenuTypography.Tab;
        var origin = new Vector2((Size.X - _labelWidth + 2) / 2, Mathf.Floor(font.GetAscent(_fontSize)));
        DrawStringOutline(font,origin,_percentage.Label,fontSize:_fontSize,size:1,modulate:Color.Color8(10, 55, 66));
        DrawString(font,origin,_percentage.Label,fontSize:_fontSize,modulate:Ink);
    }
}
