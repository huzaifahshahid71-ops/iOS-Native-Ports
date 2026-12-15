import hashlib
import json
import re
import uuid

from tools.port import disc
from tools.port.editor.missions import archive_for, mission_info, valid_mission

ARCHIVE = "SCENES/M01/M01_MAIN.ZIP"
BASE_HASH = "501ac606ce1dbed671ee14c5d78985aca999c91ac1ec8a6696c654f1f091d2ea"


def disc_signature(iso, mission="M01"):
    with open(iso, "rb") as source:
        return hashlib.sha256(disc.read_file(source, archive_for(mission))).hexdigest()


def valid_id(value):
    return isinstance(value, str) and re.fullmatch("[0-9a-f]{32}", value) is not None


def valid_title(value):
    return (isinstance(value, str) and bool(value.strip()) and value.isprintable() and
            len(value.encode("utf-8", errors="surrogatepass")) <= 90 and
            all(not 0xd800 <= ord(c) <= 0xdfff for c in value))


def validate_metadata(project):
    if project.get("mode", "campaign-patch") not in ("campaign-patch", "new-world"):
        raise ValueError("Choose a campaign-patch or new-world project.")
    mission = project.get("mission", "M01")
    if not valid_mission(mission):
        raise ValueError("Choose a supported campaign mission.")
    expected_archive = archive_for(mission)
    if "base" in project:
        base = project["base"]
        if (not isinstance(base, dict) or base.get("archive") != expected_archive or
                not isinstance(base.get("sha256"), str) or not re.fullmatch("[0-9a-f]{64}", base["sha256"])):
            raise ValueError("The project needs its mission archive and SHA-256 fingerprint.")
    if "title" in project and not valid_title(project["title"]):
        raise ValueError("Use a printable mission title of 1 to 90 UTF-8 bytes.")
    if "projectId" in project and not valid_id(project["projectId"]):
        raise ValueError("The project ID must be 32 lower-case hexadecimal characters.")
    seen = set()
    for item in project["objects"]:
        if not isinstance(item, dict) or "id" not in item:
            continue
        identity = item["id"]
        if not valid_id(identity) or identity in seen:
            raise ValueError("Each authored instance needs its own 32-character ID.")
        seen.add(identity)


def authoring_project(project, title, new_identity=False, base_hash=None):
    mission = project.get("mission", "M01")
    info = mission_info(mission)
    key = project.get("projectId")
    if new_identity:
        key = uuid.uuid4().hex
    elif not key:
        old = json.dumps(project, ensure_ascii=True, sort_keys=True, separators=(",", ":"))
        key = uuid.uuid5(uuid.NAMESPACE_URL, f"openblood:{mission}:" + old).hex
    objects = []
    for i, item in enumerate(project["objects"]):
        identity = item.get("id") or uuid.uuid5(uuid.UUID(key), str(i)).hex
        objects.append(dict(item, id=identity))
    default_title = "Untitled vineyard" if mission == "M01" else f"Untitled {info['title']}"
    default_base = dict(archive=info["archive"], sha256=base_hash or BASE_HASH)
    result = dict(project, version=2, mode=project.get("mode", "campaign-patch"), projectId=key,
                  title=project.get("title") or (title if valid_title(title) else default_title),
                  objects=objects)
    if "base" in project or mission == "M01" or base_hash:
        result["base"] = project.get("base", default_base)
    return result


def release_names(project):
    key = project["projectId"]
    if not valid_id(key):
        raise ValueError("Choose a project with a valid ID.")
    if project.get("mode") == "new-world":
        code = "G" + key[:4].upper()
        return dict(mod_id="openblood.editor." + key, level_id="level_" + key, title=project["title"],
                    code=code, scene=f"{code}/{code}_main", archive=f"SCENES/{code}/{(code + '_MAIN')[:8]}.ZIP")
    mission = project.get("mission", "M01")
    stem = "E" + key[:7].upper()
    return dict(mod_id="openblood.editor." + key, level_id="level_" + key, title=project["title"],
                stem=stem, mission_slot=mission, scene=f"{mission}/{stem}_main",
                archive=f"SCENES/{mission}/{stem}.ZIP")
