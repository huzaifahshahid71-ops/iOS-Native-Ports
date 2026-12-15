"""Audit a source-only checkout; generated files and local content must stay elsewhere."""
from pathlib import Path
import argparse,json,re,subprocess

FORBIDDEN={'.ipa','.zip','.keys','.key','.p12','.pfx','.mobileprovision','.nsp','.nsz','.xci','.xcz',
           '.nca','.nso','.bin','.bnsh','.tex','.spr','.msbt','.ttf','.otf','.bfotf','.bfttf','.metallib','.tik','.cert'}

def audit(root):
    root=Path(root).resolve()
    if (root/'.git').exists():
        names=subprocess.check_output(['git','-C',str(root),'ls-files','-z']).decode().split('\0')
        files=[root/n for n in names if n]
    else:
        files=[p for p in root.rglob('*') if p.is_file() and '__pycache__' not in p.parts]
    for p in files:
        rel=p.relative_to(root).as_posix()
        if p.suffix.lower() in FORBIDDEN or any(x.lower() in {'romfs','exefs','github-auth','shader-pkg','gamecontent'} for x in p.relative_to(root).parts):
            raise ValueError('Local/game content in source checkout: '+rel)
        data=p.read_bytes()
        data.decode('utf-8-sig')
        if b'\0' in data:raise ValueError('Binary source file: '+rel)
        if re.search(rb'gh[pousr]_[A-Za-z0-9]{24,}',data):raise ValueError('Credential-shaped text: '+rel)
    return dict(files=len(files),source_only=True,game_binaries_found=False)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__);parser.add_argument('root',nargs='?',default=Path(__file__).resolve().parents[1])
    args=parser.parse_args();print(json.dumps(audit(args.root),indent=2))
