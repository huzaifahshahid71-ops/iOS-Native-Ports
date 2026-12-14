// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.IO;
using System.Net;
using System.Text;
using System.Text.RegularExpressions;

// Read only the saved article body supplied with the English companion edition.
// No HTML, URLs, or active content are passed to a browser or rich-text renderer.
internal static class Wa2NovelDocument
{
    internal static (string File, bool Excerpt) Edition(string script) => script switch
    {
        "5400" => ("His God, Her Savior.html", true),
        "5000" => ("The Snow Melts and Until It Falls Again.pdf", false),
        "5300" => ("After the Festival - Setsuna's 30 minutes.html", true),
        "5200" => ("Twinkle Snow - Delusions.html", true),
        "5100" => ("The Idol Who Forgot How to Sing.pdf", false),
        "7000" => ("The Ordeals of Princess Setsuna.html", false),
        "7100" => ("Sunny Spring after the Typhoon.html", false),
        "7200" => ("It's No Longer the Season of White Album.html", false),
        "7300" => ("Todokanai Koi.html", false),
        _ => throw new ArgumentOutOfRangeException(nameof(script))
    };

    internal static string Read(string path)
    {
        const int limit = 1024 * 1024;
        using var stream = File.OpenRead(path);
        if (stream.Length > limit) throw new InvalidDataException();
        byte[] bytes = new byte[(int)stream.Length];
        stream.ReadExactly(bytes);
        return Article(new UTF8Encoding(false, true).GetString(bytes));
    }

    private const RegexOptions Markup = RegexOptions.IgnoreCase | RegexOptions.Singleline | RegexOptions.CultureInvariant;
    internal static string Article(string html)
    {
        var start = Regex.Match(html, """<div\s+class=["']entry-content["'][^>]*>""", Markup);
        if (!start.Success) throw new InvalidDataException();
        string content = html[(start.Index + start.Length)..];
        // These editions place the chapter navigation after a rule and sharing
        // controls in the first nested div. Neither is part of the article.
        var end = Regex.Match(content, @"<hr\b|<div\b|</div\s*>", Markup);
        if (end.Success) content = content[..end.Index];
        var paragraphs = new List<string>();
        foreach (Match paragraph in Regex.Matches(content, @"<p\b[^>]*>(.*?)</p\s*>", Markup | RegexOptions.NonBacktracking))
        {
            string text = paragraph.Groups[1].Value;
            text = Regex.Replace(text, @"<(script|style)\b[^>]*>.*?</(?:script|style)\s*>", "", Markup | RegexOptions.NonBacktracking);
            text = Regex.Replace(text, @"\s+", " ");
            text = Regex.Replace(text, @" *<br\s*/?> *", "\n", Markup);
            text = Regex.Replace(text, @"<[^>]*>", "");
            text = WebUtility.HtmlDecode(text).Trim();
            if (text.Length > 0) paragraphs.Add(text);
        }
        if (paragraphs.Count == 0) throw new InvalidDataException();
        return string.Join("\n\n", paragraphs);
    }
}
