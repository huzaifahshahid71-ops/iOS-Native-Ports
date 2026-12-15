import heapq
import math

from tools.port.scene import navmesh


def floor_hit(arrays, x, y, z):
    found = None
    for number, graph in enumerate(arrays["graphs"]):
        if not (graph[12] <= x <= graph[15] and graph[14] <= z <= graph[17]):
            continue
        index = graph[9]
        if index < 0:
            continue
        while index >= 0:
            left, right, a, b, c = arrays["split_trees"][index]
            index = right if a * x + b * z >= c else left
        if index == -1:
            continue
        height = navmesh.height_from_arrays(arrays, -2 - index, x, z)
        if found is None or abs(height - y) < abs(found[0] - y):
            found = (height, number, -2 - index)
    return found


def floor_at(arrays, x, y, z):
    hit = floor_hit(arrays, x, y, z)
    return hit[0] if hit else None


def local_point(solid, point):
    dx, dz = point[0] - solid["x"], point[2] - solid["z"]
    angle = math.radians(solid["yaw"])
    return dx * math.cos(angle) + dz * math.sin(angle), dz * math.cos(angle) - dx * math.sin(angle)


def cuts(solid, start, end, clearance=30):
    if min(start[1], end[1]) > solid["y"] + solid["height"] + 25 or max(start[1], end[1]) < solid["y"] - 90:
        return False
    a, b = local_point(solid, start), local_point(solid, end)
    enter, leave = 0, 1
    for axis, extent in enumerate((solid["length"] / 2 + clearance, solid["width"] / 2 + clearance)):
        step = b[axis] - a[axis]
        if abs(step) < 1e-7:
            if abs(a[axis]) >= extent:
                return False
        else:
            t0, t1 = (-extent - a[axis]) / step, (extent - a[axis]) / step
            enter, leave = max(enter, min(t0, t1)), min(leave, max(t0, t1))
    return enter < leave


def detour(arrays, start, end, solids, cancelled=None):
    direct = [s for s in solids if cuts(s, start, end)]
    if not direct:
        return [end]
    margins = []
    for solid in solids:
        clearance = 230
        for point in (start, end):
            x, z = local_point(solid, point)
            clearance = min(clearance, max(abs(x) - solid["length"] / 2, abs(z) - solid["width"] / 2) - 1)
        margins.append(max(30, clearance))
    candidates = [start, end]
    for solid in solids:
        if all(math.hypot(solid["x"] - s["x"], solid["z"] - s["z"]) >
               math.hypot(s["length"], s["width"]) + math.hypot(solid["length"], solid["width"]) + 150 for s in direct):
            continue
        angle = math.radians(solid["yaw"])
        for u, v in ((-1,-1), (1,-1), (1,1), (-1,1)):
            dx, dz = u * (solid["length"] / 2 + 300), v * (solid["width"] / 2 + 300)
            x = solid["x"] + dx * math.cos(angle) - dz * math.sin(angle)
            z = solid["z"] + dx * math.sin(angle) + dz * math.cos(angle)
            y = floor_at(arrays, x, solid["y"], z)
            if y is not None and abs(y - solid["y"]) < 100:
                candidates.append([x, y, z])
    queue = [(0, 0)]
    distance = {0: 0}
    parent = {}
    while queue:
        cost, index = heapq.heappop(queue)
        if index == 1:
            points = []
            while index:
                points.append(candidates[index])
                index = parent[index]
            return points[::-1]
        if cost != distance[index]:
            continue
        a = candidates[index]
        for j, b in enumerate(candidates):
            if cancelled and cancelled.is_set():
                raise InterruptedError
            new_cost = cost + math.dist(a, b)
            if new_cost >= distance.get(j, math.inf) or any(cuts(s, a, b, margin) for s, margin in zip(solids, margins)):
                continue
            steps = max(1, math.ceil(math.dist(a, b) / 50))
            for k in range(1, steps):
                x, y, z = (a[n] + (b[n] - a[n]) * k / steps for n in range(3))
                floor = floor_at(arrays, x, y, z)
                if floor is None or abs(floor - y) > 90:
                    break
            else:
                distance[j] = new_cost
                parent[j] = index
                heapq.heappush(queue, (new_cost, j))
    raise ValueError("A patrol is blocked. Leave space around the wall or move the patrol point.")
