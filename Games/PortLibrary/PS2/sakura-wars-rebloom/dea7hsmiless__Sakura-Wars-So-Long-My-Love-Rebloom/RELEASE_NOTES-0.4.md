# Rebloom 0.4 - release notes

Fourth release. Clean subtitles arrive on every platform, and the texture-pack stutter that could
freeze the picture for seconds at a time is gone.

## Clean subtitles on all four platforms

Movies now draw their subtitles with a clean vector-rasterised font (Arimo, SIL OFL) and a small
black outline with a white fill by default. There is no off switch for the clean movie look; you
choose the outline thickness and both colours instead.

In-game dialogue keeps its original appearance unless you select **Custom**. Custom lets you set a
separate dialogue text colour, outline colour and outline thickness. Changing the dialogue rows
never restyles movie text.

Settings live in **Settings > Subtitles** on Windows, Linux, Android and iOS:

| Row | Values |
| --- | --- |
| Movie outline | Thin / Small / Strong |
| Movie text color | White / Warm white / Yellow / Cyan |
| Movie outline color | Black / Dark blue / Burgundy |
| Dialogue appearance | Original (default) / Custom |
| Dialogue text color | Black / White / Warm white / Yellow / Cyan |
| Dialogue outline color | Warm white / Black / Dark blue / Burgundy |
| Dialogue outline | Thin / Small / Strong |

Changes apply at the next game start.

## The freeze fix

The pack lookup could read 4 MiB back from video memory on roughly half of all gameplay frames,
worst case several hundred milliseconds each, which read as a freeze. The lookup now rejects a
texture request outright when the installed pack declares no entry of that exact shape, so the
expensive readback cannot run for a shape the pack could never answer.

Measured on a full 15,310-frame boot: slow readbacks fell from 147 to 3. Rendering is
byte-identical to the previous build across every frame we compared.

## Packaging

All four platforms are rebuilt from the same source revision so the runtime, shader blobs and
subtitle atlas match:

| Platform | Package |
| --- | --- |
| Windows x86_64 | `Rebloom-0.4-Windows-x86_64.zip` |
| Linux x86_64 | `Rebloom-0.4-Linux-x86_64.tar.gz` and `Rebloom-0.4-x86_64.AppImage` |
| Android arm64 | `Rebloom-0.4-android-arm64.apk` |
| iOS arm64 (unsigned) | `Rebloom-0.4-ios-unsigned.ipa` |

The subtitle atlas is the same file in every package (sha256 `49ead4fb...`).

No game data ships with Rebloom: no disc image, no texture pack, no memory card. You supply your
own disc.

## Known limits

- Movie/dialogue role detection is confirmed for the opening movie and the tested dialogue
  scenes, not for every scene in the game.
- The iOS package is unsigned; it must be signed before installation.

## Confirmed on device

- Windows: two full play sessions on the reporter's machine, no freeze; worst frame 92 ms.
- iOS: installs and opens normally; the launch-time force-close is fixed.
