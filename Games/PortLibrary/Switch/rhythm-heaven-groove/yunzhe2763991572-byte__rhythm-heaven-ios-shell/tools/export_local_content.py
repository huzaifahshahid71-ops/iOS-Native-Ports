"""Export YOUR OWN previously built full IPA into local-only prepared content.

This is not a converter for arbitrary NSP/NSZ files. Never upload the output.
"""
from pathlib import Path,PurePosixPath
import argparse,hashlib,json,plistlib,shutil,zipfile
from audit_shell import P,sections
import guest_dylib

BUILDS={'main':'03ff4a3bec96bde3a2e37ce3aa4caa0c','sdk':'cff2680fe74cb7d8d13b525730d1a7fd'}
CHAIN='209b5805c541'

def outside_checkout(path):
    path=Path(path).resolve()
    if path.is_relative_to(Path(__file__).resolve().parents[1]):
        raise ValueError('Game content/output must stay outside the source checkout')
    return path

def export(source,out):
    source=Path(source).resolve(strict=True);out=outside_checkout(out)
    if out.exists():raise ValueError('Output directory must be new')
    out.mkdir(parents=True);app=out/'app';app.mkdir();rewritten=out/'rewritten';rewritten.mkdir()
    with zipfile.ZipFile(source) as z:
        if len(z.namelist())!=len(set(z.namelist())):raise ValueError('Duplicate ZIP members')
        for entry in z.infolist():
            path=PurePosixPath(entry.filename)
            if path.is_absolute() or '..' in path.parts or '\\' in entry.filename or ':' in entry.filename:
                raise ValueError('Unsafe source path')
        info=plistlib.loads(z.read(P+'Info.plist'))
        image=z.read(P+'DmIOS')
        if P+'Frameworks/Guest.framework/Guest' in z.namelist():
            image=z.read(P+'Frameworks/Guest.framework/Guest')
        spans={(seg,name):(start,size) for seg,name,start,size in sections(image)}
        for module,build in BUILDS.items():
            table=z.read(P+'dm/'+module+'.fixups.tsv')
            metadata=dict(line[2:].split() for line in table.decode().splitlines() if line.startswith('# '))
            if metadata['BUILD_ID']!=build:raise ValueError('Unsupported game build: '+module)
            parts=[]
            for segment,name in [('__TEXT','__dm'+module+'x0'),('__DM'+module+'W','__img'),('__TEXT','__dm'+module+'x1')]:
                start,length=spans[(segment,name)]
                if length%0x4000:raise ValueError('Module section is not page aligned')
                parts.append(image[start:start+length])
            if len(parts[0])+len(parts[1])!=int(metadata['PATCH_OFF'],16):
                raise ValueError('Unexpected module layout')
            (rewritten/(module+'.patched.bin')).write_bytes(b''.join(parts))
            (rewritten/(module+'.fixups.tsv')).write_bytes(table)
        guest_dylib.write(str(rewritten),str(app/'Frameworks'),list(BUILDS),bundle_id='local.rhythm.guest')
        # Copy game content only to the explicitly local output directory.
        for entry in z.infolist():
            if entry.is_dir() or not entry.filename.startswith(P):continue
            relative=entry.filename[len(P):]
            allowed=relative.startswith(('romfs/','msl/','dm/font/'))
            allowed=allowed or (relative.startswith('dm/') and '/' not in relative[3:] and (relative.endswith('.tsv') or relative=='dm/env.txt'))
            if not allowed:continue
            if relative.startswith('msl/') and not relative.startswith('msl/b-'+CHAIN+'/'):
                raise ValueError('Shader chain differs from this shell')
            dest=app/relative;dest.parent.mkdir(parents=True,exist_ok=True)
            with z.open(entry) as src,dest.open('xb') as dst:shutil.copyfileobj(src,dst,1024*1024)
    rows=[]
    for path in sorted(app.rglob('*')):
        if not path.is_file():continue
        with path.open('rb') as f:sha=hashlib.file_digest(f,'sha256').hexdigest()
        rows.append(dict(path=path.relative_to(app).as_posix(),size=path.stat().st_size,sha256=sha))
    if sum(r['path'].startswith('romfs/') for r in rows)!=7237:raise ValueError('Full supported RomFS is required')
    report=dict(schema='rhythm-local-content-1',private_local_only=True,module_build_ids=BUILDS,
        shader_chain=CHAIN,display_name=info.get('CFBundleDisplayName','Rhythm Heaven'),
        bundle_id=info['CFBundleIdentifier'],source_build=info['CFBundleVersion'],files=rows)
    (out/'content-manifest.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(dict(directory=str(out),files=len(rows),local_only=True,uploaded=False),indent=2))

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source-ipa',required=True,type=Path);parser.add_argument('--output',required=True,type=Path)
    args=parser.parse_args();export(args.source_ipa,args.output)
