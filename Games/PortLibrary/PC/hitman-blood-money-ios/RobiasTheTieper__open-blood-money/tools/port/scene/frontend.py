"""Front-end scenes and menu pictures of a custom level: briefing, debriefing, newspaper.

A campaign mission has four scenes: its main scene and three front-end scenes, the
pre-mission briefing (`<M>/<M>_Premission`), the debriefing (`<M>/<M>_postmission`) and
the newspaper (`<M>/<M>_News`). A custom level with a `scene_code` gets its own row in the
level table (the port's launcher swaps it in, docs/modding/levels/front-end-scenes.md), so the
game asks for `<code>/<code>_Premission` and so on. This module writes those scenes from
the base mission's, with the level's text and pictures:

- text: the base level's LOC folder is copied to `<code>/`, the story parts of it are
  replaced (objectives, briefing, map names), the level title is set, and the newspaper's
  mission data and articles are the recipe's;
- pictures: menu pictures (`ZWINPIC`) are sprite arrays over textures; `paint_picture`
  puts our image into the texels those sprites show, in place, so no record moves;
- a third target picture: `add_picture_slot` turns an unused briefing graphic into
  `3Picture` (`ZHM3BriefingDetail::Setup` asks for `<objective>Picture`).

Nothing here adds or removes a geom, so the scenes' run-time references, collision trees,
light lists and room trees stay the disc's.
"""
import copy
import io
import re
import struct
import zipfile
from pathlib import Path

from tools.port.scene import build_scene, gms, loc, paint, prm, prp, tex

SPRITE = struct.Struct("<3f2f2f2fI")          # SSpriteArrayElementUV
FORMAT_NAMES = {tex.ZPF8888: "rgba32", tex.ZPFP256: "p8", tex.ZPFP16: "p4"}


# --------------------------------------------------------------------------- tree helpers

def find(root, suffix):
    """The node whose path ends with `suffix` (case-insensitive); it must be unique."""
    paths = build_scene.node_paths(root)
    want = suffix.lower()
    hits = [n for _, n in root.walk() if paths[id(n)].lower().endswith(want)]
    if len(hits) != 1:
        raise KeyError(f"{len(hits)} nodes end with {suffix}")
    return hits[0]


def rename(node, buf, name):
    """Gives a geom a new name: a new BUF string; the GMS record points at it."""
    while len(buf) % 16:
        buf.append(0)
    node.compiled.name_offset = len(buf)
    buf.extend(name.encode("latin-1") + b"\0")
    while len(buf) % 16:
        buf.append(0)
    node.name = name


def picture_of(node):
    """The ZWINPIC of a picture graphic: the node itself or its only ZWINPIC child."""
    if build_scene.class_of(node) == "ZWINPIC":
        return node
    pics = [c for c in node.children if build_scene.class_of(c) == "ZWINPIC"]
    if len(pics) != 1:
        raise ValueError(f"{node.name} has {len(pics)} pictures")
    return pics[0]


# --------------------------------------------------------------------------- pictures

class Sprite:
    def __init__(self, values, prim, texture_id):
        p, u, v, scale = values[0:3], values[3:5], values[5:7], values[7:9]
        self.left, self.top = p[0] - scale[0] / 2, -p[1] - scale[1] / 2
        self.width, self.height = scale[0], scale[1]
        self.u, self.v = (min(u), max(u)), (min(v), max(v))
        self.prim, self.texture_id = prim, texture_id


def pic_resource(prims, handle):
    """(sprite values, prim handles, arrays) of a PicResourcePrim block (ZWINPIC::SetPicResourcePrim)."""
    data = prims.data(handle)
    count = struct.unpack_from("<H", data, 0)[0]
    sprites = [SPRITE.unpack_from(data, 4 + SPRITE.size * i) for i in range(count)]
    off = 4 + SPRITE.size * count
    arrays = struct.unpack_from("<H", data, off)[0]
    handles = list(struct.unpack_from(f"<{arrays}I", data, off + 4))
    records = [struct.unpack_from("<3I", data, off + 4 + 4 * arrays + 12 * k) for k in range(arrays)]
    return sprites, handles, records


def sprites_of(prims, pic):
    handle = build_scene.prop_int(pic.geom.object, "PicResourcePrim")
    if not handle:
        raise ValueError(f"{pic.name} has no PicResourcePrim")
    values, handles, records = pic_resource(prims, handle)
    out = []
    for (count, _, first), h in zip(records, handles):
        texture = struct.unpack_from("<H", prims.data(h), 4)[0]
        for i in range(first, first + count):
            out.append(Sprite(values[i], h, texture))
    return out


def _picture_size(pic, sprites):
    w = build_scene.prop_int(pic.geom.object, "m_iOriginalSizeX")
    h = build_scene.prop_int(pic.geom.object, "m_iOriginalSizeY")
    left = min(s.left for s in sprites)
    top = min(s.top for s in sprites)
    if not w or not h:
        w = int(round(max(s.left + s.width for s in sprites) - left))
        h = int(round(max(s.top + s.height for s in sprites) - top))
    return left, top, w, h


def _texel_region(sprite, tw, th):
    """The texels a sprite shows: u and v from the texture's top-left corner. A partly used
    texture (the newspaper photo's second row of tiles, v 0 to 0.84) uses its top rows."""
    c0, c1 = int(round(sprite.u[0] * tw)), int(round(sprite.u[1] * tw))
    r0, r1 = int(round(sprite.v[0] * th)), int(round(sprite.v[1] * th))
    return c0, c1, r0, r1


def render_picture(prims, textures, node):
    """The picture as the menu shows it (its sprites' texels at their places), RGBA."""
    pic = picture_of(node)
    sprites = sprites_of(prims, pic)
    left, top, w, h = _picture_size(pic, sprites)
    images = tex.images(textures, {s.texture_id for s in sprites})
    canvas = paint.Canvas(w, h, (0, 0, 0, 0))
    for s in sprites:
        tw, th, px = images[s.texture_id]
        c0, c1, r0, r1 = _texel_region(s, tw, th)
        if c1 <= c0 or r1 <= r0:
            continue
        for y in range(r0, r1):
            sy = int(s.top - top + (y - r0 + 0.5) * s.height / (r1 - r0))
            for x in range(c0, c1):
                sx = int(s.left - left + (x - c0 + 0.5) * s.width / (c1 - c0))
                if 0 <= sx < w and 0 <= sy < h:
                    i = (y * tw + x) * 4
                    canvas.put(sx, sy, tuple(px[i:i + 4]))
    return w, h, bytes(canvas.px)


def paint_picture(prims, textures, node, width, height, rgba, log=None, label=""):
    """Puts an image into a picture's texels, scaled to cover the picture and cropped.

    Every texel a sprite shows takes the image's colour at the screen point it lands on;
    the texel's alpha stays the disc's (the pictures mask their edges with it). A texture
    shared by two records and fully transparent is left alone."""
    pic = picture_of(node)
    sprites = sprites_of(prims, pic)
    left, top, w, h = _picture_size(pic, sprites)
    image = paint.fit(width, height, rgba, w, h)
    images = tex.images(textures, {s.texture_id for s in sprites})
    new = {tid: bytearray(px) for tid, (_, _, px) in images.items()}
    for s in sprites:
        tw, th, _ = images[s.texture_id]
        c0, c1, r0, r1 = _texel_region(s, tw, th)
        if c1 <= c0 or r1 <= r0:
            continue
        px = new[s.texture_id]
        for y in range(r0, r1):
            sy = min(h - 1, max(0, int(s.top - top + (y - r0 + 0.5) * s.height / (r1 - r0))))
            for x in range(c0, c1):
                sx = min(w - 1, max(0, int(s.left - left + (x - c0 + 0.5) * s.width / (c1 - c0))))
                i, j = (y * tw + x) * 4, (sy * w + sx) * 4
                px[i:i + 3] = image[j:j + 3]
    changed = 0
    for tid, px in new.items():
        if bytes(px) == images[tid][2]:
            continue
        if not any(px[3::4]):
            continue                    # nothing of it is visible
        tex.replace_texels(textures, tid, bytes(px))
        changed += 1
    if log is not None:
        log.append(f"picture {label or node.name}: {w}x{h}, {len(sprites)} sprites, {changed} textures repainted")
    return changed


def retexture(textures, patterns, width, height, rgba, log=None, label=""):
    """Repaints every texture whose name holds one of `patterns` with an image (scaled to
    cover it), in place: the debriefing's backdrop takes the level's materials."""
    hits = []
    for _, h in textures.records():
        fields = tex.record(textures, h)
        if any(p.lower() in fields["m_szName"].lower() for p in patterns):
            hits.append((fields["m_lTextureId"], fields["m_usSizeX"], fields["m_usSizeY"]))
    for tid, w, h in hits:
        tex.replace_texels(textures, tid, paint.fit(width, height, rgba, w, h))
    if log is not None:
        log.append(f"backdrop {label}: {len(hits)} textures repainted")
    return len(hits)


def add_picture_slot(root, buf, prims, textures, source, slot, name, log=None):
    """Makes the graphic `slot` a copy of the picture graphic `source` under a new name,
    with textures of its own (the source's, copied), and returns it.

    The briefing asks its resource manager for `<n>Picture` by name; the disc's level has
    pictures for its own targets only. An unused graphic of the same kinds (a ZWINGROUP
    holding one ZWINPIC: the sixth objective's arrow) is renamed rather than a geom added,
    so no run-time reference moves."""
    src_pic = picture_of(source)
    dst_pic = picture_of(slot)
    values, handles, records = pic_resource(prims, build_scene.prop_int(src_pic.geom.object, "PicResourcePrim"))
    new_handles = []
    for k, h in enumerate(handles):
        data = prims.data(h)
        tid = struct.unpack_from("<H", data, 4)[0]
        fields = tex.record(textures, tex.handles_by_id(textures)[tid])
        w, h_, px = tex.images(textures, [tid])[tid]
        new_tid = tex.add_texture(textures, px, w, h_, f"{name}_{k}"[:23], fmt=FORMAT_NAMES[fields["m_Format"]],
                                  material=fields["m_lMaterialDescription"])
        new_handles.append(prims.add_block(data[:4] + struct.pack("<H", new_tid) + data[6:]))
    block = bytearray(prims.data(build_scene.prop_int(src_pic.geom.object, "PicResourcePrim")))
    off = 4 + SPRITE.size * len(values) + 4
    struct.pack_into(f"<{len(new_handles)}I", block, off, *new_handles)
    resource = prims.add_block(bytes(block))
    rename(slot, buf, name)
    slot.geom.object = copy.deepcopy(source.geom.object)
    slot.geom.controllers = copy.deepcopy(source.geom.controllers)
    dst_pic.geom.object = copy.deepcopy(src_pic.geom.object)
    build_scene.set_prop(dst_pic.geom.object, "PicResourcePrim", resource)
    if log is not None:
        log.append(f"picture slot {name}: the graphic {slot_path_hint(slot)} with prim {resource} and "
                   f"{len(new_handles)} new textures")
    return slot


def slot_path_hint(node):
    return node.name


# --------------------------------------------------------------------------- text

def _strip_folder(root, key, keep=()):
    folder = loc.lookup(root, key)
    if folder is None or folder.children is None:
        return
    folder.children = [c for c in folder.children if c.name in keep]


def level_text(loc_bytes, base_level, code, title, extra=None, map_names=None):
    """The LOC with the level's own folder `<code>/`: a copy of the base level's (its voice
    lines and actor sounds stay usable) without the base level's story (interview, briefing,
    map names), the level title under AllLevels/Interface/LevelNames/<code>, map names and
    any other strings. Objectives and briefing are written by mission.apply_text."""
    root = loc.parse(loc_bytes)
    if loc.lookup(root, base_level) is not None and code != base_level:
        loc.copy_folder(root, base_level, code)
        for part in ("Interview", "Map"):
            loc.remove(root, f"{code}/{part}")
        _strip_folder(root, f"{code}/MissionBriefing")
    if title:
        loc.set_text(root, f"AllLevels/Interface/LevelNames/{code}", title.upper())
    for key, text in (map_names or {}).items():
        loc.set_text(root, f"{code}/Map/{key}", text)
    for key, text in (extra or {}).items():
        loc.set_text(root, key, text)
    return loc.write(root)


NEWS_FIELDS = {
    "city": "City", "date": "Date", "hospital": "Hospital", "location": "LocationName",
    "location_prefix": "LocationNamePrefix", "police": "PoliceDepartment", "police_article": "PoliceDepartmentArticle",
    "time_of_murder": "TimeOfMurder", "innocent": "InnocentType", "innocents": "InnocentTypePlural",
    "target1_name": "Target1Name", "target1_short": "Target1NameShort", "target1_short_article": "Target1NameShortArticle",
    "target1_title": "Target1Title", "target1_picture_text": "Target1PictureText",
    "target2_name": "Target2Name", "target2_short": "Target2NameShort", "target2_short_article": "Target2NameShortArticle",
    "target2_title": "Target2Title", "police_chief_comment": "PoliceChiefComment",
}


def news_number(level_name):
    """The newspaper's {CurrentLevel}: ZStatisticsTest::GenerateText takes atoi of the level
    name after its first letter (M01 is 1; a scene code GC1 is atoi("C1") = 0)."""
    digits = ""
    for ch in level_name[1:].lstrip(" "):
        if not ch.isdigit():
            break
        digits += ch
    return int(digits) if digits else 0


def news_text(loc_bytes, base_number, level_number, news, targets):
    """The newspaper's mission data (NewsPaper/Statistics/MissionData/<field>/<n>), the
    number of targets, and the side articles of Articles_M<n> (story, fillers), where n is
    the newspaper's number for the level (news_number). The base level's data and article
    layouts (number base_number, whose pictures the scene holds) are copied to n first."""
    root = loc.parse(loc_bytes)
    n = str(level_number)
    base = "NewsPaper/Statistics/MissionData"
    if loc.lookup(root, base) is None:
        return loc_bytes
    if level_number != base_number:
        b = str(base_number)
        for field in loc.lookup(root, base).children:
            if field.children is None:
                continue
            for entry in list(field.children):
                rest = entry.name[len(b):]
                if entry.text is not None and entry.name.startswith(b) and not rest[:1].isdigit():
                    loc.set_text(root, f"{base}/{field.name}/{n}{entry.name[len(b):]}", entry.text)
        src, dst = f"NewsPaper/Articles_M{b}", f"NewsPaper/Articles_M{n}"
        if loc.lookup(root, src) is not None:
            loc.copy_folder(root, src, dst)
            for c in loc.lookup(root, dst).children:
                if c.text and c.name.endswith("_Code"):
                    c.text = c.text.replace(src + "/", dst + "/")
    values = dict(news.get("mission_data", {}))
    for k, target in enumerate(targets[:2], 1):
        values.setdefault(f"target{k}_name", target.get("who", ""))
        values.setdefault(f"target{k}_short", target.get("short", target.get("who", "")))
        values.setdefault(f"target{k}_short_article", values[f"target{k}_short"])
        values.setdefault(f"target{k}_title", target.get("title", ""))
    background = values.pop("target1_background", None)
    for key, value in values.items():
        loc.set_text(root, f"{base}/{NEWS_FIELDS[key]}/{n}", value)
    if "target1_picture_text" in values:
        # The headline photo's caption names its key with the base level's number
        # (the TargetPic\Picturetext m_szStringId), not {CurrentLevel}.
        loc.set_text(root, f"{base}/Target1PictureText/{base_number}", values["target1_picture_text"])
    if background is not None:
        # Target1Background/<n>A ... F: the story's paragraphs about the first target.
        for k, letter in enumerate("ABCDEF"):
            loc.set_text(root, f"{base}/Target1Background/{n}{letter}", background[k] if k < len(background) else "")
    loc.set_text(root, f"{base}/NumberOfTargets/{n}", "{set TargetsOnMission\t= %d}" % min(2, len(targets)))
    loc.set_text(root, f"{base}/NumberOfTargets/{n}_xtra", "{set ExtraTargets = %d}" % max(0, len(targets) - 2))
    articles = f"NewsPaper/Articles_M{n}"
    for part, entry in news.get("articles", {}).items():
        folder = f"{articles}/{part}"
        if loc.lookup(root, folder) is None:
            raise ValueError(f"the newspaper has no article {part}")
        lines = [entry.get("headline", ""), entry.get("byline", "")] + list(entry.get("paragraphs", []))
        old = [c.name for c in loc.lookup(root, folder).children if c.name.isdigit()]
        for name in old:
            loc.remove(root, f"{folder}/{name}")
        for k, line in enumerate(lines, 1):
            loc.set_text(root, f"{folder}/{k:03d}", line)
        if "caption" in entry:
            # A picture's caption is read by a key with the base level's number in it
            # (the picture's Picturetext m_szStringId), so it is written there too.
            for c in list(loc.lookup(root, folder).children):
                if c.name.endswith("PicText"):
                    loc.set_text(root, f"{folder}/{c.name}", entry["caption"])
                    loc.set_text(root, f"NewsPaper/Articles_M{base_number}/{part}/{c.name}", entry["caption"])
        code = loc.lookup(root, f"{folder}_Code")
        if code is not None and code.text:
            # The layout code names the paragraphs it prints ({locale}.../001{endlocale}); a
            # different count of paragraphs needs the list rewritten.
            found = sorted(set(re.findall(re.escape(folder) + r"/(\d{3})", code.text)))
            if len(found) != len(lines):
                raise ValueError(f"{part}: the layout prints {len(found)} lines (headline, byline and "
                                 f"{len(found) - 2} paragraphs); the recipe has {len(lines)}")
    return loc.write(root)


# --------------------------------------------------------------------------- XML members

def money_xml(data, base_level, code):
    """money.xml with the base level's objective rewards copied for the level's code."""
    text = data.decode("latin-1")
    m = re.search(r'([ \t]*)<Level name="%s">.*?</Level>\r?\n' % re.escape(base_level), text, re.S)
    if not m or f'<Level name="{code}">' in text:
        return data
    block = m.group(0).replace(f'name="{base_level}"', f'name="{code}"')
    return (text[:m.end()] + block + text[m.end():]).encode("latin-1")


# --------------------------------------------------------------------------- a disc scene, edited

MEMBERS = ("GMS", "BUF", "PRP", "PRM", "TEX", "LOC")


class SceneFile:
    """A front-end scene read from the disc and edited in place: its text, pictures and the
    names of existing geoms. No geom is added or removed."""

    def __init__(self, iso, archive, stem, loose_dir=None, loose=(), log=None):
        self.log = log if log is not None else []
        spec = {"base": {"archive": archive, "loose_dir": loose_dir, "loose": list(loose)}}
        self.members, self.loose = build_scene.read_base(iso, spec)
        self.stem = stem
        self.raw = {ext: self.members[build_scene.find_member(self.members, stem, ext)] for ext in MEMBERS}
        self.g = gms.parse(self.raw["GMS"])
        self.buf = bytearray(self.raw["BUF"])
        self.p = prp.parse(self.raw["PRP"], prp.scene_geoms(self.raw["GMS"], self.raw["BUF"]))
        self.root = build_scene.build_tree(self.g, self.p, self.raw["BUF"])
        self.prims = prm.parse(self.raw["PRM"])
        self.textures = tex.parse(self.raw["TEX"])
        self.tree_changed = False

    def find(self, suffix):
        return find(self.root, suffix)

    def members_out(self):
        out = dict(self.raw)
        out["PRM"] = prm.write(self.prims)
        out["TEX"] = tex.write(self.textures)
        if self.tree_changed:
            out["GMS"] = gms.write(self.g)
            out["BUF"] = bytes(self.buf)
            self.p.root = build_scene.rebuild_prp(self.root)
            out["PRP"] = prp.write(self.p)
        return out

    def write(self, files_dir, archive, new_stem, xml_edits=None):
        """Writes the archive (members renamed to `new_stem`, the GUI files kept, edited by
        xml_edits {member name: function(bytes) -> bytes}) and the loose WAV/WHD beside it."""
        path = Path(files_dir) / archive
        path.parent.mkdir(parents=True, exist_ok=True)
        out = self.members_out()
        buffer = io.BytesIO()
        with zipfile.ZipFile(buffer, "w") as z:
            for name, data in self.members.items():
                ext = name.rsplit(".", 1)[-1].upper()
                if name.lower().startswith("scenes/"):
                    data = out.get(ext, data)
                    name = f"{new_stem}.{ext}"
                else:
                    for member, edit in (xml_edits or {}).items():
                        if name.lower() == member.lower():
                            data = edit(data)
                info = zipfile.ZipInfo(name, date_time=(2006, 5, 26, 0, 0, 0))
                info.create_system = 3
                info.compress_type = zipfile.ZIP_DEFLATED
                z.writestr(info, data)
        path.write_bytes(buffer.getvalue())
        for name, data in self.loose.items():
            path.with_suffix(Path(name).suffix).write_bytes(data)
        self.log.append(f"wrote {path} ({path.stat().st_size} bytes)")
        return path
