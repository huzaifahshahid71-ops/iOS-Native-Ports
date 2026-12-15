# SPDX-License-Identifier: Apache-2.0
import importlib.util
import plistlib
import tempfile
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location("prepare_ios", Path(__file__).parents[1] / "tools/prepare_ios_project.py")
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class NativeExportTests(unittest.TestCase):
    def test_export_keeps_bridge_orientation_and_is_repeatable(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            app = root / "WA2"
            project = root / "WA2.xcodeproj"
            app.mkdir()
            project.mkdir()
            (app / "dummy.cpp").write_text("// exported plugin registrations\n")
            (project / "project.pbxproj").write_text('fileRef = ABC /* dummy.cpp */; };\nlastKnownFileType = sourcecode.cpp.cpp;\nOTHER_LDFLAGS = "$(inherited) -framework UIKit";\n')
            storyboard = app / "Launch Screen.storyboard"
            storyboard.write_text('<document><viewController><view><subviews><imageView image="SplashImage"/>'
                                  '</subviews><color/><constraints/></view></viewController><resources>'
                                  '<image name="SplashImage"/></resources></document>')
            plist = app / "WA2-Info.plist"
            plist.write_bytes(plistlib.dumps({"CFBundleIdentifier": "org.wa2player.english"}))
            module.prepare(root)
            first = (project / "project.pbxproj").read_text()
            module.prepare(root)
            self.assertEqual(first, (project / "project.pbxproj").read_text())
            self.assertNotIn("SplashImage", storyboard.read_text())
            self.assertNotIn("constraints", storyboard.read_text())
            self.assertIn("<color", storyboard.read_text())
            self.assertIn('-fobjc-arc', first)
            self.assertIn('-framework UIKit', first)
            self.assertEqual(first.count('-Wl,-framework,PDFKit'), 1)
            for name in ("start", "update", "present", "poll", "metrics", "free"):
                self.assertIn('-Wl,-u,_wa2_phone_' + name, first)
            info = plistlib.loads(plist.read_bytes())
            self.assertEqual("org.wa2player.english", info["CFBundleIdentifier"])
            self.assertIn("game files", info["NSLocalNetworkUsageDescription"])
            self.assertEqual(3, len(info["UISupportedInterfaceOrientations"]))
            self.assertIn("UIInterfaceOrientationPortrait", info["UISupportedInterfaceOrientations"])
            self.assertEqual(1, (app / "dummy.mm").read_text().count('#include "WA2PhoneUI.mm"'))
            self.assertTrue((app / "WA2PhoneUI.mm").is_file())
