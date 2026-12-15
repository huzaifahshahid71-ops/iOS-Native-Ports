# SPDX-License-Identifier: Apache-2.0
extends SceneTree

func _initialize() -> void:
    check_catalog.call_deferred()

func check_catalog() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for frame in range(120):
        await process_frame
    var menu = root.find_child("SpecialContentsMenu", true, false)
    if menu == null or not menu.is_visible_in_tree():
        push_error("Special Contents catalog is not visible.")
        quit(1)
        return
    var section = menu.find_child("Section1", true, false)
    var title: Label = section.find_children("*", "Label", true, false)[0]
    var lettering = title.get_theme_font("font") as FontFile
    if not lettering is FontFile or lettering.allow_system_fallback or not lettering.has_char("M".unicode_at(0)):
        push_error("The imported catalog lettering did not initialize on first launch.")
        quit(1)
        return
    for symbol in ["~", "·"]:
        var glyph = lettering.get_glyph_index(32, symbol.unicode_at(0), 0)
        var uv = Rect2i(lettering.get_glyph_uv_rect(0, Vector2i(32, 0), glyph))
        var texture = lettering.get_glyph_texture_idx(0, Vector2i(32, 0), glyph)
        var sheet = lettering.get_texture_image(0, Vector2i(32, 0), texture) if texture >= 0 else null
        if sheet == null or not uv.has_area() or not sheet.get_region(uv).get_used_rect().has_area():
            push_error("Catalog punctuation has no visible ink: " + symbol)
            quit(1)
            return
    if DisplayServer.get_name() != "headless":
        RenderingServer.force_draw(false)
        root.get_texture().get_image().save_png("res://build/sc-catalog.png")
    var voice: BaseButton = menu.find_child("Section3", true, false)
    if not voice.disabled and voice.find_child("CatalogLettering", true, false) != null:
        var held := InputEventScreenTouch.new()
        held.position = voice.get_global_rect().get_center()
        held.pressed = true
        root.push_input(held, true)
        await process_frame
        var hint: TextureRect = menu.find_child("CommandHint", true, false)
        var cell := hint.texture as AtlasTexture
        if not hint.is_visible_in_tree() or cell == null or cell.region.position.y != 40:
            push_error("Holding Voice Drama must display its original command hint.")
            quit(1)
            return
        held.pressed = false
        held.canceled = true
        root.push_input(held, true)
        for frame in 3: await process_frame
        if hint.is_visible_in_tree() or not menu.get("AtTitle"):
            push_error("Canceling a touch must clear the catalog hint and keep the title open.")
            quit(1)
            return
    await click_button(menu.find_child("Section2", true, false))
    await process_frame
    var imported: BaseButton = menu.find_child("Document5400", true, false)
    if imported != null and not imported.disabled:
        await click_button(imported)
        for frame in 6: await process_frame
        var reader = menu.find_child("LocalNovel", true, false)
        var article = reader.find_child("Article", true, false) as Label if reader != null else null
        var back = reader.find_child("BackDocument", true, false) as BaseButton if reader != null else null
        if article == null or article.text.is_empty() or back == null or not root.get_visible_rect().encloses(back.get_global_rect()):
            push_error("Imported novel text and its return control must fit the reading viewport.")
            quit(1)
            return
        await click_button(back)
        await process_frame
        if menu.find_child("Document5400", true, false) == null or not imported.is_visible_in_tree():
            push_error("Closing an imported novel must return to the same novel list.")
            quit(1)
            return
    if not menu.get("AtTitle"):
        await click_button(menu.find_child("Back", true, false))
        await process_frame
    await click_button(menu.find_child("Section1", true, false))
    await process_frame
    var first = menu.find_child("Story6001", true, false)
    if first == null or first.disabled:
        push_error("Kazusa mini-after is unavailable in the mounted catalog.")
        quit(1)
        return
    await click_button(first)
    # Selection completes after the authored fade and a rendered frame.
    var deadline := Time.get_ticks_msec() + 5000
    var state: Dictionary = {}
    while Time.get_ticks_msec() < deadline:
        await process_frame
        state = current_scene.call("GetPortDiagnostics")
        if state.get("script") == "6001": break
    if state["state"] != "GAME" or state["script"] != "6001":
        var hovered = root.gui_get_hovered_control()
        var hovered_path = str(hovered.get_path()) if hovered != null else "none"
        push_error("Clicking the first catalog entry did not launch Kazusa mini-after; hovered=" + hovered_path)
        quit(1)
        return
    print("WA2_CATALOG_SELECTION passed")
    quit(0)

func click_button(button: BaseButton) -> void:
    # Exercise GUI hit testing on the production TextureButton.
    var position = button.get_global_rect().get_center()
    var motion = InputEventMouseMotion.new()
    motion.position = position
    root.push_input(motion, true)
    for pressed in [true, false]:
        var click = InputEventMouseButton.new()
        click.position = position
        click.button_index = MOUSE_BUTTON_LEFT
        click.pressed = pressed
        root.push_input(click, true)
        await process_frame
