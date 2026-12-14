// The port's HUD look, after Hitman: Blood Money - Reprisal (hudstylesdl.h).

#include "hitman3/gui/_sdl/hudstylesdl.h"
#include "hitman3/gui/_sdl/hudanchorsdl.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include <SDL3/SDL.h>

enum {
    // The game's frames the HUD counts as shown after ZOSD last drew it.
    HUD_SHOWN_FRAMES = 2
};

static uint32 s_lGameHudFrame;
static bool s_bGameHudSeen;

void PortGameHudDrawn()
{
    if (g_pSysInterface) {
        s_lGameHudFrame = g_pSysInterface->m_lFrameCount;
        s_bGameHudSeen = true;
    }
}

bool HudGameHudShown()
{
    if (!g_pSysInterface || !s_bGameHudSeen || !g_pGameData || !GetHM3GameData()->GetHitman())
        return false;
    if (g_pEngineData && g_pEngineData->IsPaused())
        return false;
    return g_pSysInterface->m_lFrameCount - s_lGameHudFrame <= HUD_SHOWN_FRAMES;
}

void HudGetPicture(SHudPicture *pPicture)
{
    const ImGuiIO &Io = ImGui::GetIO();
    const float fScaleX = Io.DisplayFramebufferScale.x > 0.0f ? Io.DisplayFramebufferScale.x : 1.0f;
    const float fScaleY = Io.DisplayFramebufferScale.y > 0.0f ? Io.DisplayFramebufferScale.y : 1.0f;
    float Rect[4];
    GpuPictureRect(Io.DisplaySize.x * fScaleX, Io.DisplaySize.y * fScaleY, Rect);
    pPicture->fX = Rect[0] / fScaleX;
    pPicture->fY = Rect[1] / fScaleY;
    pPicture->fWidth = Rect[2] / fScaleX;
    pPicture->fHeight = Rect[3] / fScaleY;
    pPicture->fScale = pPicture->fHeight / 448.0f;
}

ImVec2 HudLogicalToScreen(const SHudPicture &Picture, float fX, float fY)
{
    const SGpuViewSDL &View = GpuView();
    const float fU = (fX - View.fLeft) / View.fWidth;
    return ImVec2(Picture.fX + fU * Picture.fWidth, Picture.fY + fY / 448.0f * Picture.fHeight);
}

ImU32 HudColor(uint32 lRgb, float fAlpha)
{
    const int a = static_cast<int>(SDL_clamp(fAlpha, 0.0f, 1.0f) * 255.0f);
    return IM_COL32((lRgb >> 16) & 0xff, (lRgb >> 8) & 0xff, lRgb & 0xff, a);
}

ImFont *HudCondensed()
{
    ImFont *pFont = DebugUiHudCondensedFont();
    return pFont ? pFont : ImGui::GetFont();
}

ImFont *HudBody()
{
    ImFont *pFont = DebugUiHudFont();
    return pFont ? pFont : ImGui::GetFont();
}

ImFont *HudHeavy()
{
    ImFont *pFont = DebugUiHudHeavyFont();
    return pFont ? pFont : HudCondensed();
}

// Reprisal sets its HUD in a narrower cut of Barlow Condensed Bold.
static float HudFontWidth(const ImFont *pFont)
{
    return pFont && pFont == DebugUiHudHeavyFont() ? 0.9f : 1.0f;
}

ImVec2 HudTextSize(ImFont *pFont, float fSize, const char *pszText)
{
    ImVec2 Size = pFont->CalcTextSizeA(fSize, FLT_MAX, 0.0f, pszText);
    Size.x *= HudFontWidth(pFont);
    return Size;
}

void HudText(ImDrawList *pList, ImFont *pFont, float fSize, const ImVec2 &Position, ImU32 lColor, const char *pszText)
{
    const float fWidth = HudFontWidth(pFont);
    const int lFirst = pList->VtxBuffer.Size;
    pList->AddText(pFont, fSize, Position, lColor, pszText);
    if (fWidth != 1.0f) {
        for (int i = lFirst; i < pList->VtxBuffer.Size; ++i)
            pList->VtxBuffer[i].pos.x = Position.x + (pList->VtxBuffer[i].pos.x - Position.x) * fWidth;
    }
}

void HudBand(ImDrawList *pList, const ImVec2 &Min, const ImVec2 &Max, float fRule, float fAlpha)
{
    pList->AddRectFilled(Min, Max, HudColor(HUD_BLACK, 0.82f * fAlpha));
    pList->AddRectFilled(Min, ImVec2(Max.x, Min.y + fRule), HudColor(HUD_RED, fAlpha));
    pList->AddRectFilled(ImVec2(Min.x, Max.y - fRule), Max, HudColor(HUD_RED, fAlpha));
}

// A white diamond with a black exclamation mark.
void HudIconPointOfInterest(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha)
{
    const float s = fSize;
    pList->AddQuadFilled(ImVec2(Centre.x, Centre.y - s), ImVec2(Centre.x + s, Centre.y), ImVec2(Centre.x, Centre.y + s), ImVec2(Centre.x - s, Centre.y),
        HudColor(HUD_WHITE, fAlpha));
    const float i = s * 0.78f;
    pList->AddQuadFilled(ImVec2(Centre.x, Centre.y - i), ImVec2(Centre.x + i, Centre.y), ImVec2(Centre.x, Centre.y + i), ImVec2(Centre.x - i, Centre.y),
        HudColor(HUD_BLACK, fAlpha));
    HudGlyphAlert(pList, Centre, s * 0.62f, HudColor(HUD_WHITE, fAlpha));
}

// A white square with an arrow leaving through a doorway.
void HudIconExit(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha)
{
    const float s = fSize;
    const ImU32 lWhite = HudColor(HUD_WHITE, fAlpha);
    const ImU32 lBlack = HudColor(HUD_BLACK, fAlpha);
    pList->AddRectFilled(ImVec2(Centre.x - s, Centre.y - s), ImVec2(Centre.x + s, Centre.y + s), lWhite);
    pList->AddRectFilled(ImVec2(Centre.x - s * 0.8f, Centre.y - s * 0.8f), ImVec2(Centre.x + s * 0.8f, Centre.y + s * 0.8f), lBlack);
    const float t = SDL_max(1.0f, s * 0.16f);
    pList->AddLine(ImVec2(Centre.x + s * 0.1f, Centre.y - s * 0.55f), ImVec2(Centre.x - s * 0.5f, Centre.y - s * 0.55f), lWhite, t);
    pList->AddLine(ImVec2(Centre.x - s * 0.5f, Centre.y - s * 0.55f), ImVec2(Centre.x - s * 0.5f, Centre.y + s * 0.55f), lWhite, t);
    pList->AddLine(ImVec2(Centre.x - s * 0.5f, Centre.y + s * 0.55f), ImVec2(Centre.x + s * 0.1f, Centre.y + s * 0.55f), lWhite, t);
    pList->AddLine(ImVec2(Centre.x - s * 0.15f, Centre.y), ImVec2(Centre.x + s * 0.5f, Centre.y), lWhite, t);
    pList->AddTriangleFilled(ImVec2(Centre.x + s * 0.65f, Centre.y), ImVec2(Centre.x + s * 0.3f, Centre.y - s * 0.3f),
        ImVec2(Centre.x + s * 0.3f, Centre.y + s * 0.3f), lWhite);
}

// The crosshair's ring and ticks, in one colour and width.
static void TargetStrokes(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor, float t)
{
    pList->AddCircle(Centre, fSize, lColor, 24, t);
    pList->AddLine(ImVec2(Centre.x - fSize * 1.45f, Centre.y), ImVec2(Centre.x - fSize * 0.7f, Centre.y), lColor, t);
    pList->AddLine(ImVec2(Centre.x + fSize * 0.7f, Centre.y), ImVec2(Centre.x + fSize * 1.45f, Centre.y), lColor, t);
    pList->AddLine(ImVec2(Centre.x, Centre.y - fSize * 1.45f), ImVec2(Centre.x, Centre.y - fSize * 0.7f), lColor, t);
    pList->AddLine(ImVec2(Centre.x, Centre.y + fSize * 0.7f), ImVec2(Centre.x, Centre.y + fSize * 1.45f), lColor, t);
}

// A bright red disc with a white rim under a red crosshair, all outlined in
// black so it reads on any ground.
void HudIconTarget(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAlpha)
{
    const ImU32 lRed = HudColor(HUD_TARGET, fAlpha);
    const float t = SDL_max(2.0f, fSize * 0.24f);
    // A dark backing so it reads on teal and on the red health arc.
    pList->AddCircleFilled(Centre, fSize * 1.25f, HudColor(HUD_BLACK, 0.45f * fAlpha), 20);
    TargetStrokes(pList, Centre, fSize, HudColor(HUD_BLACK, 0.6f * fAlpha), t + 1.5f);
    pList->AddCircleFilled(Centre, fSize * 0.55f + 1.0f, HudColor(HUD_BLACK, 0.6f * fAlpha), 16);
    TargetStrokes(pList, Centre, fSize, lRed, t);
    pList->AddCircle(Centre, fSize + t * 0.5f + 0.5f, HudColor(HUD_WHITE, 0.7f * fAlpha), 24, 1.0f);
    pList->AddCircleFilled(Centre, fSize * 0.55f, lRed, 16);
    pList->AddCircle(Centre, fSize * 0.55f, HudColor(HUD_WHITE, fAlpha), 16, 1.0f);
}

static ImVec2 Rotate(const ImVec2 &Centre, float x, float y, float fAngle)
{
    const float c = SDL_cosf(fAngle);
    const float s = SDL_sinf(fAngle);
    return ImVec2(Centre.x + x * c - y * s, Centre.y + x * s + y * c);
}

void HudIconPerson(ImDrawList *pList, const ImVec2 &Centre, float fSize, uint32 lRgb, float fAngle, bool bHollow, float fAlpha)
{
    const ImU32 lColor = HudColor(lRgb, fAlpha);
    // The wedge sits on the edge of the dot, towards where the person faces.
    pList->AddTriangleFilled(Rotate(Centre, 0.0f, -fSize * 1.65f, fAngle), Rotate(Centre, fSize * 0.75f, -fSize * 0.6f, fAngle),
        Rotate(Centre, -fSize * 0.75f, -fSize * 0.6f, fAngle), lColor);
    if (bHollow) {
        pList->AddCircle(Centre, fSize, lColor, 16, SDL_max(1.0f, fSize * 0.3f));
        return;
    }
    pList->AddCircleFilled(Centre, fSize, lColor, 16);
    pList->AddCircle(Centre, fSize + 0.5f, HudColor(HUD_BLACK, 0.85f * fAlpha), 16, 1.5f);
}

void HudIconHitman(ImDrawList *pList, const ImVec2 &Centre, float fSize, float fAngle, float fAlpha)
{
    const ImU32 lWhite = HudColor(HUD_WHITE, fAlpha);
    // A tight black outline round the ring and the arrow.
    const ImU32 lBlack = HudColor(HUD_BLACK, 0.9f * fAlpha);
    const float t = SDL_max(1.5f, fSize * 0.35f);
    // One glyph: a ring with the arrow growing out of its rim.
    pList->AddTriangleFilled(Rotate(Centre, 0.0f, -fSize * 2.1f, fAngle), Rotate(Centre, fSize * 0.95f, -fSize * 0.45f, fAngle),
        Rotate(Centre, -fSize * 0.95f, -fSize * 0.45f, fAngle), lBlack);
    pList->AddCircle(Centre, fSize * 0.8f, lBlack, 20, t + 2.5f);
    pList->AddTriangleFilled(Rotate(Centre, 0.0f, -fSize * 1.85f, fAngle), Rotate(Centre, fSize * 0.7f, -fSize * 0.6f, fAngle),
        Rotate(Centre, -fSize * 0.7f, -fSize * 0.6f, fAngle), lWhite);
    pList->AddCircle(Centre, fSize * 0.8f, lWhite, 20, SDL_max(1.5f, fSize * 0.35f));
}

void HudGlyphAlert(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor)
{
    const float w = SDL_max(2.0f, fSize * 0.4f);
    pList->AddRectFilled(ImVec2(Centre.x - w * 0.5f, Centre.y - fSize), ImVec2(Centre.x + w * 0.5f, Centre.y + fSize * 0.35f), lColor);
    pList->AddRectFilled(ImVec2(Centre.x - w * 0.5f, Centre.y + fSize * 0.62f), ImVec2(Centre.x + w * 0.5f, Centre.y + fSize), lColor);
}

void HudGlyphTrespass(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor)
{
    const float t = SDL_max(1.5f, fSize * 0.3f);
    pList->AddCircle(Centre, fSize * 0.85f, lColor, 20, t);
    pList->AddLine(ImVec2(Centre.x - fSize * 0.6f, Centre.y + fSize * 0.6f), ImVec2(Centre.x + fSize * 0.6f, Centre.y - fSize * 0.6f), lColor, t);
}

void HudGlyphHealth(ImDrawList *pList, const ImVec2 &Centre, float fSize, ImU32 lColor)
{
    const float w = SDL_max(2.0f, fSize * 0.38f);
    pList->AddRectFilled(ImVec2(Centre.x - w * 0.5f, Centre.y - fSize * 0.8f), ImVec2(Centre.x + w * 0.5f, Centre.y + fSize * 0.8f), lColor);
    pList->AddRectFilled(ImVec2(Centre.x - fSize * 0.8f, Centre.y - w * 0.5f), ImVec2(Centre.x + fSize * 0.8f, Centre.y + w * 0.5f), lColor);
}
