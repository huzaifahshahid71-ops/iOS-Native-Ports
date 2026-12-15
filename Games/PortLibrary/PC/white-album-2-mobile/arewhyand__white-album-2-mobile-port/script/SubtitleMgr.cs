// Apple port: synchronized, edition-specific upstream subtitles on every client.
using System;
using System.Collections.Generic;
using System.Linq;
using Godot;

public partial class SubtitleMgr : Node
{
    public SubtitleRoot Data { get; private set; } = new();
    public IReadOnlyList<Wa2EnglishSubtitle> English { get; private set; } = Array.Empty<Wa2EnglishSubtitle>();
    public bool EnglishTrackFileRejected { get; private set; }
    [Export] public Label TextLabel;
    private sealed record Playback(Wa2Audio Audio, AudioStream Stream, IReadOnlyList<ContentSegment> Dialogue,
        IReadOnlyList<ContentSegment> Song, Label Caption, Label Lyrics, Wa2EnglishSubtitle English,
        Func<double> PlaybackPosition);
    private readonly Dictionary<Wa2Audio, Playback> _playing = new();
    private Dictionary<(int Id, int Chapter), Wa2AlignedDramaTrack> _englishDrama = new();
    public int EnglishDramaChapterCount => _englishDrama.Count;

    public override void _Ready()
    {
        var game = Wa2GameData.Current;
        if (game?.Language == "en")
        {
            if (game.IsSpecialContents) LoadEnglishDrama(game.Resolve(game.DramaSubtitlePath));
            LoadEnglish(game);
            GD.Print($"WA2_ENGLISH_SUBTITLES tracks={English.Count} cues={English.Sum(s => s.Content.Count)}");
            TextLabel.OffsetLeft = 48;
            TextLabel.OffsetRight = -48;
            TextLabel.AutowrapMode = TextServer.AutowrapMode.WordSmart;
            TextLabel.MouseFilter = Control.MouseFilterEnum.Ignore;
            TextLabel.LabelSettings = (LabelSettings)TextLabel.LabelSettings.Duplicate();
            TextLabel.LabelSettings.FontSize = 30;
            return;
        }
        if (game == null || game.Language != "zh-Hans") return;
        string path = "res://assets/subtitles/" + (game.IsSpecialContents ? "special" : "main") + ".zh-Hans.yaml";
        string external = game.Resolve("subtitles/zh-Hans.yaml");
        if (System.IO.File.Exists(external)) path = external;
        if (!FileAccess.FileExists(path)) return;
        try
        {
            using var file = FileAccess.Open(path, FileAccess.ModeFlags.Read);
            if (file == null || file.GetLength() > 2_000_000)
                throw new System.IO.InvalidDataException("Unreadable or oversized subtitle file.");
            Data = Wa2Subtitles.Parse(file.GetAsText());
        }
        catch (Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or
            UnauthorizedAccessException or YamlDotNet.Core.YamlException or FormatException or OverflowException)
        { GD.PushWarning("Optional Chinese subtitles could not be loaded. Check subtitles/zh-Hans.yaml."); }
    }

    private void LoadEnglish(Wa2GameData game)
    {
        try { English = Wa2EnglishSubtitles.Read(game.Resolve(game.EnglishSubtitlePath)); }
        catch (Exception ex) when (ex is System.IO.FileNotFoundException or System.IO.DirectoryNotFoundException)
        {
            // Patches can omit optional supplementary captions.
        }
        catch (Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or
            UnauthorizedAccessException or System.Text.DecoderFallbackException)
        {
            EnglishTrackFileRejected = true;
            GD.PushWarning("Could not load optional English subtitles: " + ex.Message);
        }
    }

    private void LoadEnglishDrama(string path)
    {
        if (!System.IO.File.Exists(path)) return;
        try
        {
            using var file = System.IO.File.OpenRead(path);
            if (file.Length > 2_000_000) throw new System.IO.InvalidDataException("Radio subtitle file exceeds its size limit.");
            using var reader = new System.IO.StreamReader(file, new System.Text.UTF8Encoding(false, true));
            _englishDrama = Wa2AlignedDramaTrack.Parse(reader.ReadToEnd());
        }
        catch (Exception ex) when (ex is System.IO.IOException or System.IO.InvalidDataException or UnauthorizedAccessException or
            System.Text.Json.JsonException or System.Text.DecoderFallbackException or FormatException or InvalidOperationException or KeyNotFoundException)
        {
            GD.PushWarning("Could not load optional English radio subtitles: " + ex.Message);
        }
    }

    public void ListenVoice(int scene, int id, Wa2Audio audio)
    {
        var english = English.FirstOrDefault(s => s.Matches(scene, id, false));
        Attach(audio, english?.Content ?? Data.VoiceSubtitle.FirstOrDefault(s => s.Scene == scene && s.Id == id)?.Content, english: english);
    }

    public void ListenSe(int id, Wa2Audio audio)
    {
        var english = English.FirstOrDefault(s => s.Matches(Wa2EngineMain.Engine?.Label ?? -1, id, true));
        Attach(audio, english?.Content ?? Data.SoundSubtitle.FirstOrDefault(s => s.Id == id)?.Content, english: english);
    }

    public void ListenDrama(int id, int chapter, byte[] audioData, Wa2Audio audio, Label caption, Label lyrics,
        Func<double> playbackPosition)
    {
        var dialogue = _englishDrama.GetValueOrDefault((id, chapter))?.ForAudio(audioData, audio.Stream.GetLength() * 1000)
            ?? Data.VoiceDrama.FirstOrDefault(s => s.Id == id && s.Chapter == chapter)?.Content;
        var song = Data.Song.FirstOrDefault(s => s.Id == id && s.Chapter == chapter)?.Content;
        caption.Visible = dialogue?.Count > 0;
        lyrics.Visible = song?.Count > 0;
        Attach(audio, dialogue, song, caption, lyrics, playbackPosition: playbackPosition);
    }

    private void Attach(Wa2Audio audio, IReadOnlyList<ContentSegment> dialogue,
        IReadOnlyList<ContentSegment> song = null, Label caption = null, Label lyrics = null, Wa2EnglishSubtitle english = null,
        Func<double> playbackPosition = null)
    {
        StopListening(audio);
        if (dialogue == null && song == null) return;
        _playing[audio] = new Playback(audio, audio.Stream, dialogue ?? Array.Empty<ContentSegment>(),
            song ?? Array.Empty<ContentSegment>(), caption, lyrics, english, playbackPosition);
    }

    public void StopListening(Wa2Audio audio)
    {
        if (!_playing.Remove(audio, out var previous)) return;
        SetText(previous.Caption, "");
        SetText(previous.Lyrics, "");
    }

    private static void SetText(Label label, string text)
    {
        if (GodotObject.IsInstanceValid(label) && label.Text != text) label.Text = text;
    }

    public override void _Process(double delta)
    {
        var global = new List<string>();
        foreach (var entry in _playing.Values.ToArray())
        {
            var audio = entry.Audio;
            var engine = Wa2EngineMain.Engine;
            bool ended = entry.English != null && engine != null && entry.English.HasEnded(engine.Label, engine.CurMessageIdx);
            if (ended || !GodotObject.IsInstanceValid(audio) || audio.Stream != entry.Stream || (!audio.Playing && !audio.StreamPaused))
            {
                StopListening(audio);
                continue;
            }
            double time = (entry.PlaybackPosition?.Invoke() ?? audio.GetPlaybackPosition()) * 1000;
            string text = Wa2Subtitles.TextAt(entry.Dialogue, time);
            if (entry.Caption != null) SetText(entry.Caption, text);
            else if (text.Length > 0) global.Add(text);
            SetText(entry.Lyrics, Wa2Subtitles.TextAt(entry.Song, time));
        }
        SetText(TextLabel, string.Join("\n", global));
    }
}
