import argparse
import json
import re
from pathlib import Path


def catalogue(files):
    templates = {}
    seen = set()
    for path in files:
        data = json.loads(path.read_text())
        level = re.search(r"M\d\d", data.get("scene", path.stem).upper())[0]
        if level in seen:
            raise ValueError(f"Duplicate scene {level}")
        seen.add(level)
        for item in data["templates"]:
            templates.setdefault(item["name"], set()).add(level)
    lines = ["return {"]
    for name in sorted(templates):
        levels = " ".join(sorted(templates[name]))
        lines.append(f'  [{json.dumps(name, ensure_ascii=False)}] = "{levels}",')
    return "\n".join(lines + ["}", ""])


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("files", nargs="+", type=Path)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    args.output.write_text(catalogue(args.files))
