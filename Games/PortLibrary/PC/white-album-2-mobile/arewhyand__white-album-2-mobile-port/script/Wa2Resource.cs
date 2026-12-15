// Apple port changes: throw contextual mount errors before scene creation.
using Godot;
using System;
using System.Text;
using System.Collections.Generic;
using System.Linq;
public class Wa2Resource
{
	public static string ResPath;
	// Sprites, backgrounds and CGs are decoded on the main thread; reuse recent
	// textures so expression changes and repeated backgrounds do not re-decode.
	private static readonly Wa2LruCache<ImageTexture> TextureCache = new(OS.GetName() == "tvOS" ? 64L << 20 : 128L << 20);
	private static string _globalResPath, _globalResSource;
	public static void ClearCaches()
	{
		TextureCache.Clear();
		_globalResPath = _globalResSource = null;
	}
	// public static void Clear()
	// {
	// 	SoundDic.Clear();
	// 	ImageDic.Clear();

	// }
	// public static Dictionary<string, AudioStream> SoundDic { get; private set; } = new();
	// // public static Dictionary<string, FileAccess> PakDir { get; private set; } = new();
	public static Dictionary<string, FileEntry> FileDic { get; private set; } = new();
	internal static bool HasScriptPair(string name) =>
		FileDic.GetValueOrDefault(name + ".bnr")?.Size > 0 && FileDic.GetValueOrDefault(name + ".txt")?.Size > 0;
	// public static Dictionary<string, ImageTexture> ImageDic { get; private set; } = new();
	public static AudioStream LoadOggSound(string path)
	{
		byte[] buffer = LoadFileBuffer(path);

		if (buffer == null)
		{
			return null;
		}
		AudioStream oggStream = AudioStreamOggVorbis.LoadFromBuffer(buffer);
		return oggStream;
		// SoundDic[path] = oggStream;
	}
	// public static VideoStream GetMovie(string name){
	// 	VideoStream video=new();
	// 	video.File=ResPath+"movie/"+name+"0.mp4";
	// 	return video;
	// }
	public class BgImage
	{
		public Texture2D texture;
		public string Effect;
		public string Mask;
	}
	public static AudioStream LoadWavSound(string path)
	{
		// GD.Print(path);
		byte[] buffer = LoadFileBuffer(path);
		if (buffer == null)
		{
			return null;
		}
		AudioStream wavStream = AudioStreamWav.LoadFromBuffer(buffer);
		return wavStream;

	}
	public static Texture2D GetTvImage(int id)
	{
		return GetTgaImage(string.Format("tv{0:D6}.tga", id));
	}
	public static Texture2D GetMaskImage(int id)
	{
		return GetBmpImage(string.Format("f0{0:D3}.bmp", id));
	}
	private static string VoiceFileName(int label, int id, int chr) => $"{label:D4}_{id:D4}_{chr:D2}.ogg";
	internal static bool HasVoiceStream(int label, int id, int chr) => FileDic.ContainsKey(VoiceFileName(label, id, chr));
	public static AudioStream GetVoiceStream(int label, int id, int chr) => GetOggStream(VoiceFileName(label, id, chr));
	public static AudioStream GetSeStream(int id)
	{
		if (FileDic.ContainsKey(string.Format("se_{0:D4}.wav", id)))
		{
			return GetWavStream(string.Format("se_{0:D4}.wav", id));
		}
		else
		{
			return GetOggStream(string.Format("se_{0:D4}.ogg", id));
		}
	}
	public static AudioStream GetOggStream(string path)
	{
		path = path.ToLowerInvariant();
		// GD.Print(SoundDic.GetValueOrDefault(path));
		return LoadOggSound(path);
	}
	public static ImageTexture GetCgImage(int id, int no)
	{
		string path = string.Format("v{0:D5}{1:D1}.tga", id, no);
		// GD.Print(path);
		return GetTgaImage(path);

	}
	public static ImageTexture GetCgImage(int id)
	{
		string path = string.Format("v{0:D6}.tga", id);
		// GD.Print(path);
		return GetTgaImage(path);

	}
	public static ImageTexture GetBgImage(int id, int type, int no)
	{
		string path = string.Format("B{0:D4}{1:D1}{2:D1}.tga", id, no, type);
		// GD.Print(path);
		return GetSceneTgaImage(path);

	}
	public static ImageTexture GetChrImage(int id, int type)
	{
		string path = string.Format("{0:S}{1:D6}.tga", Wa2Def.CharDict[id], type);
		// GD.Print(path);
		return GetSceneTgaImage(path);

	}
	// Menu and gallery art keeps the archived palette. Only the script's
	// background, characters and bitmap layers inherit its scene effect.
	public static ImageTexture GetTgaImage(string path) => LoadTgaImage(path, "");
	public static ImageTexture GetSceneTgaImage(string path) =>
		LoadTgaImage(path, Wa2EngineMain.Engine?.EffectMode ?? "");
	public static ImageTexture GetBmpImage(string path)
	{
		path = path.ToLowerInvariant();



		// GD.Print(SoundDic.GetValueOrDefault(path));
		return LoadBmpImage(path);
	}
	private static ImageTexture LoadTgaImage(string path,string effect)
	{
		// ulong start = Time.GetTicksMsec();
		path = path.ToLowerInvariant();
		string key = effect.Length == 0 ? path : path + "|" + effect;
		if (TextureCache.TryGet(key, out ImageTexture cached))
		{
			return cached;
		}
		byte[] buffer = LoadFileBuffer(path);
		// GD.Print(path);
		if (buffer == null)
		{
			return null;
		}
		using Image image = DecodeTga(buffer);
		if (effect != "")
		{
			SetImageEffect(image, effect);
		}
		ImageTexture tgaImage = ImageTexture.CreateFromImage(image);
		// A CG has no separate background plane. Retain only a tiny color field
		// for the optional surround, never a second recognizable copy of its cast.
		if (path.StartsWith("v", StringComparison.Ordinal) || path.StartsWith("h", StringComparison.Ordinal) ||
			path.StartsWith("sys_0720", StringComparison.Ordinal))
		{
			using var colors = (Image)image.Duplicate();
			colors.Resize(4, 4, Image.Interpolation.Lanczos);
			tgaImage.SetMeta("wa2_surround", ImageTexture.CreateFromImage(colors));
		}
		// Presentation metadata comes from the decoded CPU image, never a GPU
		// readback during an expression change. Metadata dies with the LRU texture.
		if (Wa2Def.CharDict.Values.Any(prefix => path.StartsWith(prefix, StringComparison.Ordinal)))
		{
			Rect2I ink = image.GetUsedRect();
			tgaImage.SetMeta("wa2_ink", (Rect2)ink);
			if (ink.HasArea())
			{
				var upper = new Rect2I(ink.Position, new Vector2I(ink.Size.X, Math.Max(1, (int)(ink.Size.Y * 0.36f))));
				using var head = image.GetRegion(upper);
				tgaImage.SetMeta("wa2_head_x", upper.Position.X + head.GetUsedRect().GetCenter().X);
				// A broad opaque edge signals a cropped pose. Small contacts can
				// include antialiased strands at the top of a complete silhouette.
				if (ink.Position.Y == 0)
				{
					using var edge = image.GetRegion(new Rect2I(ink.Position, new Vector2I(ink.Size.X, 1)));
					edge.Convert(Image.Format.Rgba8);
					var pixels = edge.GetData();
					int opaque = 0;
					for (int i = 3; i < pixels.Length; i += 4)
						if (pixels[i] > 127) opaque++;
					if (opaque >= 32) tgaImage.SetMeta("wa2_crop_top", true);
				}
			}
		}
		tgaImage.ResourceName=path;
		TextureCache.Add(key, tgaImage, (long)image.GetWidth() * image.GetHeight() * 4);
		return tgaImage;
	}
	public static Image DecodeTga(byte[] buffer)
	{
		Wa2Tga.ValidateDimensions(buffer);
		if (Wa2Tga.TryDecodeIndexed(buffer, out int width, out int height, out byte[] rgba))
			return Image.CreateFromData(width, height, false, Image.Format.Rgba8, rgba);
		if (buffer.Length >= 18)
		{
			if (buffer[16] == 0) buffer[16] = 32;
			if (buffer[17] == 0 && buffer[16] == 32) buffer[17] = 8;
		}
		var image = new Image();
		if (image.LoadTgaFromBuffer(buffer) != Error.Ok)
		{
			image.Dispose();
			throw new System.IO.InvalidDataException("Cannot decode game TGA image.");
		}
		return image;
	}
	private static void SetImageEffect(Image image, string effect)
	{
		byte[] data = image.GetData();
		byte[] bytes = LoadFileBuffer(effect);
		if (bytes == null)
		{
			return;
		}
		if (bytes.Length == 1280)
		{
			if (bytes != null)
			{
				for (int i = 0; i < data.Length; i += 4)
				{
					int gray = (77 * data[i] + 151 * data[i + 1] + 28 * data[i + 2]) >> 8;
					data[i] = bytes[256 + gray];
					data[i + 1] = bytes[512 + gray];
					data[i + 2] = bytes[768 + gray];
				}
				image.SetData(image.GetWidth(), image.GetHeight(), false, image.GetFormat(), data);
			}
		}
		else if (bytes.Length == 768)
		{
			for (int i = 0; i < data.Length; i += 4)
			{
				int gray = (77 * data[i] + 151 * data[i + 1] + 28 * data[i + 2]) >> 8;
				data[i] = bytes[0 + gray];
				data[i + 1] = bytes[256 + gray];
				data[i + 2] = bytes[512 + gray];
			}
			image.SetData(image.GetWidth(), image.GetHeight(), false, image.GetFormat(), data);
		}
		else if (bytes.Length == 256)
		{
			for (int i = 0; i < data.Length; i += 4)
			{
				int gray = (77 * data[i] + 151 * data[i + 1] + 28 * data[i + 2]) >> 8;
				data[i] = bytes[gray];
				data[i + 1] = bytes[gray];
				data[i + 2] = bytes[gray];
			}
			image.SetData(image.GetWidth(), image.GetHeight(), false, image.GetFormat(), data);
		}

	}
	public static ImageTexture LoadBmpImage(string path)
	{
		path = path.ToLowerInvariant();
		byte[] buffer = LoadFileBuffer(path);

		if (buffer == null)
		{
			return null;
		}
		Image image = new();
		image.LoadBmpFromBuffer(buffer);
		image.Convert(Image.Format.Rgb8);
		ImageTexture tgaImage = ImageTexture.CreateFromImage(image);
		tgaImage.ResourceName=path;
		return tgaImage;
	}
	public static AudioStream GetWavStream(string path)
	{
		path = path.ToLowerInvariant();



		// GD.Print(SoundDic.GetValueOrDefault(path));
		return LoadWavSound(path);
	}

	public static AudioStream GetBgmStream(int id, bool loop = false)
	{
		AudioStream single = GetOggStream(string.Format("BGM_{0:D3}.OGG", id));
		if (single != null)
		{
			return single;
		}
		else
		{
			if (!loop)
			{
				return GetOggStream(string.Format("BGM_{0:D3}_A.OGG", id));
			}
			else
			{
				return GetOggStream(string.Format("BGM_{0:D3}_B.OGG", id));
			}
		}
	}
	public static byte[] LoadFileBuffer(string path)
	{
		path = path.ToLowerInvariant();
		FileEntry entry = FileDic.GetValueOrDefault(path);
		return LoadFileBuffer(entry);
	}
	public static byte[] LoadFileBuffer(FileEntry entry)
	{
		if (entry == null)
		{
			return null;
		}

		if (!ReferenceEquals(_globalResSource, ResPath))
		{
			_globalResPath = ProjectSettings.GlobalizePath(ResPath);
			_globalResSource = ResPath;
		}
		string fullPath = System.IO.Path.Combine(_globalResPath, entry.PkgPath);
		return ReadArchiveMember(fullPath,entry);
	}
	internal static byte[] ReadArchiveMember(string fullPath, FileEntry entry, int limit = Wa2Pak.MaxMemberBytes) =>
        Wa2Pak.ReadMember(fullPath, entry, limit);

    internal static void InstallIndex(string path, Dictionary<string, FileEntry> index)
    {
        ClearCaches();
        ResPath = path;
        FileDic = index;
    }

    public static void LoadPak(string path, Dictionary<string, FileEntry> destination = null)
    {
        string root = System.IO.Path.IsPathFullyQualified(path) ? "" : ProjectSettings.GlobalizePath(ResPath);
        foreach (var entry in Wa2Pak.ReadIndex(System.IO.Path.Combine(root, path), path))
            (destination ?? FileDic)[entry.Key] = entry.Value;
    }

	// 	var nentry=file.get_32()
	// 	for i in nentry:
	// 		file.seek(16+i*44*4)
	// 		var crypted=file.get_32()
	// 		var file_name=file.get_buffer(24*4).get_string_from_utf8()
	// 		file.get_64()
	// 		var offset=file.get_32()
	// 		var size=file.get_32()
	// 		print(file_name)
	// 		print(offset)
	// 		print(size)	
	// 	file.Close();
	// }
}
