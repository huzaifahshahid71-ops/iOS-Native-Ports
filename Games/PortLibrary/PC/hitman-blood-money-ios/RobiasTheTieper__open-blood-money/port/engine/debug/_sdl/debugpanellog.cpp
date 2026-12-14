#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/logcapturesdl.h"

#include "imgui.h"

#include <SDL3/SDL.h>

// The Log tab: the lines the port logged (SDL_Log), newest at the bottom.
enum ELogPanelLevel {
    LOG_PANEL_ALL = 0,
    LOG_PANEL_WARNINGS,
    LOG_PANEL_ERRORS
};

static bool s_bFollow = true;
static int s_lLevel = LOG_PANEL_ALL;
static char s_szFilter[128];
static uint32 s_aShown[LOG_CAPTURE_LINES];
static uint32 s_lLastShown;
static bool s_bAtBottom = true;

static bool LineShown(const SLogCaptureLine &Line)
{
    if (s_lLevel == LOG_PANEL_WARNINGS && Line.ePriority < SDL_LOG_PRIORITY_WARN)
        return false;
    if (s_lLevel == LOG_PANEL_ERRORS && Line.ePriority < SDL_LOG_PRIORITY_ERROR)
        return false;
    return !s_szFilter[0] || SDL_strcasestr(Line.szText, s_szFilter);
}

static ImVec4 LineColour(SDL_LogPriority ePriority)
{
    if (ePriority >= SDL_LOG_PRIORITY_ERROR)
        return ImVec4(1.0f, 0.45f, 0.42f, 1.0f);
    if (ePriority == SDL_LOG_PRIORITY_WARN)
        return ImVec4(1.0f, 0.82f, 0.38f, 1.0f);
    if (ePriority <= SDL_LOG_PRIORITY_DEBUG)
        return ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled);
    return ImGui::GetStyleColorVec4(ImGuiCol_Text);
}

// The shown lines joined with line breaks, for the clipboard.
static void CopyShown(uint32 lShown)
{
    size_t lSize = 1;
    for (uint32 i = 0; i != lShown; i++)
        lSize += SDL_strlen(LogCaptureLine(s_aShown[i]).szText) + 1;
    char *pszText = static_cast<char *>(SDL_malloc(lSize));
    if (!pszText)
        return;
    char *pszAt = pszText;
    for (uint32 i = 0; i != lShown; i++) {
        const char *pszLine = LogCaptureLine(s_aShown[i]).szText;
        const size_t lLength = SDL_strlen(pszLine);
        SDL_memcpy(pszAt, pszLine, lLength);
        pszAt += lLength;
        *pszAt++ = '\n';
    }
    *pszAt = 0;
    ImGui::SetClipboardText(pszText);
    SDL_free(pszText);
}

void DebugPanelLog()
{
    ImGui::Checkbox("Follow", &s_bFollow);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.0f);
    ImGui::Combo("##level", &s_lLevel, "All lines\0Warnings and errors\0Errors\0");
    ImGui::SameLine();
    const float fButtons = ImGui::CalcTextSize("Copy").x + ImGui::CalcTextSize("Clear").x +
        ImGui::GetStyle().FramePadding.x * 4.0f + ImGui::GetStyle().ItemSpacing.x * 2.0f;
    ImGui::SetNextItemWidth(-fButtons);
    ImGui::InputTextWithHint("##filter", "Filter", s_szFilter, sizeof(s_szFilter));
    ImGui::SameLine();
    const bool bCopy = ImGui::Button("Copy");
    ImGui::SameLine();
    if (ImGui::Button("Clear"))
        LogCaptureClear();

    LogCaptureLock();
    const uint32 lCount = LogCaptureCount();
    uint32 lShown = 0;
    for (uint32 i = 0; i != lCount; i++) {
        if (LineShown(LogCaptureLine(i)))
            s_aShown[lShown++] = i;
    }
    const uint64 lDropped = LogCaptureDropped();
    if (lDropped)
        ImGui::TextDisabled("%u of %u lines, %llu older lines dropped", lShown, lCount,
            static_cast<unsigned long long>(lDropped));
    else
        ImGui::TextDisabled("%u of %u lines", lShown, lCount);
    if (bCopy)
        CopyShown(lShown);

    // Leave room for the status line and the hint under the tabs.
    const float fFooter = ImGui::GetTextLineHeightWithSpacing() * 2.0f + ImGui::GetStyle().ItemSpacing.y * 2.0f;
    float fHeight = ImGui::GetContentRegionAvail().y - fFooter;
    if (fHeight < ImGui::GetTextLineHeightWithSpacing() * 6.0f)
        fHeight = ImGui::GetTextLineHeightWithSpacing() * 6.0f;
    if (ImGui::BeginChild("##log", ImVec2(0.0f, fHeight), ImGuiChildFlags_Borders, ImGuiWindowFlags_HorizontalScrollbar)) {
        ImGuiListClipper Clipper;
        Clipper.Begin(static_cast<int>(lShown));
        while (Clipper.Step()) {
            for (int i = Clipper.DisplayStart; i < Clipper.DisplayEnd; i++) {
                const SLogCaptureLine &Line = LogCaptureLine(s_aShown[i]);
                ImGui::PushStyleColor(ImGuiCol_Text, LineColour(Line.ePriority));
                ImGui::TextUnformatted(Line.szText);
                ImGui::PopStyleColor();
            }
        }
        Clipper.End();
        // Follow new lines while the view was at the bottom: scrolled up, it stays
        // where the reader left it until they scroll down again.
        bool bScrolled = false;
        if (s_bFollow && s_bAtBottom && lShown != s_lLastShown) {
            ImGui::SetScrollHereY(1.0f);
            bScrolled = true;
        }
        s_bAtBottom = bScrolled || ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f;
    }
    ImGui::EndChild();
    s_lLastShown = lShown;
    LogCaptureUnlock();
}
