// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Globalization;
using System.Linq;
using System.Collections.Generic;

// Engine-independent rotating generations. Publish before pruning; manual
// slots and unknown files are never touched. Filenames, not wall clocks, order
// recovery so a device clock change cannot select an older checkpoint.
public sealed class ReaderRecoveryStore
{
    private readonly string _directory;
    private readonly Action<byte[]> _validate;
    public ReaderRecoveryStore(string directory, Action<byte[]> validate) { _directory = directory; _validate = validate; }
    private IEnumerable<(long generation, string path)> Entries()
    {
        if (!Directory.Exists(_directory)) yield break;
        foreach (string path in Directory.EnumerateFiles(_directory, "resume-*.sav"))
        {
            string name = Path.GetFileName(path);
            if (name.Length == 31 && long.TryParse(name.AsSpan(7, 20), NumberStyles.None, CultureInfo.InvariantCulture, out long generation))
                yield return (generation, path);
        }
    }
    public string Latest => Entries().OrderByDescending(e => e.generation)
        .Select(e => ReaderSaveStore.Resolve(e.path, _validate)).FirstOrDefault(path => path != null);
    public string NewestPath => Entries().OrderByDescending(e => e.generation).Select(e => e.path).FirstOrDefault();
    public string Publish(Action<string> write)
    {
        Directory.CreateDirectory(_directory);
        long generation = checked(Entries().Select(e => e.generation).DefaultIfEmpty(0).Max() + 1);
        string path = Path.Combine(_directory, "resume-" + generation.ToString("D20", CultureInfo.InvariantCulture) + ".sav");
        write(path);
        if (!ReaderSaveStore.IsValid(path, _validate)) throw new InvalidDataException("Recovery checkpoint failed validation.");
        foreach (var old in Entries().Where(e => ReaderSaveStore.IsValid(e.path, _validate)).OrderByDescending(e => e.generation).Skip(3))
            File.Delete(old.path);
        return path;
    }
}
