import heapq
import math

from tools.port.editor.patrol import floor_hit
from tools.port.editor.walkable import cut_floors
from tools.port.scene import navmesh


def exit_routes(nodes, groups, first_link, links, exits, first_sub):
    incoming = [[] for node in nodes]
    for entries in groups:
        for u, _, _, _ in entries:
            for j, (v, _, _, _) in enumerate(entries):
                if u != v:
                    cost = math.dist(nodes[u][:2], nodes[v][:2])
                    incoming[v].append((u, cost, first_sub + j))
        first_sub += len(entries)
    for u, node in enumerate(nodes):
        for index in range(node[3], node[4]):
            if index >= first_link:
                link = links[index - first_link]
                incoming[link[1]].append((u, link[0], -2 - index))
    table = [(-1,)] * (len(nodes) * exits * 2)
    for target in range(exits):
        distance = {target: 0}
        parent = {target: -1}
        queue = [(0, target)]
        while queue:
            length, v = heapq.heappop(queue)
            if length != distance[v]:
                continue
            for u, cost, via in incoming[v]:
                candidate = length + cost
                if candidate >= distance.get(u, math.inf):
                    continue
                distance[u], parent[u] = candidate, via
                heapq.heappush(queue, (candidate, u))
        if len(distance) != len(nodes):
            raise ValueError("A wall disconnects a vineyard navigation exit. Keep a walkable route to every original exit.")
        for u, cost in distance.items():
            at = (u * exits + target) * 2
            if cost > 32767:
                raise ValueError("The detour to a vineyard navigation exit is too long.")
            table[at:at + 2] = [(round(cost),), (parent[u],)]
    return table


def approach_nodes(table, nodes, exits, first_sub):
    via = {}
    extra_subs = []
    original_count = len(nodes)
    for u in range(original_count):
        row = u * exits * 2
        entries = table[row:row + exits * 2]
        for target in range(exits):
            parent = entries[2 * target + 1][0]
            if parent >= -1:
                continue
            if parent not in via:
                idx = len(nodes)
                node = nodes[u]
                nodes.append((*node[:3], 0, 0, *node[5:]))
                via[parent] = first_sub + len(extra_subs)
                extra_subs.append((idx, -1, node[5], -1))
                table.extend(entries)
            table[row + 2 * target + 1] = (via[parent],)
    return extra_subs


def boundary_edges(arrays, first, count):
    for index in range(first, first + count):
        component = arrays["components"][index]
        corners = arrays["corners"][component[6]:component[6] + component[0]]
        for j, (other, vertex) in enumerate(corners):
            if other < 0:
                end = corners[(j + 1) % len(corners)][1]
                yield index, j, other, arrays["vertices"][vertex][:2], arrays["vertices"][end][:2]


def stock_crossings(original, graph, local):
    edges = list(boundary_edges(local, 0, len(local["components"])))
    retained = {}
    for source, i, other, p, q in boundary_edges(original, graph[7], graph[2]):
        if other == -1:
            continue
        matches = [(c, k) for c, k, _, a, b in edges if math.dist(p, a) < 1.5 and math.dist(q, b) < 1.5]
        if len(matches) != 1:
            raise ValueError("The edited floor changes an original vineyard crossing. Leave its full edge clear.")
        c, k = matches[0]
        retained[source, i] = (c, k, -2 - other, p, q)
    return retained


def replace_graph(pf, number, triangles, crossings):
    original = pf.arrays
    graph = list(original["graphs"][number])
    built, polygons = navmesh.build(triangles, doorways=crossings)
    local = built.arrays
    exits = graph[3]
    first_component = graph[7]
    after = first_component + graph[2]
    shift = len(polygons) - graph[2]
    offset = {name: len(rows) for name, rows in original.items()}
    retained = stock_crossings(original, graph, local)
    nodes = []
    groups = [[] for poly in polygons]
    for i, node in enumerate(original["nodes"][graph[5]:graph[5] + exits]):
        comp = navmesh.get_component(built, node[0], node[1])
        if comp < 0:
            raise ValueError("A wall covers an original vineyard navigation exit. Move the wall away from that exit.")
        for li in range(node[3], node[4]):
            link = original["links"][li]
            if link[3] == 1:
                match = retained.get((node[5], link[4]))
                if not match:
                    raise ValueError("Could not identify the original vineyard exit edge.")
                comp, divider = match[:2]
                original["links"][li] = (*link[:4], divider, *link[5:])
        nodes.append((*node[:5], comp, number))
        groups[comp].append((i, -1, comp, -1))
    first_link = offset["links"]
    for x, z, height, start, end, comp, _ in local["nodes"]:
        nodes.append((x, z, height, start + first_link, end + first_link, comp, number))
    for node, divider, source, dest in local["sub_nodes"]:
        groups[source].append((node + exits, divider, source, dest))
    links = [(cost, dest + exits, number, style, action, mask, padding, controller)
             for cost, dest, _, style, action, mask, padding, controller in local["links"]]
    distances = exit_routes(nodes, groups, first_link, links, exits, offset["sub_nodes"])
    first_approach = offset["sub_nodes"] + sum(len(group) for group in groups)
    approaches = approach_nodes(distances, nodes, exits, first_approach)
    if offset["exit_dists"] + len(distances) > 65535:
        raise ValueError("The edited vineyard navigation exceeds the exit distance table size.")
    def shifted(c):
        if c >= after:
            return c + shift
        if c >= first_component:
            return first_component + min(c - first_component, len(polygons) - 1)
        return c
    def leaf(side):
        return -2 - shifted(-2 - side) if side < -1 else side
    original["split_trees"] = [(leaf(a), leaf(b), *eq) for a, b, *eq in original["split_trees"]]
    original["nodes"] = [(*node[:5], shifted(node[5]), node[6]) for node in original["nodes"]]
    remapped = [(shifted(c) if c >= -1 else -2 - shifted(-2 - c), v) for c, v in original["corners"]]
    for source, i, other, p, q in boundary_edges(original, 0, len(original["components"])):
        target = -2 - other
        if first_component <= target < after:
            match = next((c for (old, _), (c, _, dest, a, b) in retained.items()
                          if old == target and dest == source and math.dist(p, b) < 2 and math.dist(q, a) < 2), None)
            if match is None:
                raise ValueError("Could not reconnect a neighbouring vineyard floor to its original exit.")
            at = original["components"][source][6] + i
            remapped[at] = (-2 - first_component - match, remapped[at][1])
    original["corners"] = remapped
    original["sub_nodes"] = [(n, d, shifted(c), shifted(t)) for n, d, c, t in original["sub_nodes"]]
    for i in range(number + 1, len(original["graphs"])):
        g = list(original["graphs"][i])
        g[7] += shift
        original["graphs"][i] = tuple(g)
    def absolute(c):
        return c + first_component if c >= 0 else c
    def branch(side):
        if side >= 0:
            return side + offset["split_trees"]
        return side - first_component if side < -1 else -1
    original["split_trees"].extend((branch(a), branch(b), *eq) for a, b, *eq in local["split_trees"])
    original["plane_equations"].extend(local["plane_equations"])
    original["height_trees"].extend((a - offset["plane_equations"], b - offset["plane_equations"], *eq)
                                    for a, b, *eq in local["height_trees"])
    original["vertices"].extend(local["vertices"])
    new_corners = [(absolute(c), v + offset["vertices"]) for c, v in local["corners"]]
    for c, divider, dest, _, _ in retained.values():
        at = local["components"][c][6] + divider
        new_corners[at] = (-2 - shifted(dest), new_corners[at][1])
    original["corners"].extend(new_corners)
    original["nodes"].extend((*n[:5], absolute(n[5]), number) for n in nodes)
    original["links"].extend(links)
    components = []
    for i, row in enumerate(local["components"]):
        c = list(row)
        c[1], c[5] = len(groups[i]), number
        c[6] += offset["corners"]
        c[7] = len(original["sub_nodes"])
        c[9] += offset["height_trees"]
        components.append(tuple(c))
        original["sub_nodes"].extend((n + offset["nodes"], d, absolute(s), absolute(t)) for n, d, s, t in groups[i])
    original["sub_nodes"].extend((n + offset["nodes"], d, absolute(s), absolute(t)) for n, d, s, t in approaches)
    original["components"][first_component:after] = components
    graph[0], graph[2], graph[5] = len(nodes), len(components), offset["nodes"]
    graph[8], graph[9] = offset["exit_dists"], offset["split_trees"]
    graph[10], graph[11] = offset["height_trees"], len(local["plane_equations"])
    original["graphs"][number] = tuple(graph)
    original["exit_dists"].extend(distances)
    if any(len(rows) >= 32767 for name, rows in original.items() if name != "exit_dists"):
        raise ValueError("The edited vineyard navigation exceeds the scene index limit.")


def fit_doors(pf, panels, solids):
    from tools.port.editor.variant import navigation_surfaces
    groups = {}
    for door in panels:
        hit = floor_hit(pf.arrays, *door["center"])
        if hit is None or abs(hit[0] - door["center"][1]) > 80:
            raise ValueError(f'{door["name"]} needs a walkable floor at its opening.')
        groups.setdefault(hit[1], []).append(door)
    surfaces = navigation_surfaces(pf)
    for number in sorted(groups, reverse=True):
        graph = pf.arrays["graphs"][number]
        polygons = surfaces[graph[7]:graph[7] + graph[2]]
        triangles = [(p[0], p[i], p[i + 1]) for p in polygons for i in range(1, len(p) - 1)]
        replace_graph(pf, number, cut_floors(triangles, solids), groups[number])
