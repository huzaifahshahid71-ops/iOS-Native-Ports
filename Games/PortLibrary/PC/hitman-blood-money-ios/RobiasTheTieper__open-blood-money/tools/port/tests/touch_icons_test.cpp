// Headless checks of icon selection and the actual ImGui texture used by the
// touch overlay. No GPU, game install or reference artwork is needed.
#include "engine/system/_sdl/touchicons.h"

using namespace TouchIcons;

static int failures;
#define CHECK(expr) \
    do { \
        if (!(expr)) { \
            SDL_Log("FAIL %s:%d: %s", __FILE__, __LINE__, #expr); \
            ++failures; \
        } \
    } while (0)

static void TestSelection() {
    STouchContextSDL c = {};
    c.bHasItem = c.bCanThrow = true;
    CHECK(Button(TOUCH_BTN_HOLSTER, c, false) == Ready);
    c.bRightHandOccupied = true;
    CHECK(Button(TOUCH_BTN_HOLSTER, c, false) == Holster);
    CHECK(Button(TOUCH_BTN_PLACE, c, false) == Place);
    c.bCanRetrieve = true;
    CHECK(Button(TOUCH_BTN_PLACE, c, false) == Retrieve);
    auto checkBoth = [&](Icon icon) {
        CHECK(Button(TOUCH_BTN_FIRE, c, false) == icon);
        CHECK(Button(TOUCH_BTN_FIRE_LEFT, c, false) == icon);
    };
    checkBoth(Punch);
    c.bHasFibreWire = true;
    checkBoth(Strangle);
    c.bHasFirearm = true;
    checkBoth(Fire);
    c.bHasRemote = true;
    checkBoth(Detonate);
    c.bHasSyringe = true;
    checkBoth(Inject);
    c.bIsThrowing = true;
    checkBoth(ThrowAttack);
    c.bHasCoin = true;
    checkBoth(Coin);

    c = {};
    c.bScoped = true;
    CHECK(Button(TOUCH_BTN_ZOOM_IN, c, false) == FiveX);
    CHECK(Button(TOUCH_BTN_ZOOM_IN, c, true) == TwoX);
    CHECK(Button(TOUCH_BTN_CAMERA, c, false) == Scope);
    c.bScoped = false;
    c.bBinoculars = true;
    CHECK(Button(TOUCH_BTN_CAMERA, c, false) == CloseBinoculars);
    CHECK(Button(TOUCH_BTN_ZOOM_IN, c, true) == ZoomIn);
    CHECK(Button(TOUCH_BTN_ZOOM_OUT, c, false) == ZoomOut);
}

static void TestAtlas() {
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.DisplaySize = ImVec2(1920, 1080);
    io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
    ImGui::NewFrame();
    // Force atlas growth after some controls have already been submitted.
    for (int i = 0; i < Count; ++i)
        CHECK(Draw(ImGui::GetForegroundDrawList(), Icon(i), ImVec2(80, 80), 70, White));
    ImGui::Render();

    ImGui::NewFrame();
    ImDrawList *draw = ImGui::GetForegroundDrawList();
    ImTextureData *texture = io.Fonts->TexData;
    for (int i = 0; i < Count; ++i) {
        const Icon icon = Icon(i);
        const int start = draw->VtxBuffer.Size;
        const ImU32 tint = IM_COL32(255, 255, 255, 96);
        CHECK(Draw(draw, icon, ImVec2(100, 100), 56, tint));
        CHECK(draw->VtxBuffer.Size == start + 4);
        if (draw->VtxBuffer.Size != start + 4)
            continue;
        const ImDrawVert &v = draw->VtxBuffer[start];
        CHECK(v.col == tint && v.pos.x == 44 && v.pos.y == 44);
        const int left = SDL_roundf(v.uv.x * texture->Width);
        const int top = SDL_roundf(v.uv.y * texture->Height);
        auto pixel = [&](int x, int y) {
            return *static_cast<const ImU32 *>(texture->GetPixelsAt(left + x, top + y));
        };
        CHECK((pixel(0, 0) & IM_COL32_A_MASK) == 0);
        if (icon < Pause) {
            CHECK(pixel(70, 2) == White);
            CHECK(pixel(70, 9) == Panel);
        }
        if (icon == Scope)
            CHECK(pixel(70, 70) == Red);
        if (icon == Pickup || icon == Drop)
            CHECK(pixel(121, 71) == Red);
        if (icon == ZoomIn || icon == ZoomOut)
            CHECK(pixel(70, 40) == (icon == ZoomIn ? White : Panel));
        if (icon == Map)
            CHECK(pixel(128, 72) == Panel);
        if (icon == Pause)
            CHECK(pixel(82, 120) == White && pixel(128, 120) == Panel);
    }
    STouchButtonRectSDL edit = {};
    edit.eId = TOUCH_BTN_SNEAK;
    edit.fX = edit.fY = 100;
    edit.fW = edit.fH = 56;
    edit.fAlpha = 1;
    edit.bCircle = true;
    const int start = draw->VtxBuffer.Size;
    CHECK(DrawEditor(draw, edit, {}));
    CHECK(draw->VtxBuffer.Size > start + 4);
    CHECK(texture == io.Fonts->TexData);
    ImGui::Render();
    ImGui::DestroyContext();
}

int main() {
    TestSelection();
    TestAtlas();
    TestAtlas(); // The launcher and the game have independent lifetimes.
    return failures ? 1 : 0;
}
