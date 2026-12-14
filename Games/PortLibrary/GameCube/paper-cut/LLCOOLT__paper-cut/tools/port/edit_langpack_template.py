#!/usr/bin/env python3
"""edit_langpack_template.py DEST: a translator's edit of the template "Make a language pack template" wrote
(user/mods/my-language/lang/): DEST is a marker file beside strings.txt and pack.txt (made here, the edit's record).
The pack is named "Testish" (code xx) and "Settings" is given its translation "Ajustes (Testish)"; "Reload" and
"Menu language" likewise, so the test reads the pack's name and texts in the menus."""
import os
import re
import sys

dest = sys.argv[1]
d = os.path.dirname(dest)
pack = os.path.join(d, "pack.txt")
with open(pack, encoding="utf-8") as f:
    txt = f.read()
txt = re.sub(r"(?m)^name=.*$", "name=Testish", txt)
with open(pack, "w", encoding="utf-8", newline="\n") as f:
    f.write(txt)
sp = os.path.join(d, "strings.txt")
with open(sp, encoding="utf-8") as f:
    lines = f.read().split("\n")
want = {"Settings": "Ajustes (Testish)", "Menu language": "Idioma del menu (Testish)"}
done = 0
for i, ln in enumerate(lines[:-1]):
    if ln in want and lines[i + 1] == "":
        lines[i + 1] = want[ln]
        done += 1
if done == 0:
    sys.exit("edit_langpack_template: none of the texts is in the template")
with open(sp, "w", encoding="utf-8", newline="\n") as f:
    f.write("\n".join(lines))
with open(dest, "w") as f:
    f.write("edited %d texts\n" % done)
