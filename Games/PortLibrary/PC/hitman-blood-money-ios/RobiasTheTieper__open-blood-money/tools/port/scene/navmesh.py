"""Pathfinder4 navigation from walkable triangles (the `nav_*` meshes of a glTF level).

The input is triangles in game space (y up, centimetres). They may slope (stairs, ramps) and
lie at several heights. The output is one `PF4RunTime::ZData` graph (gms.Pathfinder) whose
components are convex polygons with their own plane:

1. Vertices are welded (within `weld` units) and triangles steeper than `max_slope` dropped.
2. Triangles are merged greedily (Hertel-Mehlhorn) into convex polygons on one plane, and
   collinear corners removed.
3. Each polygon edge is cut where it meets an edge of another polygon running the other way
   on the same line at the same height (a shared edge, also across a T-junction). The corner
   that starts a shared piece names the polygon across it; the rest are walls (-1).
4. One `ZNode` sits at the middle of each shared piece, with one `ZSubNode` on each side.
5. The split tree is a chain of half-plane tests per polygon (a failed test moves on to the
   next polygon, the last passed one is the leaf -2 - component); each component has a
   one-leaf height tree that names its plane equation (height = A x + B z + C).

`GetComponent` maps (x, z) to one component per graph, so walkable areas may not overlap in
plan; `build` reports any that do. docs/modding/levels/new-scene.md ("Navigation from meshes") has
the details and what was checked in the game.
"""
import math

from tools.port.scene import gms

PF4_FILL16 = 0xCDCD
EPS = 1e-6


class NavError(ValueError):
    pass


class Polygon:
    """A convex walkable polygon: (x, y, z) corners clockwise in (x, z) and its plane."""

    def __init__(self, points, plane):
        self.points = points
        self.plane = plane           # (A, B, C): y = A x + B z + C

    def height(self, x, z):
        a, b, c = self.plane
        return a * x + b * z + c

    def contains(self, x, z, slack=0.5):
        n = len(self.points)
        for k in range(n):
            p, q = self.points[k], self.points[(k + 1) % n]
            dx, dz = q[0] - p[0], q[2] - p[2]
            length = math.hypot(dx, dz) or 1.0
            if (dz * (x - p[0]) - dx * (z - p[2])) / length < -slack:
                return False
        return True


def _area2(pts):
    """Twice the signed area in (x, z) with x across and z up; negative means clockwise."""
    s = 0.0
    for k in range(len(pts)):
        p, q = pts[k], pts[(k + 1) % len(pts)]
        s += p[0] * q[2] - q[0] * p[2]
    return s


def _plane(p0, p1, p2):
    ux, uy, uz = p1[0] - p0[0], p1[1] - p0[1], p1[2] - p0[2]
    vx, vy, vz = p2[0] - p0[0], p2[1] - p0[1], p2[2] - p0[2]
    nx, ny, nz = uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx
    length = math.sqrt(nx * nx + ny * ny + nz * nz)
    if length < EPS:
        return None, None
    nx, ny, nz = nx / length, ny / length, nz / length
    if abs(ny) < EPS:
        return None, (nx, ny, nz)
    a, b = -nx / ny, -nz / ny
    return (a, b, p0[1] - a * p0[0] - b * p0[2]), (nx, ny, nz)


def _convex_cw(pts, eps=1e-3):
    """True if a (x, z) loop turns clockwise (or straight) at every corner."""
    n = len(pts)
    for k in range(n):
        a, b, c = pts[k - 1], pts[k], pts[(k + 1) % n]
        cross = (b[0] - a[0]) * (c[2] - b[2]) - (b[2] - a[2]) * (c[0] - b[0])
        if cross > eps * math.hypot(b[0] - a[0], b[2] - a[2]) * math.hypot(c[0] - b[0], c[2] - b[2]) + EPS:
            return False
    return True


def _drop_collinear(pts):
    out = list(pts)
    changed = True
    while changed and len(out) > 3:
        changed = False
        for k in range(len(out)):
            a, b, c = out[k - 1], out[k], out[(k + 1) % len(out)]
            ab = math.hypot(b[0] - a[0], b[2] - a[2])
            bc = math.hypot(c[0] - b[0], c[2] - b[2])
            cross = (b[0] - a[0]) * (c[2] - b[2]) - (b[2] - a[2]) * (c[0] - b[0])
            if ab < 0.01 or bc < 0.01 or abs(cross) <= 1e-4 * ab * bc:
                out.pop(k)
                changed = True
                break
    return out


def weld(triangles, tolerance=1.0):
    """(points, [(i, j, k)]) with points closer than `tolerance` merged."""
    cells = {}
    points = []
    out = []

    def index(p):
        key = tuple(int(math.floor(v / tolerance)) for v in p)
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                for dz in (-1, 0, 1):
                    for i in cells.get((key[0] + dx, key[1] + dy, key[2] + dz), ()):
                        q = points[i]
                        if max(abs(q[0] - p[0]), abs(q[1] - p[1]), abs(q[2] - p[2])) <= tolerance:
                            return i
        points.append(tuple(p))
        cells.setdefault(key, []).append(len(points) - 1)
        return len(points) - 1

    for tri in triangles:
        ids = tuple(index(p) for p in tri)
        if len(set(ids)) == 3:
            out.append(ids)
    return points, out


def merge_polygons(triangles, weld_tolerance=1.0, max_slope=60.0, max_corners=24):
    """Convex polygons (lists of vertex indices, clockwise in x, z) from walkable triangles."""
    points, tris = weld(triangles, weld_tolerance)
    min_ny = math.cos(math.radians(max_slope))
    polys = []
    for t in tris:
        plane, normal = _plane(*(points[i] for i in t))
        if plane is None or abs(normal[1]) < min_ny:
            continue
        loop = list(t)
        if _area2([points[i] for i in loop]) > 0:
            loop.reverse()
        polys.append({"loop": loop, "plane": plane, "alive": True})

    def coplanar(p, q):
        a, b, c = p["plane"]
        return all(abs(a * points[i][0] + b * points[i][2] + c - points[i][1]) < 1.0 for i in q["loop"])

    changed = True
    while changed:
        changed = False
        edges = {}
        for pi, p in enumerate(polys):
            if not p["alive"]:
                continue
            loop = p["loop"]
            for k in range(len(loop)):
                edges[(loop[k], loop[(k + 1) % len(loop)])] = pi
        order = sorted(edges, key=lambda e: -math.dist(points[e[0]], points[e[1]]))
        for a, b in order:
            pi = edges.get((a, b))
            qi = edges.get((b, a))
            if pi is None or qi is None or pi == qi:
                continue
            p, q = polys[pi], polys[qi]
            if not (p["alive"] and q["alive"]) or not coplanar(p, q):
                continue
            lp, lq = p["loop"], q["loop"]
            k = lp.index(b)
            p_rot = lp[k:] + lp[:k]            # starts at b, ends at a
            m = lq.index(a)
            q_rot = lq[m:] + lq[:m]            # starts at a, ends at b
            if p_rot[-1] != a or q_rot[-1] != b:
                continue
            union = p_rot + q_rot[1:-1]
            pts = [points[i] for i in union]
            if len(set(union)) != len(union) or not _convex_cw(pts):
                continue
            corners = _drop_collinear(pts)
            if len(corners) > max_corners or not _convex_cw(corners):
                continue
            p["loop"] = union
            q["alive"] = False
            changed = True
            for kk in range(len(lq)):
                edges.pop((lq[kk], lq[(kk + 1) % len(lq)]), None)
            for kk in range(len(union)):
                edges[(union[kk], union[(kk + 1) % len(union)])] = pi
    out = []
    for p in polys:
        if p["alive"]:
            pts = _drop_collinear([points[i] for i in p["loop"]])
            out.append(Polygon(pts, p["plane"]))
    return out


def _clip(subject, a, b):
    """Sutherland-Hodgman: the part of a convex (x, z) loop inside edge a->b (clockwise)."""
    out = []
    dx, dz = b[0] - a[0], b[1] - a[1]

    def side(p):
        return dz * (p[0] - a[0]) - dx * (p[1] - a[1])
    for k in range(len(subject)):
        p, q = subject[k - 1], subject[k]
        sp, sq = side(p), side(q)
        if sq >= 0:
            if sp < 0:
                t = sp / (sp - sq)
                out.append((p[0] + t * (q[0] - p[0]), p[1] + t * (q[1] - p[1])))
            out.append(q)
        elif sp >= 0:
            t = sp / (sp - sq)
            out.append((p[0] + t * (q[0] - p[0]), p[1] + t * (q[1] - p[1])))
    return out


def overlap_area(p, q):
    loop = [(x, z) for x, _, z in p.points]
    other = [(x, z) for x, _, z in q.points]
    for k in range(len(other)):
        loop = _clip(loop, other[k], other[(k + 1) % len(other)])
        if len(loop) < 3:
            return 0.0
    s = 0.0
    for k in range(len(loop)):
        s += loop[k][0] * loop[(k + 1) % len(loop)][1] - loop[(k + 1) % len(loop)][0] * loop[k][1]
    return abs(s) / 2


def find_overlaps(polys, min_area=25.0):
    out = []
    boxes = [(min(x for x, _, _ in p.points), max(x for x, _, _ in p.points),
              min(z for _, _, z in p.points), max(z for _, _, z in p.points)) for p in polys]
    for i in range(len(polys)):
        for j in range(i + 1, len(polys)):
            a, b = boxes[i], boxes[j]
            if a[1] <= b[0] or b[1] <= a[0] or a[3] <= b[2] or b[3] <= a[2]:
                continue
            area = overlap_area(polys[i], polys[j])
            if area > min_area:
                out.append((i, j, area))
    return out


def _shared_pieces(polys, height_tolerance=25.0, line_tolerance=1.0):
    """{(i, k): [(t0, t1, j)]}: the parts of edge k of polygon i that polygon j shares."""
    out = {}
    edges = []
    for i, p in enumerate(polys):
        n = len(p.points)
        for k in range(n):
            edges.append((i, k, p.points[k], p.points[(k + 1) % n]))
    for i, k, p, q in edges:
        dx, dz = q[0] - p[0], q[2] - p[2]
        length = math.hypot(dx, dz)
        if length < 1.0:
            continue
        ux, uz = dx / length, dz / length
        for j, m, r, s in edges:
            if j == i:
                continue
            ex, ez = s[0] - r[0], s[2] - r[2]
            elen = math.hypot(ex, ez)
            if elen < 1.0 or (ex * ux + ez * uz) / elen > -0.999:
                continue                    # not running the other way
            if abs(uz * (r[0] - p[0]) - ux * (r[2] - p[2])) > line_tolerance or \
                    abs(uz * (s[0] - p[0]) - ux * (s[2] - p[2])) > line_tolerance:
                continue                    # not on the same line
            tr = ((r[0] - p[0]) * ux + (r[2] - p[2]) * uz)
            ts = ((s[0] - p[0]) * ux + (s[2] - p[2]) * uz)
            lo, hi = max(0.0, min(tr, ts)), min(length, max(tr, ts))
            if hi - lo < 1.0:
                continue
            ok = True
            for t in (lo, hi):
                x, z = p[0] + ux * t, p[2] + uz * t
                if abs(polys[i].height(x, z) - polys[j].height(x, z)) > height_tolerance:
                    ok = False
            if ok:
                out.setdefault((i, k), []).append((lo / length, hi / length, j))
    return out


def _overlap_centroid(p, q):
    loop = [(x, z) for x, _, z in p.points]
    other = [(x, z) for x, _, z in q.points]
    for k in range(len(other)):
        loop = _clip(loop, other[k], other[(k + 1) % len(other)])
        if len(loop) < 3:
            return None
    n = len(loop)
    return sum(pt[0] for pt in loop) / n, sum(pt[1] for pt in loop) / n


def _partition_graphs(polys, overlaps, min_story_gap=120.0):
    """Assign each polygon a graph index so no two polygons in the same graph overlap in (x, z)."""
    conflicts = {i: set() for i in range(len(polys))}
    for i, j, area in overlaps:
        pt = _overlap_centroid(polys[i], polys[j])
        if pt is not None:
            hi, hj = polys[i].height(pt[0], pt[1]), polys[j].height(pt[0], pt[1])
            if abs(hi - hj) < min_story_gap:
                raise NavError(
                    f"{len(overlaps)} walkable areas overlap in plan at similar height (first: around "
                    f"{_centre(polys[i])} and {_centre(polys[j])}, {area:.0f} sq units); "
                    f"separate stacked floors by at least {int(min_story_gap)} cm"
                )
        conflicts[i].add(j)
        conflicts[j].add(i)

    # Order by median height so each floor clusters cleanly into the same graph.
    order = sorted(range(len(polys)), key=lambda i: (round(sum(p[1] for p in polys[i].points) / len(polys[i].points) / 100.0), i))
    graph_of = {}
    for i in order:
        used = {graph_of[j] for j in conflicts[i] if j in graph_of}
        g = 0
        while g in used:
            g += 1
        graph_of[i] = g
    num_graphs = max(graph_of.values(), default=0) + 1
    groups = [[] for _ in range(num_graphs)]
    for i in range(len(polys)):
        groups[graph_of[i]].append(i)
    return graph_of, groups


def _compute_exit_dists(graph_nodes, graph_edges, exits):
    """Compute PF4 exit_dists (dist, next_local_node) table for every (local_node, exit_idx) pair."""
    import heapq
    n = len(graph_nodes)
    if exits == 0 or n == 0:
        return []
    # Pair entries: (local_node * exits + exit_idx) -> (dist, next_local_node)
    table = [(-1, -1)] * (n * exits)
    for ex in range(exits):
        dist = [float("inf")] * n
        nxt = [-1] * n
        dist[ex] = 0.0
        nxt[ex] = ex
        heap = [(0.0, ex)]
        while heap:
            d, u = heapq.heappop(heap)
            if d > dist[u] + 1e-4:
                continue
            for v, cost in graph_edges.get(u, ()):
                nd = d + cost
                if nd + 1e-4 < dist[v]:
                    dist[v] = nd
                    nxt[v] = u
                    heapq.heappush(heap, (nd, v))
        for u in range(n):
            if math.isfinite(dist[u]):
                table[u * exits + ex] = (min(32767, int(round(dist[u]))), nxt[u])
    out = []
    for d_val, p_val in table:
        out.append((d_val,))
        out.append((p_val,))
    return out


def _build_multi_graph(polys, overlaps, bbox_margin, doorways):
    """Build multi-graph PF4 data for stacked multi-story floors connected by cross-graph ZLinks."""
    graph_of, groups = _partition_graphs(polys, overlaps)
    pieces = _shared_pieces(polys)
    arrays = {name: [] for name, _, _ in gms.PF4_ARRAYS}

    # Global plane equations
    plane_index = {}
    for poly in polys:
        key = tuple(round(v, 5) for v in poly.plane)
        if key not in plane_index:
            plane_index[key] = len(arrays["plane_equations"])
            arrays["plane_equations"].append(tuple(poly.plane))

    # Map original polygon index -> new global component index grouped by graph
    new_comp_of = {}
    ordered_polys = []
    for g_idx, members in enumerate(groups):
        for old_i in members:
            new_comp_of[old_i] = len(ordered_polys)
            ordered_polys.append((g_idx, old_i, polys[old_i]))

    # Identify all shared-edge portals: same-graph vs cross-graph
    # Cross-graph edges create one exit node on each side, linked via ZLink!
    cross_pairs = []          # (pair_key, g_a, comp_a, g_b, comp_b, mx, mz, h)
    cross_by_key = {}
    same_by_key = {}          # (g, min_c, max_c, rmx, rmz) -> (mx, mz, h, min_c)

    def edge_mid(poly, k, t0, t1):
        p, q = poly.points[k], poly.points[(k + 1) % len(poly.points)]
        tm = (t0 + t1) / 2.0
        mx = p[0] + (q[0] - p[0]) * tm
        mz = p[2] + (q[2] - p[2]) * tm
        return mx, mz, poly.height(mx, mz)

    for (old_i, k), cuts in pieces.items():
        gi = graph_of[old_i]
        ci = new_comp_of[old_i]
        for t0, t1, old_j in cuts:
            gj = graph_of[old_j]
            cj = new_comp_of[old_j]
            mx, mz, hi = edge_mid(polys[old_i], k, t0, t1)
            hj = polys[old_j].height(mx, mz)
            h = (hi + hj) / 2.0
            if gi == gj:
                key = (gi, min(ci, cj), max(ci, cj), round(mx), round(mz))
                same_by_key.setdefault(key, (mx, mz, h, min(ci, cj)))
            else:
                a_pair = (gi, ci)
                b_pair = (gj, cj)
                lo_p, hi_p = (a_pair, b_pair) if a_pair < b_pair else (b_pair, a_pair)
                key = (lo_p[0], lo_p[1], hi_p[0], hi_p[1], round(mx), round(mz))
                if key not in cross_by_key:
                    cross_by_key[key] = len(cross_pairs)
                    cross_pairs.append((key, lo_p[0], lo_p[1], hi_p[0], hi_p[1], mx, mz, h))

    # Allocate nodes per graph: exit nodes FIRST (0 .. exits-1), then internal nodes.
    graph_exits = [[] for _ in groups]
    graph_internals = [[] for _ in groups]
    exit_local_of = {}    # (pair_idx, graph_idx) -> local_node_idx
    for pidx, (_, ga, ca, gb, cb, mx, mz, h) in enumerate(cross_pairs):
        exit_local_of[(pidx, ga)] = len(graph_exits[ga])
        graph_exits[ga].append((mx, mz, h, ca, pidx, gb))
        exit_local_of[(pidx, gb)] = len(graph_exits[gb])
        graph_exits[gb].append((mx, mz, h, cb, pidx, ga))

    internal_local_of = {}
    for key, (mx, mz, h, comp_c) in same_by_key.items():
        gi = key[0]
        internal_local_of[key] = len(graph_exits[gi]) + len(graph_internals[gi])
        graph_internals[gi].append((mx, mz, h, comp_c))

    first_node_of = []
    total_nodes = 0
    for gi in range(len(groups)):
        first_node_of.append(total_nodes)
        total_nodes += len(graph_exits[gi]) + len(graph_internals[gi])

    # Emit nodes + links per graph
    for gi in range(len(groups)):
        for mx, mz, h, comp_c, pidx, other_g in graph_exits[gi]:
            other_local = exit_local_of[(pidx, other_g)]
            link_idx = len(arrays["links"])
            arrays["links"].append((0, other_local, other_g, 1, 0, 0xFFFF, 0, 0))
            arrays["nodes"].append((mx, mz, h, link_idx, link_idx + 1, comp_c, gi))
        for mx, mz, h, comp_c in graph_internals[gi]:
            arrays["nodes"].append((mx, mz, h, 0, 0, comp_c, gi))

    # Build split trees, vertices, corners, sub_nodes, height_trees, components per graph
    for gi, members in enumerate(groups):
        first_comp = len(arrays["components"])
        first_vert = len(arrays["vertices"])
        first_split = len(arrays["split_trees"])
        first_htree = len(arrays["height_trees"])
        graph_comp_indices = [new_comp_of[old_i] for old_i in members]

        # Split tree for this graph (global indices into split_trees)
        at = first_split
        for local_i, old_i in enumerate(members):
            poly = polys[old_i]
            comp_id = new_comp_of[old_i]
            n = len(poly.points)
            fail = at + n if local_i + 1 < len(members) else -1
            for k in range(n):
                p, q = poly.points[k], poly.points[(k + 1) % n]
                dx, dz = q[0] - p[0], q[2] - p[2]
                length = math.hypot(dx, dz)
                a, b = dz / length, -dx / length
                c = a * p[0] + b * p[2] - 0.5
                passed = at + k + 1 if k + 1 < n else -2 - comp_id
                arrays["split_trees"].append((fail, passed, a, b, c))
            at += n

        # Track node-to-node adjacency inside this graph for exit_dists Dijkstra
        comp_nodes = {}
        for old_i in members:
            poly = polys[old_i]
            ci = new_comp_of[old_i]
            n = len(poly.points)
            corners = []  # (p, t, neighbour_comp, global_node, is_cross)
            for k in range(n):
                p, q = poly.points[k], poly.points[(k + 1) % n]
                cuts = sorted(pieces.get((old_i, k), []))
                t = 0.0
                for t0, t1, old_j in cuts:
                    if t0 > t + 1e-4:
                        corners.append((p, t, -1, None, False))
                    gj = graph_of[old_j]
                    cj = new_comp_of[old_j]
                    mx, mz, _ = edge_mid(poly, k, t0, t1)
                    if gi == gj:
                        skey = (gi, min(ci, cj), max(ci, cj), round(mx), round(mz))
                        gnode = first_node_of[gi] + internal_local_of[skey]
                        corners.append((p, t0, cj, gnode, False))
                    else:
                        a_pair, b_pair = (gi, ci), (gj, cj)
                        lo_p, hi_p = (a_pair, b_pair) if a_pair < b_pair else (b_pair, a_pair)
                        ckey = (lo_p[0], lo_p[1], hi_p[0], hi_p[1], round(mx), round(mz))
                        pidx = cross_by_key[ckey]
                        gnode = first_node_of[gi] + exit_local_of[(pidx, gi)]
                        corners.append((p, t0, -1, gnode, True))
                    t = t1
                if t < 1 - 1e-4 or not cuts:
                    corners.append((p, t, -1, None, False))
            pts = []
            for p, t, _, _, _ in corners:
                src = poly.points.index(p)
                q = poly.points[(src + 1) % n]
                pts.append((p[0] + (q[0] - p[0]) * t, p[2] + (q[2] - p[2]) * t))
            first_corner = len(arrays["corners"])
            first_sub = len(arrays["sub_nodes"])
            m = len(pts)
            local_nodes_here = []
            for k in range(m):
                prev, cur, nxt = pts[k - 1], pts[k], pts[(k + 1) % m]
                def inward(a, b):
                    dx, dz = b[0] - a[0], b[1] - a[1]
                    length = math.hypot(dx, dz) or 1.0
                    return dz / length, -dx / length
                n1, n2 = inward(prev, cur), inward(cur, nxt)
                nx, nz = n1[0] + n2[0], n1[1] + n2[1]
                length = math.hypot(nx, nz) or 1.0
                vertex = len(arrays["vertices"])
                arrays["vertices"].append((cur[0], cur[1], poly.height(cur[0], cur[1]), nx / length, nz / length))
                _, _, nbr, gnode, is_cross = corners[k]
                arrays["corners"].append((nbr, vertex))
                if gnode is not None:
                    local_nodes_here.append(gnode - first_node_of[gi])
                    if is_cross:
                        arrays["sub_nodes"].append((gnode, -1, ci, -1))
                    else:
                        arrays["sub_nodes"].append((gnode, k, ci, nbr))
            comp_nodes[ci] = local_nodes_here
            if m > 255:
                raise NavError("a navigation area has more than 255 corners")
            height_tree = len(arrays["height_trees"])
            eq = plane_index[tuple(round(v, 5) for v in poly.plane)]
            arrays["height_trees"].append((~eq, ~eq, 0.0, 0.0, 0.0))
            arrays["components"].append((m, len(arrays["sub_nodes"]) - first_sub, 0, 0, 0, gi, first_corner, first_sub,
                                         -1, height_tree, PF4_FILL16))

        # Compute exit_dists for this graph
        g_node_count = len(graph_exits[gi]) + len(graph_internals[gi])
        g_nodes_slice = arrays["nodes"][first_node_of[gi]:first_node_of[gi] + g_node_count]
        g_edges = {}
        for lnodes in comp_nodes.values():
            for a_i in range(len(lnodes)):
                for b_i in range(a_i + 1, len(lnodes)):
                    u, v = lnodes[a_i], lnodes[b_i]
                    nu, nv = g_nodes_slice[u], g_nodes_slice[v]
                    cost = math.sqrt((nu[0] - nv[0]) ** 2 + (nu[1] - nv[1]) ** 2 + (nu[2] - nv[2]) ** 2)
                    g_edges.setdefault(u, []).append((v, cost))
                    g_edges.setdefault(v, []).append((u, cost))
        first_ed = len(arrays["exit_dists"])
        arrays["exit_dists"].extend(_compute_exit_dists(g_nodes_slice, g_edges, len(graph_exits[gi])))

        g_verts = arrays["vertices"][first_vert:]
        xs = [v[0] for v in g_verts]
        zs = [v[1] for v in g_verts]
        hs = [v[2] for v in g_verts]
        arrays["graphs"].append((
            g_node_count, len(g_verts), len(members), len(graph_exits[gi]), PF4_FILL16 - 0x10000,
            first_node_of[gi], first_vert, first_comp, first_ed, first_split, first_htree,
            len(arrays["plane_equations"]), min(xs), min(hs) - bbox_margin, min(zs),
            max(xs), max(hs) + bbox_margin, max(zs),
        ))

    if doorways:
        from tools.port.scene import door_nav
        door_nav.connect(arrays, doorways)

    for name, count in (("split_trees", len(arrays["split_trees"])), ("vertices", len(arrays["vertices"])),
                        ("corners", len(arrays["corners"]))):
        if count > 32767:
            raise NavError(f"too many navigation {name} ({count})")
    return gms.Pathfinder(arrays, 0), [p for _, _, p in ordered_polys]


def build(triangles, weld_tolerance=1.0, max_slope=60.0, bbox_margin=100.0, doorways=()):
    """(gms.Pathfinder, [Polygon]) for walkable triangles in game space."""
    polys = merge_polygons(triangles, weld_tolerance, max_slope)
    if doorways:
        from tools.port.scene import door_nav
        polys = door_nav.split_floors(polys, doorways)
    if not polys:
        raise NavError("no walkable triangles in the nav meshes")
    if len(polys) > 2000:
        raise NavError(f"{len(polys)} navigation areas; keep the nav meshes simpler")
    overlaps = find_overlaps(polys)
    if overlaps:
        return _build_multi_graph(polys, overlaps, bbox_margin, doorways)
    pieces = _shared_pieces(polys)
    arrays = {name: [] for name, _, _ in gms.PF4_ARRAYS}

    # Planes, shared and in first-use order.
    plane_index = {}
    for poly in polys:
        key = tuple(round(v, 5) for v in poly.plane)
        if key not in plane_index:
            plane_index[key] = len(arrays["plane_equations"])
            arrays["plane_equations"].append(tuple(poly.plane))

    # Split tree: one chain of edge tests per polygon.
    at = 0
    for i, poly in enumerate(polys):
        n = len(poly.points)
        fail = at + n if i + 1 < len(polys) else -1
        for k in range(n):
            p, q = poly.points[k], poly.points[(k + 1) % n]
            dx, dz = q[0] - p[0], q[2] - p[2]
            length = math.hypot(dx, dz)
            a, b = dz / length, -dx / length
            c = a * p[0] + b * p[2] - 0.5            # half a unit of slack on every edge
            passed = at + k + 1 if k + 1 < n else -2 - i
            arrays["split_trees"].append((fail, passed, a, b, c))
        at += n

    # Nodes: one per shared piece, keyed by the pair and the piece's middle.
    node_of = {}

    def node_for(i, j, p0, p1):
        mx, mz = (p0[0] + p1[0]) / 2, (p0[2] + p1[2]) / 2
        key = (min(i, j), max(i, j), round(mx), round(mz))
        if key not in node_of:
            node_of[key] = len(arrays["nodes"])
            h = (polys[i].height(mx, mz) + polys[j].height(mx, mz)) / 2
            arrays["nodes"].append((mx, mz, h, 0, 0, min(i, j), 0))
        return node_of[key]

    for i, poly in enumerate(polys):
        n = len(poly.points)
        corners = []                            # (x, z, neighbour, node)
        for k in range(n):
            p, q = poly.points[k], poly.points[(k + 1) % n]
            cuts = sorted(pieces.get((i, k), []))
            t = 0.0
            for t0, t1, j in cuts:
                if t0 > t + 1e-4:
                    corners.append((p, t, -1, None))
                a = tuple(p[c] + (q[c] - p[c]) * t0 for c in range(3))
                b = tuple(p[c] + (q[c] - p[c]) * t1 for c in range(3))
                corners.append((p, t0, j, node_for(i, j, a, b)))
                t = t1
            if t < 1 - 1e-4 or not cuts:
                corners.append((p, t, -1, None))
        # Positions of the corners and their inward normals.
        pts = []
        for k, (p, t, j, node) in enumerate(corners):
            src = poly.points.index(p)
            q = poly.points[(src + 1) % n]
            pts.append((p[0] + (q[0] - p[0]) * t, p[2] + (q[2] - p[2]) * t))
        first_corner = len(arrays["corners"])
        first_sub = len(arrays["sub_nodes"])
        m = len(pts)
        for k in range(m):
            prev, cur, nxt = pts[k - 1], pts[k], pts[(k + 1) % m]

            def inward(a, b):
                dx, dz = b[0] - a[0], b[1] - a[1]
                length = math.hypot(dx, dz) or 1.0
                return dz / length, -dx / length
            n1, n2 = inward(prev, cur), inward(cur, nxt)
            nx, nz = n1[0] + n2[0], n1[1] + n2[1]
            length = math.hypot(nx, nz) or 1.0
            vertex = len(arrays["vertices"])
            arrays["vertices"].append((cur[0], cur[1], poly.height(cur[0], cur[1]), nx / length, nz / length))
            j, node = corners[k][2], corners[k][3]
            arrays["corners"].append((j, vertex))
            if node is not None:
                arrays["sub_nodes"].append((node, k, i, j))
        if m > 255:
            raise NavError("a navigation area has more than 255 corners")
        height_tree = len(arrays["height_trees"])
        eq = plane_index[tuple(round(v, 5) for v in poly.plane)]
        arrays["height_trees"].append((~eq, ~eq, 0.0, 0.0, 0.0))
        arrays["components"].append((m, len(arrays["sub_nodes"]) - first_sub, 0, 0, 0, 0, first_corner, first_sub,
                                     -1, height_tree, PF4_FILL16))
    if doorways:
        door_nav.connect(arrays, doorways)
    xs = [v[0] for v in arrays["vertices"]]
    zs = [v[1] for v in arrays["vertices"]]
    hs = [v[2] for v in arrays["vertices"]]
    arrays["graphs"] = [(len(arrays["nodes"]), len(arrays["vertices"]), len(polys), 0, PF4_FILL16 - 0x10000, 0, 0, 0,
                         0, 0, 0, len(arrays["plane_equations"]), min(xs), min(hs) - bbox_margin, min(zs), max(xs),
                         max(hs) + bbox_margin, max(zs))]
    for name, count in (("split_trees", len(arrays["split_trees"])), ("vertices", len(arrays["vertices"])),
                        ("corners", len(arrays["corners"]))):
        if count > 32767:
            raise NavError(f"too many navigation {name} ({count})")
    return gms.Pathfinder(arrays, 0), polys


def _centre(poly):
    n = len(poly.points)
    return tuple(round(sum(p[c] for p in poly.points) / n) for c in range(3))


def locate(polys, x, y, z, height_tolerance=120.0):
    """(component, height) of the area under (x, y, z), or (-1, None)."""
    best = (-1, None)
    for i, poly in enumerate(polys):
        if poly.contains(x, z):
            h = poly.height(x, z)
            if abs(h - y) <= height_tolerance and (best[1] is None or abs(h - y) < abs(best[1] - y)):
                best = (i, h)
    return best


def get_component(pf, x, z, y=None):
    """GetComponent on the built split tree(s), as the engine walks them."""
    trees = pf.arrays["split_trees"]
    graphs = pf.arrays["graphs"]
    if len(graphs) <= 1 and y is None:
        index = graphs[0][9] if graphs else 0
        while True:
            side0, side1, a, b, c = trees[index]
            side = side1 if a * x + b * z >= c else side0
            if side < 0:
                return -2 - side
            index = side
    best_comp = -1
    best_dist = float("inf")
    for graph in graphs:
        if not (graph[12] <= x <= graph[15] and graph[14] <= z <= graph[17]):
            continue
        index = graph[9]
        if index < 0:
            continue
        while index >= 0:
            side0, side1, a, b, c = trees[index]
            index = side1 if a * x + b * z >= c else side0
        if index < -1:
            comp = -2 - index
            if y is None:
                return comp
            dist = abs(component_height(pf, comp, x, z) - y)
            if dist < best_dist:
                best_dist = dist
                best_comp = comp
    return best_comp


def component_height(pf, comp, x, z):
    return height_from_arrays(pf.arrays, comp, x, z)


def height_from_arrays(arrays, comp, x, z):
    first = arrays["components"][comp][9]
    if first < 0:
        return 0.0
    node = 0
    while True:
        node += first
        s0, s1, a, b, c = arrays["height_trees"][node]
        code = s1 if c <= a * x + b * z else s0
        if code < 0:
            break
        node = code
    a, b, c = arrays["plane_equations"][~code]
    return a * x + b * z + c


def connected(pf):
    """Components reachable from component 0 through corner neighbours and cross-graph links."""
    comps = pf.arrays["components"]
    corners = pf.arrays["corners"]
    nodes = pf.arrays["nodes"]
    links = pf.arrays["links"]
    graphs = pf.arrays["graphs"]
    sub_nodes = pf.arrays["sub_nodes"]
    seen = {0}
    todo = [0]
    while todo:
        c = todo.pop()
        n, n_sub, first_c, first_sub = comps[c][0], comps[c][1], comps[c][6], comps[c][7]
        for k in range(n):
            j = corners[first_c + k][0]
            if j >= 0 and j not in seen:
                seen.add(j)
                todo.append(j)
        for s in range(n_sub):
            nidx = sub_nodes[first_sub + s][0]
            node = nodes[nidx]
            for li in range(max(0, node[3]), max(0, node[4])):
                lk = links[li]
                tg = graphs[lk[2]]
                target_node = nodes[tg[5] + lk[1]]
                tc = target_node[5]
                if tc >= 0 and tc not in seen:
                    seen.add(tc)
                    todo.append(tc)
    return seen
