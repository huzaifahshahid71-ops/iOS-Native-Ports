#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Compile the real UIKit view and exercise it in an available iPhone simulator."""
import json
import platform
import plistlib
import shutil
import subprocess
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / "build/native-ui"
APP = OUTPUT / "PhonePreview.app"
BUNDLE = "org.wa2player.ui-preview"


def run(*args, timeout=90):
    print("Running:", " ".join(args), flush=True)
    return subprocess.check_output(args, text=True, timeout=timeout).strip()


def main():
    APP.mkdir(parents=True, exist_ok=True)
    sdk = run("xcrun", "--sdk", "iphonesimulator", "--show-sdk-path")
    architecture = "arm64" if platform.machine() == "arm64" else "x86_64"
    subprocess.run(["xcrun", "clang++", "-fobjc-arc", "-std=c++17", "-target",
                    architecture + "-apple-ios18.0-simulator", "-isysroot", sdk,
                    "-framework", "UIKit", "-framework", "Foundation", "-framework", "AVFoundation",
                    "-framework", "CoreGraphics", "-framework", "QuartzCore", "-framework", "PDFKit", "-framework", "CoreHaptics", "-framework", "GameController",
                    str(ROOT / "native/tests/PhoneUiPreview.mm"), "-o", str(APP / "PhonePreview")], check=True)
    orientations = ["UIInterfaceOrientationPortrait", "UIInterfaceOrientationLandscapeLeft", "UIInterfaceOrientationLandscapeRight"]
    (APP / "Info.plist").write_bytes(plistlib.dumps({
        "CFBundleIdentifier": BUNDLE, "CFBundleExecutable": "PhonePreview", "CFBundleName": "PhonePreview",
        "CFBundlePackageType": "APPL", "CFBundleVersion": "1", "CFBundleShortVersionString": "1.0",
        "MinimumOSVersion": "18.0", "UIDeviceFamily": [1], "UILaunchScreen": {},
        "UISupportedInterfaceOrientations": orientations,
        "UIApplicationSceneManifest": {"UIApplicationSupportsMultipleScenes": False,
            "UISceneConfigurations": {"UIWindowSceneSessionRoleApplication": [{
                "UISceneConfigurationName": "WA2", "UISceneDelegateClassName": "WA2SceneDelegate"}]}}
    }))
    run("codesign", "--force", "--sign", "-", str(APP))
    devices = json.loads(run("xcrun", "simctl", "list", "devices", "available", "--json"))["devices"]
    sdk_version = tuple(map(int, run("xcrun", "--sdk", "iphonesimulator", "--show-sdk-version").split(".")[:2]))
    candidates = [device for runtime, items in devices.items() if "iOS-" in runtime
                  and tuple(map(int, runtime.split("iOS-")[-1].split("-")[:2])) == sdk_version
                  for device in items if "iPhone" in device["name"]]
    candidates.sort(key=lambda item: ("Pro Max" in item["name"], item["name"]), reverse=True)
    if not candidates:
        raise RuntimeError(f"No iPhone simulator matches the selected Xcode SDK {sdk_version}")
    device = candidates[0]
    identifier = device["udid"]
    print("Testing native view on", device["name"], flush=True)
    if device["state"] != "Booted":
        run("xcrun", "simctl", "boot", identifier)
    run("xcrun", "simctl", "bootstatus", identifier, "-b", timeout=180)
    run("xcrun", "simctl", "install", identifier, str(APP))
    run("xcrun", "simctl", "launch", identifier, BUNDLE)
    data = Path(run("xcrun", "simctl", "get_app_container", identifier, BUNDLE, "data")) / "Documents"
    finished = False
    for _ in range(90):
        if (data / "checks.json").exists():
            finished = True
            break
        time.sleep(1)
    for file in data.iterdir():
        if file.suffix in (".png", ".json"):
            shutil.copy2(file, OUTPUT / file.name)
    if not finished:
        # Keep the last completed stage and simulator evidence on a crash/hang;
        # previously the timeout discarded every useful diagnostic artifact.
        subprocess.run(["xcrun", "simctl", "io", identifier, "screenshot", str(OUTPUT / "timeout.png")], timeout=20)
        with (OUTPUT / "simulator-failure.log").open("w") as log:
            subprocess.run(["xcrun", "simctl", "spawn", identifier, "log", "show", "--last", "4m", "--style", "compact",
                            "--predicate", 'process == "PhonePreview"'], stdout=log, stderr=log, timeout=30)
        diagnostics = Path.home() / "Library/Logs/DiagnosticReports"
        for file in diagnostics.glob("PhonePreview*.ips"):
            shutil.copy2(file, OUTPUT / file.name)
        raise RuntimeError("Native UI preview did not finish; partial captures and crash diagnostics retained")
    checks = json.loads((OUTPUT / "checks.json").read_text())
    print(json.dumps(checks, indent=2))
    assert all(check["passed"] for check in checks), "Native phone UI check failed"


if __name__ == "__main__":
    main()
