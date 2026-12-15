"""Open Blood Money Level Editor — Blender 4.2+ Extension."""

from __future__ import annotations

from . import (
    builder_campaign,
    builder_custom,
    external_wizard,
    ops_create,
    overlays,
    panels,
    props,
    repo_bridge,
)

bl_info = {
    "name": "Open Blood Money Level Editor",
    "author": "Open Blood Money",
    "version": (0, 1, 0),
    "blender": (4, 2, 0),
    "location": "View3D > Sidebar > Open Blood Money",
    "description": "Create, port, and edit Hitman: Blood Money (Glacier) levels directly in Blender",
    "category": "Import-Export",
}

MODULES = (
    props,
    ops_create,
    external_wizard,
    builder_custom,
    builder_campaign,
    overlays,
    panels,
)


def register():
    try:
        repo_bridge.ensure_sys_path()
    except Exception:
        pass
    for mod in MODULES:
        mod.register()


def unregister():
    for mod in reversed(MODULES):
        mod.unregister()
