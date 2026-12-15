// SPDX-License-Identifier: Apache-2.0
using System;

/// <summary>English presentation rules, applied after the script table is split.</summary>
public static class Wa2EnglishText
{
    public static bool IsHalfWidth(char c) => c <= '\u007f' || c is >= '\uff61' and <= '\uff9f';

    public static int Advance(char c, int size, int spacing) =>
        Math.Max(1, IsHalfWidth(c) ? (size + spacing) / 2 : size + spacing);

    public static char DecodeMarker(char c) => c switch
    {
        '~' => ',', '^' => ' ', '`' => '\'', _ => c
    };

    // A few English lines split a sentence boundary into two size spans
    // and omit the actual separator. Other tag boundaries retain their ink.
    internal static bool NeedsSpaceAtSizeTagSeam(string text,int end)
    {
        if(end<2 || end+6>=text.Length || text[end-1] is not ('?' or '!') ||
            !char.IsAsciiLetter(text[end-2]) || text[end+1]!='<' || text[end+2] is not ('F' or 'f') ||
            !char.IsAsciiDigit(text[end+3]))return false;
        int start=end+3;
        while(start<text.Length && char.IsAsciiDigit(text[start]))start++;
        return start+2<text.Length && char.IsAsciiLetterUpper(text[start]) &&
            char.IsAsciiLetterLower(text[start+1]) && char.IsAsciiLetterLower(text[start+2]);
    }

    // Authored newlines remain authoritative. This fallback keeps ordinary
    // untagged English words together when the available width is exceeded.
    // Tagged spans retain the parser's own sizing and character wrapping.
    public static int WordWidth(string text, int start, int size, int spacing)
    {
        int width = 0;
        for (int i = start; i < text.Length; i++)
        {
            char c = DecodeMarker(text[i]);
            if (char.IsWhiteSpace(c) || c is '<' or '>' or '\\' or '|') break;
            width += Advance(c, size, spacing);
        }
        return width;
    }
}
