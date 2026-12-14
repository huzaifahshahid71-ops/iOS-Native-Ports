#!/usr/bin/env python3
"""Remake rooms parity check: what the remake's own data and rules give for a room's rendering settings, against what
our renderer resolved and drew with (the game's TTYD_REMAKE_PARITY_DUMP files).

The expected side is worked out here on its own, from the player's own remake files (the extracted Switch remake
folder: $PAPERCUT_REMAKE_DIR, or --remake) and our written behaviour notes on how the remake treats them. It never
imports or calls the renderer's code, and the readers below are this tool's own (the settings files are text, the
probe headers and camera roads small binaries, the model, light and effect files public container formats). Nothing
read from the remake is written into the tree: the outputs go wherever --out / --report point (keep them outside it).

  remake_parity.py states [--rooms a,b]           the room-states the remake has data for (set x category)
  remake_parity.py expected --room R [--set S] [--cat C] [--json]
                                                    one room-state's expected values
  remake_parity.py compare DUMPS [--report FILE] [--json FILE]
                                                    every dump in DUMPS (the game's per room-state JSON) against
                                                    its expected values: field by field, a PASS/FAIL table per
                                                    room-state, every mismatch with its expected and actual value
                                                    and the behaviour note section it comes from

Field names are shared by both sides (see FIELDS). A field the game's dump doesn't carry is one our renderer doesn't
use: it is listed ("not used"), not failed. A dump field with no expected value is listed too ("no rule").
"""
import argparse
import glob
import json
import math
import os
import re
import struct
import sys
import zlib

try:
    from compression import zstd as _zstd  # Python 3.14+
except ImportError:  # pragma: no cover
    _zstd = None

DEFAULT_REMAKE = os.environ.get("PAPERCUT_REMAKE_DIR", "")


def crc(s):
    return zlib.crc32(s.encode("utf-8")) & 0xFFFFFFFF


def unzst(path):
    with open(path, "rb") as f:
        b = f.read()
    if path.endswith(".zst"):
        if _zstd is None:
            raise SystemExit("this Python has no zstd (needs 3.14+)")
        b = _zstd.decompress(b)
    return b


# ---------------------------------------------------------------------------------------------- settings files ---
# A text file: a hex count of sets, that many index lines, then each set as a "<crc of its name>" line followed by
# "<crc of its key>:<value>" lines. A key is the CRC-32 of "/" + its block + "/" + its name.

class Settings:
    def __init__(self, path):
        self.sets = {}
        if not os.path.exists(path):
            return
        lines = open(path, encoding="utf-8-sig").read().split("\n")
        n = int(lines[0], 16)
        cur = None
        for line in lines[1 + n:]:
            line = line.rstrip("\r")
            if not line:
                continue
            if ":" not in line:
                cur = self.sets.setdefault(int(line, 16), {})
                continue
            k, v = line.split(":", 1)
            if cur is not None:
                cur[int(k, 16)] = v

    def get(self, name):
        return self.sets.get(crc(name))


def fval(v):
    """a value as the files write it: an integer, a float's bits as 0x..., a list of decimals, or a string"""
    if v is None:
        return None
    if v.startswith("0x") or v.startswith("0X"):
        f = struct.unpack("<f", struct.pack("<I", int(v[2:], 16)))[0]
        return f if math.isfinite(f) else 0.0
    if "," in v:
        try:
            return [float(x) for x in v.split(",") if x != ""]
        except ValueError:
            return v
    try:
        return float(v)
    except ValueError:
        return v


class SetView:
    """one set's values by key name (with a prefix): missing keys give the default"""

    def __init__(self, entries, prefix=""):
        self.e = entries or {}
        self.prefix = prefix

    def has(self, name):
        return crc(self.prefix + name) in self.e

    def raw(self, name):
        return self.e.get(crc(self.prefix + name))

    def num(self, name, default):
        v = fval(self.raw(name))
        if isinstance(v, list):
            return v[0] if v else default
        return default if v is None or isinstance(v, str) else v

    def vec(self, name, default):
        v = fval(self.raw(name))
        if isinstance(v, list) and len(v) >= len(default):
            return v[:len(default)]
        if isinstance(v, float) and len(default) == 1:
            return [v]
        return list(default)

    def on(self, name, default):
        v = fval(self.raw(name))
        if v is None or isinstance(v, (str, list)):
            return default
        return v != 0.0

    def text(self, name, default=""):
        v = self.raw(name)
        return default if v is None else v


# ----------------------------------------------------------------------------------------------- the remake data ---
class Remake:
    def __init__(self, root):
        self.root = root
        st = os.path.join(root, "graphics", "settings")
        self.rp = Settings(os.path.join(st, "render_params.data"))
        self.sub = Settings(os.path.join(st, "sub_render_params.data"))
        self.chara = Settings(os.path.join(st, "chara.data"))
        self.item = Settings(os.path.join(st, "item.data"))
        self.effect = Settings(os.path.join(st, "effect.data"))
        self._probe = {}

    def field(self, *p):
        return os.path.join(self.root, "map", "field", *p)

    def set_names(self):
        """the render sets whose names we can give (from the room file names and the state suffixes)"""
        names = set()
        fdir = self.field()
        base = set()
        for f in os.listdir(fdir):
            base.add(f.split(".")[0])
        cands = set(base)
        for n in base:
            for suf in ("_noon", "_evening", "_night", "_moamoa", "_after", "_red", "_ED", "_KAG", "_KAG2", "_dark",
                        "_quiz", "_afterSTG4"):
                cands.add(n + suf)
        cands.add("fld_default")
        for n in cands:
            if crc(n) in self.rp.sets:
                names.add(n)
        return sorted(names)

    def categories(self, set_name):
        """the categories of <set>_Sub that carry keys, in file order"""
        s = self.sub.get(set_name + "_Sub")
        if not s:
            return []
        out = []
        for i in range(1, 13):
            if crc("/C%d/globalLightColor" % i) in s or crc("/C%d/globalExposureBias" % i) in s:
                out.append("C%d" % i)
        return out

    def probe_header(self, name):
        if name in self._probe:
            return self._probe[name]
        p = self.field(name + ".probe.header.zst")
        h = None
        if os.path.exists(p):
            d = unzst(p)
            if len(d) >= 0x60:
                w = struct.unpack_from("<3I3I3f3f3f", d, 0)
                f = struct.unpack_from("<6f", d, 0x3C)
                h = {"version": w[0], "basis": w[1], "count": w[2], "n": list(w[3:6]), "origin": list(w[6:9]),
                     "cell": list(w[9:12]), "sun_rgb": list(w[12:15]), "scale": f[1], "reference": f[2],
                     "entries": []}
                for i in range(w[2]):
                    o = 0x60 + i * 0x50
                    if o + 0x50 > len(d):
                        break
                    nm = d[o:o + 0x40].split(b"\0")[0].decode("ascii", "replace")
                    az, alt = struct.unpack_from("<2f", d, o + 0x44)
                    has_dir, enabled = struct.unpack_from("<2H", d, o + 0x4C)
                    h["entries"].append({"name": nm, "az": az, "alt": alt, "has_dir": has_dir != 0,
                                         "enabled": enabled != 0})
                # (the notes, P4: +0x50 the sun's intensity, 0 = no sun colour; the direction the first entry that
                # carries one gives, else 0 / 0; the colour always +0x30)
                h["sun_intensity"] = struct.unpack_from("<f", d, 0x50)[0]
                h["has_sun"] = any(e["enabled"] for e in h["entries"])
        self._probe[name] = h
        return h


# ------------------------------------------------------------------------------------------------- the fields ---
# name -> (behaviour note section, tolerance kind). Kinds: "f" a number (abs 1e-3 or rel 1e-3), "deg" an angle
# (0.25 degrees, wrapped), "dir" a unit vector (0.01 per component), "rgb" a colour (abs 2e-3 or rel 1e-3 per
# channel), "b" an on/off, "s" a string, "i" an integer
FIELDS = {
    "set": ("1", "s"), "category": ("1.1", "s"),
    "exposure.ev": ("2.1 / 7.1", "f"), "exposure.mul": ("7.1", "f"),
    "tone.max_brightness": ("7.2", "f"), "tone.contrast": ("7.2", "f"), "tone.linear_start": ("7.2", "f"),
    "tone.linear_length": ("7.2", "f"), "tone.black_tightness": ("7.2", "f"), "tone.black_pedestal": ("7.2", "f"),
    "tone.exponent": ("7.2", "f"),
    "bloom.on": ("7.4", "b"), "bloom.threshold": ("7.4", "f"), "bloom.power": ("7.4", "f"),
    "bloom.blend": ("7.4", "f"), "bloom.mesh_mask": ("7.4", "b"), "bloom.custom_threshold": ("7.4", "f"),
    "bloom.custom_power": ("7.4", "f"), "bloom.first": ("7.4", "i"), "bloom.smooth": ("7.4", "b"), "bloom.fast": ("7.4", "b"),
    "vignette.on": ("7.3", "b"), "vignette.type": ("7.3", "i"), "vignette.radius": ("7.3", "f"),
    "vignette.softness": ("7.3", "f"), "vignette.falloff": ("7.3", "f"), "vignette.ellipse": ("7.3", "b"),
    "fog.on": ("8.1", "b"), "fog.dist_on": ("8.1", "b"), "fog.height_on": ("8.1", "b"),
    "fog.start": ("8.1 / 8.2", "f"), "fog.end": ("8.1 / 8.2", "f"), "fog.exp": ("8.2", "f"),
    "fog.height_start": ("8.2", "f"), "fog.height_end": ("8.2", "f"), "fog.height_exp": ("8.2", "f"),
    "fog.height_type": ("8.2", "i"), "fog.height_farzclip": ("8.2", "f"), "fog.rgb": ("8.2", "rgb"),
    "fog.additive": ("8.2", "b"),
    "dof.on": ("7.6", "b"), "dof.near_start": ("7.6", "f"), "dof.near_end": ("7.6", "f"),
    "dof.far_start": ("7.6", "f"), "dof.far_end": ("7.6", "f"), "dof.blur": ("7.6", "f"), "dof.only_far": ("7.6", "b"),
    "sharpen.limit": ("7.7", "f"),
    "sun.manual": ("2.1", "b"), "sun.rgb": ("2.1", "rgb"), "sun.az": ("2.1", "deg"), "sun.alt": ("2.1", "deg"),
    "sun.toward": ("2.1", "dir"), "sun.on": ("2.2", "b"),
    "ambient.rgb": ("2.1", "rgb"),
    "ibl.diffuse": ("2.1", "rgb"), "ibl.specular": ("2.1", "rgb"), "ibl.metal": ("2.1", "rgb"),
    "ibl.rot_h": ("2.1 / 4.5", "deg"), "ibl.rot_v": ("2.1 / 4.5", "deg"),
    "ibl.rot_h_metal": ("2.1 / 4.5", "deg"), "ibl.rot_v_metal": ("2.1 / 4.5", "deg"),
    "ibl.name_spec": ("2.1 / 4.5", "s"), "ibl.name_diff": ("2.1 / 4.5", "s"), "ibl.name_metal": ("2.1 / 4.5", "s"),
    "gi.indirect": ("4.2", "f"), "gi.saturation": ("4.2", "f"),
    "probe_shadow.intensity": ("4.3", "f"), "probe_shadow.as_bright": ("4.3", "b"),
    "probe_shadow.enhance_low": ("4.3", "f"), "probe_shadow.enhance_high": ("4.3", "f"),
    "hl.intensity": ("2.4", "f"), "hl.level": ("2.4", "f"),
    "ao.mix_albedo": ("2.2", "f"),
    "ssao.on": ("12.7", "b"), "ssao.radius": ("12.7", "f"), "ssao.bias": ("12.7", "f"),
    "ssao.power": ("12.7", "f"), "ssao.only_chara": ("12.7", "b"),
    "shadow.sun_on": ("5.1 / 5.3", "b"), "shadow.dynamic_on": ("1.2", "b"), "shadow.darkness": ("5.3", "f"),
    "shadow.to_occlusion": ("5.3", "f"), "shadow.cards_in_sun": ("F18", "b"), "map.clip": ("Q15", "s"), "shadow.point_darkness": ("5.3", "f"),
    "shadow.normal_offset": ("5.3", "f"), "shadow.paper_offset_scale": ("5.3", "f"), "shadow.on_base": ("5.3", "b"),
    "shadow.mul_bake_ratio": ("2.3 / 5.3", "f"), "shadow.correct_scale": ("2.3", "f"),
    "shadow.correct_begin": ("2.3", "f"), "shadow.diff_ibl_k": ("2.3 / 5.3", "f"), "shadow.diff_ibl_exp": ("2.3", "f"),
    "shadow.toward": ("5.1", "dir"), "shadow.depth_bias": ("5.3", "f"),
    "paper.own_dir": ("5.4", "b"), "paper.az": ("5.4", "deg"), "paper.alt": ("5.4", "deg"),
    "paper.offset_dir": ("5.4", "b"), "paper.threshold": ("5.4", "deg"), "paper.darkness": ("5.4 / 1.5", "f"), "paper.on": ("5.4", "b"),
    "paper.dark_fade_on": ("Q4", "b"), "paper.dark_fade": ("Q4", "f"), "paper.blur_fade_on": ("Q4", "b"),
    "paper.blur_fade": ("Q4", "f"), "paper.blur_taps": ("Q4", "f"), "paper.blur_intensity": ("Q4", "f"),
    "paper.blur_bias": ("Q4", "f"), "paper2.own_dark": ("Q4", "b"), "paper2.darkness": ("Q4", "f"),
    "paper2.dark_fade_on": ("Q4", "b"), "paper2.dark_fade": ("Q4", "f"), "paper2.blur_fade_on": ("Q4", "b"),
    "paper2.blur_fade": ("Q4", "f"),
    "chara.set": ("6.1", "s"), "chara.use_sub": ("6.1", "b"), "chara.indirect": ("6.1 / 6.2", "f"),
    "chara.probe_shadow": ("6.1", "f"), "chara.emission": ("6.1", "f"), "chara.shading": ("6.1", "f"),
    "chara.ratio": ("6.1", "f"), "chara.direct": ("6.1", "f"), "chara.add_on": ("6.1", "b"),
    "chara.add": ("6.1", "rgb"),
    "clear.linear": ("2.1", "rgb"),
    "fxdata.ratio": ("11.2", "f"), "fxdata.exposure": ("11.2", "f"),
    "ssr.on": ("12.7", "b"), "ssr.normal_y": ("12.7", "f"), "ssr.direct": ("12.7", "f"),
    "ssr.color_range": ("12.7", "f"), "ssr.ci_begin": ("12.7 / 1.5", "f"), "ssr.ci_end": ("12.7", "f"),
    "ssr.ci_distance": ("12.7", "f"), "ssr.model_ci_begin": ("1.5", "f"), "ssr.model_ci_end": ("1.5", "f"),
    "ssr.model_ci_distance": ("1.5", "f"),
    "caustics.on": ("3.7", "b"),
    "dark_frame.on": ("2.5", "b"),
    "probes.set": ("4.1 / 4.4", "s"), "probes.grid": ("4.1", "f"), "probes.origin": ("4.1", "f"),
    "probes.cell": ("4.1", "f"), "probes.lamp_scale": ("3.3 / 4.1", "f"),
}

# --------------------------------------------------------------------------------------------- expected values ---
DEF_SUN_AZ, DEF_SUN_ALT = 135.0, 50.0


def sun_dir(az, alt):
    """the way a sun's light travels (2.1): normalize(-sinA cosE, -sinE, cosA cosE)"""
    a, e = math.radians(az), math.radians(alt)
    v = [-math.sin(a) * math.cos(e), -math.sin(e), math.cos(a) * math.cos(e)]
    n = math.sqrt(sum(x * x for x in v)) or 1.0
    return [x / n for x in v]


def srgb_to_linear(c):
    return c / 12.92 if c <= 0.04045 else ((c + 0.055) / 1.055) ** 2.4


class Expected:
    """one room-state's expected values: a dict name -> value, and the rule each came from (notes)"""

    def __init__(self, rm, room, set_name=None, cat="", rest_check=True, story=405):
        self.rm = rm
        self.room = room
        self.story = story
        self.notes = {}
        self.v = {}
        self.questions = []
        sid = set_name or room
        if rm.rp.get(sid) is None:
            self.notes["set"] = "no set named %s: fld_default loads (1)" % sid
            sid_data = "fld_default"
        else:
            sid_data = sid
        self.set = sid
        self.cat = cat or ""
        self.base = SetView(rm.rp.get(sid_data))
        subs = rm.sub.get(sid + "_Sub")
        self.catv = SetView(subs, "/%s/" % cat) if cat and subs else None
        if cat and (not subs or not self.catv.has("globalLightColor")):
            self.notes["category"] = "the set has no category %s" % cat
            self.catv = None
        self.v["set"] = sid
        self.v["category"] = cat or "default"
        self.build()

    # a category key over the base value (a key the category doesn't name keeps the snapshot: the base)
    def c(self, name, base_value):
        if self.catv is not None and self.catv.has(name):
            v = fval(self.catv.raw(name))
            if isinstance(base_value, list):
                return list(v) if isinstance(v, list) else base_value
            if isinstance(base_value, bool):
                return v != 0.0 if isinstance(v, float) else base_value
            if isinstance(base_value, str):
                return self.catv.raw(name)
            return v if isinstance(v, float) else base_value
        return base_value

    def build(self):
        b, v = self.base, self.v
        # ---- room switches (1.2)
        manual = b.on("/env/manualSunEnable", True)
        dyn = b.on("/env/dynamicShadowEnable", True)
        v["sun.manual"] = manual
        v["shadow.dynamic_on"] = dyn
        v["dark_frame.on"] = b.on("/env/darkFrameEnable", False)
        # ---- exposure (2.1, 7.1)
        ev = self.c("globalExposureBias", b.num("/env/exposure/bias", 0.0))
        v["exposure.ev"] = ev
        v["exposure.mul"] = 2.0 ** ev
        # ---- the sun (2.1)
        sun_rgb = self.c("globalLightColor", b.vec("/env/globalLightColor", [1, 1, 1]))
        az = self.c("globalLightAzimuth", b.num("/env/azimuth", DEF_SUN_AZ))
        alt = self.c("globalLightAltitude", b.num("/env/altitude", DEF_SUN_ALT))
        if not manual:
            ph = self.rm.probe_header(self.probe_set())
            mul = self.c("bakeSunIntensityMultiplier", b.vec("/env/bakeSunIntensityMultiplier", [1, 1, 1]))
            ent = None
            if ph:
                for e in ph["entries"]:
                    if e["has_dir"]:
                        ent = e
                        break
            if ph and ph["has_sun"]:
                no_colour = ph["sun_intensity"] == 0.0
                sun_rgb = [0.0 if no_colour else ph["sun_rgb"][k] * mul[k] for k in range(3)]
                az, alt = (ent["az"], ent["alt"]) if ent is not None else (0.0, 0.0)
                self.notes["sun.rgb"] = "manual sun off: the probe header's baked sun x the multiplier (2.1, P4)"
            else:
                sun_rgb = [0.0, 0.0, 0.0]
                self.notes["sun.rgb"] = "manual sun off and no baked sun in the probes: no sun (2.1)"
        v["sun.rgb"] = sun_rgb
        v["sun.az"] = az
        v["sun.alt"] = alt
        d = sun_dir(az, alt)
        v["sun.toward"] = [-x for x in d]
        v["sun.on"] = any(x > 0 for x in sun_rgb)
        # ---- ambient and IBL (2.1)
        v["ambient.rgb"] = self.c("globalLightAmbient", b.vec("/env/globalLightAmbient", [0, 0, 0]))
        dt = self.c("globalLightDiffIblIntensity", b.vec("/env/globalLightDiffIblIntensity", sun_rgb))
        de = self.c("diffIblExposure", b.num("/env/diffIblExposure", 1.0))
        st = self.c("globalLightSpecAmbient", b.vec("/env/globalLightSpecAmbient", sun_rgb))
        se = self.c("specIblExposure", b.num("/env/specIblExposure", 1.0))
        mt = self.c("globalLightMetalIblIntensity", b.vec("/env/globalLightSpecAmbient_metal", sun_rgb))
        me = self.c("metalIblExposure", b.num("/env/specIblExposure_metal", 1.0))
        v["ibl.diffuse"] = [x * de for x in dt]
        v["ibl.specular"] = [x * se for x in st]
        v["ibl.metal"] = [x * me for x in mt]
        v["ibl.rot_h"] = self.c("iblRotateH", b.num("/env/iblRotateH", 0.0))
        v["ibl.rot_v"] = self.c("iblRotateV", b.num("/env/iblRotateV", 0.0))
        v["ibl.rot_h_metal"] = self.c("iblRotateH_metal", b.num("/env/iblRotateH_metal", 0.0))
        v["ibl.rot_v_metal"] = self.c("iblRotateV_metal", b.num("/env/iblRotateV_metal", 0.0))
        # (Q12: the room's names at load, an empty diffuse derived from the spec name, an empty or unknown one falling
        # back by index (Env0_Specular-CC, Env0_Diffuse-CC, nok_01_Specular-CC); a category's iblName_* then only when
        # not empty: an empty one keeps the cube in force)
        spec = b.text("/env/ibl", "")
        diff = b.text("/env/ibl_diffuse", "") or spec.replace("Specular-CC", "Diffuse-CC")
        metal = b.text("/env/ibl_metal", "") or spec
        spec, diff, metal = spec or "Env0_Specular-CC", diff or "Env0_Diffuse-CC", metal or "nok_01_Specular-CC"
        v["ibl.name_spec"] = self.c("iblName_spec", "") or spec
        v["ibl.name_diff"] = self.c("iblName_diff", "") or diff
        v["ibl.name_metal"] = self.c("iblName_metal", "") or metal
        # ---- probes' light (4.2, 4.3)
        v["gi.indirect"] = self.c("indirectIntensity", b.num("/env/indirectIntensity", 1.0))
        v["gi.saturation"] = self.c("indirectSaturation", b.num("/env/indirectSaturation", 0.0))
        v["probe_shadow.intensity"] = self.c("probeShadowIntensity", b.num("/env/probeShadowIntensity", 1.0))
        v["probe_shadow.as_bright"] = self.c("probeShadowIntensityAsBright",
                                             b.on("/env/probeShadowIntensityAsBright", False))
        v["probe_shadow.enhance_low"] = self.c("probeShadow_EnhanceLow", b.num("/env/probeShadow_EnhanceLow", 0.0))
        v["probe_shadow.enhance_high"] = self.c("probeShadow_EnhanceHigh",
                                                b.num("/env/probeShadow_EnhanceHigh", 0.0))
        # ---- high luminance (2.4)
        v["hl.intensity"] = self.c("highLuminance_Intensity", b.num("/env/highLuminance_Intensity", 0.0))
        v["hl.level"] = self.c("highLuminance_BufferLevel", b.num("/env/highLuminance_BufferLevel", 128.0))
        v["ao.mix_albedo"] = self.c("aoMixAlbedo", b.num("/env/aoMixAlbedo", 0.5))
        # ---- the screen-space occlusion (12.7; the room's own /ssao/ block)
        v["ssao.on"] = b.on("/ssao/visible", True)
        v["ssao.radius"] = b.num("/ssao/radius", 2.0)
        v["ssao.bias"] = b.num("/ssao/bias", 0.5)
        v["ssao.power"] = b.num("/ssao/power_exponent", 5.0)
        v["ssao.only_chara"] = b.on("/ssao/applyOnlyChara", False)
        # ---- tone curve (7.2)
        for key, nm, dv in (("max_brightness", "maxBrightness", 1.0), ("contrast", "contrast", 1.0),
                            ("linear_start", "linearSectionStart", 0.22), ("linear_length", "linearSectionLength", 0.4),
                            ("black_tightness", "blackTightness", 1.33), ("black_pedestal", "blackPedestal", 0.0),
                            ("exponent", "exponent", 1.0)):
            v["tone." + key] = self.c("tonemap/" + nm, b.num("/tonemap/triple/" + nm, dv))
        # ---- bloom (7.4): the room block, a category's bloomParams over it
        # (F13: one hidden flag; visible=0 at load skips the other /bloom/ keys, which keep 1, 1, 1; each category
        # apply copies its bloomParams in and sets hidden = w <= 0)
        bon = b.on("/bloom/visible", True)
        bp = ([b.num("/bloom/threshold", 1.0), b.num("/bloom/power", 1.0), b.num("/bloom/blendfactor", 1.0), 1.0]
              if bon else [1.0, 1.0, 1.0, 0.0])
        bp = self.c("bloomParams", bp)
        v["bloom.on"] = bp[3] > 0.0
        v["bloom.threshold"] = bp[0]
        v["bloom.power"] = bp[1]
        v["bloom.blend"] = bp[2]
        v["bloom.mesh_mask"] = self.c("enableCustomBloom", b.on("/bloom/meshBloomMask", False) and bon)  # (F16)
        v["bloom.custom_threshold"] = self.c("customBloom_Threshold", b.num("/bloom/custom_threshold", 1.0) if bon else 1.0)
        v["bloom.custom_power"] = self.c("customBloom_Power", b.num("/bloom/custom_power", 1.0) if bon else 1.0)
        # (the chain's first size blurred: 0 at 1/2 with expensiveOption, else 1 at 1/4; Q14)
        v["bloom.first"] = 0 if b.on("/bloom/expensiveOption", False) else 1
        v["bloom.smooth"] = b.on("/bloom/enableSmoothFilter", False)
        v["bloom.fast"] = b.on("/bloom/enableFastMode", False)
        # ---- vignette (7.3)
        v["vignette.on"] = b.on("/vignette/visible", False)
        v["vignette.type"] = int(b.num("/vignette/type", 1))
        v["vignette.radius"] = b.num("/vignette/radius", 1.4)
        v["vignette.softness"] = b.num("/vignette/softness", 0.8)
        v["vignette.falloff"] = b.num("/vignette/falloff", 0.35)
        v["vignette.ellipse"] = b.on("/vignette/ellipse", True)
        # ---- fog (8.1, 8.2): the room's two enables stay the room's
        fvis = b.on("/expfog/visible", True) and self.c("expFog_visible", True)
        dist_on = b.on("/expfog/distFogEnable", False)
        h_on = b.on("/expfog/heightEnable", False)
        v["fog.on"] = fvis and (dist_on or h_on)
        v["fog.dist_on"] = dist_on
        v["fog.height_on"] = h_on
        v["fog.start"] = self.c("expFog_distFogStart", b.num("/expfog/distFogStart", 0.0))
        v["fog.end"] = self.c("expFog_distFogEnd", b.num("/expfog/distFogEnd", 100.0))
        v["fog.exp"] = self.c("expFog_distFogExp1", b.num("/expfog/distFogExp", 2.0))
        v["fog.height_start"] = self.c("expFog_heightFogStart", b.num("/expfog/heightFogStart", 0.0))
        v["fog.height_end"] = self.c("expFog_heightFogEnd", b.num("/expfog/heightFogEnd", 0.0))
        v["fog.height_exp"] = self.c("expFog_heightFogExp1", b.num("/expfog/heightFogExp", 2.0))
        v["fog.height_type"] = int(b.num("/expfog/heightFogStartType", 0))
        v["fog.height_farzclip"] = b.num("/expfog/heightFogFarZClip", -500.0)
        col = self.c("expFog_color", b.vec("/expfog/color", [1, 1, 1]))
        inten = self.c("expFog_intensity", b.num("/expfog/intensity", 1.0))
        v["fog.rgb"] = [x * inten for x in col]
        v["fog.additive"] = b.num("/expfog/blend", 0.0) == 0.0
        # ---- depth of field (7.6), sharpen (7.7): the room's own
        v["dof.on"] = b.on("/dof/visible", False) and b.num("/dof/blurSize", 0.0) > 0.0
        v["dof.near_start"] = b.num("/dof/nearStart", 0.0)
        v["dof.near_end"] = b.num("/dof/nearEnd", 0.0)
        v["dof.far_start"] = b.num("/dof/farStart", 0.0)
        v["dof.far_end"] = b.num("/dof/farEnd", 0.0)
        v["dof.blur"] = b.num("/dof/blurSize", 0.0)
        v["dof.only_far"] = b.on("/dof/onlyFarOptimization", False)
        v["sharpen.limit"] = b.num("/sharpen/round_color_limit", 1.0)
        # ---- shadows (5.1 - 5.3)
        sun_shadow = self.c("sunShadowEnable", b.on("/env/sunShadowEnable", True))
        v["shadow.sun_on"] = sun_shadow  # (the notes, F12: env/dynamicShadowEnable is the lamps' shadows only)
        v["shadow.darkness"] = self.c("sunShadowDarkness", b.num("/receiveShadow/sunShadowDarkness", 40.0))
        v["shadow.to_occlusion"] = b.num("/receiveShadow/sunShadowToOcclusion", 0.0)
        v["shadow.point_darkness"] = b.num("/receiveShadow/pointLightShadowDarkness", 100.0)
        nofs = b.on("/receiveShadow/normalOffset", True)
        v["shadow.normal_offset"] = 0.2 if nofs else 0.0
        v["shadow.paper_offset_scale"] = -0.5 if b.on("/receiveShadow/reversePeraCharaNormalOffset", False) else 1.0
        v["shadow.on_base"] = b.on("/receiveShadow/receiveSunDynamicOnBase", True)
        v["shadow.mul_bake_ratio"] = self.c("dynamicShadowMulBakeShadowRatio",
                                            b.num("/env/dynamicShadowMulBakeShadowRatio", 0.0))
        v["shadow.correct_scale"] = self.c("shadowCorrect_BrightScale", b.num("/env/shadowCorrect_BrightScale", 1.0))
        v["shadow.correct_begin"] = self.c("shadowCorrect_BrightBegin", b.num("/env/shadowCorrect_BrightBegin", 0.0))
        v["shadow.diff_ibl_k"] = b.num("/env/dynamicShadowForDiffIbl", 0.0)
        v["shadow.diff_ibl_exp"] = b.num("/env/dynamicShadowForDiffIblExponent", 1.0)
        v["shadow.depth_bias"] = 0.001
        # the casting light (5.1): the event shadow light, else the cascades' own direction, else the sun in use
        if b.on("/event/shadowLightEnable", False):
            sd = sun_dir(b.num("/event/shadowLightAzimuth", 225.0), b.num("/event/shadowLightAltitude", 45.0))
        elif b.on("/depthShadow/enableCustomLightDir", False):
            sd = sun_dir(b.num("/depthShadow/azimuth", 170.0), b.num("/depthShadow/altitude", 40.0))
        else:
            sd = d
        v["shadow.toward"] = [-x for x in sd]
        # ---- paper shadow (5.4, 1.5)
        # (room keys under /pera_shadow/, the PeraObjShadow constructor's defaults; a category's peraShadow_* keys
        # over channel 1, the fade ones renamed: darknessFadeMin/Max, blurFadeMin/Max, shadowDarkness; channel 2
        # has no category form)
        PS = "/pera_shadow/"
        own = self.c("peraShadow_usePeraShadowLightDir", b.on(PS + "usePeraShadowLightDir", False))
        v["paper.own_dir"] = own
        v["paper.az"] = self.c("peraShadow_azimuth", b.num(PS + "azimuth", 125.0))
        v["paper.alt"] = self.c("peraShadow_altitude", b.num(PS + "altitude", 70.0))
        v["paper.offset_dir"] = self.c("peraShadow_useOffsetLightDir", b.on(PS + "useOffsetLightDir", True))
        v["paper.threshold"] = self.c("peraShadow_thresholdAngleDeg", b.num(PS + "thresholdAngleDeg", 60.0))
        v["paper.dark_fade_on"] = self.c("peraShadow_enableDarknessFade", b.on(PS + "enableDarknessFade", True))
        v["paper.dark_fade"] = [self.c("peraShadow_darknessFadeMin", b.num(PS + "darknessMinRate", 0.0)),
                                self.c("peraShadow_darknessFadeMax", b.num(PS + "darknessMaxRate", 8.0))]
        v["paper.blur_fade_on"] = self.c("peraShadow_enableBlurFade", b.on(PS + "enableBlurFade", True))
        v["paper.blur_fade"] = [self.c("peraShadow_blurFadeMin", b.num(PS + "blurMinRate", 0.2)),
                                self.c("peraShadow_blurFadeMax", b.num(PS + "blurMaxRate", 2.0))]
        v["paper.blur_taps"] = float(int(self.c("peraShadow_blurSamplingCount", b.num(PS + "blurSamplingCount", 8.0))))
        v["paper.blur_intensity"] = self.c("peraShadow_blurIntensity", b.num(PS + "blurIntensity", 10.0))
        v["paper.blur_bias"] = self.c("peraShadow_blurBias", b.num(PS + "blurBias", 20.0))
        v["paper2.own_dark"] = b.on(PS + "usePeraShadowDarkness2", False)
        v["paper2.darkness"] = b.num(PS + "peraShadowDarkness2", 100.0)
        v["paper2.dark_fade_on"] = b.on(PS + "enableDarknessFade2", True)
        v["paper2.dark_fade"] = [b.num(PS + "darknessMinRate2", 0.0), b.num(PS + "darknessMaxRate2", 8.0)]
        v["paper2.blur_fade_on"] = b.on(PS + "enableBlurFade2", True)
        v["paper2.blur_fade"] = [b.num(PS + "blurMinRate2", 0.2), b.num(PS + "blurMaxRate2", 2.0)]
        if self.c("peraShadow_usePeraShadowDarkness", b.on(PS + "usePeraShadowDarkness", False)):
            pd = self.c("peraShadow_shadowDarkness", b.num(PS + "peraShadowDarkness", 100.0))
        else:
            pd = v["shadow.darkness"]
        v["paper.darkness"] = pd
        # (5.4: every frame, every visible model with a casting paper-shadow component; no set switch turns it off)
        v["paper.on"] = b.on("/pera_shadow/visible", True)
        # (F18: the paper cards are kept out of the sun's cascades while the room shows paper shadows)
        v["shadow.cards_in_sun"] = not v["paper.on"]  # (the notes, F12: 0 only in gor_10, tou_20, one more)
        # ---- clear colour (2.1): sRGB to linear, over the exposure
        cc = b.vec("/env/clearColor", [0, 0, 0])
        v["clear.linear"] = [srgb_to_linear(x) / v["exposure.mul"] for x in cc]
        # ---- reflections (12.7, 1.5, 1.3): the room block, then the category's ssr_* keys over it
        v["ssr.on"] = b.on("/ssr/isActiveSSR", False) and not self.c("ssr_onlyIBL", b.on("/ssr/new/onlyIBL", False))
        v["ssr.normal_y"] = self.c("ssr_normalYThreshold", b.num("/ssr/normalYThreshold", 1.0))
        dcr = self.c("ssr_directColorRatio", b.num("/ssr/new/directColorRatio", 0.0))
        v["ssr.direct"] = dcr if dcr > 0 else -1.0
        v["ssr.color_range"] = self.c("ssr_colorRange", b.num("/ssr/colorRange", 1.0))
        v["ssr.ci_begin"] = self.c("ssr_colorIntensity_begin", b.num("/ssr/new/colorIntensity_begin", 1.0))
        v["ssr.ci_end"] = self.c("ssr_colorIntensity_end", b.num("/ssr/new/colorIntensity_end", 1.0))
        v["ssr.ci_distance"] = self.c("ssr_colorIntensity_distance", b.num("/ssr/new/colorIntensity_distance", 1.0))
        v["ssr.model_ci_begin"] = b.num("/ssr/new/model_ref/colorIntensity_begin", 0.5)
        v["ssr.model_ci_end"] = b.num("/ssr/new/model_ref/colorIntensity_end", 0.25)
        v["ssr.model_ci_distance"] = b.num("/ssr/new/model_ref/colorIntensity_distance", 10.0)
        v["caustics.on"] = b.on("/caustics/applyCaustics", False)
        # ---- characters (6.1)
        self.build_chara()
        # ---- effect.data (11.2)
        es = self.rm.effect.get(self.room)
        ev_ = SetView(es, "/0/")
        v["fxdata.ratio"] = ev_.num("nonMetalBeautyLightingRatio", 100.0) if es else 100.0
        v["fxdata.exposure"] = ev_.num("nonMetalExposureOnUnlit", 0.0) if es else 0.0
        # ---- probes (4.1, 4.4)
        ps = self.probe_set()
        ph = self.rm.probe_header(ps)
        v["probes.set"] = ps if ph else ""
        if ph:
            v["probes.grid"] = [float(x) for x in ph["n"]]
            v["probes.origin"] = ph["origin"]
            v["probes.cell"] = ph["cell"]
            v["probes.lamp_scale"] = ph["scale"] / (ph["reference"] or 160.0)
        else:
            v["probes.lamp_scale"] = 1.0 / 160.0

    def probe_set(self):
        """the probe set (4.4): the place's when the category names one, else the render set id's"""
        place = self.catv.text("place", "") if self.catv is not None else ""
        if place and self.rm.probe_header(place):
            return place
        # (Q2: the riddle-tower passages' scripts load <room>_after probes alone from STG8_06 (390) on)
        if self.room in ("las_19", "las_21", "las_23", "las_25") and self.story >= 390 and                 self.rm.probe_header(self.room + "_after"):
            return self.room + "_after"
        return self.set

    def build_chara(self):
        v = self.v
        # (the notes, P1: a set reached by script, rsh_04_noon, switches the chara set of its own name where one
        # exists, else the map's stays)
        name = "P_" + self.set
        cs = self.rm.chara.get(name)
        if cs is None:
            name = "P_" + self.room
            cs = self.rm.chara.get(name)
        if cs is None:
            name = "P_Default"
            cs = self.rm.chara.get(name)
        cv = SetView(cs, "/")
        v["chara.set"] = name if cs is not None else ""
        use = cv.on("peraCharaUseSubSetting", False)
        v["chara.use_sub"] = use
        vals = {"indirect": cv.num("peraCharaIndirectIntensity", 0.85),
                "probe_shadow": cv.num("peraCharaProbeShadowIntensity", 1.0),
                "emission": cv.num("peraCharaEmission", 0.15), "shading": cv.num("peraCharaShadingType", 0.5),
                "ratio": cv.num("peraCharaLightingRatio", 100.0), "direct": cv.num("peraCharaDirectIntensity", 1.0)}
        if use and self.catv is not None:
            # (the notes, P2: a C category's own pera keys, else the entry constants it was snapshotted with; only
            # "default" holds the chara set's)
            entry = {"indirect": 1.0, "probe_shadow": 1.0, "emission": 0.0, "shading": 1.0, "ratio": 100.0,
                     "direct": 1.0}
            for k, key in (("indirect", "peraIndirectScale"), ("probe_shadow", "peraCharaProbeShadowIntensity"),
                           ("emission", "peraEmission"), ("shading", "peraIsHalfLambert"),
                           ("ratio", "peraLightingRatio"), ("direct", "peraCharaDirectScale")):
                vals[k] = self.c(key, entry[k])
        for k, x in vals.items():
            v["chara." + k] = x
        v["chara.add_on"] = cv.on("peraCharaEnableAddColorParam", False)
        v["chara.add"] = cv.vec("peraCharaAddColorParam", [0, 0, 0])


# ------------------------------------------------------------------------- the rest each room's script gives ---
# Where our behaviour notes say which category (or set) a room rests on, by its story state (the capture rows' own
# state). Elsewhere a room rests on its own set with no category (the notes: categories come only from script calls).
REST = {
    "jon_06": ("jon_06", "C1", "8.1: before Bonetail, C1 at once on every entry"),
    "gor_01": ("gor_01", "", "2.8: no category at rest"),
    "las_29": ("las_29", "", "3.9: ordinary entry sets no sub category"),
}


def rest_of(room, dump_set, story=405):
    # (a2 follow-up, story 405) the fortress's load_draw_pram: aji_NN_red from STG7_25 (376) through STG8_END (402),
    # plain before and after; aji_04 then plays map anim C1 (evt_emergency); its quiz set only during the quiz
    if room == "aji_17" and story == 375:
        return ("aji_17_dark", "C1", "Q6: load_draw_pram, aji_17 at 375: its dark set, then C1")
    if room.startswith("aji_"):
        red = 376 <= story <= 402
        st = room + "_red" if red and dump_set == room + "_red" else room
        # (aji_04's "C1" is a map animation, not a sub render category: the render category stays the set's own)
        return (st, "", "Q5/Q6: load_draw_pram" + (" (_red)" if red else ""))
    # gon_11 from STG1_16 (55): ChangeSubRenderParams("C1", 0), the set stays gon_11
    if room == "gon_11":
        return ("gon_11", "C1" if story >= 55 else "", "Q5: C1 from STG1_16")
    if room in REST:
        return REST[room]
    if room.startswith("rsh_0") and dump_set.startswith(room + "_"):
        return (dump_set, "", "3.10: the zone's set, no category in the corridor")
    return (room, "", "1.1: no category unless a script sets one [assumed]")


# ------------------------------------------------------------------------------------------------- comparing ---
def close(kind, e, a):
    if kind in ("s",):
        return str(e) == str(a)
    if kind == "b":
        return bool(e) == bool(a)
    if kind == "i":
        return int(round(float(e))) == int(round(float(a)))
    if isinstance(e, list) or isinstance(a, list):
        if not isinstance(e, list) or not isinstance(a, list) or len(e) != len(a):
            return False
        return all(close("dir" if kind == "dir" else "f", x, y) for x, y in zip(e, a))
    e, a = float(e), float(a)
    if kind == "deg":
        d = (a - e + 180.0) % 360.0 - 180.0
        return abs(d) <= 0.25
    if kind == "dir":
        return abs(a - e) <= 0.01
    return abs(a - e) <= max(1e-3, 1e-3 * abs(e))


def fmt(x):
    if isinstance(x, float):
        return ("%.4f" % x).rstrip("0").rstrip(".") if x == x else "nan"
    if isinstance(x, list):
        return "(" + ", ".join(fmt(y) for y in x) + ")"
    if isinstance(x, bool):
        return "on" if x else "off"
    return str(x)


# a field that means nothing while its feature is off: the switch it hangs from (not judged when that switch is off
# in the remake's data and ours alike)
GATES = (("bloom.custom_", "bloom.mesh_mask"), ("bloom.", "bloom.on"), ("fog.height_", "fog.height_on"),
         ("fog.start", "fog.dist_on"), ("fog.end", "fog.dist_on"), ("fog.exp", "fog.dist_on"), ("fog.", "fog.on"),
         ("dof.", "dof.on"), ("ssao.", "ssao.on"), ("vignette.", "vignette.on"), ("ssr.", "ssr.on"), ("paper.darkness", "paper.on"),
         ("shadow.darkness", "shadow.sun_on"), ("shadow.depth_bias", "shadow.sun_on"),
         ("shadow.normal_offset", "shadow.sun_on"), ("shadow.paper_offset_scale", "shadow.sun_on"),
         ("shadow.toward", "shadow.sun_on"), ("shadow.diff_ibl_", "shadow.sun_on"), ("chara.add", "chara.add_on"))
# (compared through another field: the sun's azimuth and altitude as the direction it gives)
COVERED = {"sun.az": "sun.toward", "sun.alt": "sun.toward"}


def gate_of(name):
    for pre, gate in GATES:
        if name.startswith(pre) and name != gate:
            return gate
    return None


def compare_one(rm, dump):
    room = dump.get("room", "")
    sname = dump.get("set", room)
    cat = dump.get("category", "default")
    cat = "" if cat in ("default", "") else cat
    _STORY[0] = int(dump.get("story", 405) or 405)
    exp = Expected(rm, room, sname, cat, story=_STORY[0])
    act = dump.get("fields", {})
    rows = []
    for name, ev in exp.v.items():
        sec, kind = FIELDS.get(name, ("?", "f"))
        if name in ("set", "category"):
            continue
        if name not in act:
            gate, off = gate_of(name), None
            while gate and off is None:
                if gate in exp.v and gate in act:
                    off = gate if not exp.v[gate] and not act[gate] else ""
                else:
                    gate = gate_of(gate)  # (a switch not dumped hangs from its own: fog.dist_on from fog.on)
            if off:
                rows.append((name, "n/a", ev, None, sec, "%s off on both sides" % off))
            elif name in COVERED and COVERED[name] in act:
                rows.append((name, "n/a", ev, None, sec, "compared as %s" % COVERED[name]))
            else:
                rows.append((name, "unused", ev, None, sec, exp.notes.get(name, "")))
            continue
        ok = close(kind, ev, act[name])
        rows.append((name, "ok" if ok else "MISMATCH", ev, act[name], sec, exp.notes.get(name, "")))
    for name, av in act.items():
        if name not in exp.v and not name.startswith("_"):
            rows.append((name, "no rule", None, av, FIELDS.get(name, ("?",))[0], ""))
    # the state the room rests on (when the notes say which)
    rset_, rcat, why = rest_of(room, sname, int(dump.get("story", 405) or 405))
    st_ok = dump.get("at_rest", True) is False or (rset_ == sname and (rcat or "default") == (cat or "default"))
    rows.insert(0, ("state", "ok" if st_ok else "question" if "[assumed]" in why else "MISMATCH", "%s / %s" % (rset_, rcat or "default"),
                    "%s / %s" % (sname, cat or "default"), why.split(":")[0], why))
    # (a set a script reached: whether its call also switched the chara set is known for the rsh rooms only)
    if sname != room and exp.v.get("chara.set") == "P_" + sname and not room.startswith("rsh_"):
        rows = [(r[0], "question", r[2], r[3], r[4], "6.1: did the script that reached this set switch the chara set "
                 "too (ChangeRenderParamsAndTryOther) or not?") if r[0].startswith("chara.") and r[1] == "MISMATCH"
                else r for r in rows]
    # (a story-state probe set, las_NN_after, with no render set of that name: which call loads it, and whether the
    # render set then falls to fld_default, is not in the notes)
    ps = str(act.get("probes.set", ""))
    if ps.startswith(room + "_") and ps != sname and ps != exp.probe_set():
        rows = [(r[0], "question", r[2], r[3], r[4], "4.4: a state probe set (%s) under render set %s: is it loaded "
                 "by a render-params call whose set is missing (then fld_default), or by change grid light probe?"
                 % (ps, sname)) if r[0].startswith("probes.") and r[1] == "MISMATCH" else r for r in rows]
    # (Q15: aji_04's init runs evt_emergency: the map's material clip C1, C2 at exactly STG7_25, our 376)
    if room == "aji_04" and "map.clip" in act:
        want = "C2" if _STORY[0] == 376 else "C1"
        rows.append(("map.clip", "ok" if act["map.clip"] == want else "MISMATCH", want, act["map.clip"], "Q15",
                     "gmap::ChangeAnime by evt_emergency"))
    # lists (lamps, effects, decals, camera): their own comparers
    for key, fn in LIST_COMPARERS.items():
        if key in dump:
            rows.extend(fn(rm, room, sname, cat, dump[key]))
    return exp, rows


# ---- the road camera (camera notes 3): map/field/<room>.cam(.zst), an object file whose .data holds a header (field of
# view, near, far as its first three floats) and the curve records, each starting with its CamCrv_ name. In a record,
# distance, elevation and look-at turn are each a float followed by its animation hook (enable, curve index); the
# offsets below are this tool's own census (the placeholder CamCrv_Rserve's 60 / 16 / -6 in every room that has only it)
CAM_DIST, CAM_ELEV, CAM_TURN = 0x6C, 0x78, 0x84


def cam_data(rm, room):
    import struct
    path = os.path.join(rm.root, "map", "field", room + ".cam.zst")
    raw = None
    if os.path.isfile(path):
        raw = unzst(path)
    elif os.path.isfile(path[:-4]):
        raw = open(path[:-4], "rb").read()
    if raw is None or raw[:4] != b"\x7fELF":
        return None
    shoff = struct.unpack_from("<Q", raw, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", raw, 0x3A)
    secs = [struct.unpack_from("<IIQQQQ", raw, shoff + i * shentsize) for i in range(shnum)]
    names = secs[shstrndx][4]
    data = None
    for name, typ, _flags, _addr, off, size in secs:
        if raw[names + name:raw.index(b"\0", names + name)] == b".data":
            data = raw[off:off + size]
    if data is None:
        return None
    fov, near, far = struct.unpack_from("<3f", data, 0)
    curves = {}
    i = 0
    while True:
        i = data.find(b"CamCrv_", i)
        if i < 0:
            break
        nm = data[i:data.index(b"\0", i)].decode("ascii", "replace")
        rec = {}
        for key, off in (("distance", CAM_DIST), ("elevation", CAM_ELEV), ("turn", CAM_TURN)):
            v, hook = struct.unpack_from("<fI", data, i + off)
            rec[key] = v
            rec[key + "_animated"] = hook != 0
        curves[nm] = rec
        i += len(nm)
    return {"fov": fov, "near": near, "far": far, "curves": curves}


def cmp_camera(rm, room, sname, cat, cam):
    rows = []
    c = cam_data(rm, room)
    if c is None:
        return [("camera", "no rule", None, cam.get("curve"), "camera 3", "no .cam for the room")]
    curve = cam.get("curve", "")
    rows.append(("camera.fov", "ok" if close("f", c["fov"], cam.get("fov", 0)) else "MISMATCH", c["fov"],
                 cam.get("fov"), "camera 3 / 5.5", "the header's field of view"))
    rec = c["curves"].get(curve)
    if rec is None:
        rows.append(("camera.curve", "MISMATCH" if curve else "unused", sorted(c["curves"]), curve, "camera 5.1",
                     "the curve followed is not in the room's file"))
        return rows
    # (a placeholder-only room follows Mario on CamCrv_Rserve like any road: 9.3, 11-29j, over camera 5.6)
    for key in ("distance", "elevation", "turn"):
        if rec[key + "_animated"]:
            rows.append(("camera." + key, "n/a", rec[key], cam.get(key), "camera 3",
                         "animated by its curve (sampled at the pivot's t): not compared"))
            continue
        ok = close("f", rec[key], cam.get(key, float("nan")))
        rows.append(("camera." + key, "ok" if ok else "MISMATCH", rec[key], cam.get(key), "camera 3 / 5.5",
                     curve))
    return rows


# ---- the effects (11.2, the notes' F6 / F10): effect/particle/<file>.ptcl(.zst), VFXB sections (magic, size, child,
# next, sub, data offset as six u32), ESET sets holding EMTR emitters (children are child emitters); each emitter's
# data block has its name at +0x10 and the fields below
NONE32 = 0xFFFFFFFF
EMITTER_FIELDS = {  # dump field -> (offset, kind, section)
    "path": (0x764, "i32", "11.2 path table"),
    "blend_preset": (0x89E, "u8", "11.2 render state"),
    "depth_test": (0x899, "b", "11.2 render state"),
    "depth_write": (0x89B, "b", "11.2 render state"),
    "color_scale": (0x3B0, "f32", "11.2 / 3.9"),
    "offset_mode": (0x8AC, "u8", "11.2, F10 camera offset"),
    "offset": (0xD8, "f32", "11.2, F10 camera offset"),
}
_PTCL = {}


def ptcl_emitters(rm, name):
    import struct
    if name in _PTCL:
        return _PTCL[name]
    out = {}
    path = os.path.join(rm.root, "effect", "particle", name + ".ptcl.zst")
    if os.path.isfile(path):
        d = unzst(path)

        def walk(o, eset):
            while o != NONE32 and o + 0x18 <= len(d):
                mag = d[o:o + 4]
                _size, child, nxt, _sub, doff = struct.unpack_from("<5I", d, o + 4)
                at = o + doff
                if mag == b"ESET":
                    eset = d[at + 0x10:at + 0x50].split(bytes(1))[0].decode("ascii", "replace")
                elif mag == b"EMTR":
                    nm = d[at + 0x10:at + 0x50].split(bytes(1))[0].decode("ascii", "replace")
                    out.setdefault((eset, nm), at)
                if child != NONE32 and mag in (b"ESET", b"EMTR"):
                    walk(o + child, eset)
                o = o + nxt if nxt != NONE32 else NONE32
        walk(0x60, "")
        out = {k: (d, at) for k, at in out.items()}
    _PTCL[name] = out
    return out


def emitter_expected(d, at):
    import struct
    v = {}
    for k, (off, kind, _sec) in EMITTER_FIELDS.items():
        if kind == "i32":
            v[k] = struct.unpack_from("<i", d, at + off)[0]
        elif kind == "u8":
            v[k] = d[at + off]
        elif kind == "b":
            v[k] = d[at + off] != 0
        else:
            v[k] = struct.unpack_from("<f", d, at + off)[0]
    v["pivot"] = list(struct.unpack_from("<2f", d, at + 0xD0))
    v["blend_enable"] = d[at + 0x898] != 0
    return v


def cmp_emitters(rm, room, sname, cat, ems):
    rows = []
    n_ok = 0
    for em in ems:
        tab = ptcl_emitters(rm, em.get("file", ""))
        hit = tab.get((em.get("set", ""), em.get("emitter", "")))
        tag = "fx %s/%s" % (em.get("set"), em.get("emitter"))
        if hit is None:
            rows.append((tag, "no rule", None, em.get("file"), "11.2", "not found in the file"))
            continue
        ev = emitter_expected(*hit)
        for k, (_off, kind, sec) in EMITTER_FIELDS.items():
            if k not in em:
                continue
            ok = close("b" if kind == "b" else "f", ev[k], em[k])
            if ok:
                n_ok += 1
            else:
                rows.append((tag + "." + k, "MISMATCH", ev[k], em[k], sec, ""))
        if "pivot" in em and isinstance(em["pivot"], list):
            if close("f", ev["pivot"], em["pivot"]):
                n_ok += 1
            else:
                rows.append((tag + ".pivot", "MISMATCH", ev["pivot"], em["pivot"], "11.2, F10 pivot", ""))
        # (F11: +0x898 is target 0's blend enable, the +0x89e preset its factors; when set, paths 3, 8, 11, 12 and
        # 16 also alpha-blend target 1)
        if "blend_on" in em:
            if bool(em["blend_on"]) == ev["blend_enable"]:
                n_ok += 1
            else:
                rows.append((tag + ".blend_on", "MISMATCH", ev["blend_enable"], em["blend_on"], "11.2, F11", ""))
        if "blend_target1" in em:
            t1 = ev["blend_enable"] and ev["path"] in (3, 8, 11, 12, 16)
            if bool(em["blend_target1"]) == t1:
                n_ok += 1
            else:
                rows.append((tag + ".blend_target1", "MISMATCH", t1, em["blend_target1"], "11.2, F11", ""))
    rows.append(("fx (%d emitters)" % len(ems), "ok", n_ok, n_ok, "11.2", "fields that match"))
    return rows


# ---- the light decals (12.2, 12.6): each decal shape is <bone>__<material>; the bone's user data DecalParams (15
# floats: 9 intensity, 10 shadow reception, 11 kind). Read from the map model by its strings: a user-data entry is
# (name string, data, count u32, type u32: 1 float), a bone record (name string, its user-data array, ...), each
# string a u16 length and its characters
_DECALS = {}


def decal_params(rm, mapname):
    import struct
    if mapname in _DECALS:
        return _DECALS[mapname]
    out = {}
    path = os.path.join(rm.root, "map", "field", mapname + ".bfres.zst")
    if os.path.isfile(path):
        d = unzst(path)

        def s_at(o):
            if not 0 <= o < len(d) - 2:
                return ""
            n = struct.unpack_from("<H", d, o)[0]
            return d[o + 2:o + 2 + n].decode("ascii", "replace")

        so = d.find(bytes([11, 0]) + b"DecalParams")
        j = 0
        ptr = struct.pack("<Q", so) if so >= 0 else None
        while ptr is not None:
            j = d.find(ptr, j)
            if j < 0:
                break
            dp, cnt, typ = struct.unpack_from("<QII", d, j + 8)
            if 0 < cnt < 64 and typ == 1 and dp + 4 * cnt <= len(d):
                vals = struct.unpack_from("<%df" % cnt, d, dp)
                # (the bone: a record whose user-data array (+8) holds this entry, its count the u16 at +0x32)
                hit = None
                for base in range(j, max(j - 0x40 * 32, 0), -0x40):
                    k = d.find(struct.pack("<Q", base))
                    while k >= 0 and hit is None:
                        if k >= 8 and k - 8 + 0x34 <= len(d):
                            n = struct.unpack_from("<H", d, k - 8 + 0x32)[0]
                            nm = s_at(struct.unpack_from("<Q", d, k - 8)[0])
                            if 0 < n <= 64 and base + n * 0x40 > j and nm and nm.isprintable() and len(nm) < 96:
                                hit = nm
                        k = d.find(struct.pack("<Q", base), k + 1)
                    if hit:
                        out[hit] = list(vals)
                        break
            j += 1
    _DECALS[mapname] = out
    return out


def cmp_decals(rm, room, sname, cat, decals):
    rows = []
    n_ok = 0
    mapname = room
    table = decal_params(rm, mapname)
    for dc in decals:
        if dc.get("model", mapname) != mapname:
            continue  # (an object's decals: its own model, not read here)
        vals = table.get(dc.get("bone", ""))
        if vals is None or len(vals) < 15:
            continue  # (only the light decals' 15 floats are named)
        tag = "decal %s" % dc.get("bone")
        for k, i in (("intensity", 9), ("shadow", 10)):
            if close("f", vals[i], dc.get(k, float("nan"))):
                n_ok += 1
            else:
                rows.append((tag + "." + k, "MISMATCH", vals[i], dc.get(k), "12.2 / 12.6", "DecalParams %d" % i))
    rows.append(("decals (%d)" % len(decals), "ok", n_ok, n_ok, "12.2", "light decal fields that match"))
    return rows


# ---- the lamps (3.1 - 3.3): map/field/<model>.light.bfres(.zst), its light animations (FLIT records: the magic,
# then the name string at +8, the user-data array at +0x20, the type string, point or spot, at +0x30). A lamp takes
# its settings from the light animation of its key's name with a LightParams float array; the first in the file
# stands in for scene 0's [the file's first scene holds every lamp in the rooms checked]. Colour and animated
# intensity come from curves, not read here
_LIGHTS = {}


def light_params(rm, model):
    import struct
    if model in _LIGHTS:
        return _LIGHTS[model]
    out = {}
    path = os.path.join(rm.root, "map", "field", model + ".light.bfres.zst")
    if os.path.isfile(path):
        d = unzst(path)

        def s_at(o):
            if not 0 < o < len(d) - 2:
                return None
            n = struct.unpack_from("<H", d, o)[0]
            try:
                t = d[o + 2:o + 2 + n].decode("ascii")
            except UnicodeDecodeError:
                return None
            return t if t.isprintable() else None

        f = d.find(b"FLIT")
        while f >= 0:
            name = s_at(struct.unpack_from("<Q", d, f + 8)[0])
            arr = struct.unpack_from("<Q", d, f + 0x20)[0]
            kind = s_at(struct.unpack_from("<Q", d, f + 0x30)[0])
            if name and kind in ("point", "spot") and name not in out and 0 < arr < len(d):
                for i in range(32):
                    e = arr + i * 0x40
                    if e + 0x18 > len(d):
                        break
                    un = s_at(struct.unpack_from("<Q", d, e)[0])
                    if un is None:
                        break
                    dp, cnt, typ = struct.unpack_from("<QII", d, e + 8)
                    if un == "LightParams" and typ == 1 and 0 < cnt < 32:
                        out[name] = (kind, list(struct.unpack_from("<%df" % cnt, d, dp)))
                        break
            f = d.find(b"FLIT", f + 4)
    _LIGHTS[model] = out
    return out


def lamp_expected(kind, lp):
    def at(i, dflt):
        return lp[i] if i < len(lp) else dflt
    if kind == "point":
        inner, outer = at(1, 1.0), at(2, 5.0)
        v = {"shadow": at(3, 0) != 0, "dark_flame": at(7, 0) != 0, "diffuse_off": at(8, 0) != 0,
             "channel": at(9, 0) >= 1, "wrap": at(10, 1.0), "spec": at(11, 1.0), "back": at(12, 0) == 0}
        hi = 200.0
    else:
        inner, outer = at(3, 1.0), at(4, 5.0)
        v = {"cone_in": at(1, 20.0), "cone_out": at(2, 80.0), "shadow": at(5, 0) != 0, "diffuse_off": at(6, 0) != 0,
             "channel": at(8, 0) >= 1, "wrap": at(9, 1.0), "spec": at(10, 1.0), "back": at(11, 0) == 0}
        hi = 1000.0
    outer = min(max(outer, 0.02), hi)
    inner = min(max(inner, 0.01), outer - 0.01)
    v["inner"], v["outer"] = inner, outer
    return v


def name_key(name):
    """a remake name's key, "#h" + its 64-bit FNV-1a (the committed tables keep keys, not names)"""
    h = 0xcbf29ce484222325
    for b in name.encode():
        h = ((h ^ b) * 0x100000001b3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % h


# The lamps a room's script holds at fixed values as it loads (Q6/Q7): gon_11 from story 55 plays its light
# animation 3, the six C2 spots lit (intensity, colour), the two event spots off. By the lamps' keys
SCRIPT_LAMPS = {
    "gon_11": (55, {
        "#he91fb1a0d2aace64": (50.0, (0.9, 0.9, 1.0)), "#he91fb4a0d2aad37d": (30.0, (0.9, 0.9, 1.0)),
        "#he91fb3a0d2aad1ca": (45.0, (0.9, 0.9, 1.0)), "#he91faea0d2aac94b": (35.0, (0.9, 0.9, 1.0)),
        "#he91fada0d2aac798": (30.0, (1.0, 1.0, 1.0)), "#h33df38864b73b46f": (50.0, (1.0, 1.0, 1.0)),
        "#h61bb2c59f23ba767": (0.0, None), "#h61bb2d59f23ba91a": (0.0, None)}),
}
_STORY = [405]


def cmp_lamps(rm, room, sname, cat, lamps):
    rows = []
    n_ok = n_seen = 0
    table = light_params(rm, room)
    held = SCRIPT_LAMPS.get(room)
    held = held[1] if held and _STORY[0] >= held[0] else {}
    for lm in lamps:
        want = held.get(name_key(lm.get("name", "")))
        hit = table.get(lm.get("name", ""))
        if want is not None:
            got = float(lm.get("intensity", 0.0)) * float(lm.get("anim", 0.0))  # (Q14: LightParams[0] x anim x)
            want = (want[0] * (hit[1][0] if hit and hit[1] else 0.0), want[1])
            ok = abs(got - want[0]) <= max(1e-3, 1e-3 * want[0])
            n_ok += ok
            if not ok:
                rows.append(("lamp %s.held_intensity" % lm.get("name"), "MISMATCH", want[0], got, "Q7",
                             "LightParams[0] x the script's light animation's intensity"))
            if want[1] is not None and "rgb" in lm:
                if close("f", list(want[1]), lm["rgb"]):
                    n_ok += 1
                else:
                    rows.append(("lamp %s.held_rgb" % lm.get("name"), "MISMATCH", list(want[1]), lm["rgb"], "Q7", ""))
        hit = table.get(lm.get("name", ""))
        if hit is None:
            continue
        n_seen += 1
        ev = lamp_expected(*hit)
        for k, e in ev.items():
            dk = {"cone_in": "cone_in", "cone_out": "cone_out"}.get(k, k)
            if dk not in lm:
                continue
            ok = close("b" if isinstance(e, bool) else "f", e, lm[dk])
            if ok:
                n_ok += 1
            else:
                rows.append(("lamp %s.%s" % (lm.get("name"), k), "MISMATCH", e, lm[dk], "3.2 / 3.3", hit[0]))
    rows.append(("lamps (%d, %d in the light file)" % (len(lamps), n_seen), "ok", n_ok, n_ok, "3", ""))
    return rows


LIST_COMPARERS = {"camera": cmp_camera, "emitters": cmp_emitters, "decals": cmp_decals, "lamps": cmp_lamps}


def cmd_compare(a):
    rm = Remake(a.remake)
    files = sorted(glob.glob(os.path.join(a.dumps, "**", "*.json"), recursive=True))
    results = []
    for f in files:
        try:
            dump = json.load(open(f, encoding="utf-8"))
        except (OSError, ValueError) as e:
            print("unreadable %s: %s" % (f, e), file=sys.stderr)
            continue
        if "fields" not in dump:
            continue
        exp, rows = compare_one(rm, dump)
        results.append((dump, rows, exp))
    # one result per room-state (the last dump of each)
    by = {}
    for dump, rows, exp in results:
        by[(dump.get("room"), dump.get("set"), dump.get("category"))] = (dump, rows, exp)
    lines = []
    n_pass = 0
    table = []
    for key in sorted(by, key=lambda k: tuple(str(x) for x in k)):
        dump, rows, exp = by[key]
        bad = [r for r in rows if r[1] == "MISMATCH"]
        used = [r for r in rows if r[1] in ("ok", "MISMATCH")]
        # (a field the spec gives that our renderer doesn't use is a fail too: a pass is every field used and equal)
        if not bad and not any(r[1] == "unused" for r in rows):
            n_pass += 1
        table.append((key, len(used), len(bad), len([r for r in rows if r[1] == "unused"]), dump))
    all_states = []
    for s in rm.set_names():
        all_states.append((s, ""))
        for c in rm.categories(s):
            all_states.append((s, c))
    lines.append("# Remake rooms parity")
    lines.append("")
    lines.append("Made by tools/port/remake_parity.py compare from the game's TTYD_REMAKE_PARITY_DUMP files and the "
                 "player's own remake files. Internal; never committed.")
    lines.append("")
    lines.append("- Room-states the remake has data for (named render sets x their categories): **%d** (%d sets)"
                 % (len(all_states), len(rm.set_names())))
    lines.append("- Room-states dumped by the game and checked: **%d**" % len(by))
    lines.append("- PASS (every spec'd field used by our renderer and matching; a field not used is a fail): **%d** of %d"
                 % (n_pass, len(by)))
    lines.append("- Story values are the GameCube's (GSW 0): the remake numbers its 406 steps from 0 with no gaps, the "
                 "same as ours through STG4_04 (185); ours has a value 186 with no step of its own, so from STG4_04_01 "
                 "on ours is the remake's + 1 (STG7_25 375 -> 376, STG8_END 401 -> 402)")
    lines.append("")
    lines.append("| room | set | category | fields used | mismatches | not used | result |")
    lines.append("|---|---|---|---|---|---|---|")
    for key, nu, nb, nn, dump in table:
        lines.append("| %s | %s | %s | %d | %d | %d | %s |" % (key[0], key[1], key[2], nu, nb, nn,
                                                               "PASS" if nb == 0 and nn == 0 else "FAIL"))
    lines.append("")
    lines.append("## Mismatches")
    for key in sorted(by, key=lambda k: tuple(str(x) for x in k)):
        dump, rows, exp = by[key]
        bad = [r for r in rows if r[1] == "MISMATCH"]
        if not bad:
            continue
        lines.append("")
        lines.append("### %s (set %s, %s)" % key)
        lines.append("| field | expected | actual | section | note |")
        lines.append("|---|---|---|---|---|")
        for r in bad:
            lines.append("| %s | %s | %s | %s | %s |" % (r[0], fmt(r[2]), fmt(r[3]), r[4], r[5]))
    lines.append("")
    lines.append("## Not used by our renderer (expected values with no counterpart in the dump)")
    unused = {}
    for key, (dump, rows, exp) in by.items():
        for r in rows:
            if r[1] == "unused":
                unused.setdefault(r[0], set()).add(key[0])
    for name in sorted(unused):
        lines.append("- %s (%s): %d room-states" % (name, FIELDS.get(name, ("?",))[0], len(unused[name])))
    norule = {}
    for key, (dump, rows, exp) in by.items():
        for r in rows:
            if r[1] == "no rule":
                norule.setdefault(r[0], set()).add(key[0])
    if norule:
        lines.append("")
        lines.append("## Dumped with no expected rule")
        for name in sorted(norule):
            lines.append("- %s: %d room-states" % (name, len(norule[name])))
    asked = {}
    for key, (dump, rows, exp) in by.items():
        for r in rows:
            if r[1] == "question":
                asked.setdefault(r[5], []).append("%s %s (expected %s, ours %s)" % (key[0], r[0], fmt(r[2]),
                                                                                    fmt(r[3])))
    if asked:
        lines.append("")
        lines.append("## Listed, not judged (the notes disagree)")
        for q, where in sorted(asked.items()):
            lines.append("- %s: %d, e.g. %s" % (q, len(where), "; ".join(where[:3])))
    qs = sorted(set(QUESTIONS))
    if qs:
        lines.append("")
        lines.append("## Open questions (the notes are silent or ambiguous)")
        for q in qs:
            lines.append("- " + q)
    out = "\n".join(lines) + "\n"
    if a.report:
        os.makedirs(os.path.dirname(os.path.abspath(a.report)), exist_ok=True)
        open(a.report, "w", encoding="utf-8").write(out)
    if a.json:
        json.dump({"%s|%s|%s" % k: [list(map(lambda x: x if not isinstance(x, set) else list(x), r))
                                     for r in rows] for k, (d, rows, e) in by.items()},
                  open(a.json, "w", encoding="utf-8"), indent=1, default=str)
    print("checked %d room-states, %d pass, %d fail" % (len(by), n_pass, len(by) - n_pass))
    for key, nu, nb, nn, dump in table:
        print("  %-8s %-18s %-8s %3d used %3d bad  %s" % (key[0], key[1], key[2], nu, nb, "PASS" if nb == 0 and nn == 0 else "FAIL"))


QUESTIONS = []


def cmd_states(a):
    rm = Remake(a.remake)
    rooms = set(a.rooms.split(",")) if a.rooms else None
    n = 0
    for s in rm.set_names():
        if rooms and s.split("_")[0] + "_" + s.split("_")[1] not in rooms and s not in rooms:
            continue
        cats = rm.categories(s)
        print("%s: base%s" % (s, "".join(" " + c for c in cats)))
        n += 1 + len(cats)
    print("%d room-states" % n)


def cmd_expected(a):
    rm = Remake(a.remake)
    e = Expected(rm, a.room, a.set, a.cat or "")
    if a.json:
        print(json.dumps({"values": e.v, "notes": e.notes}, indent=1))
        return
    for k, x in e.v.items():
        print("%-28s %-40s %s" % (k, fmt(x), FIELDS.get(k, ("?",))[0]))
    for k, n in e.notes.items():
        print("note %s: %s" % (k, n))


# ------------------------------------------------------------------------------------------- running the game ---
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
RUN_SETTINGS = {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1, "update_check": 0,
                "paper_notes": 0, "widescreen": 1, "aspect_ratio": 6, "background_input": 1, "remake_look": 2,
                "remake_rooms": 2, "remake_levels_060": 1, "remake_menus": 0, "playable_luigi": 0}


def run_one(job):
    """one game in one GameCube room (a fresh user folder, TTYD_FAST, offscreen): its parity dumps into out/dumps"""
    import shutil
    import subprocess
    room, story, extra, a = job
    tag = room + ("@" + str(story) if story else "")
    d = os.path.join(a.out, "runs", tag.replace("@", "_s"))
    shutil.rmtree(d, ignore_errors=True)
    user = os.path.join(d, "user")
    os.makedirs(user)
    with open(os.path.join(user, "settings.txt"), "w") as f:
        f.write("".join("%s=%s\n" % kv for kv in RUN_SETTINGS.items()))
    inp = os.path.join(d, "input.txt")
    # (+PRE=...: input lines run once the room is in, before the wait, ';' between them: the reference capture's own
    # framing, walk_to X Z to where its Mario stood)
    pre = "".join(kv.split("=", 1)[1].replace(";", "\n") + "\n" for kv in extra if kv.startswith("PRE="))
    extra = [kv for kv in extra if not kv.startswith("PRE=")]
    with open(inp, "w") as f:
        shot = "shot parity\nwait 30\n" if a.shot else ""
        f.write("wait_map %s 1200\n%swait %d\n%send\n" % (room, pre, a.frames, shot))
    dumps = os.path.join(a.out, "dumps", tag.replace("@", "_s"))
    if a.keep and glob.glob(os.path.join(dumps, "*.json")):
        shutil.rmtree(d, ignore_errors=True)
        return "%s: kept" % tag
    shutil.rmtree(dumps, ignore_errors=True)
    env = dict(os.environ, TTYD_OFFSCREEN="1", TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_STORY=str(story or 405),
               TTYD_PARTY="1", TTYD_MAP=room, TTYD_INPUT=inp, TTYD_WINDOW_POS="-5000,-5000",
               TTYD_WINDOW_SIZE="1280x720", TTYD_REMAKE_ROOT=a.remake, TTYD_REMAKE_PARITY_DUMP=dumps,
               TTYD_GOD="1", TTYD_AUTO_TEXT="1", TTYD_DISC_DIRECT="1", TTYD_SHOT_DIR=d, TTYD_REMAKE_ROOMS_DEV="1", TTYD_CACHE_DIR=os.path.join(a.out, ".cache"))
    for kv in extra:
        k, v = kv.split("=", 1)
        env[k] = v
    for kv in a.env or []:
        k, v = kv.split("=", 1)
        env[k] = v
    os.makedirs(env["TTYD_CACHE_DIR"], exist_ok=True)
    with open(os.path.join(d, "stdout.log"), "w", encoding="utf-8", errors="replace") as log:
        try:
            rc = subprocess.run([a.exe, a.iso], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=a.timeout,
                                cwd=os.path.dirname(a.exe)).returncode
        except subprocess.TimeoutExpired:
            rc = "timeout"
    shutil.rmtree(user, ignore_errors=True)
    n = len(glob.glob(os.path.join(dumps, "*.json")))
    return "%s: rc=%s, %d dumps" % (tag, rc, n)


def cmd_run(a):
    from concurrent.futures import ThreadPoolExecutor
    jobs = []
    for r in a.rooms.split(","):
        r = r.strip()
        if not r:
            continue
        room, _, story = r.partition("@")
        extra = []
        if "+" in story:
            story, _, rest = story.partition("+")
            extra = rest.split("+")
        jobs.append((room, int(story) if story else 0, extra, a))
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for line in ex.map(run_one, jobs):
            print(line, flush=True)


def main():
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    try:
        import local_paths  # noqa: F401  (this machine's paths: git-ignored local-docs/paths.env)
    except ImportError:
        pass
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--remake", default=os.environ.get("PAPERCUT_REMAKE_DIR", ""), help="the extracted remake folder (the player's own)")
    sp = p.add_subparsers(dest="cmd", required=True)
    s = sp.add_parser("states")
    s.add_argument("--rooms")
    s.set_defaults(fn=cmd_states)
    e = sp.add_parser("expected")
    e.add_argument("--room", required=True)
    e.add_argument("--set")
    e.add_argument("--cat")
    e.add_argument("--json", action="store_true")
    e.set_defaults(fn=cmd_expected)
    c = sp.add_parser("compare")
    c.add_argument("dumps")
    c.add_argument("--report")
    c.add_argument("--json")
    c.set_defaults(fn=cmd_compare)
    r = sp.add_parser("run", help="play the game in each room (offscreen, TTYD_FAST, fresh user folders) for dumps")
    r.add_argument("--rooms", required=True, help="GameCube rooms, room[@story][+KEY=VALUE...], comma separated")
    r.add_argument("--out", required=True, help="where runs/ and dumps/ go (keep it outside the tree)")
    r.add_argument("--exe", default=os.path.join(ROOT, "build-pc-us-aurora", "ttyd-us.exe"))
    r.add_argument("--iso", default=os.environ.get("TTYD_ISO") or (glob.glob(
        os.path.join(os.path.dirname(ROOT), "ttyd-port", "orig", "G8ME01", "*.iso")) or [""])[0])
    r.add_argument("--jobs", type=int, default=2)
    r.add_argument("--frames", type=int, default=150, help="frames to stay once in the room")
    r.add_argument("--timeout", type=int, default=420)
    r.add_argument("--env", action="append")
    r.add_argument("--keep", action="store_true", help="skip rooms that already have a dump")
    r.add_argument("--shot", action="store_true", help="a still of the room at the end (into the run folder)")
    r.set_defaults(fn=cmd_run)
    a = p.parse_args()
    if a.cmd != "run":
        pass
    if not os.path.isdir(a.remake):
        raise SystemExit("no remake folder at %s (--remake or $PAPERCUT_REMAKE_DIR)" % a.remake)
    a.fn(a)


if __name__ == "__main__":
    main()
