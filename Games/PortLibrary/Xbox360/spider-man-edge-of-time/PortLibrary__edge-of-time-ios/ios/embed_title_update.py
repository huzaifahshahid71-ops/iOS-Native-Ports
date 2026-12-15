#!/usr/bin/env python3
"""Embed both locally supplied title-update files in an unsigned development app.
Run before app signing. This does not extract STFS packages or validate guest codegen compatibility.
"""
import argparse, hashlib, json, shutil
from pathlib import Path

p=argparse.ArgumentParser()
p.add_argument("--update-dir",type=Path,required=True,help="Locally extracted, matching Title Update #1")
p.add_argument("--app",type=Path,required=True,help="Existing unsigned iOS .app bundle")
a=p.parse_args()
if not a.app.is_dir() or a.app.suffix!=".app" or not (a.app/"Info.plist").is_file():
 p.error("Provide an existing iOS .app bundle")
if (a.app/"_CodeSignature").exists():
 p.error("Embed title update before signing")
files=("Default.xexp","Data/GameLogic.dllp")
manifest={}
for name in files:
 src=a.update_dir/name
 if not src.is_file() or src.stat().st_size==0:
  p.error("Missing or empty title update module: "+name)
 with src.open("rb") as f:
  manifest[name]={"bytes":src.stat().st_size,"sha256":hashlib.file_digest(f,"sha256").hexdigest()}
dest=a.app/"tu"
if dest.exists():
 p.error("Bundle already contains a title update; refusing to overwrite")
try:
 for name in files:
  out=dest/name;out.parent.mkdir(parents=True,exist_ok=True)
  shutil.copy2(a.update_dir/name,out)
  with out.open("rb") as f:
   if hashlib.file_digest(f,"sha256").hexdigest()!=manifest[name]["sha256"]:
    raise RuntimeError("Copied title update differs")
 (dest/"manifest.json").write_text(json.dumps({"title_id":"415608B2","media_id":"13B1B679","files":manifest,"compatibility":"must be checked against actual codegen inputs"},indent=2)+"\n")
except Exception:
 if dest.exists():shutil.rmtree(dest)
 raise
print("Embedded both locally supplied patches in",dest)
