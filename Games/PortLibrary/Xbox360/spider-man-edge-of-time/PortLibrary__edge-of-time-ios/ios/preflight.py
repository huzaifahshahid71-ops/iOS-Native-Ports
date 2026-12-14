#!/usr/bin/env python3
# Local iOS development preflight. No game data is downloaded.
from pathlib import Path
import shutil, subprocess, sys
root=Path(__file__).resolve().parent.parent
print("Upstream:",subprocess.check_output(["git","-C",str(root),"rev-parse","HEAD"],text=True).strip())
print("Free disk: %.1f GiB"%(shutil.disk_usage(root).free/2**30))
print("iPhoneOS SDK:",subprocess.check_output(["xcrun","--sdk","iphoneos","--show-sdk-version"],text=True).strip())
missing=[]
for rel in ["assets/Default.xex","assets/Data/GameLogic.dll"]:
 p=root/rel
 if not p.is_file(): missing.append(rel)
 else:
  with p.open("rb") as f:
   if f.read(4)!=b"XEX2": missing.append(rel+" (invalid XEX2 header)")
if missing:
 print("Missing build inputs:",*missing,sep="\n  ")
 print("Supply your own compatible USA Xbox 360 game data with the required title update applied to both modules.")
if not (root/"generated/shader_cache.cpp").is_file() and not (root/"assets/shaders").is_dir():
 print("Missing shader inputs: generated/shader_cache.cpp or assets/shaders/")
print("Title update compatibility must be validated by the upstream build tools; file headers alone are insufficient.")
sys.exit(1 if missing else 0)
