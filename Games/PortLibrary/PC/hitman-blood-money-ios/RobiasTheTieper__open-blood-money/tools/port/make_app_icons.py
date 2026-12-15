#!/usr/bin/env python3
"""Render the native icon variants from the shared 1024px foreground artwork."""
import argparse
from io import BytesIO
import json
from pathlib import Path
import struct

from PIL import Image, ImageDraw, ImageFilter, ImageOps

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / "port/launcher/icons"
SIZE = 1024
LANCZOS = Image.Resampling.LANCZOS


def center_artwork(image, width, height):
    image = image.convert("RGBA")
    bounds = image.getchannel("A").getbbox()
    if bounds is None:
        raise ValueError("The icon foreground is empty")
    image = image.crop(bounds)
    scale = min(width / image.width, height / image.height)
    image = image.resize((round(image.width * scale), round(image.height * scale)), LANCZOS)
    canvas = Image.new("RGBA", (SIZE, SIZE))
    canvas.alpha_composite(image, ((SIZE - image.width) // 2, (SIZE - image.height) // 2))
    return canvas


def backdrop(top, bottom):
    gradient = Image.new("RGBA", (1, SIZE))
    for row in range(SIZE):
        t = row / (SIZE - 1)
        gradient.putpixel((0, row), tuple(round(a * (1 - t) + b * t) for a, b in zip(top, bottom)) + (255,))
    return gradient.resize((SIZE, SIZE))


def compose(background, art):
    icon = background.copy()
    alpha = art.getchannel("A").filter(ImageFilter.GaussianBlur(18)).point(lambda value: value * 3 // 4)
    shadow = Image.new("RGBA", art.size, (13, 3, 9))
    shadow.putalpha(alpha)
    icon.alpha_composite(shadow, (0, 13))
    icon.alpha_composite(art)
    return icon


def desktop_tile(image, inset):
    tile_size = SIZE - 2 * inset
    tile = image.resize((tile_size, tile_size), LANCZOS)
    mask = Image.new("L", (tile_size * 2, tile_size * 2))
    ImageDraw.Draw(mask).rounded_rectangle((0, 0, mask.width - 1, mask.height - 1),
                                          radius=round(tile_size * 0.225) * 2, fill=255)
    tile.putalpha(mask.resize(tile.size, LANCZOS))
    canvas = Image.new("RGBA", (SIZE, SIZE))
    canvas.alpha_composite(tile, (inset, inset))
    return canvas


def save(image, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    image.save(path, optimize=True)


def save_macos_fallback(image, path):
    # ICNS stores the normal and Retina renditions in distinct records, even
    # when they share a pixel size.
    renditions = ((b"icp4", 16), (b"icp5", 32), (b"ic11", 32), (b"ic12", 64),
                  (b"ic07", 128), (b"ic08", 256), (b"ic13", 256), (b"ic09", 512),
                  (b"ic14", 512), (b"ic10", 1024))
    blocks = []
    for tag, size in renditions:
        with BytesIO() as stream:
            image.resize((size, size), LANCZOS).save(stream, format="PNG", optimize=True)
            png = stream.getvalue()
        blocks.append(struct.pack(">4sI", tag, len(png) + 8) + png)
    path.write_bytes(struct.pack(">4sI", b"icns", 8 + sum(map(len, blocks))) + b"".join(blocks))


def write_icons(source):
    output = SOURCE
    art = center_artwork(Image.open(source), 790, 764)
    light = backdrop((142, 28, 52), (39, 7, 18))
    dark = backdrop((67, 15, 31), (15, 8, 15))
    icon = compose(light, art)
    save(art, output / "AppIcon.icon/Assets/Twins.png")

    desktop = desktop_tile(icon, 30)
    save(desktop.resize((256, 256), LANCZOS), output / "OpenBloodMoneyWindow.png")
    desktop.save(output / "OpenBloodMoney.ico", sizes=[(n, n) for n in (16, 20, 24, 32, 40, 48, 64, 96, 128, 256)])
    save_macos_fallback(desktop_tile(icon, 100), output / "OpenBloodMoney.icns")

    catalog = output / "iOS.xcassets"
    icon_set = catalog / "AppIcon.appiconset"
    appearances = ((None, icon), ("dark", compose(dark, art)),
                   ("tinted", ImageOps.grayscale(compose(backdrop((37, 37, 37), (12, 12, 12)), art))))
    images = []
    for name, image in appearances:
        filename = f"{name or 'default'}.png"
        save(image.convert("RGB"), icon_set / filename)
        entry = {"filename": filename, "idiom": "universal", "platform": "ios", "size": "1024x1024"}
        if name:
            entry["appearances"] = [{"appearance": "luminosity", "value": name}]
        images.append(entry)
    info = {"author": "xcode", "version": 1}
    (catalog / "Contents.json").write_text(json.dumps({"info": info}, indent=2) + "\n")
    (icon_set / "Contents.json").write_text(json.dumps({"images": images, "info": info}, indent=2) + "\n")

    android = output / "android"
    # An adaptive drawable is 108dp across. The artwork must survive the
    # launcher's 66dp safe-zone circle, including its narrowest masks.
    foreground = center_artwork(art, 480, 448)
    mono = Image.new("RGBA", foreground.size, "white")
    mono.putalpha(foreground.getchannel("A"))
    for name, image in (("background", light), ("foreground", foreground), ("monochrome", mono)):
        save(image.resize((432, 432), LANCZOS), android / f"openbloodmoney_{name}.png")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--model", type=Path, help="transparent foreground captured from your game files")
    args = parser.parse_args()
    write_icons(args.model or SOURCE / "AppIcon.icon/Assets/Twins.png")


if __name__ == "__main__":
    main()
