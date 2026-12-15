// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;

// Optional translation-specific read flags use the same original bit addresses
// and atomic publisher, independently of shared route/CG/chapter progression.
public sealed class Wa2ReadProgress
{
    public const int Size = 1024 * 512;
    private readonly string _path;
    private readonly byte[] _bytes;
    public bool Dirty { get; private set; }
    public static void Validate(byte[] bytes)
    { if (bytes.Length != Size) throw new InvalidDataException("Translation read history has an invalid size."); }
    public Wa2ReadProgress(string path)
    {
        _path = path;
        string source = ReaderSaveStore.Resolve(path, Validate);
        if (source == null && (File.Exists(path) || File.Exists(path + ".previous")))
            throw new InvalidDataException("Translation read history is damaged; the original files were preserved.");
        _bytes = source == null ? new byte[Size] : ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(source));
    }
    public bool Read(int script, int message) => script >= 0 && script < 1024 && message >= 0 && message < 4096 &&
        (_bytes[script * 512 + message / 8] & (0x80 >> (message % 8))) != 0;
    public void Mark(int script, int message)
    {
        if (script < 0 || script >= 1024 || message < 0 || message >= 4096 || Read(script,message)) return;
        _bytes[script * 512 + message / 8] |= (byte)(0x80 >> (message % 8)); Dirty = true;
    }
    public void Flush()
    {
        if (!Dirty) return;
        Directory.CreateDirectory(Path.GetDirectoryName(_path));
        ReaderSaveStore.Write(_path, _bytes, Validate); Dirty = false;
    }
}
