# SPDX-License-Identifier: Apache-2.0
# Uses local data only; no original assets or translated text enter CI.
extends SceneTree
func _initialize(): run.call_deferred()
func run():
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher); current_scene = launcher
    for n in range(30): await process_frame
    if current_scene == launcher: push_error("Game did not mount"); quit(1); return
    var game = current_scene
    game.set_process(false)
    var checks = game.call("VerifyPhoneOptions")
    var theme_checks = game.call("VerifyPhoneTheme")
    if not checks is Dictionary or not theme_checks is Dictionary: quit(1); return
    checks.merge(theme_checks)
    checks.merge(game.call("VerifyPhoneReading"))
    var font_archive = OS.get_environment("WA2_MAO_FONT_ARCHIVE")
    if not font_archive.is_empty():
        var font_checks = game.call("VerifyEnglishPhoneFonts", font_archive)
        if not font_checks is Dictionary: quit(1); return
        checks.merge(font_checks)
    var archive = OS.get_environment("WA2_MAO_TEST_ARCHIVE")
    if not archive.is_empty():
        var translation_checks = game.call("VerifyTranslationProfiles", archive)
        if not translation_checks is Dictionary: quit(1); return
        checks.merge(translation_checks)
    var recovery_checks = game.call("VerifyRecoveryAndPreferences")
    if not recovery_checks is Dictionary: quit(1); return
    checks.merge(recovery_checks)
    var failed = false
    for key in checks:
        print("PHONE_COMPAT ", key, "=", checks[key])
        if not checks[key]: failed = true
    var output = FileAccess.open("res://build/phone-options-translation.json", FileAccess.WRITE)
    output.store_string(JSON.stringify(checks, "  ")); output.close()
    quit(1 if failed else 0)
