#!/usr/bin/env python3
"""Extract shader containers and the two reference PAKs from local retail PKZs.
Avoid writing all decompressed packages to disk. Outputs must remain local.
"""
from pathlib import Path
import argparse, hashlib, struct, zlib, shutil, sys, subprocess, tempfile
p=argparse.ArgumentParser()
p.add_argument('--game',type=Path,default=Path('game-local'))
p.add_argument('--output',type=Path,default=Path('assets/shaders'))
p.add_argument('--paks',type=Path,default=Path('out/reference-pak'))
a=p.parse_args()
a.output.mkdir(parents=True,exist_ok=True);a.paks.mkdir(parents=True,exist_ok=True)
def decode(path):
    tool=Path('out/pkz-host/pkztool').resolve()
    if not tool.is_file(): raise ValueError('Build pkztool first')
    with tempfile.TemporaryDirectory(prefix='shader-unpack-',dir='out') as d:
        dest=Path(d)/'local.pak'
        run=subprocess.run([str(tool),'unpack',str(path),str(dest)],capture_output=True,text=True)
        if run.returncode: raise ValueError(run.stderr.strip() or 'pkztool unpack failed')
        return dest.read_bytes()
paths=sorted(a.game.rglob('*.pkz'))
if not paths: raise SystemExit('No local PKZs')
seen=set();found=0;total=0;errors=[]
for i,path in enumerate(paths):
    if shutil.disk_usage(a.output).free<3*2**30:raise SystemExit('Stopped: less than 3 GiB available')
    try:
        raw=decode(path);total+=len(raw)
        if path.name.lower() in ['main.pkz','common.pkz']:
            name=path.stem.capitalize()+'.pak';(a.paks/name).write_bytes(raw)
        # Match the pinned XenosRecomp scanner: four-byte aligned 0x102A11xx,
        # virtual + physical sizes and zero reserved fields.
        pos=0
        while True:
            off=raw.find(b'\x10\x2a\x11',pos)
            if off<0 or off+36>=len(raw):break
            pos=off+1
            if off%4:continue
            flags,vs,ps,_,ct,dt,sh,r1,r2=struct.unpack_from('>9I',raw,off)
            size=vs+ps
            if not (36<=size<=len(raw)-off and r1==r2==0):continue
            found+=1; pos=off+size
            data=raw[off:off+size];h=hashlib.sha256(data).hexdigest()
            if h not in seen:
                seen.add(h); dest=a.output/(h+'.bin')
                if dest.exists() and dest.read_bytes()!=data:raise ValueError('hash filename conflict')
                if not dest.exists():dest.write_bytes(data)
        if (i+1)%20==0 or i+1==len(paths):print(f'{i+1}/{len(paths)} PKZs | {len(seen)} unique shaders | {total/2**30:.2f} GiB processed',flush=True)
    except (OSError,ValueError,zlib.error,struct.error) as e:
        errors.append((str(path),str(e))); print('ERROR',path,e,flush=True)
print('RESULT packages',len(paths),'found',found,'unique',len(seen),'errors',len(errors),flush=True)
if errors or not seen or not all((a.paks/n).is_file() for n in ['Main.pak','Common.pak']):sys.exit(1)
