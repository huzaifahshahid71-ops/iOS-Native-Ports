"""Coordinate, rotation, and scale conversions between Blender, glTF, and Glacier.

Conventions:
- Blender: metres, Z-up, right-handed.
- glTF: metres, Y-up, right-handed. Blender's glTF exporter maps (bx, by, bz) -> (bx, bz, -by).
- Glacier (Hitman: Blood Money): centimetres, Y-up, Z-flipped relative to glTF.
  gltf_level.py maps glTF (gx, gy, gz) -> Glacier (gx * 100, gy * 100, -gz * 100).

Composing Blender -> glTF -> Glacier gives the exact identity:
    Glacier (x, y, z) = (bx * 100, bz * 100, by * 100)
    Blender (bx, by, bz) = (x / 100, z / 100, y / 100)

Yaw conventions:
- gltf_level markers (start, actor_*, route_*, object_*) face local +Y in Blender
  (local -Z in glTF), so at Blender euler Z = 0, Glacier yaw = 180 deg:
      marker_yaw_deg = wrap_deg(deg(rz) + 180)
      blender_rz_rad = rad(marker_yaw_deg - 180)
- PS2 mesh/door instances exported via viewport.py rotate directly around glTF +Y
  (= Blender +Z) by Glacier yaw with no 180 deg offset:
      ps2_yaw_deg = wrap_deg(deg(rz))
      blender_rz_rad = rad(ps2_yaw_deg)
"""

from __future__ import annotations

import math

UNITS_PER_METRE = 100.0


def wrap_deg(angle: float) -> float:
    """Wrap degrees to (-180, 180]."""
    a = (angle + 180.0) % 360.0 - 180.0
    return 180.0 if a <= -180.0 else a


def blender_to_glacier(p) -> tuple[float, float, float]:
    """Convert Blender (x, y, z) metres -> Glacier (x, y, z) centimetres."""
    return (
        float(p[0]) * UNITS_PER_METRE,
        float(p[2]) * UNITS_PER_METRE,
        float(p[1]) * UNITS_PER_METRE,
    )


def glacier_to_blender(p) -> tuple[float, float, float]:
    """Convert Glacier (x, y, z) centimetres -> Blender (x, y, z) metres."""
    return (
        float(p[0]) / UNITS_PER_METRE,
        float(p[2]) / UNITS_PER_METRE,
        float(p[1]) / UNITS_PER_METRE,
    )


def blender_vec_to_glacier(v) -> tuple[float, float, float]:
    """Convert a direction/offset vector from Blender to Glacier axes (no unit scaling)."""
    return (float(v[0]), float(v[2]), float(v[1]))


def glacier_vec_to_blender(v) -> tuple[float, float, float]:
    """Convert a direction/offset vector from Glacier to Blender axes (no unit scaling)."""
    return (float(v[0]), float(v[2]), float(v[1]))


def blender_to_gltf_pos(p) -> tuple[float, float, float]:
    """Convert Blender (x, y, z) metres -> glTF (x, y, z) metres."""
    return (float(p[0]), float(p[2]), -float(p[1]))


def glacier_to_gltf_pos(p) -> tuple[float, float, float]:
    """Convert Glacier (x, y, z) centimetres -> glTF (x, y, z) metres."""
    return (
        float(p[0]) / UNITS_PER_METRE,
        float(p[1]) / UNITS_PER_METRE,
        -float(p[2]) / UNITS_PER_METRE,
    )


def marker_glacier_yaw_from_blender_rz(rz_rad: float) -> float:
    """Glacier yaw (degrees) for a marker facing local +Y in Blender."""
    return round(wrap_deg(math.degrees(rz_rad) + 180.0), 3)


def marker_blender_rz_from_glacier_yaw(yaw_deg: float) -> float:
    """Blender Z rotation (radians) for a marker facing local +Y in Blender."""
    return math.radians(wrap_deg(yaw_deg - 180.0))


def ps2_glacier_yaw_from_blender_rz(rz_rad: float) -> float:
    """Glacier yaw (degrees) for an imported PS2 door/prop node."""
    return round(wrap_deg(math.degrees(rz_rad)), 3)


def ps2_blender_rz_from_glacier_yaw(yaw_deg: float) -> float:
    """Blender Z rotation (radians) for an imported PS2 door/prop node."""
    return math.radians(wrap_deg(yaw_deg))


def blender_yaw_from_matrix(mat4) -> float:
    """Extract world-space Z rotation (radians) of a Blender object's local +Y axis."""
    # Local +Y column in Blender 4x4 matrix is column 1: (mat[0][1], mat[1][1])
    yx = float(mat4[0][1])
    yy = float(mat4[1][1])
    if abs(yx) < 1e-9 and abs(yy) < 1e-9:
        return 0.0
    # When rz = 0, local +Y = (0, 1); atan2(-yx, yy) = 0.
    return math.atan2(-yx, yy)


def marker_yaw_from_object(obj) -> float:
    """Return Glacier yaw (degrees) for a Blender object whose forward is local +Y."""
    return marker_glacier_yaw_from_blender_rz(blender_yaw_from_matrix(obj.matrix_world))


def ps2_yaw_from_object(obj) -> float:
    """Return Glacier yaw (degrees) for an imported PS2 door/prop object."""
    return ps2_glacier_yaw_from_blender_rz(blender_yaw_from_matrix(obj.matrix_world))


def glacier_forward_from_yaw(yaw_deg: float) -> tuple[float, float, float]:
    """Glacier forward unit vector (x, 0, z) matching gltf_level.yaw_of."""
    rad = math.radians(yaw_deg)
    return (math.sin(rad), 0.0, -math.cos(rad))


def blender_forward_from_yaw(yaw_deg: float) -> tuple[float, float, float]:
    """Blender forward unit vector (bx, by, 0) for a Glacier yaw angle."""
    gx, _, gz = glacier_forward_from_yaw(yaw_deg)
    return (gx, gz, 0.0)


def sandbox_yaw_from_object(obj) -> float:
    """Return sandbox.lua yaw (degrees: fx=cos, fz=sin) for a Blender object facing local +Y."""
    mat = obj.matrix_world
    yx = float(mat[0][1])
    yy = float(mat[1][1])
    if abs(yx) < 1e-9 and abs(yy) < 1e-9:
        return 90.0
    return round(wrap_deg(math.degrees(math.atan2(yy, yx))), 3)


def sandbox_blender_forward_from_yaw(yaw_deg: float) -> tuple[float, float, float]:
    """Blender forward unit vector (bx, by, 0) matching sandbox.lua (fx=cos, fz=sin)."""
    rad = math.radians(yaw_deg)
    return (math.cos(rad), math.sin(rad), 0.0)


def spot_yaw_pitch_from_object(obj) -> tuple[float, float]:
    """Return (yaw_deg, pitch_deg) for a Blender SPOT light (pointing along local -Z) matching lighting.py."""
    mat = obj.matrix_world
    # Local -Z column in Blender 4x4 matrix is negative column 2
    bx = -float(mat[0][2])
    by = -float(mat[1][2])
    bz = -float(mat[2][2])
    length = math.sqrt(bx * bx + by * by + bz * bz)
    if length < 1e-9:
        return (0.0, 90.0)
    # Glacier (dx, dy, dz) = (bx, bz, by) / length
    dx, dy, dz = bx / length, bz / length, by / length
    pitch = math.degrees(math.asin(max(-1.0, min(1.0, -dy))))
    if abs(dx) < 1e-7 and abs(dz) < 1e-7:
        yaw = marker_yaw_from_object(obj)
    else:
        yaw = wrap_deg(math.degrees(math.atan2(dx, -dz)))
    return (round(yaw, 3), round(max(-90.0, min(90.0, pitch)), 3))
