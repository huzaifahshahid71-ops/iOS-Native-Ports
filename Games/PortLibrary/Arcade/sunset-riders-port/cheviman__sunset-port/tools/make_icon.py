"""
Name:        make_icon.py
Description: makes the port's icons from Sebas's pictures (local/, kept out of the repository): the computers',
             the Switch's, Android's and iOS's, and Android TV's banner. tmnt-port's tools/make_icon.py
Version:     0.1.0
Created:     10-12-2026
Modified:    10-12-2026
Author:      Sebastian Toyos

Usage: python tools/make_icon.py [--pictures FOLDER]
       python tools/make_icon.py --ico PICTURE ICO

From FOLDER (local/ by default): icon_cormano_rifle.jpg, the square drawing of Cormano behind the barrels, and
banner_riders.jpg, the title with the four riders.
- ports/sdl/icon: ssriders.png (1024 x 1024, Linux's), ssriders.ico (16 to 256, Windows' executables) and
  ssriders.icns (the macOS .apps);
- ports/android/res: the launcher's icon, ic_launcher_art.png (288 x 288, the picture in the adaptive icon's 72 dp
  that the launcher shows) and ic_launcher.png (192 x 192, the icon before Android 8), and Android TV's banner,
  drawable-xhdpi/banner.png (320 x 180);
- ports/switch/icon.jpg (256 x 256, the HOME menu's);
- ports/ios/Assets.xcassets/AppIcon.appiconset/icon_1024.png (iOS's).
Where a platform takes no see-through (iOS, the Switch, Android's adaptive art) the picture is over its frame's
colour.

--ico makes the Windows executable's icon of one picture instead (CMakeLists.txt, with local/icon_cormano.png or
SSRIDERS_PC_ICON): square, the picture whole in the middle of it, see-through around. Where this Python has no Pillow
(CMake finds one of its own) a .png goes into the .ico as it is.
"""
import argparse
import struct
import sys
from pathlib import Path

try:
    from PIL import Image, ImageOps
except ImportError:
    Image = None

ROOT = Path(__file__).resolve().parent.parent
ICON = "icon_cormano_rifle.jpg"
BANNER_PICTURE = "banner_riders.jpg"
BANNER_SIZE = (320, 180)                 # Android TV's banner, in xhdpi's pixels
BACKGROUND = (90, 31, 42)                # the frame's colour, where there is no see-through
OUT = ROOT / "ports" / "sdl" / "icon"
ANDROID = ROOT / "ports" / "android" / "res" / "mipmap-xxxhdpi"
BANNER = ROOT / "ports" / "android" / "res" / "drawable-xhdpi" / "banner.png"
SWITCH = ROOT / "ports" / "switch" / "icon.jpg"
IOS = ROOT / "ports" / "ios" / "Assets.xcassets" / "AppIcon.appiconset" / "icon_1024.png"
NAME = "ssriders"
SIZE = 1024
ICO_SIZES = [16, 24, 32, 48, 64, 128, 256]
PNG_START = bytes([0x89]) + b"PNG"


def square(image):
    """'image' (RGBA) in the middle of a square with nothing around it."""
    side = max(image.size)
    out = Image.new("RGBA", (side, side), (0, 0, 0, 0))
    out.paste(image, ((side - image.width) // 2, (side - image.height) // 2))
    return out


def portrait(folder):
    """The portrait without the picture's see-through margins, square (RGBA)."""
    image = Image.open(folder / ICON).convert("RGBA")
    return square(image.crop(image.getchannel("A").getbbox()))


def opaque(image, side):
    """'image' (RGBA, square) 'side' pixels square over the frame's colour (RGB)."""
    out = Image.new("RGBA", (side, side), BACKGROUND + (255,))
    out.alpha_composite(image.resize((side, side), Image.LANCZOS))
    return out.convert("RGB")


def make_all(folder):
    for name in (ICON, BANNER_PICTURE):
        if not (folder / name).is_file():
            sys.exit(f"{folder / name}: not there (--pictures FOLDER says where the pictures are)")
    for out in (OUT, ANDROID, BANNER.parent, SWITCH.parent, IOS.parent):
        out.mkdir(parents=True, exist_ok=True)

    picture = portrait(folder)
    large = picture.resize((SIZE, SIZE), Image.LANCZOS)
    large.save(OUT / f"{NAME}.png")
    large.save(OUT / f"{NAME}.ico", sizes=[(side, side) for side in ICO_SIZES])
    large.save(OUT / f"{NAME}.icns")
    opaque(picture, 288).save(ANDROID / "ic_launcher_art.png")
    picture.resize((192, 192), Image.LANCZOS).save(ANDROID / "ic_launcher.png")
    opaque(picture, 256).save(SWITCH, quality=95)
    opaque(picture, SIZE).save(IOS)    # (the system rounds its corners)
    banner = Image.open(folder / BANNER_PICTURE).convert("RGB")
    ImageOps.fit(banner, BANNER_SIZE, Image.LANCZOS).save(BANNER, optimize=True)    # (16:9, cut at the middle)
    for out in (OUT / f"{NAME}.png", OUT / f"{NAME}.ico", OUT / f"{NAME}.icns", ANDROID / "ic_launcher_art.png",
                ANDROID / "ic_launcher.png", BANNER, SWITCH, IOS):
        print(f"written: {out.relative_to(ROOT).as_posix()}")


def picture_ico(picture, ico):
    """The .ico of 'picture', made square with nothing around it where it is not."""
    side = ICO_SIZES[-1]
    image = square(Image.open(picture).convert("RGBA")).resize((side, side), Image.LANCZOS)
    Path(ico).parent.mkdir(parents=True, exist_ok=True)
    image.save(ico, sizes=[(size, size) for size in ICO_SIZES])


def png_ico(picture, ico):
    """The .ico of one picture, the .png as it is (Windows Vista on): square, 256 x 256 at most; Windows scales it for
    the smaller sizes."""
    data = Path(picture).read_bytes()
    if data[:4] != PNG_START:
        sys.exit(f"{picture}: not a .png (without Pillow only a .png can be made an icon)")
    width, height = struct.unpack(">II", data[16:24])
    if width != height or width > 256:
        sys.exit(f"{picture}: {width} x {height} (without Pillow it has to be square, 256 x 256 at most)")
    # (ICONDIR: one image; ICONDIRENTRY: 256 is written 0, 32 bits a pixel, the .png after these 22 bytes)
    entry = struct.pack("<BBBBHHII", width % 256, height % 256, 0, 0, 1, 32, len(data), 22)
    Path(ico).parent.mkdir(parents=True, exist_ok=True)
    Path(ico).write_bytes(struct.pack("<HHH", 0, 1, 1) + entry + data)


def main():
    parser = argparse.ArgumentParser(description="The port's icons from Sebas's pictures")
    parser.add_argument("--pictures", type=Path, default=ROOT / "local", help="the folder with the pictures")
    parser.add_argument("--ico", nargs=2, metavar=("PICTURE", "ICO"), help="only an .ico of one picture")
    options = parser.parse_args()
    if options.ico:
        (picture_ico if Image else png_ico)(*options.ico)
    elif Image is None:
        sys.exit("Pillow is needed: pip install Pillow")
    else:
        make_all(options.pictures)


if __name__ == "__main__":
    main()
