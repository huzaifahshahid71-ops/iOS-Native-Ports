import math

from tools.port.scene.glb import png_encode


def project(point):
    x, y, z = point
    return .82 * x - .57 * z, .25 * x - .9 * y + .36 * z, .51 * x + .44 * y + .74 * z


def thumbnail(meshes, textures, width=168, height=112):
    projected = [[project(p) for p in positions] for _, positions, _, _ in meshes]
    points = [p for mesh in projected for p in mesh]
    xmin, xmax = min(p[0] for p in points), max(p[0] for p in points)
    ymin, ymax = min(p[1] for p in points), max(p[1] for p in points)
    scale = min((width - 16) / max(xmax - xmin, 1), (height - 12) / max(ymax - ymin, 1))
    ox, oy = (width - scale * (xmax + xmin)) / 2, (height - scale * (ymax + ymin)) / 2
    pixels = bytearray(width * height * 4)
    depth = [-math.inf] * (width * height)
    for verts, (texture, positions, uv, triangles) in zip(projected, meshes):
        image = textures.get(texture)
        screen = [(ox + x * scale, oy + y * scale, z) for x, y, z in verts]
        for ia, ib, ic in triangles:
            a, b, c = screen[ia], screen[ib], screen[ic]
            det = (b[1] - c[1]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[1] - c[1])
            if abs(det) < .0001:
                continue
            pa, pb, pc = positions[ia], positions[ib], positions[ic]
            u = [pb[i] - pa[i] for i in range(3)]
            v = [pc[i] - pa[i] for i in range(3)]
            normal = [u[1]*v[2] - u[2]*v[1], u[2]*v[0] - u[0]*v[2], u[0]*v[1] - u[1]*v[0]]
            light = .64 + .36 * abs(.25*normal[0] + .9*normal[1] - .35*normal[2]) / max(.00001, math.hypot(*normal))
            for y in range(max(0, math.floor(min(a[1], b[1], c[1]))), min(height, math.ceil(max(a[1], b[1], c[1])))):
                for x in range(max(0, math.floor(min(a[0], b[0], c[0]))), min(width, math.ceil(max(a[0], b[0], c[0])))):
                    dx, dy = x + .5 - c[0], y + .5 - c[1]
                    wa = ((b[1] - c[1]) * dx + (c[0] - b[0]) * dy) / det
                    wb = ((c[1] - a[1]) * dx + (a[0] - c[0]) * dy) / det
                    wc = 1 - wa - wb
                    if min(wa, wb, wc) < 0:
                        continue
                    z = wa*a[2] + wb*b[2] + wc*c[2]
                    j = y * width + x
                    if z <= depth[j]:
                        continue
                    color = (180, 178, 165, 255)
                    if image:
                        w, h, rgba = image
                        tx = math.floor((wa*uv[ia][0] + wb*uv[ib][0] + wc*uv[ic][0]) * w) % w
                        ty = math.floor((wa*uv[ia][1] + wb*uv[ib][1] + wc*uv[ic][1]) * h) % h
                        k = 4 * (ty*w + tx)
                        color = rgba[k:k+4]
                    if color[3] < 64:
                        continue
                    depth[j] = z
                    pixels[j*4:j*4+4] = bytes((int(color[0]*light), int(color[1]*light), int(color[2]*light), 255))
    return png_encode(width, height, bytes(pixels))
