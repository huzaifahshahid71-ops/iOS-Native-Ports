#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Add a single-window scene lifecycle adapter to Godot 4.5's exported project."""
import argparse
import plistlib
import re
import shutil
import xml.etree.ElementTree as ET
from pathlib import Path

PHONE_SYMBOLS = ('start', 'update', 'present', 'poll', 'metrics', 'free', 'haptic')


def prepare(directory):
    projects = list(directory.glob("*.xcodeproj"))
    if len(projects) != 1:
        raise ValueError("Expected one exported Xcode project")
    project = projects[0]
    application = directory / project.stem
    source = application / "dummy.cpp"
    target = application / "dummy.mm"
    if source.exists():
        source.rename(target)
    if not target.is_file():
        raise FileNotFoundError("Exported Godot plugin source is missing")
    text = target.read_text()
    for name in ("WA2SceneDelegate.mm", "WA2PhoneUI.mm"):
        include = '#include "' + name + '"'
        if include not in text:
            text += "\n" + include + "\n"
        shutil.copy2(Path(__file__).parents[1] / "native/ios" / name, application / name)
    target.write_text(text)
    shutil.copy2(Path(__file__).parents[1] / "native/ios/WA2Theme.h", application / "WA2Theme.h")
    shutil.copy2(Path(__file__).parents[1] / "native/ios/WA2SpecialsViews.h", application / "WA2SpecialsViews.h")
    (application / "WA2CloudBridge.mm").unlink(missing_ok=True)
    pbx = project / "project.pbxproj"
    text = pbx.read_text().replace("dummy.cpp", "dummy.mm")
    text = text.replace("lastKnownFileType = sourcecode.cpp.cpp;", "lastKnownFileType = sourcecode.cpp.objcpp;")
    # Only the small UIKit translation unit uses ARC; precompiled Godot code
    # keeps its own memory-management settings.
    text = re.sub(r'(fileRef = [^;]+ /\* dummy.mm \*/;)(?! settings)',
                  r'\1 settings = {COMPILER_FLAGS = "-fobjc-arc"; };', text)
    for flag in ['-Wl,-u,_wa2_phone_' + symbol for symbol in PHONE_SYMBOLS] + ['-Wl,-framework,PDFKit', '-Wl,-framework,CoreHaptics', '-Wl,-framework,GameController', '-Wl,-framework,AVFoundation']:
        if flag not in text:
            text = text.replace('OTHER_LDFLAGS = "', 'OTHER_LDFLAGS = "' + flag + ' ')
            text = text.replace("OTHER_LDFLAGS = (", 'OTHER_LDFLAGS = (\n\t\t\t\t\t"' + flag + '",')
    if '-Wl,-u,_wa2_phone_start' not in text:
        raise ValueError("Cannot retain the native phone bridge: linker settings missing")
    pbx.write_text(text)
    plist = application / (project.stem + "-Info.plist")
    with plist.open("rb") as stream:
        info = plistlib.load(stream)
    # UIKit and Godot's loading overlay both instantiate this exported storyboard.
    # Keep the template's root view and background without its stock image.
    storyboard = application / "Launch Screen.storyboard"
    tree = ET.parse(storyboard)
    view = tree.find(".//viewController/view")
    if view is None:
        raise ValueError("Missing iOS launch view")
    for node in list(view):
        if node.tag in ("subviews", "constraints"):
            view.remove(node)
    resources = tree.getroot().find("resources")
    if resources is not None:
        tree.getroot().remove(resources)
    tree.write(storyboard, encoding="utf-8", xml_declaration=True)
    # Change the Home Screen label without moving the app's existing container.
    info["CFBundleDisplayName"] = "WHITE ALBUM2"
    info["CFBundleName"] = "WHITE ALBUM2"
    info["NSLocalNetworkUsageDescription"] = "Transfer your game files from a computer on your local network."
    info["UIFileSharingEnabled"] = True
    info["LSSupportsOpeningDocumentsInPlace"] = True
    orientations = ["UIInterfaceOrientationPortrait", "UIInterfaceOrientationLandscapeLeft", "UIInterfaceOrientationLandscapeRight"]
    info["UISupportedInterfaceOrientations"] = orientations
    info["UISupportedInterfaceOrientations~ipad"] = orientations
    info["UIApplicationSceneManifest"] = {
        "UIApplicationSupportsMultipleScenes": False,
        "UISceneConfigurations": {"UIWindowSceneSessionRoleApplication": [{
            "UISceneConfigurationName": "WA2", "UISceneDelegateClassName": "WA2SceneDelegate"}]}}
    with plist.open("wb") as stream:
        plistlib.dump(info, stream)
    print("Prepared UIKit scene lifecycle in " + str(project))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path)
    prepare(parser.parse_args().directory)
