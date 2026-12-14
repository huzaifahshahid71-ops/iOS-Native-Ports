import plistlib
#!/usr/bin/env python3
import pathlib, shutil, subprocess, tempfile

def main():
    repo = pathlib.Path(__file__).resolve().parent.parent
    ios_app = repo / "out/build/ios-release/Release-iphoneos/PsiOps.app"
    if not ios_app.exists():
        raise SystemExit("ERROR: Build iOS first with: cmake --build --preset ios-release")

    # Direktno upisi Game Mode i FullScreen kljuceve u PsiOps.app/Info.plist
    app_plist = ios_app / "Info.plist"
    if app_plist.exists():
        with open(app_plist, "rb") as f:
            pl = plistlib.load(f)
        pl["CFBundleIdentifier"] = ".".join(["www", "vrkutak", "com", "psi"])
        # Generisi sve required iOS & iPadOS Home Screen ikone iz resources/psiops.png
        src_png = repo / "resources/psiops.png"
        if src_png.exists():
            icon_specs = [
                ("AppIcon60x60@2x.png", 120),
                ("AppIcon60x60@3x.png", 180),
                ("AppIcon76x76@2x~ipad.png", 152),
                ("AppIcon83.5x83.5@2x~ipad.png", 167),
                ("AppIcon1024x1024.png", 1024),
            ]
            for fname, px in icon_specs:
                dst_icon = ios_app / fname
                subprocess.run(
                    ["sips", "-z", str(px), str(px), str(src_png), "--out", str(dst_icon)],
                    stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False
                )
            pl["CFBundleIcons"] = {
                "CFBundlePrimaryIcon": {
                    "CFBundleIconFiles": ["AppIcon60x60"],
                    "UIPrerenderedIcon": True,
                }
            }
            pl["CFBundleIcons~ipad"] = {
                "CFBundlePrimaryIcon": {
                    "CFBundleIconFiles": ["AppIcon60x60", "AppIcon76x76", "AppIcon83.5x83.5"],
                    "UIPrerenderedIcon": True,
                }
            }
        pl["LSApplicationCategoryType"] = "public.app-category.action-games"
        pl["GCSupportsGameMode"] = True
        pl["UIRequiresFullScreen"] = True
        pl["UIStatusBarHidden"] = True
        pl["UIViewControllerBasedStatusBarAppearance"] = False
        pl["UISupportedInterfaceOrientations"] = [
            "UIInterfaceOrientationLandscapeLeft",
            "UIInterfaceOrientationLandscapeRight",
        ]
        pl["UISupportedInterfaceOrientations~ipad"] = [
            "UIInterfaceOrientationLandscapeLeft",
            "UIInterfaceOrientationLandscapeRight",
        ]
        with open(app_plist, "wb") as f:
            plistlib.dump(pl, f)

    shutil.copy2(repo / "config/game.toml", ios_app / "game.toml")
    spv_cache = repo / "out/build/macos-release/cache/vk_shaders.bin"
    if spv_cache.exists():
        (ios_app / "cache").mkdir(exist_ok=True)
        shutil.copy2(spv_cache, ios_app / "cache/vk_shaders.bin")

    icon_png = repo / "out/build/macos-release/icon.png"
    if icon_png.exists():
        icons = ((120, "AppIcon60x60@2x.png"), (180, "AppIcon60x60@3x.png"), (152, "AppIcon76x76@2x~ipad.png"))
        for px, name in icons:
            subprocess.run(
                ["sips", "-z", str(px), str(px), str(icon_png), "--out", str(ios_app / name)],
                stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True
            )

    out_dir = repo / "out/build/ios-release"
    ipa_path = out_dir / "Psi-Ops-iOS-arm64.ipa"
    if ipa_path.exists():
        ipa_path.unlink()

    with tempfile.TemporaryDirectory() as tmp:
        payload = pathlib.Path(tmp) / "Payload"
        payload.mkdir()
        shutil.copytree(ios_app, payload / "PsiOps.app", symlinks=True)
        subprocess.run(["zip", "-r", "-y", "-q", str(ipa_path), "Payload"], cwd=str(tmp), check=True)

    print(f"OK: Kreiran iOS IPA paket: {ipa_path} ({ipa_path.stat().st_size / (1024*1024):.1f} MB)")

if __name__ == "__main__":
    main()
