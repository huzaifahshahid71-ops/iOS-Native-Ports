// SPDX-License-Identifier: Apache-2.0
using Godot;
using System;
using System.IO;
using System.Linq;
using GDict = Godot.Collections.Dictionary;
using GArray = Godot.Collections.Array;

// Phone presentation of the existing catalog and unlock flags. This adapter
// never changes script offsets or unlocks a gallery item to make it selectable.
public partial class Wa2PhoneUi
{
    private string _specialCategory;
    private int _returnReplayPage = -1;
    public void ReturnFromSceneReplay(int replay) => _returnReplayPage = Math.Clamp((replay - 1) / 12, 0, 1);
    private int _galleryPage;
    public static readonly string[] VoiceMessageNames = { "Kazusa", "Setsuna", "Koharu", "Chiaki", "Mari" };
    public static int[] UnlockedCgVariants(int slot, Func<int, int> flag) => slot >= 0 && slot < Wa2Def.CgSlot.Length
        ? Wa2Def.CgSlot[slot].Where(id => flag(id) == 1).ToArray() : Array.Empty<int>();

    // Disposable copies only; use the active archive resolver, including its
    // translation overrides. Original files and application resources are never written.
    private static string SpecialImage(string resource, int width = 0)
    {
        string directory = Path.Combine(OS.GetCacheDir(), "wa2-specials-v1", Wa2GameData.Current.Language + "-" + Wa2TextOrigin.ActiveHash());
        Directory.CreateDirectory(directory);
        string path = Path.Combine(directory, resource + "-" + width + ".png");
        if (System.IO.File.Exists(path)) { System.IO.File.SetLastWriteTimeUtc(path,DateTime.UtcNow); return path; }
        byte[] bytes = Wa2Resource.LoadFileBuffer(resource + ".tga");
        if (bytes == null) return "";
        using Image image = Wa2Resource.DecodeTga(bytes);
        if (width > 0 && image.GetWidth() > width)
            image.Resize(width, Math.Max(1, image.GetHeight() * width / image.GetWidth()), Image.Interpolation.Lanczos);
        if (image.SavePng(path) != Error.Ok) return "";
        // Full-resolution gallery images can be large. Keep a small disposable
        // on-disk working set; thumbnails and original resources stay separate.
        if (width == 0) foreach (var stale in new DirectoryInfo(directory).EnumerateFiles("*-0.png").OrderByDescending(f => f.LastWriteTimeUtc).Skip(8)) {
            try { stale.Delete(); } catch (IOException) { /* A viewer may still hold the file. */ }
        }
        return path;
    }

    private void BeginSpecials(string category)
    {
        var game = Wa2EngineMain.Engine;
        if (game?.State != Wa2EngineMain.GameState.TITLE) throw new InvalidOperationException("Open Specials from the title screen.");
        Pause();
        if (_specialCategory == category) return;
        game.SoundMgr.StopVoice(0);
        game.SoundMgr.StopBgm();
        _specialCategory = category;
        int bgm = category switch { "gallery" => 41, "scenes" => 15, "hub" => 31, _ => -1 };
        if (bgm >= 0) game.SoundMgr.PlayBgm(bgm);
    }

    private void EndSpecials()
    {
        if (_specialCategory == null) return;
        var game = Wa2EngineMain.Engine;
        game?.SoundMgr.StopVoice(0);
        if (game?.State == Wa2EngineMain.GameState.TITLE) game.SoundMgr.PlayBgm(31);
        _specialCategory = null;
    }

    private void SpecialMenu(string title, GArray rows, string back = "specials", string layout = "", string image = "")
    {
        Pause();
        wa2_phone_present(Json.Stringify(new GDict { ["title"] = title, ["rows"] = rows, ["back"] = back,
            ["layout"] = layout, ["image"] = image }));
    }

    private void ShowSpecials()
    {
        var title=Wa2EngineMain.Engine.UiMgr.TitleMenu;
        if(title.UsesSharedMobileLayout)
        {
            EndSpecials();
            Resume(); Dismiss();
            title.OnSpecialButtonDown();
            return;
        }
        BeginSpecials("hub");
        SpecialMenu("Specials", new GArray {
            Row("CG gallery", "extras:gallery:0", "Illustrations you have encountered"),
            Row("Scene replay", "extras:scenes:0", "Revisit unlocked scenes"),
            Row("Music", "extras:music", "Listen to unlocked tracks"),
            Row("Voice messages", "extras:voices", "Messages from the cast") }, "dismiss", "grid");
    }

    private void ShowGallery(int page)
    {
        BeginSpecials("gallery");
        _galleryPage = Math.Clamp(page, 0, (Wa2Def.CgSlot.Length - 1) / 12);
        var game = Wa2EngineMain.Engine; var rows = new GArray();
        for (int n = _galleryPage * 12; n < Math.Min(Wa2Def.CgSlot.Length, (_galleryPage + 1) * 12); n++) {
            if (Wa2Def.CgSlot[n].Length == 0) continue;
            int[] unlocked = UnlockedCgVariants(n, id => game.GetCgFlag(id));
            var row = Row(unlocked.Length > 0 ? $"Illustration {n + 1:000}" : "Locked", "extras:cg:" + n + ":0", enabled: unlocked.Length > 0);
            // Use the first unlocked variation, never a locked base illustration.
            if (unlocked.Length > 0) row["thumbnail"] = SpecialImage($"v{unlocked[0]:D6}", 480);
            rows.Add(row);
        }
        rows.Add(Row("Previous page", "extras:gallery:" + (_galleryPage - 1), enabled: _galleryPage > 0));
        rows.Add(Row("Next page", "extras:gallery:" + (_galleryPage + 1), enabled: (_galleryPage + 1) * 12 < Wa2Def.CgSlot.Length));
        SpecialMenu($"CG gallery · {_galleryPage + 1}", rows, layout: "grid");
    }

    private void ShowCg(int slot, int variant)
    {
        BeginSpecials("gallery");
        int[] unlocked = UnlockedCgVariants(slot, id => Wa2EngineMain.Engine.GetCgFlag(id));
        if (variant < 0 || variant >= unlocked.Length) return;
        var rows = new GArray {
            Row("Previous", $"extras:cg:{slot}:{variant - 1}", enabled: variant > 0),
            Row("Next", $"extras:cg:{slot}:{variant + 1}", enabled: variant + 1 < unlocked.Length) };
        SpecialMenu($"{slot + 1:000} · {variant + 1}/{unlocked.Length}", rows, "extras:gallery:" + _galleryPage,
            "artwork", SpecialImage($"v{unlocked[variant]:D6}"));
    }

    private void ShowSceneReplays(int page)
    {
        BeginSpecials("scenes"); page = Math.Clamp(page, 0, 1);
        var game = Wa2EngineMain.Engine; var rows = new GArray();
        for (int n = page * 12; n < Math.Min(Wa2Def.SceneSlots.Length, (page + 1) * 12); n++) {
            var scene = Wa2Def.SceneSlots[n]; bool unlocked = game.ReadSysFlag(scene.Item5) == 1;
            var row = Row(unlocked ? $"Scene {n + 1:00}" : "Locked", "extras:replay:" + n, enabled: unlocked);
            if (unlocked) row["thumbnail"] = SpecialImage($"tv{scene.Item1:D6}");
            rows.Add(row);
        }
        rows.Add(Row(page == 0 ? "Next page" : "Previous page", "extras:scenes:" + (1 - page)));
        SpecialMenu("Scene replay", rows, layout: "grid");
    }

    private void ShowMusic()
    {
        BeginSpecials("music"); var game = Wa2EngineMain.Engine;
        // Same conditional unlock as the original music page.
        if (game.ReadSysFlag(0x68) == 1 && game.ReadSysFlag(0xa3) == 1) game.SetBgmFlag(0x22);
        var rows = new GArray { Row("Stop playback", "extras:stop") };
        for (int n = 0; n < Wa2Def.BgmSlot.Length; n++) {
            int id = Wa2Def.BgmSlot[n]; bool unlocked = game.GetBgmFlag(id) == 1;
            var row = Row(unlocked ? $"Track {n + 1:00}" : "Locked", "extras:track:" + n, enabled: unlocked);
            if (unlocked) row["musicIndex"] = n;
            row["primary"] = game.SoundMgr.MenuMusicTrack == id;
            rows.Add(row);
        }
        SpecialMenu("Music", rows);
    }

    private void ShowVoiceMessages()
    {
        BeginSpecials("voices"); var rows = new GArray();
        foreach (int n in new[] { 3, 1, 0, 2, 4 }) {
            var row = Row(VoiceMessageNames[n], "extras:voice:" + n);
            row["thumbnail"] = SpecialImage("sys_0720" + n, 480);
            rows.Add(row);
        }
        SpecialMenu("Voice messages", rows, layout: "grid");
    }

    private void ActSpecials(string command)
    {
        var game = Wa2EngineMain.Engine;
        if (game?.State != Wa2EngineMain.GameState.TITLE) return;
        var part = command.Split(':');
        int n = part.Length > 2 && int.TryParse(part[2], out int parsed) ? parsed : 0;
        game.SoundMgr.PlayMenuCue(Wa2Resource.GetSeStream(9212));
        switch (part[1]) {
            case "gallery": ShowGallery(n); break;
            case "cg": if (part.Length == 4 && int.TryParse(part[3], out int v)) ShowCg(n, v); break;
            case "scenes": ShowSceneReplays(n); break;
            case "replay":
                if (n < 0 || n >= Wa2Def.SceneSlots.Length || game.ReadSysFlag(Wa2Def.SceneSlots[n].Item5) != 1) return;
                EndSpecials(); Resume(); game.SoundMgr.StopAll();
                game.ReplayMode = n + 1; game.StartScript("9999"); game.UiMgr.OpenGame(); Dismiss(); break;
            case "music": ShowMusic(); break;
            case "track":
                if (n < 0 || n >= Wa2Def.BgmSlot.Length || game.GetBgmFlag(Wa2Def.BgmSlot[n]) != 1) return;
                BeginSpecials("music"); game.SoundMgr.PlayBgm(Wa2Def.BgmSlot[n]); ShowMusic(); break;
            case "stop": game.SoundMgr.StopBgm(); ShowMusic(); break;
            case "voices": game.SoundMgr.StopVoice(0); ShowVoiceMessages(); break;
            case "voice":
                if (n < 0 || n >= VoiceMessageNames.Length) return;
                BeginSpecials("voices"); game.SoundMgr.StopVoice(0); game.SoundMgr.PlayVoiceMessage(n);
                SpecialMenu(VoiceMessageNames[n], new GArray { Row("Replay", "extras:voice:" + n), Row("Stop", "extras:voice_stop") },
                    "extras:voices", "artwork", SpecialImage("sys_0720" + n)); break;
            case "voice_stop": game.SoundMgr.StopVoice(0); break;
        }
    }
}
