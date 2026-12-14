import tempfile
from pathlib import Path

from tools.port.editor import catalog
from tools.port.editor.mission_logic import lua_table

ITEMS = {
    "Guest invitation": "Item_PartyInvitation_01",
    "Hotel keycard 704": "Item_KeyCard_Room_704",
    "Hotel keycard 705": "Item_KeyCard_Room_705",
    "Coin": "Item_Coin_01",
    "Binoculars": "Equip_Binoculars_01",
    "Radio": "Item_Radio_01",
}
OUTFITS = {
    "Suit": "HitmanTemplate",
    "Vineyard guard": "Clothbundles!HMAS_ChileanGuard_01",
    "Chilean militia": "Clothbundles!HMAS_SoldierChileanMilitia_01",
    "Winery worker": "Clothbundles!HMAS_DrugLabWorker_01",
    "Television crew": "Clothbundles!HMAS_TVCrewMale_01",
}


def items(project):
    return [o for o in project["objects"] if o["kind"] == "Pickup"]


def validate_choice(record, field, choices, message):
    value = record.get(field)
    if not isinstance(value, str) or value not in choices:
        raise ValueError(f"Choose {message} for {record.get('name', 'the action')}.")


def resolve_item(label):
    return ITEMS.get(label, label)


def resolve_outfit(label):
    return OUTFITS.get(label, label)


def conditions(item):
    result = {}
    if "requiredItem" in item:
        result.update(requiredItem=resolve_item(item["requiredItem"]), itemLabel=item["requiredItem"])
    if "requiredOutfit" in item:
        label = item["requiredOutfit"]
        template = resolve_outfit(label)
        result.update(requiredOutfit=template if label == "Suit" else (template[:-2] if template.endswith(("_01", "_02")) else template), outfitLabel=label)
    return result


def script(project):
    records = [dict(id=o["id"], x=o["x"], y=o["y"], z=o["z"], yaw=o["yaw"], template=resolve_item(o["pickup"])) for o in items(project)]
    body = Path(__file__).with_name("pickups.lua").read_text(encoding="utf-8")
    return "local pickups = " + lua_table(records) + "\n" + body


def preview_files(iso, cache):
    from tools.port.editor.doors import preview_files as door_models
    from tools.port.editor.project import disc_signature
    from tools.port.editor.variant import read_scene
    from tools.port.scene import build_scene as scene, prm

    files = door_models(iso, cache)
    directory = cache / "pickup-models-v2" / disc_signature(iso)
    directory.mkdir(parents=True, exist_ok=True)
    models = {label: directory / (template + ".glb") for label, template in ITEMS.items()}
    if not all(path.is_file() for path in models.values()):
        b = read_scene(iso)
        nodes = {n.name: n for _, n in b.root.walk() if scene.class_of(n) == "ZHM3ItemTemplate" and n.name in ITEMS.values()}
        dump = prm.as_dump(b.prims)
        with tempfile.TemporaryDirectory(dir=directory) as tmp:
            for name, path in models.items():
                template = nodes.get(ITEMS[name])
                parts = []
                if template:
                    for ground in template.children:
                        if ground.compiled.prim:
                            parts.extend(catalog.mesh_parts(b, ground, dump))
                if not parts:
                    raise ValueError(f"This disc has no ground model for {name}.")
                model = Path(tmp) / path.name
                catalog.write_mesh(b, name, parts, model)
                model.replace(path)
    return {**files, **{"pickup:" + label: path for label, path in models.items()}}
