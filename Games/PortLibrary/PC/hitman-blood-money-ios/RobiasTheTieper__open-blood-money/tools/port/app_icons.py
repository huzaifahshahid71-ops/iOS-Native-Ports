"""Stage the shared native app icon resources for the port's packages."""
from pathlib import Path
import plistlib
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[2]
ICONS = ROOT / "port/launcher/icons"
DESKTOP_ID = "io.github.robiasthetieper.openbloodmoney"


def install_apple_icon(plist, resources, platform, deployment_target):
    version_info = plistlib.loads(subprocess.check_output(["xcrun", "actool", "--version"]))
    tool_version = version_info["com.apple.actool.version"]["short-bundle-version"]
    layered = int(tool_version.split(".")[0]) >= 26
    with plist.open("rb") as stream:
        info = plistlib.load(stream)
    if platform == "macosx" and not layered:
        shutil.copyfile(ICONS / "OpenBloodMoney.icns", resources / "OpenBloodMoney.icns")
        info["CFBundleIconFile"] = "OpenBloodMoney.icns"
    else:
        source = ICONS / ("AppIcon.icon" if layered else "iOS.xcassets")
        targets = ["--target-device", "iphone", "--target-device", "ipad"] if platform == "iphoneos" else ["--target-device", "mac"]
        with tempfile.TemporaryDirectory(prefix="app-icons-", dir=resources.parent) as temporary:
            fragment = Path(temporary) / "IconInfo.plist"
            subprocess.run(["xcrun", "actool", str(source), "--compile", str(resources),
                            "--platform", platform, "--minimum-deployment-target", deployment_target,
                            "--app-icon", "AppIcon", "--output-partial-info-plist", str(fragment),
                            *targets], check=True)
            with fragment.open("rb") as stream:
                info.update(plistlib.load(stream))
    with plist.open("wb") as stream:
        plistlib.dump(info, stream)


def stage_linux_icon(directory):
    entry = directory / "share/applications" / f"{DESKTOP_ID}.desktop"
    image = directory / "share/icons/hicolor/256x256/apps" / f"{DESKTOP_ID}.png"
    entry.parent.mkdir(parents=True, exist_ok=True)
    image.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(ICONS / entry.name, entry)
    shutil.copyfile(ICONS / "OpenBloodMoneyWindow.png", image)
