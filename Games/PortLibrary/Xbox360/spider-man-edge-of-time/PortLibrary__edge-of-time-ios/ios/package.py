#!/usr/bin/env python3
"""Package the local iPhoneOS development build, including only the supplied TU1.
The original ISO, base XEX modules and loose retail game data are not copied.
"""
from pathlib import Path
import hashlib, json, plistlib, shutil, subprocess, tempfile, zipfile, re, os
ROOT=Path(__file__).resolve().parent.parent
BUILD=ROOT/"out/runtime-ios18/game/EdgeOfTimeRecomp.app"
SDK=ROOT/"thirdparty/rexglue-sdk/out/ios-arm64"
OUT=ROOT/"out"/os.environ.get("EOT_IPA_NAME","SpiderMan-EdgeOfTime-iOS18-dev-unsigned.ipa")
EXE="EdgeOfTimeRecomp"
BUNDLE="com.portlibrary.edgeoftime"
def run(*args):return subprocess.check_output([str(x) for x in args],stderr=subprocess.STDOUT,text=True)
def verify(path):
    desc=run("xcrun","vtool","-show-build",path)
    if not ("platform IOS" in desc and re.search(r"minos\s+18\.0(?:\s|$)",desc)):
        raise RuntimeError("Not an iOS 18.0 binary: "+str(path))
    if "arm64" not in run("file",path):raise RuntimeError("Not ARM64")
def plist(path,content):
    path.write_bytes(plistlib.dumps(content,fmt=plistlib.FMT_BINARY))
    run("plutil","-lint",path)
def sha(path):
    with path.open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
with tempfile.TemporaryDirectory(prefix="eot-ipa-",dir=ROOT/"out") as tmp:
    temp=Path(tmp);app=temp/"Payload/EdgeOfTime.app";app.mkdir(parents=True)
    exe=app/EXE
    shutil.copy2(BUILD/EXE,exe)
    info=dict(CFBundleDevelopmentRegion="en",CFBundleDisplayName="Edge of Time",CFBundleExecutable=EXE,
        CFBundleIdentifier=BUNDLE,CFBundleName="Edge of Time",CFBundlePackageType="APPL",
        CFBundleInfoDictionaryVersion="6.0",CFBundleShortVersionString="0.1.0",CFBundleVersion=os.environ.get("EOT_BUILD_NUMBER","1"),
        CFBundleSupportedPlatforms=["iPhoneOS"],MinimumOSVersion="18.0",UIDeviceFamily=[1,2],
        UIRequiredDeviceCapabilities=["arm64","metal"],
        UISupportedInterfaceOrientations=["UIInterfaceOrientationLandscapeLeft","UIInterfaceOrientationLandscapeRight"],
        UIRequiresFullScreen=True,UIFileSharingEnabled=True,LSSupportsOpeningDocumentsInPlace=True,
        UILaunchScreen={},DTPlatformName="iphoneos",DTPlatformVersion="27.2",DTSDKName="iphoneos27.2",
        GCGameController=True,GCSupportsControllerUserInteraction=True)
    info["UISupportedInterfaceOrientations~ipad"]=info["UISupportedInterfaceOrientations"]
    icon_src=ROOT/"res/app/icon/reeot_icon.png"
    for name,size in [("AppIcon60x60@2x.png",120),("AppIcon60x60@3x.png",180),("AppIcon76x76@2x.png",152),("AppIcon83.5x83.5@2x.png",167)]:
        run("sips","-z",size,size,icon_src,"--out",app/name)
    info["CFBundleIcons"]={"CFBundlePrimaryIcon":{"CFBundleIconFiles":["AppIcon60x60"],"UIPrerenderedIcon":False}}
    info["CFBundleIcons~ipad"]={"CFBundlePrimaryIcon":{"CFBundleIconFiles":["AppIcon60x60","AppIcon76x76","AppIcon83.5x83.5"],"UIPrerenderedIcon":False}}
    plist(app/"Info.plist",info)
    sources={"rexruntime":SDK/"librexruntime.dylib","reeot_GameLogic":BUILD/"reeot_GameLogic",
             "MoltenVK":SDK/"libMoltenVK.1.4.1.dylib","vulkan":SDK/"libvulkan.1.4.357.dylib"}
    binaries=[exe];names={}
    for name,src in sources.items():
        verify(src);old=run("otool","-D",src).splitlines()[1].strip()
        fw=app/"Frameworks"/(name+".framework");fw.mkdir(parents=True)
        dest=fw/name;shutil.copy2(src,dest);new="@rpath/"+name+".framework/"+name;names[old]=new
        run("install_name_tool","-id",new,dest)
        plist(fw/"Info.plist",dict(CFBundleExecutable=name,CFBundleIdentifier=BUNDLE+"."+name.replace("_","-"),
            CFBundleName=name,CFBundlePackageType="FMWK",CFBundleVersion="1",CFBundleShortVersionString="0.1.0",
            CFBundleSupportedPlatforms=["iPhoneOS"],MinimumOSVersion="18.0"))
        binaries.append(dest)
    for binary in binaries:
        verify(binary)
        deps=run("otool","-L",binary)
        for old,new in names.items():
            if old!=new and old in deps:run("install_name_tool","-change",old,new,binary)
        want="@executable_path/Frameworks" if binary==exe else "@loader_path/.."
        if want not in run("otool","-l",binary):run("install_name_tool","-add_rpath",want,binary)
        subprocess.run(["codesign","--remove-signature",str(binary)],capture_output=True)
        verify(binary)
        print("Verified ARM64 iOS 18.0:",binary.name,flush=True)
    for name in ["gamecontrollerdb.txt","build_stamp.txt","program_files.txt"]:
        src=BUILD/name
        if src.is_file():shutil.copy2(src,app/name)
    subprocess.run(["python3",str(ROOT/"ios/embed_title_update.py"),"--update-dir",str(ROOT/"title-update-local"),"--app",str(app)],check=True)
    assert sha(app/"tu/Default.xexp")=="6462a35e47050863b1b27b1d3396f64a4ed4a40c54902bba8703f67763304156"
    assert sha(app/"tu/Data/GameLogic.dllp")=="ec91e75997cea977f84f29ed7a4b51f29c9b935ada35d600c4f9981bbee8bc4e"
    shutil.copy2(ROOT/"LICENSE",app/"Upstream-LICENSE.txt")
    candidate=temp/OUT.name
    subprocess.run(["/usr/bin/zip","-q","-r",str(candidate),"Payload"],cwd=temp,check=True)
    with zipfile.ZipFile(candidate) as z:
        assert z.testzip() is None
        assert not any(x.lower().endswith((".iso","/default.xex","/gamelogic.dll")) for x in z.namelist())
        print("Verified IPA archive entries:",len(z.namelist()),flush=True)
    if OUT.exists():raise FileExistsError(OUT)
    shutil.move(candidate,OUT)
print("LOCAL UNSIGNED IPA:",OUT,OUT.stat().st_size,"bytes")
print("SHA256",sha(OUT))
