#!/usr/bin/env python3
import os, pathlib, shutil, subprocess, tempfile

def main():
    repo = pathlib.Path(__file__).resolve().parent.parent
    build = repo / "out/build/macos-release"
    app = pathlib.Path("/Applications/Psi-Ops.app")
    contents = app / "Contents"
    macos_dir = contents / "MacOS"
    res_dir = contents / "Resources"
    fw_dir = contents / "Frameworks"

    if app.exists():
        shutil.rmtree(app)

    for d in (macos_dir, res_dir, fw_dir):
        d.mkdir(parents=True, exist_ok=True)

    icon_png = build / "icon.png"
    if icon_png.exists():
        with tempfile.TemporaryDirectory() as tmp:
            iconset = pathlib.Path(tmp) / "AppIcon.iconset"
            iconset.mkdir()
            sizes = [
                (16, "icon_16x16.png"), (32, "icon_16x16@2x.png"),
                (32, "icon_32x32.png"), (64, "icon_32x32@2x.png"),
                (128, "icon_128x128.png"), (256, "icon_128x128@2x.png"),
                (256, "icon_256x256.png"), (512, "icon_256x256@2x.png"),
                (512, "icon_512x512.png"), (1024, "icon_512x512@2x.png"),
            ]
            for px, fname in sizes:
                subprocess.run(
                    ["sips", "-z", str(px), str(px), str(icon_png), "--out", str(iconset / fname)],
                    stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=True
                )
            subprocess.run(["iconutil", "-c", "icns", str(iconset), "-o", str(res_dir / "AppIcon.icns")], check=True)

    shutil.copy2(build / "PsiOps", macos_dir / "PsiOpsBin")
    os.chmod(macos_dir / "PsiOpsBin", 0o755)
    shutil.copy2(build / "libPsiOps.dylib", macos_dir / "libPsiOps.dylib")
    os.utime(macos_dir / "libPsiOps.dylib", None)

    shutil.copy2(repo / "config/game.toml", res_dir / "game.toml")
    if icon_png.exists():
        shutil.copy2(icon_png, res_dir / "icon.png")

    hb_lib = pathlib.Path("/opt/homebrew/lib")
    for lib_name in ("libvulkan.1.dylib", "libMoltenVK.dylib", "libSDL3.0.dylib", "libzstd.1.dylib"):
        src = (hb_lib / lib_name).resolve()
        if src.exists():
            shutil.copy2(src, fw_dir / src.name)
            if src.name != lib_name:
                (fw_dir / lib_name).symlink_to(src.name)

    if (build / "cache").exists():
        shutil.copytree(build / "cache", res_dir / "cache")
    if (build / "settings.toml").exists():
        shutil.copy2(build / "settings.toml", res_dir / "settings.toml")

    launcher_sh = macos_dir / "PsiOps"
    launcher_sh.write_text(
        '#!/bin/bash\n'
        'DIR="$(cd "$(dirname "$0")" && pwd)"\n'
        'RES="$(cd "$DIR/../Resources" && pwd)"\n'
        'FW="$(cd "$DIR/../Frameworks" && pwd)"\n'
        'WORK="$HOME/Library/Application Support/PsiOps"\n'
        'mkdir -p "$WORK"\n'
        'cat << EOF > "$WORK/MoltenVK_icd.json"\n'
        '{\n'
        '    "file_format_version": "1.0.0",\n'
        '    "ICD": {\n'
        '        "library_path": "$FW/libMoltenVK.dylib",\n'
        '        "api_version": "1.2.0"\n'
        '    }\n'
        '}\n'
        'EOF\n'
        'ln -sfn "$RES/game.toml" "$WORK/game.toml"\n'
        'ln -sfn "$RES/icon.png" "$WORK/icon.png"\n'
        'if [ ! -d "$WORK/cache" ] && [ -d "$RES/cache" ]; then\n'
        '    cp -Rp "$RES/cache" "$WORK/cache"\n'
        'fi\n'
        'if [ ! -f "$WORK/settings.toml" ] && [ -f "$RES/settings.toml" ]; then\n'
        '    cp -p "$RES/settings.toml" "$WORK/settings.toml"\n'
        'fi\n'
        'export SDL_VULKAN_LIBRARY="$FW/libvulkan.1.dylib"\n'
        'export VK_ICD_FILENAMES="$WORK/MoltenVK_icd.json"\n'
        'export DYLD_FALLBACK_LIBRARY_PATH="$FW:/opt/homebrew/lib:/usr/local/lib"\n'
        'export MVK_CONFIG_FULL_IMAGE_VIEW_SWIZZLE=1\n'
        'cd "$WORK"\n'
        'exec "$DIR/PsiOpsBin" "$@"\n',
        encoding="utf-8"
    )
    os.chmod(launcher_sh, 0o755)

    (contents / "Info.plist").write_text(
        '<?xml version="1.0" encoding="UTF-8"?>\n'
        '<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://apple.com">\n'
        '<plist version="1.0">\n'
        '<dict>\n'
        '    <key>CFBundleName</key><string>Psi-Ops: The Mindgate Conspiracy</string>\n'
        '    <key>CFBundleDisplayName</key><string>Psi-Ops: The Mindgate Conspiracy</string>\n'
        '    <key>CFBundleIdentifier</key><string>com.mindgate.psiops.recomp</string>\n'
        '    <key>CFBundleVersion</key><string>1.2.0</string>\n'
        '    <key>CFBundleShortVersionString</key><string>1.2.0</string>\n'
        '    <key>CFBundleExecutable</key><string>PsiOps</string>\n'
        '    <key>CFBundleIconFile</key><string>AppIcon</string>\n'
        '    <key>CFBundlePackageType</key><string>APPL</string>\n'
        '    <key>NSHighResolutionCapable</key><true/>\n'
        '    <key>LSMinimumSystemVersion</key><string>13.0</string>\n'
        '</dict>\n'
        '</plist>\n',
        encoding="utf-8"
    )

    subprocess.run(["codesign", "--force", "--deep", "--sign", "-", str(app)], check=True)
    print("OK: /Applications/Psi-Ops.app je spakovan!")

if __name__ == "__main__":
    main()
