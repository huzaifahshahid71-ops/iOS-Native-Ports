"""Fill a source-built shell with locally prepared content. Never uploads or signs."""
from pathlib import Path,PurePosixPath
import argparse,hashlib,json,plistlib,shutil,zipfile
from audit_shell import audit,P,sections
from export_local_content import outside_checkout,BUILDS,CHAIN

def digest(path):
    with path.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()

def pack(shell,content,output):
    shell=Path(shell).resolve(strict=True);content=outside_checkout(content).resolve(strict=True)
    output=outside_checkout(output)
    if output.suffix.lower()!='.ipa' or output.exists():raise ValueError('Output must be a new .ipa file')
    temporary=output.with_suffix('.building.ipa')
    if temporary.exists():raise ValueError('Temporary output already exists')
    shell_report=audit(shell)
    manifest=json.loads((content/'content-manifest.json').read_text())
    if manifest['schema']!='rhythm-local-content-1' or manifest['module_build_ids']!=BUILDS or manifest['shader_chain']!=CHAIN:
        raise ValueError('Prepared content is not compatible with this shell')
    rows={}
    for row in manifest['files']:
        relative=row['path'];path=PurePosixPath(relative)
        if path.is_absolute() or '..' in path.parts or '\\' in relative or ':' in relative:
            raise ValueError('Unsafe local-content path')
        allowed=relative.startswith(('romfs/','msl/b-'+CHAIN+'/','dm/font/','Frameworks/Guest.framework/'))
        allowed=allowed or (relative.startswith('dm/') and '/' not in relative[3:] and (relative.endswith('.tsv') or relative=='dm/env.txt'))
        if not allowed or relative in rows:raise ValueError('Not an allowed content member')
        f=(content/'app'/relative).resolve(strict=True)
        if not f.is_relative_to(content/'app') or f.stat().st_size!=row['size'] or digest(f)!=row['sha256']:
            raise ValueError('Local content digest mismatch: '+relative)
        rows[relative]=row
    for name in ('Frameworks/Guest.framework/Guest','dm/main.fixups.tsv','dm/sdk.fixups.tsv','dm/shader_map.tsv','dm/c1_full.tsv','dm/font/standard.ttf','dm/font/nintendo_ext.ttf','romfs/shader/shader_NX.bnsh'):
        if name not in rows:raise ValueError('Required content missing: '+name)
    guest=(content/'app/Frameworks/Guest.framework/Guest').read_bytes()
    guest_sections=sections(guest)
    if len([s for s in guest_sections if s[0].startswith('__DM')])!=2:raise ValueError('Guest module sections missing')
    output.parent.mkdir(parents=True,exist_ok=True)
    with zipfile.ZipFile(shell) as base:
        plist=plistlib.loads(base.read(P+'Info.plist'))
        plist['CFBundleDisplayName']=manifest['display_name']
        plist['CFBundleIdentifier']=manifest['bundle_id']
        plist['CFBundleVersion']=str(max(int(plist['CFBundleVersion']),int(manifest['source_build']))+1)
        with zipfile.ZipFile(temporary,'x',allowZip64=True) as out:
            for entry in base.infolist():
                relative=entry.filename[len(P):]
                if relative in rows:continue
                data=plistlib.dumps(plist,fmt=plistlib.FMT_BINARY,sort_keys=False) if relative=='Info.plist' else base.read(entry)
                out.writestr(entry,data)
            for relative in rows:
                compression=zipfile.ZIP_STORED if relative.startswith('romfs/') else zipfile.ZIP_DEFLATED
                entry=zipfile.ZipInfo(P+relative);entry.compress_type=compression
                entry.external_attr=(0o100755 if relative=='Frameworks/Guest.framework/Guest' else 0o100644)<<16
                entry.file_size=rows[relative]['size']
                with (content/'app'/relative).open('rb') as src,out.open(entry,'w') as dst:
                    shutil.copyfileobj(src,dst,1024*1024)
    with zipfile.ZipFile(temporary) as z:
        if len(z.namelist())!=len(set(z.namelist())):raise ValueError('Duplicate output members')
        for relative,row in rows.items():
            h=hashlib.sha256()
            with z.open(P+relative) as f:
                while chunk:=f.read(1024*1024):h.update(chunk)
            if h.hexdigest()!=row['sha256']:raise ValueError('Packed content digest mismatch')
        if z.testzip():raise ValueError('Output ZIP CRC failed')
        if z.read(P+'DmIOS')!=zipfile.ZipFile(shell).read(P+'DmIOS'):
            raise ValueError('Shell host changed')
    temporary.rename(output)
    report=dict(path=str(output),size=output.stat().st_size,sha256=digest(output),local_only=True,
        unsigned=True,uploaded=False,all_content_sha256_matches=True,zip_crc_passed=True,
        shell_sha256=shell_report['sha256'],embedded_in_host_game_sections=0,
        guest_framework_present=True,physical_device_tested=False)
    output.with_suffix('.verification.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(report,indent=2))

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--shell',required=True,type=Path);parser.add_argument('--content',required=True,type=Path);parser.add_argument('--output',required=True,type=Path)
    a=parser.parse_args();pack(a.shell,a.content,a.output)
