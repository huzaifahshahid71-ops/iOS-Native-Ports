"""A tiny RGBA canvas for the level tools: shapes, a 5 x 7 bitmap font, resampling and PNG.

The level recipes' pictures (target photos, the pause map, the newspaper page) are drawn
by our own generators, and the builder draws a plain page when a recipe has none. Standard
library only, deterministic: the same calls give the same bytes.
"""
import math

from tools.port.scene import glb

# 5 x 7 glyphs, one string of five characters per row, '#' set.
FONT = {
    "A": [".###.", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"],
    "B": ["####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."],
    "C": [".###.", "#...#", "#....", "#....", "#....", "#...#", ".###."],
    "D": ["####.", "#...#", "#...#", "#...#", "#...#", "#...#", "####."],
    "E": ["#####", "#....", "#....", "####.", "#....", "#....", "#####"],
    "F": ["#####", "#....", "#....", "####.", "#....", "#....", "#...."],
    "G": [".###.", "#...#", "#....", "#.###", "#...#", "#...#", ".####"],
    "H": ["#...#", "#...#", "#...#", "#####", "#...#", "#...#", "#...#"],
    "I": [".###.", "..#..", "..#..", "..#..", "..#..", "..#..", ".###."],
    "J": ["..###", "...#.", "...#.", "...#.", "...#.", "#..#.", ".##.."],
    "K": ["#...#", "#..#.", "#.#..", "##...", "#.#..", "#..#.", "#...#"],
    "L": ["#....", "#....", "#....", "#....", "#....", "#....", "#####"],
    "M": ["#...#", "##.##", "#.#.#", "#.#.#", "#...#", "#...#", "#...#"],
    "N": ["#...#", "#...#", "##..#", "#.#.#", "#..##", "#...#", "#...#"],
    "O": [".###.", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."],
    "P": ["####.", "#...#", "#...#", "####.", "#....", "#....", "#...."],
    "Q": [".###.", "#...#", "#...#", "#...#", "#.#.#", "#..#.", ".##.#"],
    "R": ["####.", "#...#", "#...#", "####.", "#.#..", "#..#.", "#...#"],
    "S": [".####", "#....", "#....", ".###.", "....#", "....#", "####."],
    "T": ["#####", "..#..", "..#..", "..#..", "..#..", "..#..", "..#.."],
    "U": ["#...#", "#...#", "#...#", "#...#", "#...#", "#...#", ".###."],
    "V": ["#...#", "#...#", "#...#", "#...#", "#...#", ".#.#.", "..#.."],
    "W": ["#...#", "#...#", "#...#", "#.#.#", "#.#.#", "#.#.#", ".#.#."],
    "X": ["#...#", "#...#", ".#.#.", "..#..", ".#.#.", "#...#", "#...#"],
    "Y": ["#...#", "#...#", ".#.#.", "..#..", "..#..", "..#..", "..#.."],
    "Z": ["#####", "....#", "...#.", "..#..", ".#...", "#....", "#####"],
    "0": [".###.", "#...#", "#..##", "#.#.#", "##..#", "#...#", ".###."],
    "1": ["..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."],
    "2": [".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"],
    "3": ["#####", "...#.", "..#..", "...#.", "....#", "#...#", ".###."],
    "4": ["...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."],
    "5": ["#####", "#....", "####.", "....#", "....#", "#...#", ".###."],
    "6": ["..##.", ".#...", "#....", "####.", "#...#", "#...#", ".###."],
    "7": ["#####", "....#", "...#.", "..#..", ".#...", ".#...", ".#..."],
    "8": [".###.", "#...#", "#...#", ".###.", "#...#", "#...#", ".###."],
    "9": [".###.", "#...#", "#...#", ".####", "....#", "...#.", ".##.."],
    " ": [".....", ".....", ".....", ".....", ".....", ".....", "....."],
    ".": [".....", ".....", ".....", ".....", ".....", ".##..", ".##.."],
    ",": [".....", ".....", ".....", ".....", ".##..", "..#..", ".#..."],
    ":": [".....", ".##..", ".##..", ".....", ".##..", ".##..", "....."],
    "-": [".....", ".....", ".....", "#####", ".....", ".....", "....."],
    "'": ["..#..", "..#..", ".#...", ".....", ".....", ".....", "....."],
    "!": ["..#..", "..#..", "..#..", "..#..", "..#..", ".....", "..#.."],
    "?": [".###.", "#...#", "....#", "...#.", "..#..", ".....", "..#.."],
    "/": ["....#", "....#", "...#.", "..#..", ".#...", "#....", "#...."],
    "$": ["..#..", ".####", "#.#..", ".###.", "..#.#", "####.", "..#.."],
    "&": [".##..", "#..#.", "#.#..", ".#...", "#.#.#", "#..#.", ".##.#"],
}


class Canvas:
    def __init__(self, width, height, colour=(0, 0, 0, 255)):
        self.width, self.height = width, height
        self.px = bytearray(bytes(colour) * (width * height))

    # ------------------------------------------------------------------ pixels
    def get(self, x, y):
        i = (y * self.width + x) * 4
        return tuple(self.px[i:i + 4])

    def put(self, x, y, colour, alpha=1.0):
        if not (0 <= x < self.width and 0 <= y < self.height):
            return
        i = (y * self.width + x) * 4
        if alpha >= 1.0 and len(colour) == 4 and colour[3] == 255:
            self.px[i:i + 4] = bytes(colour)
            return
        a = alpha * (colour[3] / 255.0 if len(colour) == 4 else 1.0)
        for k in range(3):
            self.px[i + k] = int(round(self.px[i + k] * (1 - a) + colour[k] * a))
        self.px[i + 3] = max(self.px[i + 3], int(round(255 * a)))

    # ------------------------------------------------------------------ shapes
    def rect(self, x0, y0, x1, y1, colour):
        for y in range(max(0, int(y0)), min(self.height, int(y1))):
            for x in range(max(0, int(x0)), min(self.width, int(x1))):
                self.put(x, y, colour)

    def frame(self, x0, y0, x1, y1, colour, width=1):
        self.rect(x0, y0, x1, y0 + width, colour)
        self.rect(x0, y1 - width, x1, y1, colour)
        self.rect(x0, y0, x0 + width, y1, colour)
        self.rect(x1 - width, y0, x1, y1, colour)

    def ellipse(self, cx, cy, rx, ry, colour, shade=None):
        """A filled ellipse; shade(nx, ny) may scale the colour (nx, ny in -1..1)."""
        for y in range(max(0, int(cy - ry - 1)), min(self.height, int(cy + ry + 2))):
            for x in range(max(0, int(cx - rx - 1)), min(self.width, int(cx + rx + 2))):
                nx, ny = (x + 0.5 - cx) / rx, (y + 0.5 - cy) / ry
                d = nx * nx + ny * ny
                if d <= 1.0:
                    k = shade(nx, ny) if shade else 1.0
                    c = tuple(max(0, min(255, int(colour[i] * k))) for i in range(3)) + (255,)
                    edge = min(1.0, (1.0 - d) * max(rx, ry) / 1.5)
                    self.put(x, y, c, edge)

    def polygon(self, points, colour):
        ys = [p[1] for p in points]
        for y in range(max(0, int(min(ys))), min(self.height, int(max(ys)) + 1)):
            yc = y + 0.5
            xs = []
            for (xa, ya), (xb, yb) in zip(points, points[1:] + points[:1]):
                if (ya <= yc < yb) or (yb <= yc < ya):
                    xs.append(xa + (yc - ya) * (xb - xa) / (yb - ya))
            xs.sort()
            for a, b in zip(xs[0::2], xs[1::2]):
                for x in range(max(0, int(round(a))), min(self.width, int(round(b)))):
                    self.put(x, y, colour)

    def line(self, x0, y0, x1, y1, colour, width=1):
        steps = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
        for s in range(steps + 1):
            t = s / steps
            x, y = x0 + (x1 - x0) * t, y0 + (y1 - y0) * t
            self.rect(x - width / 2, y - width / 2, x + width / 2 + 1, y + width / 2 + 1, colour)

    # ------------------------------------------------------------------ text
    def text(self, x, y, string, colour, scale=1, spacing=1):
        """Draws text in the 5 x 7 font (upper case); returns the width drawn."""
        cx = x
        for ch in string.upper():
            glyph = FONT.get(ch, FONT["?"])
            for gy, row in enumerate(glyph):
                for gx, bit in enumerate(row):
                    if bit == "#":
                        self.rect(cx + gx * scale, y + gy * scale, cx + (gx + 1) * scale, y + (gy + 1) * scale, colour)
            cx += (5 + spacing) * scale
        return cx - x

    @staticmethod
    def text_width(string, scale=1, spacing=1):
        return len(string) * (5 + spacing) * scale

    def text_centred(self, cx, y, string, colour, scale=1, spacing=1):
        return self.text(int(cx - self.text_width(string, scale, spacing) / 2), y, string, colour, scale, spacing)

    def paragraph(self, x, y, width, string, colour, scale=1, leading=3):
        """Word-wrapped text; returns the y below the last line."""
        words, line = string.split(), ""
        advance = (7 + leading) * scale
        for word in words:
            trial = (line + " " + word).strip()
            if self.text_width(trial, scale) > width and line:
                self.text(x, y, line, colour, scale)
                y += advance
                line = word
            else:
                line = trial
        if line:
            self.text(x, y, line, colour, scale)
            y += advance
        return y

    # ------------------------------------------------------------------ whole image
    def noise(self, amount, seed=1):
        """Adds deterministic grain of +-amount to the colour channels."""
        state = seed & 0xFFFFFFFF
        for i in range(0, len(self.px), 4):
            state = (state * 1103515245 + 12345) & 0x7FFFFFFF
            d = (state >> 8) % (2 * amount + 1) - amount
            for k in range(3):
                self.px[i + k] = max(0, min(255, self.px[i + k] + d))

    def png(self):
        return glb.png_encode(self.width, self.height, bytes(self.px))

    def save(self, path):
        with open(path, "wb") as f:
            f.write(self.png())


def load_png(path):
    with open(path, "rb") as f:
        return glb.png_decode(f.read())


def resample(width, height, rgba, new_width, new_height):
    """Area-average (down) or bilinear (up) resampling of an RGBA image."""
    out = bytearray(new_width * new_height * 4)
    sx, sy = width / new_width, height / new_height
    for y in range(new_height):
        for x in range(new_width):
            if sx >= 1.0 and sy >= 1.0:
                x0, x1 = int(x * sx), max(int(x * sx) + 1, int((x + 1) * sx))
                y0, y1 = int(y * sy), max(int(y * sy) + 1, int((y + 1) * sy))
                acc = [0, 0, 0, 0]
                n = 0
                for yy in range(y0, min(y1, height)):
                    for xx in range(x0, min(x1, width)):
                        i = (yy * width + xx) * 4
                        for k in range(4):
                            acc[k] += rgba[i + k]
                        n += 1
                value = [(a + n // 2) // n for a in acc]
            else:
                fx, fy = max(0.0, (x + 0.5) * sx - 0.5), max(0.0, (y + 0.5) * sy - 0.5)
                xa, ya = min(int(fx), width - 1), min(int(fy), height - 1)
                xb, yb = min(xa + 1, width - 1), min(ya + 1, height - 1)
                tx, ty = fx - xa, fy - ya
                value = []
                for k in range(4):
                    a = rgba[(ya * width + xa) * 4 + k] * (1 - tx) + rgba[(ya * width + xb) * 4 + k] * tx
                    b = rgba[(yb * width + xa) * 4 + k] * (1 - tx) + rgba[(yb * width + xb) * 4 + k] * tx
                    value.append(int(round(a * (1 - ty) + b * ty)))
            out[(y * new_width + x) * 4:(y * new_width + x) * 4 + 4] = bytes(value)
    return bytes(out)


def fit(width, height, rgba, new_width, new_height):
    """Scale to cover new_width x new_height, keeping the aspect, and crop the centre."""
    scale = max(new_width / width, new_height / height)
    w, h = max(new_width, int(math.ceil(width * scale))), max(new_height, int(math.ceil(height * scale)))
    big = resample(width, height, rgba, w, h)
    x0, y0 = (w - new_width) // 2, (h - new_height) // 2
    out = bytearray()
    for y in range(new_height):
        out += big[((y0 + y) * w + x0) * 4:((y0 + y) * w + x0 + new_width) * 4]
    return bytes(out)
