"""Attribute decompilation targets using source provenance, not function names."""

import json
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
CATEGORIES = ("game", "sdk", "runtime", "third_party", "unclassified")


def load_scope(path=ROOT / "tools/config/decomp-scope.json"):
    scope = json.loads(Path(path).read_text())
    if scope["version"] != 2:
        raise ValueError("Unsupported decompilation scope version")
    for key in ("source_prefixes", "dependency_origin_prefixes"):
        if not set(scope[key]) <= set(CATEGORIES):
            raise ValueError("Unknown decompilation scope category")
    if not set(scope.get("function_overrides", {}).values()) <= set(CATEGORIES):
        raise ValueError("Unknown function override category")
    return scope


def normalize_origin(path):
    path = (path or "").replace("\\", "/").lower()
    path = re.sub(r"^z:/+code/+", "", path)
    return "/".join(part for part in path.split("/") if part not in ("", ".", ".."))


def dependency_origin(origin, scope):
    for category, prefixes in scope["dependency_origin_prefixes"].items():
        if any(origin.startswith(prefix.lower()) for prefix in prefixes):
            return category
    return None


def source_category(source, scope):
    for category, prefixes in scope["source_prefixes"].items():
        if any(source.lower().startswith(prefix.lower()) for prefix in prefixes):
            return category
    return "unclassified"


def classify_object(name, scope):
    origin = normalize_origin(name)
    category = dependency_origin(origin, scope)
    if category:
        return category
    # These flat object records were reviewed through their sce*/SIF/kernel/
    # MPEG symbols. Do not classify every new top-level object as Sony code.
    if origin in scope["sdk_objects"]:
        return "sdk"
    return source_category("src/" + origin, scope)


def classify_function(row, scope):
    if row["kind"] != "function":
        return "layout"
    override = scope.get("function_overrides", {}).get(row["id"])
    if override:
        return override
    # A standard-library inline function can live in a game translation unit.
    # Prefer its recorded definition path when that identifies a dependency.
    category = dependency_origin(normalize_origin(row.get("debug_path")), scope)
    if category:
        return category
    if "object" in row:
        return classify_object(row["object"], scope)
    return source_category(row["source"], scope)
