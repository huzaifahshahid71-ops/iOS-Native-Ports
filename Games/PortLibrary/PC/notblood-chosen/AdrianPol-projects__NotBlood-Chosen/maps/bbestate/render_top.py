# top-down picture of BBESTATE.json: brighter = higher floor; sky areas greenish, roofed grey-brown
import json, sys
from PIL import Image, ImageDraw
prj = json.load(open('BBESTATE.json'))
S = 1 / 40
xs = [p[0] for r in prj['rooms'] for p in r['pts']]; ys = [p[1] for r in prj['rooms'] for p in r['pts']]
X0, Y0 = min(xs) - 512, min(ys) - 512
W, H = int((max(xs) - X0 + 512) * S), int((max(ys) - Y0 + 512) * S)
im = Image.new('RGB', (W, H), (20, 18, 18)); d = ImageDraw.Draw(im)
f = lambda x, y: ((x - X0) * S, (y - Y0) * S)
for r in prj['rooms']:
    k = max(0, min(1, (r['floor'] + 1024) / 3584))
    if r['kind'] == 'door': c = (220, 40, 40)
    elif r['kind'] == 'lift': c = (60, 120, 255)
    elif r['secret']: c = (200, 60, 220)
    elif r['sky']: c = (int(40 + 120 * k), int(90 + 150 * k), int(40 + 90 * k))
    else: c = (int(90 + 140 * k), int(80 + 120 * k), int(70 + 100 * k))
    d.polygon([f(*p) for p in r['pts']], fill=c, outline=None)
col = {1: (255, 255, 255), 2: (255, 255, 0)}
for t in prj['things']:
    x, y = f(t['x'], t['y']); c = col.get(t['type'], (255, 140, 0) if t['type'] < 100 else (0, 230, 230) if t['type'] < 140 else (255, 0, 255))
    rr = 5 if t['type'] in (1, 2) else 3
    d.ellipse([x - rr, y - rr, x + rr, y + rr], fill=c)
im.save(sys.argv[1] if len(sys.argv) > 1 else 'BBESTATE_top.png')
print(W, H)
