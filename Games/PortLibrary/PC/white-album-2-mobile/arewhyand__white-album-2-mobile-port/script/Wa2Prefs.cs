using Godot;
using System;
using System.Collections.Generic;
using System.IO;


public class Wa2Prefs
{
	public ConfigFile ConfigFile = new();
	private Wa2HudPlacement _placement;
	internal Wa2HudPlacement Placement => _placement ??= new(this);
	public Wa2EngineMain _engine;
	public int[] MsgWaitIdxs = { 0, 4, 2, 1 };
	private string _settingsPath;
	private static string ResolveSettings(string path)
	{
		string readable=ReaderSaveStore.Resolve(path,ValidateSettings);
		if(readable==null && ReaderSaveStore.HasCandidate(path))
			throw new InvalidDataException("Settings and their recovery copy are damaged. Existing files were preserved.");
		return readable;
	}
	// An edition can be opened in a language the main game has never used.
	// Seed that language once, then respect its own main-game preferences.
	private static string LatestMainSettings(string settingsPath)
	{
		var root=Directory.GetParent(Path.GetDirectoryName(settingsPath));
		if(root==null || !root.Exists)return null;
		string latest=null;
		DateTime newest=DateTime.MinValue;
		foreach(var directory in root.EnumerateDirectories())
		{
			if(directory.Name is not ("en" or "ja" or "zh-Hans" or "zh-Hant"))continue;
			string file=ReaderSaveStore.Resolve(Path.Combine(directory.FullName,"SYSTEM.ini"),ValidateSettings);
			if(file==null)continue;
			var modified=File.GetLastWriteTimeUtc(file);
			if(modified<=newest)continue;
			latest=file;
			newest=modified;
		}
		return latest;
	}
	public void Init(Wa2EngineMain e)
	{
		_engine = e;
		string localPath=ProjectSettings.GlobalizePath(e.SavPath+"SYSTEM.ini");
		var edition=Wa2GameData.Current;
		_settingsPath=localPath;
		if(edition?.IsSpecialContents==true)
		{
			string mainProfile=Wa2Content.SaveProfile(false,edition.Language);
			_settingsPath=ProjectSettings.GlobalizePath(Wa2EngineMain.ProfileDirectory(mainProfile)+"SYSTEM.ini");
		}
		string readable;
		try { readable=ResolveSettings(_settingsPath); }
		catch (InvalidDataException) when (_settingsPath!=localPath)
		{
			// Keep the companion playable and leave the damaged main files in place.
			_settingsPath=localPath;
			readable=ResolveSettings(localPath);
			_engine.PersistenceNotice="Main-game settings could not be read. Special Contents is using its own settings.";
		}
		bool migrate=false;
		if(readable==null && _settingsPath!=localPath)
		{
			readable=ReaderSaveStore.Resolve(localPath,ValidateSettings) ?? LatestMainSettings(_settingsPath) ?? ResolveSettings(localPath);
			migrate=readable!=null;
		}
		SetDefault(false);
		if (readable != null)
		{
			using var saved = new ConfigFile();
			saved.Parse(System.Text.Encoding.UTF8.GetString(ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(readable))));
			foreach (string section in saved.GetSections()) foreach (string key in saved.GetSectionKeys(section))
				ConfigFile.SetValue(section, key, saved.GetValue(section, key));
			// Let the corresponding legacy value supply the new preference
			// until it is explicitly changed or restored to defaults.
			foreach(string key in new[]{HoldActionKey,PageTintPercentKey,SceneDimPercentKey,Wa2Haptics.ControlPreference})
				if(!saved.HasSectionKey("DEFAULT",key))ConfigFile.EraseSectionKey("DEFAULT",key);
			// A newly filled default must not manufacture unread-skip consent.
			if (!saved.HasSectionKey("DEFAULT", "unread_skip_confirmed")) SetConfig("unread_skip_confirmed", 0);
			// Older profiles stored Resume even when it was never selected.
			if (!saved.HasSectionKey("DEFAULT", "title_launch_default")) SetConfig("auto_resume", 0);
			if (readable.EndsWith(".previous",StringComparison.Ordinal)) _engine.PersistenceNotice = "Settings were recovered from their previous valid copy.";
		}
		EnsureConfigDefaults();
		if(migrate)Save();
		SetVolume(0, GetConfig("all_vol"));
		SetVolume(1, GetConfig("bgm_vol"));
		SetVolume(2, GetConfig("se_vol"));
		SetVolume(3, GetConfig("voice_vol"));
		
	}
	public void SetWindowAlpha(int alpha)
	{
		SetConfig("win_alpha", alpha);
		_engine.AdvMain.UpdateWindowAlpha();
	}
	public void SetWindowAlphaVis(int alpha)
	{
		SetConfig("win_alpha_vis", alpha);
		_engine.AdvMain.UpdateWindowAlpha();
	}
	public void SetWindowAlphaNovel(int alpha)
	{
		SetConfig("win_alpha_novel", alpha);
		_engine.AdvMain.UpdateWindowAlpha();
	}
	public void SetConfig(string key, int val)
	{
		ConfigFile.SetValue("DEFAULT", key, val);
	}
	public void SetVolume(int idx, int val)
	{
		if (val == 0 || !AudioEnabled(idx))
		{
			AudioServer.SetBusVolumeDb(idx, -80);
		}
		else
		{
			AudioServer.SetBusVolumeDb(idx, Mathf.LinearToDb(val / 256.0f));
		}


		switch (idx)
		{
			case 0:
				// GD.Print(val);
				SetConfig("all_vol", val);
				break;
			case 1:
				SetConfig("bgm_vol", val);
				break;
			case 2:
				SetConfig("se_vol", val);
				break;
			case 3:
				SetConfig("voice_vol", val);
				break;
		}

	}
	private static readonly string[] AudioFlags={"all_sound","bgm","se","voice"};
	private static readonly string[] AudioLevels={"all_vol","bgm_vol","se_vol","voice_vol"};
	public bool AudioEnabled(int bus) => GetConfig(AudioFlags[bus])!=0;
	public void SetAudioEnabled(int bus,bool enabled)
	{
		SetConfig(AudioFlags[bus],enabled?1:0);
		SetVolume(bus,GetConfig(AudioLevels[bus]));
	}
	public void ApplyAudioLevels()
	{
		for(int bus=0;bus<4;bus++)SetVolume(bus,GetConfig(AudioLevels[bus]));
	}
	public bool CanPlayCharVoice(int idx)
	{
		switch (idx)
		{
			case 0:
			case 3:
			case 4:
			case 5:
				return GetConfig("char_voice" + idx) == 1;
			case 2:
				return GetConfig("char_voice1") == 1;
			case 1:
				return GetConfig("char_voice2") == 1;
			case 10:
				return GetConfig("char_voice6") == 1;
			case 11:
				return GetConfig("char_voice7") == 1;
			case 12:
			case 13:
			case 15:
			case 17:
			case 18:
			case 20:
			case 21:
			case 27:
			case 28:
			case 30:
			case 31:
			case 32:
			case 36:
				return GetConfig("char_voice8") == 1;
			case 14:
			case 16:
			case 19:
			case 22:
			case 23:
			case 24:
			case 25:
			case 26:
			case 29:
			case 33:
			case 34:
			case 35:
				return GetConfig("char_voice9") == 1;
		}
		return true;
	}
	public int GetConfig(string key)
	{
		return (int)ConfigFile.GetValue("DEFAULT", key);
	}
	public static int CharacterGroup(int id) => id switch {
		0 or 3 or 4 or 5 => id, 2 => 1, 1 => 2, 10 => 6, 11 => 7,
		12 or 13 or 15 or 17 or 18 or 20 or 21 or 27 or 28 or 30 or 31 or 32 or 36 => 8,
		14 or 16 or 19 or 22 or 23 or 24 or 25 or 26 or 29 or 33 or 34 or 35 => 9, _ => -1 };
	public int GetMsgWait()
	{
		return GetConfig("msg_wait");
	}
	public void Save()
	{
		byte[] bytes = System.Text.Encoding.UTF8.GetBytes(ConfigFile.EncodeToText());
		string path = _settingsPath;
		if (System.IO.File.Exists(path) && ReaderSaveStore.IsValid(path, ValidateSettings) &&
			bytes.AsSpan().SequenceEqual(ReaderSaveStore.ReadBounded(path))) return;
		// Keep SYSTEM.ini readable by the existing tools; atomic publication and
		// syntax/type validation protect it without adding a binary trailer.
		System.IO.Directory.CreateDirectory(Path.GetDirectoryName(path));
		ReaderSaveStore.Write(path, bytes, ValidateSettings, seal: false);
		Wa2TvStorage.TryPersist();
	}
	private static void ValidateSettings(byte[] bytes)
	{
		if (bytes.Length == 0 || bytes.Length > 1024 * 1024) throw new System.IO.InvalidDataException("Invalid settings size.");
		using var config = new ConfigFile();
		string text;
		try { text = new System.Text.UTF8Encoding(false, true).GetString(bytes); }
		catch (System.Text.DecoderFallbackException ex) { throw new System.IO.InvalidDataException("Invalid settings encoding.", ex); }
		if (config.Parse(text) != Error.Ok || !config.HasSection("DEFAULT")) throw new System.IO.InvalidDataException("Invalid settings document.");
		foreach (string key in config.GetSectionKeys("DEFAULT"))
			if (config.GetValue("DEFAULT", key).VariantType != Variant.Type.Int) throw new System.IO.InvalidDataException("Invalid setting: " + key);
	}
	public bool AllowUnreadSkipping => GetConfig("msg_cut_optin") == 1 &&
		ConfigFile.HasSectionKey("DEFAULT", "unread_skip_confirmed") && GetConfig("unread_skip_confirmed") == 1;
	public void SetUnreadSkipping(bool enabled)
	{
		SetConfig("msg_cut_optin", enabled ? 1 : 0);
		SetConfig("unread_skip_confirmed", enabled ? 1 : 0);
		Save();
	}
	public int GetMsgWaitIdx()
	{
		return Array.IndexOf(MsgWaitIdxs, GetMsgWait());
	}
	public int GetMsgWaitValue(int idx)
	{
		return MsgWaitIdxs[idx];
	}

	internal void EnsureConfigDefaults()
	{
		string section = "DEFAULT";
		if (!ConfigFile.HasSectionKey(section, "reader_spacing")) ConfigFile.SetValue(section, "reader_spacing", 1);
		if (!ConfigFile.HasSectionKey(section, "dock_style")) ConfigFile.SetValue(section, "dock_style", (int)Wa2DockStyle.Classic);
		if (!ConfigFile.HasSectionKey(section, "dock_left_handed")) ConfigFile.SetValue(section, "dock_left_handed", 0);
		if (!ConfigFile.HasSectionKey(section, "dock_quick_shortcuts")) ConfigFile.SetValue(section, "dock_quick_shortcuts", 1);
		if (!ConfigFile.HasSectionKey(section, "reader_tap_anywhere")) ConfigFile.SetValue(section, "reader_tap_anywhere", 1);
		if (!ConfigFile.HasSectionKey(section, "reader_next_swipe")) ConfigFile.SetValue(section, "reader_next_swipe", 0);
		if (!ConfigFile.HasSectionKey(section, "reader_backlog_swipe")) ConfigFile.SetValue(section, "reader_backlog_swipe", 0);
		if (ConfigFile.HasSectionKey(section, "hide_save_previews")) ConfigFile.EraseSectionKey(section, "hide_save_previews");
		if (!ConfigFile.HasSectionKey(section, "background_dim")) ConfigFile.SetValue(section, "background_dim", 0);
		if (!ConfigFile.HasSectionKey(section, "hide_character_portraits")) ConfigFile.SetValue(section, "hide_character_portraits", 0);
		if (!ConfigFile.HasSectionKey(section, Wa2Haptics.ControlPreference))
			ConfigFile.SetValue(section, Wa2Haptics.ControlPreference,
				ConfigFile.GetValue(section, Wa2StoryHaptics.Preference, 1).AsInt32() == 1 ? 1 : 0);
		// Older builds enabled unread skipping without asking. Do not interpret
		// that inherited default as an explicit choice by the reader.
		if (!ConfigFile.HasSectionKey(section, "unread_skip_confirmed"))
		{
			ConfigFile.SetValue(section, "unread_skip_confirmed", 0);
			ConfigFile.SetValue(section, "msg_cut_optin", 0);
		}
		if (!ConfigFile.HasSectionKey(section, "msg_cut_optin")) ConfigFile.SetValue(section, "msg_cut_optin", 0);
		if (!ConfigFile.HasSectionKey(section, "checkskip"))
		{
			ConfigFile.SetValue(section, "checkskip", 0);
		}
	}

	public void SetDefault(bool persist = true)
	{
		string section = "DEFAULT";
		ConfigFile.SetValue(section, "wheel", 0);
		ConfigFile.SetValue(section, "wait", 0);
		ConfigFile.SetValue(section, "msg_wait", 2);
		ConfigFile.SetValue(section, "msg_cut_optin", 0);
		ConfigFile.SetValue(section, "unread_skip_confirmed", 0);
		ConfigFile.SetValue(section, "all_sound", 1);
		ConfigFile.SetValue(section, "bgm", 1);
		ConfigFile.SetValue(section, "se", 1);
		ConfigFile.SetValue(section, "voice", 1);
		ConfigFile.SetValue(section, "all_vol", 195);
		ConfigFile.SetValue(section, "bgm_vol", 134);
		ConfigFile.SetValue(section, "se_vol", 195);
		ConfigFile.SetValue(section, "voice_vol", 256);
		ConfigFile.SetValue(section, "mov_lv", 2);
		ConfigFile.SetValue(section, "ero_voice", 0);
		ConfigFile.SetValue(section, "page_voice", 0);
		ConfigFile.SetValue(section, "char_voice0", 1);
		ConfigFile.SetValue(section, "char_voice1", 1);
		ConfigFile.SetValue(section, "char_voice2", 1);
		ConfigFile.SetValue(section, "char_voice3", 1);
		ConfigFile.SetValue(section, "char_voice4", 1);
		ConfigFile.SetValue(section, "char_voice5", 1);
		ConfigFile.SetValue(section, "char_voice6", 1);
		ConfigFile.SetValue(section, "char_voice7", 1);
		ConfigFile.SetValue(section, "char_voice8", 1);
		ConfigFile.SetValue(section, "char_voice9", 1);
		ConfigFile.SetValue(section, "menu", 0);
		ConfigFile.SetValue(section, "auto_max", 137);
		ConfigFile.SetValue(section, "win_color", 0);
		ConfigFile.SetValue(section, "win_alpha", 207);
		ConfigFile.SetValue(section, "win_alpha_vis", 134);
		ConfigFile.SetValue(section, "win_alpha_novel", 134);
		ConfigFile.SetValue(section, "win_alpha_command", 134);
		ConfigFile.SetValue(section, "win_disp", 1);
		ConfigFile.SetValue(section, "yes_no", 1);
		ConfigFile.SetValue(section, "R_click", 0);
		ConfigFile.SetValue(section, "voice_window", 0);
		ConfigFile.SetValue(section, "gvflag_window", 0);
		ConfigFile.SetValue(section, "debug_mouse", -1);
		ConfigFile.SetValue(section, "window_x", 278);
		ConfigFile.SetValue(section, "window_y", 235);
		ConfigFile.SetValue(section, "checkskip", 0);
		ConfigFile.SetValue(section, HoldActionKey, (int)Wa2HoldAction.HideMessage);
		ConfigFile.SetValue(section, Wa2StoryHaptics.Preference, 1);
		ConfigFile.SetValue(section, Wa2Haptics.ControlPreference, 1);
		ConfigFile.SetValue(section, "auto_resume", 0);
		ConfigFile.SetValue(section, "title_launch_default", 1);
		ConfigFile.SetValue(section, "translation_notices", 1);
        ConfigFile.SetValue(section, "read_per_translation", 0);
        ConfigFile.SetValue(section, Wa2ChapterProgress.Preference, (int)Wa2ChapterProgressMode.Off);
		ConfigFile.SetValue(section, "reader_spacing", 1);
		ConfigFile.SetValue(section, "reader_page_tint", 1);
		ConfigFile.SetValue(section, PageTintPercentKey, 50);
		ConfigFile.SetValue(section, "dock_style", (int)Wa2DockStyle.Classic);
		ConfigFile.SetValue(section, "dock_left_handed", 0);
		ConfigFile.SetValue(section, "dock_quick_shortcuts", 1);
		ConfigFile.SetValue(section, "reader_tap_anywhere", 1);
		ConfigFile.SetValue(section, "reader_next_swipe", 0);
		ConfigFile.SetValue(section, "reader_backlog_swipe", 0);
		ConfigFile.SetValue(section, "hide_character_portraits", 0);
		ConfigFile.SetValue(section, "background_dim", 0);
		ConfigFile.SetValue(section, SceneDimPercentKey, 0);
		foreach(string key in Wa2PhoneOptions.PortraitPositionKeys)ConfigFile.SetValue(section,key,0);
		if (persist) {ApplyAudioLevels();Save();}
	}

	// Presentation only. Preserve each original view's default leading; never
	// alter the VM label's reveal, page breaks or message-wait timing.
	public int ReaderLineSpacing(int fontSize, int standard) => GetConfig("reader_spacing") switch
	{
		0 => (int)Math.Round(fontSize * .20),
		2 => (int)Math.Round(fontSize * .55),
		_ => standard
	};
    internal const string PageTintPercentKey="reader_page_tint_percent";
    internal const string SceneDimPercentKey="background_dim_percent";
    internal const string HoldActionKey="hold_action";
    internal Wa2HoldAction HoldAction
    {
        get
        {
            int legacy=ConfigFile.GetValue("DEFAULT","checkskip",0).AsInt32()==1?(int)Wa2HoldAction.Skip:(int)Wa2HoldAction.HideMessage;
            int action=ConfigFile.GetValue("DEFAULT",HoldActionKey,legacy).AsInt32();
            return action is >=0 and <=3?(Wa2HoldAction)action:(Wa2HoldAction)legacy;
        }
    }
    internal int PageTintPercent=>Math.Clamp(ConfigFile.GetValue("DEFAULT",PageTintPercentKey,
        ConfigFile.GetValue("DEFAULT","reader_page_tint",1).AsInt32()*50).AsInt32(),0,100);
    internal int SceneDimPercent=>Math.Clamp(ConfigFile.GetValue("DEFAULT",SceneDimPercentKey,
        (ConfigFile.GetValue("DEFAULT","background_dim",0).AsInt32()*100+1)/3).AsInt32(),0,100);
    internal float SceneDimming=>.45f*SceneDimPercent/100f;
    public float FullPageTint
    {
        get
        {
            int tint=PageTintPercent;
            // Preserve Light, Default and Dark at 0, 50 and 100 percent.
            return (tint<=50?134+32*tint/50f:166+26*(tint-50)/50f)/256f;
        }
    }
}
