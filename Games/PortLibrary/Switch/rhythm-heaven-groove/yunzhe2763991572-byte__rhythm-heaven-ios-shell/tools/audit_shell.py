"""Reject game content in a distributable shell; uses only the Python standard library."""
from pathlib import Path,PurePosixPath
import argparse,hashlib,json,plistlib,re,struct,zipfile

P='Payload/DmIOS.app/'

def sections(binary):
    if struct.unpack_from('<II',binary)!=(0xfeedfacf,0x100000c):
        raise ValueError('Expected an ARM64 Mach-O executable')
    offset=32;result=[]
    for _ in range(struct.unpack_from('<I',binary,16)[0]):
        command,size=struct.unpack_from('<II',binary,offset)
        if size<8 or offset+size>len(binary):raise ValueError('Invalid Mach-O command')
        if command==0x19:
            seg=binary[offset+8:offset+24].split(b'\0')[0].decode()
            n=struct.unpack_from('<I',binary,offset+64)[0]
            for i in range(n):
                s=offset+72+80*i
                name=binary[s:s+16].split(b'\0')[0].decode()
                length=struct.unpack_from('<Q',binary,s+40)[0]
                start=struct.unpack_from('<I',binary,s+48)[0]
                result.append((seg,name,start,length))
        offset+=size
    return result

def audit(path):
    with zipfile.ZipFile(path) as z:
        if len(z.namelist())!=len(set(z.namelist())) or z.testzip():raise ValueError('Invalid ZIP')
        names=[]
        for entry in z.infolist():
            n=entry.filename
            pure=PurePosixPath(n)
            if not n.startswith(P) or pure.is_absolute() or '..' in pure.parts or '\\' in n or ':' in n:
                raise ValueError('Unexpected package path')
            if entry.is_dir():continue
            relative=n[len(P):]
            allowed=relative in {'DmIOS','Info.plist','PkgInfo','Assets.car','dm/env.txt',
                'dm/shell_info.json','dm/THIRD_PARTY_NOTICES.txt','dm/shell_manifest.json'}
            allowed=allowed or bool(re.fullmatch(r'AppIcon[^/]*\.png',relative))
            if not allowed:raise ValueError('Not a shell resource: '+relative)
            if entry.file_size>16*1024*1024:raise ValueError('Unexpectedly large shell member')
            names.append(relative)
        info=json.loads(z.read(P+'dm/shell_info.json'))
        if info['schema']!='rhythm-content-free-shell-1':raise ValueError('Wrong shell schema')
        binary=z.read(P+'DmIOS')
        for segment,name,_,_ in sections(binary):
            if segment.startswith('__DM') or re.match(r'__dm(?:main|sdk)x[01]',name):
                raise ValueError('Embedded game module section in shell')
        manifest=json.loads(z.read(P+'dm/shell_manifest.json'))
        expected={row['path']:row for row in manifest['files']}
        if set(names)-{'dm/shell_manifest.json'}!=set(expected):raise ValueError('Shell allowlist differs')
        for name,row in expected.items():
            b=z.read(P+name)
            if len(b)!=row['size'] or hashlib.sha256(b).hexdigest()!=row['sha256']:
                raise ValueError('Shell member digest differs: '+name)
        plist=plistlib.loads(z.read(P+'Info.plist'))
    with Path(path).open('rb') as f:sha=hashlib.file_digest(f,'sha256').hexdigest()
    return dict(path=str(path),size=Path(path).stat().st_size,sha256=sha,
        zip_crc_passed=True,mach_o_arm64=True,embedded_game_module_sections=0,
        romfs_files=0,guest_framework_included=False,game_shaders_fonts_icons_included=False,
        allowlisted_files=len(names),bundle_id=plist['CFBundleIdentifier'],shell_info=info)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('ipa',type=Path);parser.add_argument('--report',type=Path)
    args=parser.parse_args();report=audit(args.ipa)
    if args.report:args.report.write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(report,indent=2))
