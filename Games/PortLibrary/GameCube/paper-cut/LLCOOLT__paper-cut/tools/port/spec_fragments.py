"""Per-feature spec files for the test-row generators (hot files split, 0.6.0): a generator's LABS (a dict by id, or
a list) is its own literal plus every tools/port/specs/<generator>/*.py, by file name, so two branches that add
rows each add a file of their own and never touch the same lines.

A spec file is run with the generator's names in scope (its helpers and constants as they stand where the
generator calls extend(): pick, PRE, WALK ...) and sets LABS, the same shape as the generator's:

    # tools/port/specs/gen_labs_grad_c2/my_feature.py
    LABS = {"my_feature": dict(row="Graphics/My feature", key="my_feature", presses=1, value=1, ...)}

An id that is already there stops the generator (a dict); its --check works as before.
"""
import glob
import os

HERE = os.path.dirname(os.path.abspath(__file__))


def extend(labs, generator, names):
    """labs (dict or list) with tools/port/specs/<generator>/*.py's LABS added, by file name; returns labs"""
    for path in sorted(glob.glob(os.path.join(HERE, "specs", generator, "*.py"))):
        scope = {k: v for k, v in names.items() if k != "LABS"}
        scope["__file__"] = path
        scope["__name__"] = "spec_" + os.path.basename(path)[:-3]
        with open(path, encoding="utf-8") as f:
            exec(compile(f.read(), path, "exec"), scope)  # noqa: S102 (our own spec files)
        add = scope.get("LABS")
        if add is None:
            raise SystemExit(f"{path}: sets no LABS")
        if isinstance(labs, dict):
            again = sorted(set(add) & set(labs))
            if again:
                raise SystemExit(f"{path}: already defined: {', '.join(again)}")
            labs.update(add)
        else:
            labs.extend(add)
    return labs
