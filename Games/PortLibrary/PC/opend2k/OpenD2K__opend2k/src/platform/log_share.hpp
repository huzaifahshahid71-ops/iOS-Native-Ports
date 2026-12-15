#pragma once
// "Copy log" (data page; owner 2026-12-11, after Tempgame on Discord could not reach opend2k.log on Android 15, where
// app folders are hidden): the text put on the clipboard so a player can paste it into Discord or a GitHub issue.
// The log's first lines (version, platform, command line) plus its last lines, with the player's home folder replaced
// by "~" so the account name does not end up in a public channel. Pure (no SDL): tested by game_test (testLogShare).
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace d2k::platform {

inline constexpr std::size_t kLogShareHeadLines = 8;
inline constexpr std::size_t kLogShareMaxLines = 300;

// Replaces every occurrence of `home` (and, for a Windows path, its forward-slash spelling) with "~". A trailing
// separator on `home` is ignored; an empty or one-character home ("/") changes nothing.
inline std::string redactHome(std::string text, std::string_view home) {
    while (!home.empty() && (home.back() == '/' || home.back() == '\\')) home.remove_suffix(1);
    if (home.size() < 2) return text;
    std::vector<std::string> spellings{std::string(home)};
    if (home.find('\\') != std::string_view::npos) {
        std::string fwd(home);
        for (char& c : fwd)
            if (c == '\\') c = '/';
        spellings.push_back(fwd);
    }
    for (const std::string& h : spellings) {
        std::size_t at = 0;
        while ((at = text.find(h, at)) != std::string::npos) {
            text.replace(at, h.size(), "~");
            at += 1;
        }
    }
    return text;
}

// The clipboard text for a log: whole when it has at most `maxLines` lines, otherwise the first `headLines`, a
// "[... N lines left out ...]" line and the last (maxLines - headLines). Then redactHome.
inline std::string logTextForSharing(std::string_view log, std::string_view home,
                                     std::size_t maxLines = kLogShareMaxLines,
                                     std::size_t headLines = kLogShareHeadLines) {
    std::vector<std::string_view> lines;
    std::size_t start = 0;
    while (start < log.size()) {
        std::size_t end = log.find('\n', start);
        if (end == std::string_view::npos) end = log.size();
        lines.push_back(log.substr(start, end - start));
        start = end + 1;
    }
    std::string out;
    auto add = [&](std::string_view l) {
        out.append(l);
        out.push_back('\n');
    };
    if (headLines >= maxLines) headLines = maxLines / 2;
    if (lines.size() <= maxLines) {
        for (auto l : lines) add(l);
    } else {
        const std::size_t tail = maxLines - headLines, skipped = lines.size() - headLines - tail;
        for (std::size_t i = 0; i < headLines; ++i) add(lines[i]);
        add("[... " + std::to_string(skipped) + " lines left out ...]");
        for (std::size_t i = lines.size() - tail; i < lines.size(); ++i) add(lines[i]);
    }
    return redactHome(std::move(out), home);
}

}  // namespace d2k::platform
