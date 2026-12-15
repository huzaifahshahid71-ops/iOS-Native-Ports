// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Text;

// Reads the user's own todokanai/subtitles file; no translations are bundled.
public sealed class Wa2EnglishSubtitle
{
    public int Scene { get; init; }
    public int AudioId { get; init; }
    public int EndScene { get; init; }
    public int EndLine { get; init; }
    public List<ContentSegment> Content { get; } = new();
    public bool Matches(int scene, int id, bool soundEffect) =>
        id == AudioId && (scene == Scene || (soundEffect && Scene == 0));
    public bool HasEnded(int scene, int line) => scene == EndScene && line >= EndLine;
}

public static class Wa2EnglishSubtitles
{
    public const int MaxFileBytes = 1024 * 1024;

    public static IReadOnlyList<Wa2EnglishSubtitle> Read(string path)
    {
        using var stream = File.OpenRead(path);
        long length = stream.Length;
        if (length > MaxFileBytes) throw new InvalidDataException("The subtitle file is too large.");
        byte[] bytes = new byte[(int)length];
        stream.ReadExactly(bytes);
        return ParseUtf8(bytes);
    }

    public static IReadOnlyList<Wa2EnglishSubtitle> ParseUtf8(byte[] bytes) =>
        Parse(new UTF8Encoding(false, true).GetString(bytes));

    public static IReadOnlyList<Wa2EnglishSubtitle> Parse(string text)
    {
        var result = new List<Wa2EnglishSubtitle>();
        Wa2EnglishSubtitle current = null;
        bool header = false;
        using var reader = new StringReader(text.TrimStart('\uFEFF'));
        string line;
        int number = 0;
        while ((line = reader.ReadLine()) != null)
        {
            number++;
            line = line.Trim();
            if (line.Length == 0 || line.StartsWith("#", StringComparison.Ordinal)) continue;
            if (line == "{")
            {
                if (current != null || header) throw Error(number);
                header = true;
                continue;
            }
            if (header)
            {
                var fields = line.Split((char[])null, StringSplitOptions.RemoveEmptyEntries);
                if (fields.Length != 4) throw Error(number);
                current = new Wa2EnglishSubtitle {
                    Scene = Integer(fields[0], number), AudioId = Integer(fields[1], number),
                    EndScene = Integer(fields[2], number), EndLine = Integer(fields[3], number)
                };
                header = false;
                continue;
            }
            if (current == null) throw Error(number);
            if (line == "}")
            {
                if (current.Content.Count == 0) throw Error(number);
                result.Add(current);
                current = null;
                continue;
            }
            var cue = line.Split((char[])null, 3, StringSplitOptions.RemoveEmptyEntries);
            if (cue.Length != 3) throw Error(number);
            int begin = Integer(cue[0], number), duration = Integer(cue[1], number);
            if (duration == 0 || begin > int.MaxValue - duration) throw Error(number);
            current.Content.Add(new ContentSegment { Begin = begin, End = begin + duration,
                Text = cue[2].Replace('^', '\n') });
        }
        if (current != null || header) throw Error(number);
        return result;
    }

    private static int Integer(string text, int line) =>
        int.TryParse(text, NumberStyles.None, CultureInfo.InvariantCulture, out int value)
            ? value : throw Error(line);
    private static InvalidDataException Error(int line) => new($"Invalid English subtitles at line {line}.");
}
