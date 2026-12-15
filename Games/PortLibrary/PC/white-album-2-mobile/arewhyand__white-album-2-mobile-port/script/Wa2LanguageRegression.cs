// SPDX-License-Identifier: Apache-2.0
#if DEBUG
using Godot;
using System;
using System.IO;
using System.Linq;
using System.Collections.Generic;
using GDict = Godot.Collections.Dictionary;

public partial class Wa2Launcher
{
    public async void VerifyLanguageReload()
    {
        var checks = new GDict();
        var preserved = new Dictionary<string, byte[]>();
        void Preserve(string path) => preserved[path] = System.IO.File.Exists(path) ? System.IO.File.ReadAllBytes(path) : null;
        foreach (string name in new[] { "launcher.cfg", "translation.cfg" }) Preserve(ProjectSettings.GlobalizePath("user://" + name));
        foreach (string language in new[] { "ja", "en" })
            foreach (string name in new[] { "SYSTEM.ini", "SYSTEM.ini.previous", "sys.sav", "sys.sav.previous" })
                Preserve(ProjectSettings.GlobalizePath($"user://saves/{language}/{name}"));
        try
        {
            await ReloadLanguage("ja");
            var japanese = Wa2EngineMain.Engine;
            japanese.SetProcess(false);
            checks["Japanese mounts original script and font"] = Wa2GameData.Current.Language == "ja" && Wa2GameData.Current.FontArchive == "fnt.pak" && Wa2GameData.Current.ScriptArchive == "script.pak";
            checks["all three original chapters available"] = new[] { "1001", "2001", "3001" }.All(s => Wa2Resource.FileDic.ContainsKey(s+".bnr") && Wa2Resource.FileDic.ContainsKey(s+".txt"));
            japanese.StartScript("1001");
            string japaneseText = string.Join("", japanese.Script.Texts);
            checks["Japanese dialogue decoded"] = japaneseText.Any(c => c >= '\u3040' && c <= '\u30ff');
            byte[] japaneseFont = Wa2Resource.LoadFileBuffer("本体80.tga");
            checks["Japanese has an independent save directory"] = japanese.SavPath.Replace('\\','/').EndsWith("/ja/");
            var before = japanese;
            bool rejected = false;
            try { await ReloadLanguage("zh-Hant"); } catch (InvalidDataException) { rejected = true; }
            checks["missing pack leaves live Japanese engine intact"] = rejected && ReferenceEquals(before, Wa2EngineMain.Engine) && GodotObject.IsInstanceValid(before) && !IsReloading;
            await ReloadLanguage("en");
            var english = Wa2EngineMain.Engine; english.SetProcess(false);
            english.StartScript("1001");
            checks["English reload restores patch dialogue"] = Wa2GameData.Current.Language == "en" && string.Join("", english.Script.Texts) != japaneseText;
            checks["English restores its own font atlas"] = !japaneseFont.SequenceEqual(Wa2Resource.LoadFileBuffer("本体80.tga"));
            checks["English saves remain separate"] = english.SavPath.Replace('\\','/').EndsWith("/en/");
            checks["language reload keeps one engine and no old movie"] = GetTree().Root.GetChildren().OfType<Wa2EngineMain>().Count() == 1 && !english.VideoPlayer.IsOpen();
        }
        catch (Exception ex) { GD.PrintErr(ex); checks["exception"] = false; }
        finally
        {
            await RetireGame(Wa2EngineMain.Engine);
            foreach (var pair in preserved)
            {
                if (pair.Value == null) System.IO.File.Delete(pair.Key);
                else System.IO.File.WriteAllBytes(pair.Key, pair.Value);
            }
        }
        string output = ProjectSettings.GlobalizePath("res://build/language-reload.json");
        System.IO.File.WriteAllText(output, Json.Stringify(checks, "  "));
        GD.Print("LANGUAGE_RELOAD ", Json.Stringify(checks));
        GetTree().Quit(checks.Values.All(v => v.AsBool()) ? 0 : 1);
    }
}
#endif
