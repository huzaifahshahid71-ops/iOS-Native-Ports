#!/usr/bin/env python3
"""contact_sheet.py <frames dir> <out.png> [every-N-th] -- the run's tNNN.png frames
tiled 4 across at 320 px, labelled with their second, for a quick look at a run."""
import os, sys
from PIL import Image, ImageDraw, ImageFile
ImageFile.LOAD_TRUNCATED_IMAGES = True   # a frame copied while it was being written
d, out = sys.argv[1], sys.argv[2]
step = int(sys.argv[3]) if len(sys.argv) > 3 else 1
fs = sorted(f for f in os.listdir(d) if f.startswith("t") and f.endswith(".png"))[::step]
W, H, cols = 320, 180, 4
rows = (len(fs) + cols - 1) // cols
sheet = Image.new("RGB", (W * cols, H * rows), "black")
for i, f in enumerate(fs):
    try:
        im = Image.open(os.path.join(d, f)).convert("RGB").resize((W, H))
    except OSError:
        continue
    ImageDraw.Draw(im).text((4, 2), f[1:-4] + "s", fill=(255, 255, 0))
    sheet.paste(im, ((i % cols) * W, (i // cols) * H))
sheet.save(out)
print(out, len(fs), "frames")
