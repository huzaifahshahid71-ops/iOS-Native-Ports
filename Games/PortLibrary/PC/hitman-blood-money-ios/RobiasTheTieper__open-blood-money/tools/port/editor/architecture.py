import math


def validate_opening(item):
    opening = item.get("opening")
    if opening is None:
        return
    name = item["name"]
    if item["kind"] != "Wall" or not isinstance(opening, dict):
        raise ValueError(f"{name} needs a wall for its opening.")
    for field in ("width", "height", "offset"):
        value = opening.get(field)
        if type(value) not in (int, float) or abs(value) > 5000 or not math.isfinite(value):
            raise ValueError(f"{name} has an invalid opening {field}.")
    width, height, offset = opening["width"], opening["height"], opening["offset"]
    if width < 90 or width + 2 * abs(offset) > item["length"] - 10:
        raise ValueError(f"{name} needs a passage at least 90 cm wide and 5 cm of wall on each side.")
    if height < 190 or height > item["height"] or 0 < item["height"] - height < 5:
        raise ValueError(f"{name} needs a passage at least 190 cm high. Leave 5 cm above it or use the full wall height.")


def wall_parts(item):
    opening = item.get("opening")
    if not opening:
        return [("", item)]
    length, height = item["length"], item["height"]
    width, top, offset = opening["width"], opening["height"], opening["offset"]
    left = offset - width / 2
    right = offset + width / 2
    spans = [("_Left", -length / 2, left, 0, height), ("_Right", right, length / 2, 0, height)]
    if top < height:
        spans.append(("_Lintel", left, right, top, height))
    angle = math.radians(item["yaw"])
    parts = []
    for suffix, lo, hi, bottom, ceiling in spans:
        center = (lo + hi) / 2
        part = dict(item, x=item["x"] + center * math.cos(angle), z=item["z"] + center * math.sin(angle),
                    y=item["y"] + bottom, length=hi - lo, height=ceiling - bottom)
        del part["opening"]
        parts.append((suffix, part))
    return parts


def blocks_navigation(item):
    return item["kind"] in ("Wall", "Crate") or item["kind"] == "Prop" and item.get("collision", "solid") == "solid"
