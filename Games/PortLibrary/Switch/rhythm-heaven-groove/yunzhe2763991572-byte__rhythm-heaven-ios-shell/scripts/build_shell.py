"""Build a content-free host from source without reading any game input."""
from pathlib import Path
import hashlib,json,os,plistlib,shutil,subprocess,sys,time,zipfile

ROOT=Path(__file__).resolve().parents[1]
UP=ROOT/'upstream';OUT=ROOT/'output';OUT.mkdir(exist_ok=True)
COMMIT='eefafeb45e951616a4c2eae9b8b86161cb0bab49';GAME='0100D9F01D474000'
ENV=dict(os.environ,GAME=GAME,DM_GAME=GAME,DM_DISPLAY_NAME='Rhythm Shell',
    DM_BUNDLE_ID='org.rhythmheaven.shell',DM_APP_CATEGORY='public.app-category.music-games',DM_TEAM_ID='0000000000')

def run(args,cwd=ROOT,timeout=900,env=ENV):
    print('Running: '+' '.join(str(a) for a in args),flush=True)
    p=subprocess.run([str(a) for a in args],cwd=cwd,env=env,capture_output=True,text=True,timeout=timeout)
    with (OUT/'build.log').open('a',encoding='utf-8') as f:f.write(' '.join(str(a) for a in args)+'\n'+p.stdout+p.stderr+'\n')
    if p.returncode:
        print('\n'.join(line for line in (p.stdout+p.stderr).splitlines() if 'error:' in line.lower()))
        print((p.stdout+p.stderr)[-3000:])
        raise RuntimeError('Source-only build command failed: '+str(args[0:3]))
    return p.stdout.strip()

def source_icon(ios):
    # Original geometric icon: no file, glyph or pixel comes from the game.
    pixels=bytearray(bytes((14,23,42))*(1024*1024))
    for index,height in enumerate((240,430,620,360)):
        left=185+index*174
        for y in range(790-height,790):
            for x in range(left,left+112):
                o=(y*1024+x)*3;pixels[o:o+3]=bytes((80+index*20,180+index*12,224))
    ppm=OUT/'generic-shell-icon.ppm';ppm.write_bytes(b'P6\n1024 1024\n255\n'+pixels)
    asset=ios/'Gen/Assets.xcassets/AppIcon.appiconset';asset.mkdir(parents=True)
    run(['sips','-s','format','png',ppm,'--out',asset/'icon.png'])
    (asset/'Contents.json').write_text(json.dumps(dict(images=[dict(filename='icon.png',idiom='universal',platform='ios',size='1024x1024')],info=dict(author='xcode',version=1))))
    (asset.parent/'Contents.json').write_text('{"info":{"author":"xcode","version":1}}\n')
    return hashlib.sha256((asset/'icon.png').read_bytes()).hexdigest()

def notices():
    pieces=[(ROOT/'LICENSE').read_text(),(ROOT/'NOTICE.md').read_text()]
    for p in sorted((UP/'dm/third_party').rglob('*')):
        if p.is_file() and p.name.upper().startswith(('LICENSE','COPYING','COPYRIGHT','PATENTS')):
            pieces.append('\n--- '+p.relative_to(UP).as_posix()+' ---\n'+p.read_text(errors='replace'))
    return '\n\n'.join(pieces)

def main():
    sys.path.insert(0,str(ROOT/'tools'))
    from audit_source import audit as audit_sources
    from audit_shell import audit
    report=dict(source_only=True,game_inputs_read=False,game_inputs_uploaded=False,success=False)
    try:
        if sys.platform!='darwin':raise RuntimeError('An Apple build runner is required for the host')
        report['source_policy']=audit_sources(ROOT)
        assert run(['git','rev-parse','HEAD'],cwd=UP)==COMMIT
        manifest=json.loads((ROOT/'overlays/overlay-manifest.json').read_text())
        for row in manifest['files']:
            target=UP/row['target'];source=ROOT/'overlays'/row['file']
            if row['original_sha256'] is None:assert not target.exists(),row['target']
            else:assert hashlib.sha256(target.read_bytes()).hexdigest()==row['original_sha256'],row['target']
            assert hashlib.sha256(source.read_bytes()).hexdigest()==row['sha256'],row['file']
            shutil.copy2(source,target)
        profile=UP/'dm/games'/GAME;profile.mkdir(exist_ok=False)
        for name in ('game.tsv','dmsh_chain.h'):shutil.copy2(ROOT/'profile'/name,profile/name)
        ios=UP/'dm/ios';gen=ios/'Gen'
        assert not gen.exists();(gen/'dm').mkdir(parents=True);(gen/'msl').mkdir()
        config=run([sys.executable,'tools/gen_build.py','../host','Gen'],cwd=ios)
        assert 'OTHER_CFLAGS = $(inherited)' in config
        config=config.replace('OTHER_CFLAGS = $(inherited)','OTHER_CFLAGS = $(inherited) -DDM_SHELL')
        config+='\nOTHER_LDFLAGS = $(inherited) $(DM_FRAMEWORKS)\nDM_APPICON = AppIcon\n'
        (gen/'dm.xcconfig').write_text(config)
        (gen/'embed.S').write_text('// Content-free shell: no module images are embedded.\n')
        own_icon_sha=source_icon(ios)
        (gen/'dm/env.txt').write_text('DM_LANG=zh-Hans\nDM_AUDIO=1\nDM_OPMODE=0\nDM_NVN_CPU_INITIAL=1\nDM_TEST_NO_BC=0\n')
        shell_info=dict(schema='rhythm-content-free-shell-1',upstream_commit=COMMIT,
            program_id=GAME,shader_chain='209b5805c541',guest_loader='Guest.framework-segments-v1',
            own_generic_icon_sha256=own_icon_sha,game_content_included=False,
            required_modules=['main','sdk'],minimum_ios='26.0')
        (gen/'dm/shell_info.json').write_text(json.dumps(shell_info,indent=2))
        (gen/'dm/THIRD_PARTY_NOTICES.txt').write_text(notices())
        run(['xcodegen','generate','-q'],cwd=ios)
        dd=OUT/'device-dd'
        common=['xcodebuild','-project','DmIOS.xcodeproj','-scheme','DmIOS','-configuration','Release',
            'CODE_SIGNING_ALLOWED=NO','CODE_SIGNING_REQUIRED=NO','CODE_SIGN_IDENTITY=','ARCHS=arm64','ONLY_ACTIVE_ARCH=YES']
        run(common+['-destination','generic/platform=iOS','-derivedDataPath',dd,'build'],cwd=ios)
        built=dd/'Build/Products/Release-iphoneos/DmIOS.app'
        app=OUT/'package/Payload/DmIOS.app';app.parent.mkdir(parents=True)
        shutil.copytree(built,app)
        # The unsigned public shell has no personal provisioning/signature data.
        for name in ('_CodeSignature','embedded.mobileprovision'):
            p=app/name
            if p.is_dir():shutil.rmtree(p)
            elif p.exists():p.unlink()
        files=[]
        for p in sorted(app.rglob('*')):
            if p.is_file():files.append(dict(path=p.relative_to(app).as_posix(),size=p.stat().st_size,sha256=hashlib.sha256(p.read_bytes()).hexdigest()))
        (app/'dm/shell_manifest.json').write_text(json.dumps(dict(files=files),indent=2))
        ipa=OUT/'RhythmHeaven-shell.ipa'
        with zipfile.ZipFile(ipa,'x',compression=zipfile.ZIP_DEFLATED,compresslevel=9) as z:
            for p in sorted(app.rglob('*')):
                if p.is_file():z.write(p,'Payload/DmIOS.app/'+p.relative_to(app).as_posix())
        report['shell_audit']=audit(ipa)
        (OUT/'shell-verification.json').write_text(json.dumps(report['shell_audit'],indent=2))
        # The simulator SDK lacks Metal 4. Compile the exact startup/UI sources,
        # using abort-on-call backend functions: empty startup must never use them.
        # The fixture and substitutes are never part of the device IPA above.
        simapp=OUT/'empty-ui-simulator/DmIOS.app';simapp.mkdir(parents=True)
        sdk=run(['xcrun','--sdk','iphonesimulator','--show-sdk-path'])
        src=ios/'Sources'
        run(['xcrun','--sdk','iphonesimulator','clang','-arch','arm64','-mios-simulator-version-min=26.0',
            '-isysroot',sdk,'-fobjc-arc','-fmodules','-DDM_SHELL','-I',UP/'dm/host',
            '-I',UP/'dm/host/gen'/GAME,'-I',profile,src/'main.m',src/'front_ios.m',
            ROOT/'scripts/shell_empty_fixture.m',ROOT/'scripts/shell_empty_backend.m',
            '-o',simapp/'DmIOS','-framework','UIKit','-framework','QuartzCore',
            '-framework','Metal','-framework','AVFAudio'])
        siminfo=plistlib.loads((app/'Info.plist').read_bytes())
        for key in list(siminfo):
            if key.startswith('DT') or key in ('BuildMachineOSBuild','CFBundleIcons','CFBundleIcons~ipad'):
                del siminfo[key]
        siminfo['CFBundleSupportedPlatforms']=['iPhoneSimulator'];siminfo['UIDeviceFamily']=[1]
        (simapp/'Info.plist').write_bytes(plistlib.dumps(siminfo))
        run(['codesign','--force','--sign','-',simapp])
        inventory=json.loads(run(['xcrun','simctl','list','--json'],timeout=90))
        runtimes=[r for r in inventory['runtimes'] if r.get('isAvailable') and r['name'].startswith('iOS ') and int(r['version'].split('.')[0])>=26]
        stable=[r for r in runtimes if r['version'].startswith('26.')]
        runtime=sorted(stable or runtimes,key=lambda r:tuple(map(int,r['version'].split('.'))),reverse=True)[0]
        dtype=next(d for d in inventory['devicetypes'] if d['name']=='iPhone 17 Pro Max')
        device=run(['xcrun','simctl','create','ContentFreeShellTest',dtype['identifier'],runtime['identifier']],timeout=90)
        try:
            run(['xcrun','simctl','boot',device],timeout=90);run(['xcrun','simctl','bootstatus',device,'-b'],timeout=240)
            run(['xcrun','simctl','install',device,simapp],timeout=90);run(['xcrun','simctl','launch',device,'org.rhythmheaven.shell'],timeout=90)
            data=Path(run(['xcrun','simctl','get_app_container',device,'org.rhythmheaven.shell','data'],timeout=60))
            result=data/'Documents/shell-empty-test.json';deadline=time.monotonic()+60
            while not result.exists() and time.monotonic()<deadline:time.sleep(1)
            assert result.exists(),'Empty shell did not report startup'
            test=json.loads(result.read_text());assert test['passed'],test
            report['empty_shell_simulator_test']=test
            shutil.copy2(result,OUT/'shell-empty-test.json')
            shutil.copy2(data/'Documents/empty-shell-preview.png',OUT/'empty-shell-preview.png')
        finally:
            for action in ('shutdown','delete'):
                try:run(['xcrun','simctl',action,device],timeout=30)
                except Exception as cleanup_error:print('Simulator cleanup: '+str(cleanup_error),flush=True)
        report.update(success=True,physical_device_tested=False)
    except Exception as error:
        report['error']=str(error)
    (OUT/'build-summary.json').write_text(json.dumps(report,indent=2),encoding='utf-8')
    print(json.dumps(report,indent=2))
    return 0 if report['success'] else 1

if __name__=='__main__':sys.exit(main())
