// Paper Cut: line breaks for Chinese and Japanese in Dear ImGui's word wrap (cmake/ImguiCjkWrap.cmake puts
// this before ImFont::CalcWordWrapPositionA in a copy of imgui_draw.cpp). A break may come between two
// Hanzi/kana/fullwidth letters, and between one of them and a Latin word, so a Latin word stays whole and a
// line of Hanzi fills to its end; never before closing punctuation (。，、」）...) nor after opening (「（《...).
// Hangul isn't in it: Korean is spaced like English and keeps its words whole.

// a letter written without spaces around it (CJK ideographs, kana, CJK punctuation, fullwidth forms)
static inline bool ImTtydCjkBreakable(unsigned int c)
{
    return (c >= 0x2E80 && c <= 0x303F) || (c >= 0x3040 && c <= 0x30FF) || (c >= 0x31F0 && c <= 0x31FF) ||
           (c >= 0x3400 && c <= 0x4DBF) || (c >= 0x4E00 && c <= 0x9FFF) || (c >= 0xF900 && c <= 0xFAFF) ||
           (c >= 0xFE30 && c <= 0xFE4F) || (c >= 0xFF00 && c <= 0xFF60) || (c >= 0xFFE0 && c <= 0xFFE6);
}

// never the first letter of a line
static inline bool ImTtydCjkNoBreakBefore(unsigned int c)
{
    switch (c)
    {
    case '.': case ',': case ';': case ':': case '!': case '?': case ')': case ']': case '}': case '%':
    case 0x2019: case 0x201D: case 0x2026: case 0x00B7: // ’ ” … ·
    case 0x3001: case 0x3002: case 0x3009: case 0x300B: case 0x300D: case 0x300F: case 0x3011: case 0x3015:
    case 0x3017: case 0x3019: case 0x301B: case 0x301E: case 0x301F: // 、。〉》」』】〕〗〙〛〞〟
    case 0x30FC: case 0x30FB: case 0x3005: // ー ・ 々
    case 0x3041: case 0x3043: case 0x3045: case 0x3047: case 0x3049: case 0x3063: case 0x3083: case 0x3085:
    case 0x3087: case 0x308E: case 0x30A1: case 0x30A3: case 0x30A5: case 0x30A7: case 0x30A9: case 0x30C3:
    case 0x30E3: case 0x30E5: case 0x30E7: case 0x30EE: case 0x30F5: case 0x30F6: // small kana
    case 0xFF01: case 0xFF09: case 0xFF0C: case 0xFF0E: case 0xFF1A: case 0xFF1B: case 0xFF1F: case 0xFF3D:
    case 0xFF5D: case 0xFF05: // ！）,．：；？］｝％
        return true;
    default:
        return false;
    }
}

// never the last letter of a line
static inline bool ImTtydCjkNoBreakAfter(unsigned int c)
{
    switch (c)
    {
    case '(': case '[': case '{': case 0x2018: case 0x201C: // ( [ { ‘ “
    case 0x3008: case 0x300A: case 0x300C: case 0x300E: case 0x3010: case 0x3014: case 0x3016: case 0x3018:
    case 0x301A: case 0x301D: // 〈《「『【〔〖〘〚〝
    case 0xFF08: case 0xFF3B: case 0xFF5B: // （［｛
        return true;
    default:
        return false;
    }
}

// a break allowed between prev and c, where Dear ImGui's own rules (blanks, after .,;!?") don't give one
static inline bool ImTtydCjkBreakBetween(unsigned int prev, unsigned int c)
{
    if (ImCharIsBlankW(prev) || ImCharIsBlankW(c) || ImTtydCjkNoBreakBefore(c) || ImTtydCjkNoBreakAfter(prev))
        return false;
    return ImTtydCjkBreakable(prev) || ImTtydCjkBreakable(c);
}
