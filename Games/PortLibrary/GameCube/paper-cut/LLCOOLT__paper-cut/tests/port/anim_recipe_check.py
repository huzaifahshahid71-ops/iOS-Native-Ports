#!/usr/bin/env python3
"""Play as's recipe-made models, C against Python: tests/port/anim_recipe_test (port/src/common/anim_recipe_pc.c,
what the game runs at startup) against tools/port/anim_recipe.py make_pick, byte for byte, for the proof
(tests/port/anim_recipes), from the player's disc.

  anim_recipe_check.py TEST_EXE [ISO]     (ISO: default orig/G8ME01's; every model is the same on the three discs)

Needs the disc (its models are never in the repository); without one it says so and passes.
"""
import json
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, "tools", "port"))

import anim_recipe  # noqa: E402
import gcdisc  # noqa: E402

# (the test's name for it, the recipe, the name the game gives the model)
RECIPES = [
    ("proof", os.path.join(HERE, "anim_recipes", "c_pkr_proof.json"), "c_pkr_proof"),
    # Patty (Luigi's sixth partner): his own stand and the Spania's animations (from_model c_hannya, its texture
    # switches by image name), as luigi_model_pc.c makes him (tools/port/patty_motions.py)
    ("patty", os.path.join(REPO, "port", "assets", "luigi", "art", "recipes", "patty.anim"), "c_lp_hannya"),
]


def main():
    exe = os.path.abspath(sys.argv[1])
    iso = sys.argv[2] if len(sys.argv) > 2 else None
    if iso is None:
        d = os.path.join(REPO, "orig", "G8ME01")
        isos = [os.path.join(d, n) for n in (os.listdir(d) if os.path.isdir(d) else []) if n.lower().endswith(".iso")]
        if not isos:
            print("anim_recipe_check: no disc in orig/G8ME01: skipped")
            return 0
        iso = isos[0]
    disc = gcdisc.Disc(iso)
    bad = 0
    with tempfile.TemporaryDirectory() as tmp:
        for key, path, name in RECIPES:
            recipe = json.load(open(path, encoding="utf-8"))
            model = disc.read("a/" + recipe["model"])
            src = os.path.join(tmp, recipe["model"])
            open(src, "wb").write(model)
            # (a from_model's file beside it, where the test reads it)
            for other in sorted({a["from_model"] for a in recipe["anims"].values() if a.get("from_model")}):
                open(os.path.join(tmp, other), "wb").write(disc.read("a/" + other))
            anim_recipe.LOADER = lambda m: disc.read("a/" + m)
            want = anim_recipe.make_pick(model, recipe, name)
            out = os.path.join(tmp, name)
            r = subprocess.run([exe, src, key, name, out], capture_output=True, text=True)
            got = open(out, "rb").read() if r.returncode == 0 and os.path.exists(out) else None
            if got == want:
                print("anim_recipe_check: %s: %d animations, %d bytes, the same" % (key, len(recipe["anims"]), len(want)))
                continue
            bad += 1
            if got is None:
                print("anim_recipe_check: %s: the C maker failed: %s" % (key, (r.stdout + r.stderr).strip()))
                continue
            at = next((i for i in range(min(len(got), len(want))) if got[i] != want[i]), min(len(got), len(want)))
            print("anim_recipe_check: %s: differs at 0x%X (C %d bytes, Python %d)" % (key, at, len(got), len(want)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
