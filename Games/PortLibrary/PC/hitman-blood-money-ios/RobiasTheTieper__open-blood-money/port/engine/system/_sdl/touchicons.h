// Hand-drawn touch artwork. Each button is painted once into the current
// ImGui atlas so the outline, cutouts and overlapping parts fade as one image.
// Coordinates use a 140-unit disc or a 256-unit square, independent of DPI.
#pragma once

#include "engine/system/_sdl/touchcontrolssdl.h"
#include "imgui.h"
#include <SDL3/SDL.h>

namespace TouchIcons {

enum Icon {
    Pickup,
    Drop,
    Place,
    Retrieve,
    Holster,
    Ready,
    Crouch,
    Instinct,
    Disguise,
    Punch,
    Fire,
    Reload,
    ThrowStart,
    ThrowAttack,
    Coin,
    Inject,
    Strangle,
    Detonate,
    Scope,
    CloseBinoculars,
    TwoX,
    FiveX,
    ZoomIn,
    ZoomOut,
    Pause,
    Journal,
    Map,
    StickBase,
    StickThumb,
    Count
};

// The two Fire buttons always share the same item state. Throw aim is a
// distinct action from carrying something that could be thrown.
static Icon Button(ETouchButtonIdSDL id, const STouchContextSDL &context, bool zoomed)
{
    switch (id) {
    case TOUCH_BTN_FIRE:
    case TOUCH_BTN_FIRE_LEFT:
        if (context.bHasCoin)
            return Coin;
        if (context.bIsThrowing)
            return ThrowAttack;
        if (context.bHasSyringe)
            return Inject;
        if (context.bHasRemote)
            return Detonate;
        if (context.bHasFirearm || context.bScoped || context.bLastStand)
            return Fire;
        return context.bHasFibreWire ? Strangle : Punch;
    case TOUCH_BTN_PICKUP: return Pickup;
    case TOUCH_BTN_HOLSTER: return context.bRightHandOccupied ? Holster : Ready;
    case TOUCH_BTN_PLACE: return context.bCanRetrieve ? Retrieve : Place;
    case TOUCH_BTN_SNEAK: return Crouch;
    case TOUCH_BTN_INSTINCT: return Instinct;
    case TOUCH_BTN_DROP: return Drop;
    case TOUCH_BTN_RELOAD: return Reload;
    case TOUCH_BTN_THROW: return ThrowStart;
    case TOUCH_BTN_DISGUISE: return Disguise;
    case TOUCH_BTN_CAMERA: return context.bBinoculars ? CloseBinoculars : Scope;
    case TOUCH_BTN_ZOOM_IN: return context.bScoped ? (zoomed ? TwoX : FiveX) : ZoomIn;
    case TOUCH_BTN_ZOOM_OUT: return ZoomOut;
    case TOUCH_BTN_MAP: return Map;
    case TOUCH_BTN_PAUSE: return Pause;
    case TOUCH_BTN_BRIEFING: return Journal;
    default: return Count;
    }
}

constexpr ImU32 White = IM_COL32_WHITE;
constexpr ImU32 Grey = IM_COL32(194, 194, 194, 255);
constexpr ImU32 Red = IM_COL32(130, 0, 3, 255);
constexpr ImU32 Panel = IM_COL32(0, 0, 0, 87);

struct Point {
    float x, y;
    bool control = false;
};

static Point Q(float x, float y)
{
    return {x, y, true};
}

// Fill at subpixel resolution. Assigning the panel colour cuts back through
// all previous layers, including the translucent background of the button.
struct Canvas {
    static constexpr int AA = 3;
    int side;
    ImVector<ImU32> pixels;

    explicit Canvas(int size) : side(size * AA)
    {
        pixels.resize(side * side, size == 140 ? Panel : IM_COL32(255, 255, 255, 0));
    }

    int Edge(float x) const { return SDL_clamp(int(x * AA + .5f), 0, side); }
    void Span(int y, float x0, float x1, ImU32 color)
    {
        const int end = Edge(x1);
        for (int i = Edge(x0); i < end; ++i)
            pixels[y * side + i] = color;
    }

    void Box(float x0, float y0, float x1, float y1, ImU32 color = White, float radius = 0)
    {
        for (int y = Edge(y0); y < Edge(y1); ++y) {
            const float p = (y + .5f) / AA;
            const float dy = SDL_max(0.f, radius - SDL_min(p - y0, y1 - p));
            const float inset = radius - SDL_sqrtf(SDL_max(0.f, radius * radius - dy * dy));
            Span(y, x0 + inset, x1 - inset, color);
        }
    }

    void Disc(float x, float y, float radius, ImU32 color = White)
    {
        Box(x - radius, y - radius, x + radius, y + radius, color, radius);
    }

    // Straight segments and quadratic curves. The last point joins the first.
    template <int N> void Path(const Point (&p)[N], ImU32 color = White) { Fill(p, N, color); }

    void Fill(const Point *p, int count, ImU32 color)
    {
        ImVector<ImVec2> v;
        v.reserve(count * 4);
        float top = p[0].y, bottom = top;
        for (int i = 0; i < count; ++i) {
            const Point &b = p[i];
            top = SDL_min(top, b.y);
            bottom = SDL_max(bottom, b.y);
            if (!b.control) {
                v.push_back(ImVec2(b.x, b.y));
                continue;
            }
            const Point &a = p[(i + count - 1) % count], &c = p[(i + 1) % count];
            for (int j = 1; j < 12; ++j) {
                const float t = j / 12.f, s = 1 - t;
                v.push_back(
                    ImVec2(s * s * a.x + 2 * s * t * b.x + t * t * c.x, s * s * a.y + 2 * s * t * b.y + t * t * c.y));
            }
        }
        ImVector<float> cuts;
        cuts.reserve(v.Size);
        for (int y = Edge(top); y < Edge(bottom); ++y) {
            const float h = (y + .5f) / AA;
            cuts.resize(0);
            for (int i = 0, j = v.Size - 1; i < v.Size; j = i++) {
                const ImVec2 &a = v[j], &b = v[i];
                if ((a.y > h) == (b.y > h))
                    continue;
                const float x = a.x + (b.x - a.x) * (h - a.y) / (b.y - a.y);
                int k = cuts.Size;
                cuts.push_back(x);
                while (k && cuts[k - 1] > x) {
                    cuts[k] = cuts[k - 1];
                    --k;
                }
                cuts[k] = x;
            }
            for (int i = 1; i < cuts.Size; i += 2)
                Span(y, cuts[i - 1], cuts[i], color);
        }
    }

    void Write(ImU32 *out, int pitch) const
    {
        for (int y = 0; y < side; y += AA) {
            for (int x = 0; x < side; x += AA) {
                unsigned red = 0, green = 0, blue = 0, alpha = 0;
                for (int dy = 0; dy < AA; ++dy)
                    for (int dx = 0; dx < AA; ++dx) {
                        const ImU32 color = pixels[(y + dy) * side + x + dx];
                        red += (color >> IM_COL32_R_SHIFT) & 255;
                        green += (color >> IM_COL32_G_SHIFT) & 255;
                        blue += (color >> IM_COL32_B_SHIFT) & 255;
                        alpha += color >> IM_COL32_A_SHIFT;
                    }
                const auto average = [](unsigned value) { return (value + AA * AA / 2) / (AA * AA); };
                out[x / AA] = IM_COL32(average(red), average(green), average(blue), average(alpha));
            }
            out += pitch;
        }
    }

    static ImU32 Gradient(float t)
    {
        const int v = int(255 * t);
        return IM_COL32(v, v, v, int(87 + 168 * t));
    }

    // The white tail of each motion arrow fades into the dark disc.
    void Fade(float x0, float y0, float x1, float y1, float dx, float dy)
    {
        for (int y = Edge(y0); y < Edge(y1); ++y)
            for (int x = Edge(x0); x < Edge(x1); ++x) {
                ImU32 &p = pixels[y * side + x];
                if (p != White)
                    continue;
                const float t = SDL_clamp(
                    ((x + .5f) / AA - (dx < 0 ? x1 : x0)) * dx + ((y + .5f) / AA - (dy < 0 ? y1 : y0)) * dy, 0.f, 1.f);
                p = Gradient(t * t * (3 - 2 * t));
            }
    }
    void Hand(bool up)
    {
        Path({{110, 40}, Q(116, 48), {113, 64}, Q(108, 71), {93, 72}, Q(78, 78), {66, 79}, Q(53, 71), {69, 67}, {79, 65},
            Q(81, 56), {74, 55}, {45, 47}, Q(19, 54), {21, 45}, Q(21, 43), {32, 42}, {45, 37}, {71, 40}});
        Path({{19, 49}, Q(25, 53), {37, 50}, {24, 54}, Q(18, 54), {19, 49}});
        Path({{28, 56}, {45, 49}, {51, 51}, {36, 56}});
        Path({{41, 57}, {54, 52}, {65, 55}, Q(59, 54), {47, 60}, Q(40, 61), {41, 57}});
        Path({{111, 36}, {135, 36}, {135, 88}, {119, 87}, {115, 81}, {118, 81}, {121, 84}, {123, 80}, Q(124, 51), {111, 36}},
            Grey);
        Path({{114, 34}, {119, 34}, Q(128, 46), {123, 79}, Q(114, 81), {111, 74}, {116, 75}, Q(122, 51), {114, 34}});
        Disc(121, 71, 2.5f, Red);
        if (up) {
            Path({{23, 92}, {43, 70}, {62, 92}, {52, 92}, {52, 117}, {34, 117}, {34, 92}});
            Fade(33, 92, 53, 117, 0, -.038f);
        } else {
            Path({{23, 94}, {34, 94}, {34, 68}, {52, 68}, {52, 94}, {62, 94}, {43, 116}});
            Fade(33, 68, 53, 94, 0, .042f);
        }
    }

    void Case(bool retrieve)
    {
        Path({{16, 47}, {25, 44}, {25, 47}, {36, 49}, {41, 47}, {41, 51}, {47, 53}, {47, 47}, {55, 49}, {55, 54}, {61, 56},
            {63, 52}, {65, 53}, {65, 57}, {76, 60}, {84, 57}, {94, 61}, {80, 67}});
        Path({{16, 47}, {79, 69}, {80, 123}, {81, 69}, {95, 63}, {94, 120}, Q(94, 124), {80, 127}, Q(39, 110), {18, 96}});
        Path({{42, 49}, {42, 37}, {61, 41}, {61, 54}, {57, 53}, {57, 45}, {46, 42}, {46, 50}});
        Path({{26, 45}, {33, 43}, {40, 45}, {35, 47}});
        Path({{66, 55}, {74, 53}, {82, 56}, {75, 58}});
        if (retrieve) {
            Path({{106, 22}, {116, 41}, {94, 45}, {99, 37}, Q(79, 35), {62, 43}, Q(78, 19), {103, 30}});
            Fade(60, 22, 93, 44, .032f, .004f);
        } else {
            Path({{72, 24}, {78, 30}, Q(99, 13), {119, 39}, Q(103, 31), {85, 36}, {92, 43}, {69, 46}});
            Fade(87, 21, 117, 45, -.032f, 0);
        }
    }

    void Equipment(bool ready)
    {
        Path({{44, 42}, {45, 22}, {48, 21}, {49, 19}, {70, 25}, {71, 24}, {79, 27}, Q(84, 27), {85, 16}, Q(89, 17), {91, 25},
            {95, 25}, {100, 20}, Q(103, 20), {100, 27}, {105, 29}, {104, 36}, {102, 36}, {103, 47}, Q(91, 48), {84, 57},
            {76, 58}, {75, 63}, {73, 63}, {72, 50}});
        Path({{76, 55}, Q(79, 51), {84, 54}, {83, 55}, {76, 56}}, Panel);
        Path({{69, 69}, Q(79, 68), {84, 61}, Q(94, 51), {106, 52}, {104, 117}, Q(96, 121), {85, 118}, Q(84, 96), {76, 89},
                 Q(69, 83), {69, 69}},
            IM_COL32(179, 179, 179, 255));
        if (ready) {
            Path({{17, 80}, {39, 56}, {60, 80}, {49, 80}, {49, 102}, {29, 102}, {29, 80}});
            Fade(29, 80, 49, 102, 0, -.046f);
        } else {
            Path({{18, 85}, {29, 85}, {29, 62}, {52, 62}, {52, 85}, {63, 85}, {41, 109}});
            Fade(29, 62, 52, 85, 0, .043f);
        }
    }

    void Sneak()
    {
        Path({{90, 42}, {90, 33}, Q(89, 24), {99, 22}, Q(109, 23), {108, 34}, {106, 35}, {107, 38}, {105, 39}, {104, 44},
            Q(98, 41), {94, 46}, Q(94, 39), {90, 42}});
        Path({{35, 63}, Q(56, 29), {80, 33}, Q(95, 31), {90, 48}, {86, 51}, {86, 46}, {67, 60}, {74, 76}, {63, 81}, {55, 59},
                 Q(54, 56), {69, 41}, Q(49, 54), {54, 61}, {60, 74}, Q(45, 76), {35, 63}},
            Grey);
        Path({{35, 67}, Q(47, 77), {61, 76}, {63, 83}, {68, 81}, {67, 96}, {72, 98}, Q(61, 105), {46, 112}, Q(36, 111),
                 {35, 105}, {52, 94}, {40, 81}, Q(34, 75), {35, 67}},
            Grey);
        Path({{32, 108}, {34, 106}, Q(37, 115), {48, 113}, {55, 118}, Q(41, 127), {32, 108}}, Grey);
        Path({{72, 64}, {84, 54}, {88, 46}, {90, 49}, {85, 55}, {74, 64}}, Red);
        Path({{69, 61}, {86, 46}, {84, 52}, {72, 62}}, Grey);
        Path({{84, 57}, Q(92, 52), {100, 60}, {95, 60}, {98, 63}});
        Path({{72, 65}, {88, 73}, Q(94, 76), {81, 89}, {75, 80}, {77, 78}}, Grey);
        Path(
            {{67, 82}, {73, 79}, Q(82, 88), {81, 94}, {76, 88}, {77, 96}, {74, 89}, {73, 97}, {71, 90}, {70, 96}, {68, 88}});
        Path({{72, 100}, {77, 96}, {81, 96}, {86, 98}, Q(87, 101), {72, 100}}, Grey);
    }

    void Emblem()
    {
        Path({{24, 59}, Q(40, 49), {64, 48}, Q(21, 59), {64.5f, 73}, {65, 105}, Q(54, 85), {41, 88}, Q(20, 93), {58, 106},
            Q(9, 97), {17, 76}, Q(26, 86), {46, 82}, Q(66, 77), {24, 59}});
        Path({{68, 41}, Q(95, 41), {109, 51}, Q(81, 63), {81, 70}, Q(81, 76), {103, 78}, Q(121, 79), {125, 68}, Q(135, 87),
            {75, 98}, Q(116, 84), {88, 80.5f}, Q(76, 81), {68, 96}, {69, 72}, Q(110, 49), {68, 41}});
        Path({{70, 19}, Q(64, 35), {68, 42}, Q(72, 52), {71, 61}, {65, 63}, Q(69, 53), {64, 43}, Q(60, 35), {70, 19}});
    }

    void Clothes()
    {
        Path({{19, 39}, {33, 25}, {35, 46}, {41, 68}, {48, 86}, {30, 68}, {19, 51}, {25, 45}}, Grey);
        Path({{33, 25}, {45, 21}, {34, 38}});
        Path({{34, 40}, {44, 26}, {46, 33}, Q(39, 53), {41, 69}});
        Path({{52, 21}, {64, 25}, {63, 37}});
        Path({{53, 27}, {63, 40}, {56, 70}, Q(58, 50), {51, 33}});
        Path({{64, 25}, {78, 39}, {72, 45}, {78, 51}, Q(67, 72), {48, 86}, {56, 67}, {62, 42}}, Grey);
        Path({{76, 25}, {96, 15}, {93, 24}, Q(112, 29), {116, 46}, {105, 51}, Q(99, 36), {91, 35}, {89, 43}});
        Fade(91, 24, 116, 51, -.017f, -.027f);
        Path({{18, 86}, Q(30, 101), {43, 104}, {45, 95}, {61, 113}, {42, 123}, {43, 115}, Q(24, 111), {18, 86}});
        Fade(18, 86, 43, 117, .024f, .024f);
        Path({{69, 120}, Q(74, 116), {75, 94}, Q(76, 69), {97, 69}, Q(122, 66), {123, 91}, {127, 124}});
        Path({{77, 104}, Q(79, 118), {89, 120}, Q(77, 120), {77, 104}}, Panel);
        Path({{90, 91}, {90, 86}, Q(90, 81), {98, 81}, Q(108, 80), {108, 87}, {108, 95}, {101, 100}, {101, 103}, {94, 103},
                 {94, 97}, {100, 92}, {100, 87}, Q(97, 83), {97, 88}, {97, 91}},
            Panel);
        Box(95, 105, 102, 112, Panel);
        Path({{85, 63}, Q(88, 55), {96, 58}, Q(114, 54), {109, 63}, {100, 66}, {105, 70}, {97, 67}, {88, 71}, {94, 66}});
        Path(
            {{87, 62}, {91, 59}, Q(96, 62), {104, 59}, {109, 62}, {100, 64}, {98, 62}, {98, 66}, {94, 62}, {93, 64}}, Panel);
        Path({{96, 67}, {96, 72}, {87, 74}, {94, 70}, {98, 68}, {101, 74}, {98, 72}}, Panel);
    }

    void Fist()
    {
        Path({{22, 61}, Q(21, 44), {39, 44}, Q(46, 34), {58, 38}, Q(68, 26), {85, 32}, {97, 34}, Q(109, 32), {109, 47},
            Q(111, 72), {107, 91}, Q(102, 96), {88, 93}, {84, 58}, {83, 94}, Q(75, 101), {65, 96}, {61, 63}, {61, 96},
            Q(57, 101), {46, 97}, {41, 70}, {41, 96}, Q(35, 100), {29, 97}, Q(22, 81), {22, 61}});
        Path({{74, 100}, {84, 97}, Q(109, 101), {109, 93}, {112, 79}, Q(115, 106), {106, 109}, Q(94, 112), {78, 108},
            Q(74, 106), {74, 100}});
    }

    void Cartridge()
    {
        Path({{22, 93}, {26, 89}, {52, 115}, {48, 119}});
        Path({{31, 88}, {70, 51}, {76, 51}, {90, 65}, {89, 72}, {51, 110}});
        Path({{77, 49}, Q(96, 32), {108, 31}, Q(112, 38), {92, 64}});
    }

    void ReloadIcon()
    {
        Disc(70, 70, 53.5f);
        Disc(70, 70, 44.5f, Panel);
        // The circular arrow fades out clockwise, ending below the arrowhead.
        for (int y = 0; y < side; ++y)
            for (int x = Edge(35); x < side; ++x) {
                ImU32 &p = pixels[y * side + x];
                if (p != White)
                    continue;
                const float a = SDL_atan2f(x + .5f - 70 * AA, 70 * AA - y - .5f);
                if (a > -.70f) {
                    const float t = a < 1.5f ? .035f + .39f * a : .62f + .24f * (a - 1.5f);
                    p = Gradient(SDL_clamp(t, 0.f, 1.f));
                }
            }
        Path({{24, 30}, {45, 29}, {43, 51}});
        for (int i = -1; i <= 1; ++i) {
            const float x = 69.5f + i * 18;
            const float w = i ? 5.4f : 8.6f;
            const float y = i ? 64 : 60.5f;
            const float end = i ? 92.5f : 97;
            const ImU32 ink = i ? Grey : White;
            Path({{x - w + 1 - i * 2, y - 2.5f}, Q(x - w + 1 - i * 2, y - 17), {x - i * 2, y - 16 - w * .8f},
                     Q(x + w - 1 - i * 2, y - 17), {x + w - 1 - i * 2, y - 2.5f}},
                ink);
            Path({{x - w, y + 3}, {x - w + 2, y}, {x + w - 2, y}, {x + w, y + 3}, {x + w, end}, {x - w, end}}, ink);
            Box(x - w - 2 + i, end + 2, x + w + 2 + i, end + 5, ink);
        }
    }

    void ThrowPose()
    {
        Path({{17, 66}, Q(11, 27), {41, 26}, Q(73, 27), {73, 40}, {54, 43}, {55, 52}, {33, 57}, Q(22, 52), {21, 70},
                 {71, 60}, {76, 63}, {77, 76}, {73, 78}, {69, 94}, Q(55, 96), {42, 87}, Q(31, 79), {21, 78}},
            Grey);
        Path({{24, 67}, Q(25, 57), {34, 59}, {58, 54}, {57, 45}, {75, 43}, {65, 55}, {68, 58}});
        Path({{69, 53}, {76, 43}, Q(106, 37), {120, 42}, {105, 47}, {101, 42}, {91, 41}, {79, 44}, {74, 51}});
        Path(
            {{68, 55}, {76, 45}, {80, 44}, {80, 50}, {75, 50}, {80, 56}, {82, 44}, {87, 43}, {88, 55}, {89, 43}, {95, 42},
                {95, 54}, {97, 42}, {101, 43}, {104, 52}, Q(119, 54), {125, 67}, Q(121, 75), {110, 75}, {105, 70}, {81, 65}},
            Grey);
        Path({{107, 73}, Q(121, 83), {132, 59}, {141, 69}, {140, 136}, {116, 128}}, Grey);
        Path({{106, 72}, Q(119, 84), {132, 63}, {136, 70}, Q(128, 81), {110, 85}});
        Disc(128, 73, 2, Red);
        Path({{17, 79}, Q(31, 80), {51, 94}, {46, 96}, {16, 83}});
        Path({{4, 89}, {18, 80}, Q(35, 87), {51, 96}, Q(79, 106), {112, 133}, {21, 138}}, Grey);
    }

    void Toss(bool coin)
    {

        if (coin) {
            Path({{3, 78}, {22, 74}, {33, 119}, {12, 120}}, Grey);
            Path({{23, 75}, {33, 72}, Q(28, 92), {42, 116}, {32, 119}, Q(17, 100), {23, 75}});
            Disc(34, 116, 2.4f, Red);
            Path({{36, 71}, {48, 56}, {71, 44}, Q(83, 33), {82, 44}, Q(80, 53), {67, 59}, {62, 66}, {86, 67}, Q(83, 68),
                     {84, 76}, {66, 76}, Q(59, 76), {63, 86}, Q(58, 91), {64, 96}, Q(58, 105), {75, 111}, Q(51, 114),
                     {41, 110}, Q(31, 90), {36, 71}},
                Grey);
            Path({{88, 68}, Q(100, 67), {98, 75}, Q(94, 81), {87, 77}, Q(86, 71), {88, 68}}, Grey);
            Path({{66, 79}, {89, 80}, Q(94, 84), {89, 88}, {66, 86}, Q(62, 83), {66, 79}}, Grey);
            Path({{66, 89}, {87, 91}, Q(91, 97), {86, 100}, {66, 95}, Q(62, 91), {66, 89}}, Grey);
            Path({{67, 98}, {82, 102}, Q(85, 109), {80, 110}, {67, 105}, Q(63, 101), {67, 98}}, Grey);
            Path({{91, 33}, Q(103, 28), {116, 40}, Q(117, 51), {100, 44}, Q(88, 40), {91, 33}});
            Path({{88, 37}, Q(94, 48), {115, 48}, Q(109, 54), {95, 47}, Q(87, 43), {88, 37}});
        } else {
            Path({{2, 88}, {16, 86}, {23, 119}, {12, 113}}, Grey);
            Path({{15, 86}, {23, 85}, Q(26, 105), {35, 117}, {26, 121}, Q(15, 102), {15, 86}});
            Disc(27, 114, 2, Red);
            Path({{26, 85}, {41, 75}, Q(54, 51), {52, 70}, Q(49, 77), {42, 78}, Q(62, 71), {80, 64}, Q(98, 60), {59, 82},
                     Q(74, 78), {94, 81}, Q(103, 87), {94, 87}, {78, 87}, {66, 91}, {86, 96}, Q(95, 104), {83, 102},
                     {62, 99}, Q(56, 102), {68, 110}, Q(75, 121), {52, 107}, {33, 110}, Q(27, 100), {26, 85}},
                Grey);
            Path({{23, 53}, Q(28, 33), {51, 29}, {50, 19}, {69, 32}, {52, 50}, {51, 41}, Q(39, 42), {31, 55}});
            Fade(23, 22, 47, 56, .027f, -.025f);
            Path({{72, 15}, Q(78, 11), {82, 17}, {83, 23}, {94, 43}, {101, 40}, Q(120, 76), {121, 102}, {92, 53}});
        }
    }

    void Syringe()
    {
        Path({{39, 19}, {54, 34}, {56, 33}, {81, 61}, Q(92, 70), {99, 59}, {97, 63}, {91, 70}, {88, 73}, {84, 79}, {83, 74},
            {50, 39}, {50, 35}});
        Path({{58, 38}, {70, 52}, {66, 55}, {55, 42}}, Red);
        Path({{79, 56}, Q(100, 49), {94, 61}, Q(87, 67), {79, 56}}, Grey);
        Path({{84, 79}, {91, 84}, Q(84, 96), {89, 101}, {95, 101}, Q(97, 85), {102, 86}, {108, 85}, Q(106, 92), {106, 107},
                 {108, 126}, {78, 139}, Q(77, 130), {62, 119}, {48, 99}, Q(69, 111), {69, 94}, Q(80, 98), {79, 87},
                 Q(86, 87), {86, 76}},
            Grey);
        Path({{61, 70}, Q(59, 62), {66, 61}, {82, 78}, Q(84, 86), {76, 84}}, Grey);
        Path({{53, 82}, Q(49, 75), {57, 73}, {75, 87}, Q(80, 94), {70, 93}}, Grey);
        Path({{48, 95}, Q(43, 89), {48, 86}, {66, 94}, Q(69, 104), {57, 99}}, Grey);
        Path({{88, 73}, {96, 83}, {103, 83}, Q(110, 79), {110, 84}, Q(96, 83), {93, 99}, {90, 99}, Q(89, 92), {94, 85},
            {87, 77}});
    }

    void Wire()
    {
        Path({{19, 43}, Q(27, 25), {58, 27}, Q(82, 27), {81, 59}, {38, 100}, Q(30, 101), {29, 92}, {28, 90}, {38, 88},
            {27, 88}, {26, 81}, {20, 81}, {25, 66}, {21, 63}, {22, 45}});
        Path({{31, 122}, {85, 85}, Q(94, 111), {95, 140}, {38, 133}}, Grey);
        Path({{48, 98}, {80, 69}, {82, 81}, {53, 101}});
        Path({{89, 55}, Q(89, 49), {95, 43}, Q(93, 36), {102, 35}, Q(100, 27), {111, 33}}, Grey);
        Path({{95, 62}, {116, 40}, {120, 60}, Q(112, 71), {105, 74}}, Grey);
        Path({{45, 95}, {113, 34}, {115, 36}, {47, 98}});
        Path({{99, 80}, Q(116, 76), {122, 59}, {137, 70}, {121, 124}}, Grey);
        Path({{100, 79}, Q(114, 76), {122, 59}, {126, 63}, Q(115, 82), {102, 85}});
        Path({{120, 59}, Q(125, 56), {125, 66}, {123, 63}}, Panel);
        Disc(105, 83, 2, Red);
    }

    void Remote()
    {
        Path({{0, 64}, {22, 57}, Q(19, 81), {33, 114}, {29, 133}, {3, 104}}, Grey);
        Path({{32, 113}, {46, 111}, {41, 129}, {36, 123}}, Grey);
        Path({{22, 60}, {32, 56}, Q(25, 71), {36, 92}, Q(18, 107), {45, 116}, {34, 123}, Q(20, 102), {22, 60}});
        Path({{32, 66}, {50, 46}, Q(65, 39), {90, 29}, {112, 36}, Q(120, 39), {105, 43}, {90, 43}, Q(65, 52), {37, 90}},
            Grey);
        Path({{33, 106}, Q(58, 61), {85, 51}, {92, 61}, Q(80, 59), {81, 69}, Q(72, 67), {70, 77}, Q(65, 82), {69, 90},
            Q(64, 99), {76, 101}, {43, 111}, Q(38, 114), {33, 106}});
        Path({{45, 116}, {72, 104}, {83, 106}, {62, 108}}, Grey);
        Path({{87, 51}, {94, 48}, {102, 57}, {95, 60}}, Red);
        Path({{95, 48}, {100, 47}, {107, 54}, {103, 56}}, Red);
        Path({{98, 60}, {111, 53}, Q(118, 62), {106, 61}});
        Path({{85, 63}, {116, 64}, Q(124, 68), {116, 76}, {84, 69}}, Grey);
        Path({{76, 71}, {112, 78}, Q(117, 81), {111, 87}, {73, 78}}, Grey);
        Path({{72, 80}, {105, 89}, Q(108, 96), {101, 97}, {70, 87}}, Grey);
        Path({{72, 90}, {95, 98}, Q(96, 106), {88, 105}, {70, 98}}, Grey);
    }
    void Reticle()
    {
        Disc(70, 70, 55);
        Disc(70, 70, 51, Panel);
        Box(16, 67, 53, 73);
        Box(87, 66, 124, 72);
        Box(67, 16, 72, 53);
        Box(67, 87, 72, 123);
        Box(52, 69, 88, 70);
        Box(69, 53, 70, 88);
        Disc(69.5f, 69.5f, 4.6f, Red);
    }

    void Binoculars()
    {
        Box(46, 27, 63, 39);
        Box(78, 27, 94, 39);
        Path({{36, 44}, {63, 44}, {63, 58}, {37, 86}, {31, 84}});
        Path({{68, 45}, {74, 45}, {68, 53}});
        Path({{78, 80}, {107, 51}, {110, 83}, Q(94, 90), {78, 86}});
        Path({{83, 92}, Q(96, 94), {107, 90}, {111, 107}, Q(97, 119), {79, 109}});
        Path({{43, 114}, {60, 97}, {63, 109}, Q(55, 115), {43, 114}});
        Path({{15, 115}, {114, 16}, {124, 25}, {25, 124}});
    }

    void Magnification(bool two)
    {
        Path({{70, 32}, {87, 32}, {93, 64}, {99, 32}, {116, 32}, {108, 68}, {117, 108}, {100, 108}, {93, 74}, {87, 108},
            {69, 108}, {79, 68}});
        if (two) {
            Path({{24, 60}, {24, 48}, Q(24, 30), {44, 31}, Q(64, 30), {64, 45}, {64, 65}, Q(64, 73), {49, 79}, Q(39, 83),
                {39, 95}, {64, 95}, {64, 108}, {23, 108}, {23, 89}, Q(23, 78), {37, 72}, Q(48, 68), {48, 61}, {48, 47},
                Q(44, 40), {40, 47}, {40, 60}});
        } else {
            Path({{25, 32}, {62, 32}, {62, 45}, {41, 45}, {41, 59}, Q(43, 54), {52, 54}, Q(65, 54), {65, 69}, {65, 93},
                Q(65, 110), {45, 109}, Q(24, 110), {24, 97}, {24, 85}, {40, 85}, {40, 95}, Q(44, 100), {48, 95}, {48, 69},
                Q(44, 63), {39, 69}, {39, 73}, {25, 73}});
        }
    }

    void Folder()
    {
        Path({{81, 30}, {123, 39}, {126, 54}, {231, 79}, {204, 218}, Q(202, 227), {194, 231}, {218, 78}, {75, 43}}, Grey);
        Path({{62, 42}, {215, 80}, {194, 222}, {207, 83}, {63, 45}});
        Path({{51, 46}, {203, 84}, {193, 217}, {199, 88}, {180, 83}, {180, 80}, {51, 48}});
        Path({{42, 49}, {76, 57}, {72, 64}, {43, 56}});
        Path({{181, 85}, {196, 89}, {193, 216}});
        Path({{26, 53}, {73, 66}, {80, 55}, {178, 80}, {191, 231}, {53, 156}}, Grey);
        Path(
            {{94, 81}, Q(91, 97), {99, 108}, Q(104, 118), {104, 128}, {99, 128}, Q(98, 116), {94, 106}, Q(88, 97), {94, 81}},
            Panel);
        Path({{62, 108}, Q(75, 104), {96, 112}, Q(62, 107), {101, 137}, {107, 167}, Q(97, 146), {82, 142}, Q(69, 137),
                 {102, 164}, Q(60, 136), {61, 121}, Q(73, 132), {88, 137}, Q(99, 139), {62, 108}},
            Panel);
        Path({{98, 104}, Q(128, 115), {145, 134}, Q(88, 132), {143, 161}, Q(164, 171), {168, 161}, Q(185, 188), {115, 165},
                 Q(157, 171), {122, 154}, Q(114, 151), {109, 161}, {104, 138}, Q(144, 132), {98, 104}},
            Panel);
    }

    void Location()
    {
        Disc(128, 72, 41);
        Path({{88, 82}, Q(90, 95), {128, 150}, Q(164, 98), {168, 82}});
        Disc(128, 72, 26, Panel);
        Path({{28, 155}, {96, 122}, {101, 128}, {74, 141}, {99, 158}, {115, 150}, {118, 154}, {103, 162}, {127, 179},
            {153, 166}, {138, 155}, {141, 151}, {158, 163}, {183, 150}, {159, 133}, {149, 139}, {159, 124}, {227, 172},
            {124, 227}});
        Path({{43, 156}, {69, 143}, {94, 161}, {67, 175}}, Panel);
        Path({{72, 178}, {98, 164}, {122, 182}, {95, 196}}, Panel);
        Path({{99, 199}, {127, 185}, {152, 203}, {124, 218}}, Panel);
        Path({{131, 182}, {158, 169}, {183, 187}, {157, 201}}, Panel);
        Path({{162, 166}, {187, 153}, {212, 171}, {188, 184}}, Panel);
    }

    void Paint(Icon icon)
    {
        if (icon == StickThumb) {
            Disc(128, 128, 88);
            return;
        }
        if (icon == StickBase) {
            Disc(128, 128, 128, IM_COL32(0, 0, 0, 38));
            const ImU32 mark = IM_COL32(224, 224, 224, 190);
            Path({{109, 26}, {124, 9}, {132, 9}, {146, 26}, {138, 26}, {128, 14}, {118, 26}}, mark);
            Path({{109, 230}, {118, 230}, {128, 242}, {138, 230}, {146, 230}, {132, 247}, {124, 247}}, mark);
            Path({{26, 109}, {26, 118}, {14, 128}, {26, 138}, {26, 146}, {9, 132}, {9, 124}}, mark);
            Path({{230, 109}, {247, 124}, {247, 132}, {230, 146}, {230, 138}, {242, 128}, {230, 118}}, mark);
            return;
        }
        if (icon >= Pause) {
            Box(1, 1, 255, 256, White, 20);
            Box(12, 11, 244, 244, Panel, 10);
        }
        switch (icon) {
        case Pickup:
        case Drop: Hand(icon == Pickup); break;
        case Place:
        case Retrieve: Case(icon == Retrieve); break;
        case Holster:
        case Ready: Equipment(icon == Ready); break;
        case Crouch: Sneak(); break;
        case Instinct: Emblem(); break;
        case Disguise: Clothes(); break;
        case Punch: Fist(); break;
        case Fire: Cartridge(); break;
        case Reload: ReloadIcon(); break;
        case ThrowStart: ThrowPose(); break;
        case ThrowAttack:
        case Coin: Toss(icon == Coin); break;
        case Inject: Syringe(); break;
        case Strangle: Wire(); break;
        case Detonate: Remote(); break;
        case Scope: Reticle(); break;
        case CloseBinoculars: Binoculars(); break;
        case TwoX:
        case FiveX: Magnification(icon == TwoX); break;
        case ZoomIn:
        case ZoomOut:
            Box(27, 58, 113, 82);
            if (icon == ZoomIn)
                Box(58, 27, 82, 113);
            break;
        case Pause:
            Box(61, 47, 107, 207, White, 5);
            Box(149, 47, 195, 207, White, 5);
            break;
        case Journal: Folder(); break;
        case Map: Location(); break;
        default: break;
        }
        // Large gestures meet the inside of the rim. Trim their sleeves.
        if (icon < Pause) {
            for (int y = 0; y < side; ++y) {
                const float dy = (y + .5f) / AA - 70;
                const float outer = SDL_sqrtf(70 * 70 - dy * dy);
                const float inner = SDL_sqrtf(SDL_max(0.f, 65 * 65 - dy * dy));
                Span(y, 0, 70 - outer, IM_COL32(255, 255, 255, 0));
                Span(y, 70 - outer, 70 - inner, White);
                Span(y, 70 + inner, 70 + outer, White);
                Span(y, 70 + outer, 140, IM_COL32(255, 255, 255, 0));
            }
        }
    }
};

// The launcher and gameplay use separate ImGui contexts. Keep rectangle IDs
// with the window using them, and resolve UVs again after every atlas repack.
static bool Draw(ImDrawList *draw, Icon icon, ImVec2 center, float radius, ImU32 tint)
{
    if (icon == Count)
        return false;
    ImFontAtlas *atlas = ImGui::GetIO().Fonts;
    ImGuiStorage *storage = ImGui::GetStateStorage();
    const ImGuiID key = ImGui::GetID("##TouchIcons") + int(icon);
    ImFontAtlasRectId id = storage->GetInt(key, ImFontAtlasRectId_Invalid);
    ImFontAtlasRect rect;
    const int size = icon >= Pause ? 256 : 140;
    if (id == ImFontAtlasRectId_Invalid || !atlas->GetCustomRect(id, &rect)) {
        if (atlas->TexDesiredFormat != ImTextureFormat_RGBA32)
            return false;
        id = atlas->AddCustomRect(size + 2, size + 2, &rect);
        if (id == ImFontAtlasRectId_Invalid)
            return false;
        atlas->TexPixelsUseColors = true;
        Canvas canvas(size);
        canvas.Paint(icon);
        canvas.Write(static_cast<ImU32 *>(atlas->TexData->GetPixelsAt(rect.x + 1, rect.y + 1)), atlas->TexData->Width);
        storage->SetInt(key, id);
    }
    const ImVec2 pad = atlas->TexUvScale;
    draw->AddImage(atlas->TexRef, ImVec2(center.x - radius, center.y - radius), ImVec2(center.x + radius, center.y + radius),
        ImVec2(rect.uv0.x + pad.x, rect.uv0.y + pad.y), ImVec2(rect.uv1.x - pad.x, rect.uv1.y - pad.y), tint);
    return true;
}

// Edit mode darkens the gesture under a four-way move handle. Keep the
// palette undimmed, since those buttons add a control instead of moving it.
static bool DrawEditor(ImDrawList *draw, const STouchButtonRectSDL &button, const STouchContextSDL &context)
{
    const Icon icon = Button(button.eId, context, false);
    const bool circle = button.eId != TOUCH_BTN_MAP && button.bCircle;
    const ImVec2 c =
        button.bCircle ? ImVec2(button.fX, button.fY) : ImVec2(button.fX + button.fW * .5f, button.fY + button.fH * .5f);
    const float r = button.bCircle ? button.fW : button.fH * .5f;
    const float alpha = SDL_clamp(button.fAlpha, 0.f, 1.f);
    const ImU32 ink = IM_COL32(255, 255, 255, int(alpha * 255));
    if (!Draw(draw, icon, c, r * (circle ? .94f : .86f), ink))
        return false;
    const ImU32 shade = IM_COL32(0, 0, 0, int(alpha * 179));
    if (circle) {
        draw->AddCircleFilled(c, r * .87f, shade, 48);
    } else {
        const float h = r * .79f;
        draw->AddRectFilled(ImVec2(c.x - h, c.y - h), ImVec2(c.x + h, c.y + h), shade, r * .07f);
    }
    for (int i = 0; i < 4; ++i) {
        const float dx = i == 0 ? 1 : i == 2 ? -1 : 0;
        const float dy = i == 1 ? 1 : i == 3 ? -1 : 0;
        auto point = [=](float x, float y) { return ImVec2(c.x + r * (x * dx - y * dy), c.y + r * (x * dy + y * dx)); };
        draw->AddLine(c, point(.36f, 0), ink, r * .14f);
        draw->AddTriangleFilled(point(.58f, 0), point(.34f, .25f), point(.34f, -.25f), ink);
    }
    return true;
}

} // namespace TouchIcons
