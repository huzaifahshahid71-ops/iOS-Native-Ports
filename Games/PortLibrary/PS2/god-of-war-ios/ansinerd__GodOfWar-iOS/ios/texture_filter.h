#pragma once

enum class IosTextureFilter : int
{
    GameDefault,
    Nearest,
    Bilinear,
    BilinearExceptSprites,
};

constexpr bool iosTextureUsesBilinear(IosTextureFilter mode, bool guestLinear, bool sprite)
{
    switch (mode)
    {
    case IosTextureFilter::Nearest: return false;
    case IosTextureFilter::Bilinear: return true;
    case IosTextureFilter::BilinearExceptSprites: return !sprite || guestLinear;
    case IosTextureFilter::GameDefault: return guestLinear;
    }
    return guestLinear;
}

extern "C" IosTextureFilter ps2_ios_texture_filter();
