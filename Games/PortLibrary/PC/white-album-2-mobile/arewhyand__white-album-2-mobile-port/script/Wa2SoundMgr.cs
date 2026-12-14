using Godot;
using System;
using System.Collections.Generic;
[GlobalClass]
public partial class Wa2SoundMgr : Node
{
	const int MAX_SE_CHANNELS = 10;
	const int MAX_VOICE_CHANNELS = 10;
	private Wa2BgmAudio _bgmAudio = new();
	private AudioStreamPlayer _sysSeAudio = new();
	private long _activeMenuCue = -1, _fadingMenuCue = -1;
	private Tween _menuCueFade;
	private Wa2VoiceAudio[] _voiceAudios;
	internal IReadOnlyList<Wa2VoiceAudio> StoryVoicePlayers => _voiceAudios;
	public Wa2SeAudio[] SeAudios { private set; get; }
	private Wa2EngineMain _engine;
	public int BgmId { private set; get; } = -1;
	private int _streamBgmId = -1;
	// Script state can clear BgmId at the beginning of a timed stop. Keep the
	// footer and track selection tied to the stream for the duration of the fade.
	public int MenuMusicTrack => _bgmAudio.Stream != null ? _streamBgmId : -1;
	public bool IsBgmPlaying => MenuMusicTrack >= 0 && _bgmAudio.Playing && !_bgmAudio.StreamPaused;
	internal static bool IsMenuAudioBusAudible(int bus) =>
		bus >= 0 && !AudioServer.IsBusMute(bus) && !AudioServer.IsBusMute(0) &&
		AudioServer.GetBusVolumeDb(bus) > -80 && AudioServer.GetBusVolumeDb(0) > -80;

	public float MenuMusicLevel()
	{
		int bus = AudioServer.GetBusIndex("BGM");
		if (!IsBgmPlaying || !IsMenuAudioBusAudible(bus)) return 0;
		// Read the BGM bus so voice and menu sounds never light the music meter.
		float db = Math.Max(AudioServer.GetBusPeakVolumeLeftDb(bus, 0), AudioServer.GetBusPeakVolumeRightDb(bus, 0));
		// Map output amplitude directly to the original bar. A wide dB
		// range leaves almost the whole bar lit even on quiet passages.
		return Math.Clamp(Mathf.DbToLinear(db + AudioServer.GetBusVolumeDb(0)), 0f, 1f);
	}
	public Wa2Audio GetVoicePlayer(int idx)
	{
		return _voiceAudios[idx];
	}
	public void Init(Wa2EngineMain e)
	{
		_engine = e;
	}
	public void SetVoiceVolume(int idx, int volume, int frame)
	{
		_voiceAudios[idx].SetVolume(volume, frame * _engine.FrameTime);

	}
	public void StopVoice(int idx, float time = 0.0f)
	{
		bool isCharVoice = Array.IndexOf(Wa2Def.EroChar, _voiceAudios[idx].Chr) >= 0;
		if (isCharVoice)
		{
			for (int i = 0; i < MAX_VOICE_CHANNELS; i++)
			{
				if (i != idx && _voiceAudios[i].Chr == _voiceAudios[idx].Chr && _voiceAudios[i].Stream != null)
				{
					_voiceAudios[i].Playing = true;
				}
			}
		}
		_voiceAudios[idx].StopStream(time);
		_voiceAudios[idx].Chr = -1;

	}
	public void StopAll()
	{
		StopOptionsPreview();
		for (int i = 0; i < MAX_VOICE_CHANNELS; i++)
		{
			StopVoice(i, 0);

		}
		_engine?.UiMgr?.BackLogMenu?.StopReplay();
		StopBgm();
		for (int i = 0; i < MAX_SE_CHANNELS; i++)
		{
			SeAudios[i].StopSound(0);
		}
	}
	public float GetVoiceRemainingTime(int idx)
	{
		Wa2Audio audio = _voiceAudios[idx];
		if (audio.Stream == null)
		{
			return 0;
		}
		return (float)audio.Stream.GetLength() - audio.GetPlaybackPosition();
	}
	public void SetSeVolume(int channel, int volume, float time)
	{
		if (channel >= MAX_SE_CHANNELS)
		{
			return;
		}
		SeAudios[channel].SetVolume(volume, time);
	}
	public void PlayVoiceMessage(int idx)
	{
		Wa2VoiceAudio audio = _voiceAudios[0];
		audio.PlaySound(Wa2Resource.GetOggStream(string.Format("9500_000{0:D1}_{1:D2}.ogg", idx, idx + 1)), false, 255);
		_engine.SubtitleMgr.ListenVoice(9500, idx, audio);

	}
	public void PlayVoice(int label, int id, int chr, int volume = 256, bool loop = false, int channel = 0, bool recordHistory = true)
	{
		// Backlog replay uses the same audio/character-volume path but must not
		// append old clips to the current story passage or its next save.
		bool isCharVoice = Array.IndexOf(Wa2Def.EroChar, chr) >= 0;
		Wa2VoiceAudio audio = _voiceAudios[channel];
		audio.Chr = chr;
		if (isCharVoice)
		{
			for (int i = 0; i < MAX_VOICE_CHANNELS; i++)
			{
				if (i != channel && _voiceAudios[i].Chr == chr && _voiceAudios[i].Stream != null)
				{
					_voiceAudios[i].Playing = false;
				}
				if (i != channel && _voiceAudios[i].Chr != chr && _voiceAudios[i].Stream != null && _voiceAudios[i].Playing == false)
				{
					_voiceAudios[i].Playing = true;
				}

			}
		}

		if (label == -1)
		{
			label = _engine.Label;
		}
		GD.Print("chr:", channel);
		if (channel == 0 && recordHistory)
		{
			_engine.VoiceInfos.Add(new()
			{
				Id = id,
				Chr = chr,
				Label = label,
				Volume = volume
			});
		}
		if (_engine.Prefs.CanPlayCharVoice(chr) || channel != 0)
		{
			if (!_engine.CanSkip() || _engine.DemoMode || channel != 0)
			{
				if (_engine.EroMode && Array.IndexOf(Wa2Def.EroChar, chr) < 0 && _engine.Prefs.GetConfig("ero_voice") == 1)
				{
					return;
				}
				var stream=Wa2Resource.GetVoiceStream(label,id,chr);
				if(stream==null)
				{
					audio.StopStream(0);
					GD.PushWarning($"Missing voice resource {label:D4}_{id:D4}_{chr:D2}.ogg; continuing without this voice.");
					return;
				}
				if(stream is AudioStreamOggVorbis ogg)ogg.Loop=loop;
				audio.PlaySound(stream, false, volume);
				_engine.SubtitleMgr.ListenVoice(label, id, audio);
			}
		}
	}
	public void PlayBgm(int id, bool loopFlag = true, int volume = 255)
	{
		if (id < 0)
		{
			return;
		}
		Wa2EngineMain.Engine.WirtSysFlag(100 + id, 1);
		StartBgmStream(id, loopFlag, volume);
	}

	internal void SetSpecialMenuMusic(bool audible)
	{
		// The companion title and its category lists share the intro and loop
		// of track 031. Keep the menu cue separate from story unlock flags.
		const int titleTrack = 31;
		if (BgmId == titleTrack && _bgmAudio.Stream != null)
			_bgmAudio.StreamPaused = !audible;
		else if (audible)
			StartBgmStream(titleTrack, true, 255);
	}

	private void StartBgmStream(int id, bool loopFlag, int volume)
	{
		BgmId = id;
		// Single-file tracks use the same stream for intro and loop; only split
		// _A/_B tracks need a second archive read.
		AudioStream intro = Wa2Resource.GetBgmStream(id, false);
		bool split = !Wa2Resource.FileDic.ContainsKey(string.Format("bgm_{0:D3}.ogg", id));
		AudioStream loop = split ? Wa2Resource.GetBgmStream(id, true) : intro;
		intro ??= loop;
		_streamBgmId = id;
		if (intro == null) { _bgmAudio.StopStream(0); return; }
		_bgmAudio.SetLoopStream(loop ?? intro);
		_bgmAudio.StreamPaused = false;
		_bgmAudio.PlaySound(intro, loopFlag, 0, volume);
	}
	public void StopBgm(float time = 0.0f)
	{
		_bgmAudio.StopStream(time);
		Wa2EngineMain.Engine.BgmInfo.Id = -1;
		BgmId = -1;
	}
	public float GetVoiceTime()
	{
		Wa2Audio audio = _voiceAudios[0];
		if (audio.Stream == null)
		{
			return 0;
		}
		return (float)audio.Stream.GetLength() - audio.GetPlaybackPosition();
	}
	public float GetSeTime(int channel)
	{
		if (SeAudios[channel].Stream == null)
		{
			return 0;
		}
		return (float)SeAudios[channel].Stream.GetLength() - SeAudios[channel].GetPlaybackPosition();
	}
	public static Wa2SoundMgr Instance
	{
		private set; get;

	}
	public void OnVoiceFinished(int idx)
	{
		StopVoice(idx, 0);
	}
	public override void _Ready()
	{
		Instance = this;
		_bgmAudio.Bus = "BGM";
		_sysSeAudio.Bus = "SE";
		_sysSeAudio.Stream = new AudioStreamPolyphonic();
		_bgmAudio.Name = "BgmAudio";
		_sysSeAudio.Name = "SysSeAudio";
		AddChild(_bgmAudio);
		AddChild(_sysSeAudio);
		SeAudios = new Wa2SeAudio[MAX_SE_CHANNELS];
		_voiceAudios = new Wa2VoiceAudio[MAX_VOICE_CHANNELS];
		for (int i = 0; i < MAX_SE_CHANNELS; i++)
		{
			Wa2SeAudio audio = new();
			audio.Bus = "SE";
			audio.Name = "SeAudio" + i;
			SeAudios[i] = audio;
			AddChild(audio);
		}
		for (int i = 0; i < MAX_VOICE_CHANNELS; i++)
		{
			Wa2VoiceAudio audio = new();
			audio.Bus = "VOICE";
			audio.Name = "VoiceAudio" + i;
			_voiceAudios[i] = audio;
			int idx = i;
			_voiceAudios[i].Finished += () => OnVoiceFinished(idx);
			AddChild(audio);
		}
		_sysSeAudio.Play();
	}
	public void PlaySysSe(AudioStream stream)
	{
		if (stream != null && _sysSeAudio.GetStreamPlayback() is AudioStreamPlaybackPolyphonic playback)
			PlaySystemCue(playback, stream);
	}
	internal void PlayMenuCue(AudioStream stream)
	{
		if (stream == null || _sysSeAudio.GetStreamPlayback() is not AudioStreamPlaybackPolyphonic playback) return;

		// A page cue can last longer than the transition. Retire its tail
		// when the next interaction starts so repeated taps don't stack it.
		_menuCueFade?.Kill();
		if (_fadingMenuCue >= 0) playback.StopStream(_fadingMenuCue);
		_fadingMenuCue = -1;
		if (_activeMenuCue >= 0 && playback.IsStreamPlaying(_activeMenuCue))
		{
			long tail = _fadingMenuCue = _activeMenuCue;
			_menuCueFade = CreateTween().SetIgnoreTimeScale();
			_menuCueFade.TweenMethod(Callable.From<float>(gain => playback.SetStreamVolume(tail, Mathf.LinearToDb(gain))),
				1f, .001f, .035);
			_menuCueFade.TweenCallback(Callable.From(() => { playback.StopStream(tail); _fadingMenuCue = -1; }));
		}
		_activeMenuCue = PlaySystemCue(playback, stream);
	}
	private long PlaySystemCue(AudioStreamPlaybackPolyphonic playback, AudioStream stream)
	{
		long id = playback.PlayStream(stream, bus: _sysSeAudio.Bus);
#if DEBUG
		if (id >= 0) SystemSoundForInspection?.Invoke(stream);
#endif
		return id;
	}
#if DEBUG
	internal event Action<AudioStream> SystemSoundForInspection;
#endif
	public void PlaySe(int channel, int id, bool loopFlag = false, float time = 0.0f, int volume = 255)
	{
		// GD.Print("播放音效2");
		SeAudios[channel].PlaySound(id, loopFlag, time, volume);
		_engine.SubtitleMgr.ListenSe(id, SeAudios[channel]);
	}
	// public void PlaySe(SeInfo seInfo)
	// {
	// 	PlaySe(seInfo.Channel, seInfo.Id, seInfo.Loop, seInfo.Time, seInfo.Volume);
	// }
	public void StopSe(int channel, float time = 0.0f)
	{
		if (channel >= MAX_SE_CHANNELS)
		{
			return;
		}
		SeAudios[channel].StopSound(time);
	}
	public int GetLoopSeAudioCount()
	{
		int r = 0;
		foreach (Wa2SeAudio audio in SeAudios)
		{
			if (audio.Loop && audio.Id >= 0)
			{
				r++;
			}
		}
		return r;
	}

}
