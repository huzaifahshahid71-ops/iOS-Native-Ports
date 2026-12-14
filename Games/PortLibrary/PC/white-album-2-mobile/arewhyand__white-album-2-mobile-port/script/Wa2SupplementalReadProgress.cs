// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Collections.Generic;
using System.Linq;
using System.Buffers.Binary;

// Inserted translation pages reuse message ID zero, so the original bitmap
// cannot distinguish them. Store their stable script/text-bank addresses in a
// separate versioned, atomic file; never change the original save/flag layout.
public sealed class Wa2SupplementalReadProgress
{
    private const uint Version = 1;
    private const int MaxEntries = 500000;
    private readonly string _path;
    private readonly HashSet<(int Script,int Slot)> _read = new();
    public bool Dirty { get; private set; }
    public bool Recovered { get; }
    private static bool Valid(int script,int slot) => script>=0 && script<1024 && slot>0 && slot<100000;
    public static void Validate(byte[] bytes)
    {
        if(bytes.Length<12 || !bytes.AsSpan(0,4).SequenceEqual("W2SR"u8) ||
            BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(4))!=Version)
            throw new InvalidDataException("Unsupported supplemental read-history format.");
        uint count=BinaryPrimitives.ReadUInt32LittleEndian(bytes.AsSpan(8));
        if(count>MaxEntries || bytes.Length!=12+(long)count*8)
            throw new InvalidDataException("Invalid supplemental read-history length.");
        for(int n=12;n<bytes.Length;n+=8)
            if(!Valid(BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(n)),BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(n+4))))
                throw new InvalidDataException("Invalid supplemental read-history address.");
    }
    public Wa2SupplementalReadProgress(string path)
    {
        _path=path;
        string source=ReaderSaveStore.Resolve(path,Validate);
        if(source==null)
        {
            if(File.Exists(path) || File.Exists(path+".previous"))
                throw new InvalidDataException("Supplemental read history is damaged; the files were preserved.");
            return;
        }
        Recovered=source!=path;
        byte[] bytes=ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(source));
        for(int n=12;n<bytes.Length;n+=8)
            _read.Add((BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(n)),BinaryPrimitives.ReadInt32LittleEndian(bytes.AsSpan(n+4))));
    }
    public bool Read(int script,int slot) => _read.Contains((script,slot));
    public void Mark(int script,int slot)
    {
        if(!Valid(script,slot)) throw new ArgumentOutOfRangeException(nameof(slot));
        if(_read.Count>=MaxEntries && !Read(script,slot)) throw new InvalidDataException("Supplemental read history is full.");
        if(_read.Add((script,slot))) Dirty=true;
    }
    public void Flush()
    {
        if(!Dirty) return;
        byte[] bytes=new byte[12+_read.Count*8]; "W2SR"u8.CopyTo(bytes);
        BinaryPrimitives.WriteUInt32LittleEndian(bytes.AsSpan(4),Version);
        BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(8),_read.Count);
        int n=12;
        foreach(var address in _read.OrderBy(x=>x.Script).ThenBy(x=>x.Slot))
        {
            BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(n),address.Script);
            BinaryPrimitives.WriteInt32LittleEndian(bytes.AsSpan(n+4),address.Slot);n+=8;
        }
        Directory.CreateDirectory(Path.GetDirectoryName(_path));
        ReaderSaveStore.Write(_path,bytes,Validate);Dirty=false;
    }
}
