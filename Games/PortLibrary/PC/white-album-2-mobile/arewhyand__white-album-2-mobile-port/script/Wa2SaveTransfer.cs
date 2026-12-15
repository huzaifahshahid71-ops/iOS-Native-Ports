// SPDX-License-Identifier: Apache-2.0
using System;
using System.Buffers.Binary;
using System.IO;
using System.Linq;
using System.Security.Cryptography;
using System.Text;

// Transfer files contain one existing save payload. The compatibility stamp
// binds the active script and call stack to the mounted code and text revision.
internal static class Wa2SaveTransfer
{
    private static ReadOnlySpan<byte> Magic => "WA2SLOT1"u8;
    public const int FileLimit = ReaderSaveStore.MaxBytes + 256;
    internal sealed record Draft(byte[] Payload, DateTime SavedAt);

    public static void Export(string source,string target,string profile,Func<string,byte[]> readResource)
    {
        var payload=ReaderSaveStore.Payload(ReaderSaveStore.ReadBounded(source));
        if(payload.Length>ReaderSaveStore.MaxSealedPayloadBytes)
            throw new InvalidDataException("This save exceeds the transfer size limit.");
        byte[] stamp=Compatibility(payload,readResource);
        byte[] profileBytes=Encoding.UTF8.GetBytes(profile);
        if(profileBytes.Length is 0 or >64)throw new InvalidDataException("This save profile cannot be exported.");
        using var file=new FileStream(target,FileMode.CreateNew,FileAccess.Write,FileShare.None);
        using var writer=new BinaryWriter(file);
        writer.Write(Magic);
        writer.Write((byte)profileBytes.Length);
        writer.Write(profileBytes);
        writer.Write(stamp);
        writer.Write(SHA256.HashData(payload));
        writer.Write(payload);
        writer.Flush();
        file.Flush(true);
    }

    public static Draft Review(string file,string profile,Func<string,byte[]> readResource,Func<string,bool> hasPcResource = null)
    {
        using var stream=new FileStream(file,FileMode.Open,FileAccess.Read,FileShare.Read);
        using var reader=new BinaryReader(stream);
        if(stream.Length>FileLimit)throw new InvalidDataException("This save exceeds the transfer size limit.");
        if(!reader.ReadBytes(Magic.Length).AsSpan().SequenceEqual(Magic))
        {
            if(stream.Length!=Wa2PcSaveImport.Size)
                throw new InvalidDataException("Choose a compatible Windows save or a save exported by the app.");
            if(hasPcResource==null)
                throw new InvalidDataException("Open the main game to import a Windows save.");
            stream.Position=0;
            byte[] windowsPayload=Wa2PcSaveImport.Convert(reader.ReadBytes(Wa2PcSaveImport.Size),readResource,hasPcResource);
            Wa2SaveFormat.Validate(windowsPayload);
            return CreateDraft(windowsPayload);
        }
        int profileLength=reader.ReadByte();
        if(profileLength is 0 or >64 || !reader.ReadBytes(profileLength).AsSpan().SequenceEqual(Encoding.UTF8.GetBytes(profile)))
            throw new InvalidDataException("Open the game edition and language used to export this save.");
        byte[] stamp=reader.ReadBytes(32),expected=reader.ReadBytes(32);
        int length=checked((int)(stream.Length-stream.Position));
        if(length<=0 || length>ReaderSaveStore.MaxSealedPayloadBytes)
            throw new InvalidDataException("The transfer file has an invalid size.");
        byte[] payload=reader.ReadBytes(length);
        if(payload.Length!=length || !CryptographicOperations.FixedTimeEquals(SHA256.HashData(payload),expected))
            throw new InvalidDataException("The transfer file is damaged. Export the slot again.");
        if(!CryptographicOperations.FixedTimeEquals(stamp,Compatibility(payload,readResource)))
            throw new InvalidDataException("Select the game revision and translation used to export this save.");
        return CreateDraft(payload);
    }

    private static Draft CreateDraft(byte[] payload)
    {
        var header=payload.AsSpan();
        var time=new DateTime(BinaryPrimitives.ReadInt32LittleEndian(header),
            BinaryPrimitives.ReadInt32LittleEndian(header[4..]),BinaryPrimitives.ReadInt32LittleEndian(header[12..]),
            BinaryPrimitives.ReadInt32LittleEndian(header[16..]),BinaryPrimitives.ReadInt32LittleEndian(header[20..]),
            BinaryPrimitives.ReadInt32LittleEndian(header[24..]),BinaryPrimitives.ReadInt32LittleEndian(header[28..]));
        return new Draft(payload,time);
    }

    public static string Fingerprint(string destination)
    {
        if(!ReaderSaveStore.HasCandidate(destination))return "";
        string readable=ReaderSaveStore.Resolve(destination,Wa2SaveFormat.Validate);
        if(readable==null)throw new InvalidDataException("This slot contains an unreadable save. Choose another slot.");
        return ReaderSaveLabels.Fingerprint(readable);
    }

    public static void Place(string destination,Draft draft,string expected)
    {
        void Verify()
        {
            if(Fingerprint(destination)!=expected)
                throw new InvalidDataException("This slot changed. Choose a destination again.");
        }
        Verify();
        string pending=destination+".pending-"+Guid.NewGuid().ToString("N");
        bool ownsPending=false;
        try
        {
            using(var stream=new FileStream(pending,FileMode.CreateNew,FileAccess.Write,FileShare.None))
            {
                ownsPending=true;
                stream.Write(draft.Payload);
                stream.Flush(true);
            }
            ReaderSaveStore.Commit(pending,destination,Wa2SaveFormat.Validate,(_,_)=>Verify(),replace:expected.Length>0);
        }
        finally {if(ownsPending)File.Delete(pending);}
    }

    private static byte[] Compatibility(byte[] payload,Func<string,byte[]> readResource)
    {
        var locations=Wa2SaveFormat.Inspect(payload);
        using var hash=IncrementalHash.CreateHash(HashAlgorithmName.SHA256);
        foreach(var script in locations.GroupBy(location=>location.Name).OrderBy(group=>group.Key,StringComparer.Ordinal))
        {
            byte[] code=readResource(script.Key+".bnr"),text=readResource(script.Key+".txt");
            if(code==null || text==null || text.Length==0 || script.Any(location=>location.Position>=code.Length))
                throw new InvalidDataException("A script required by this save is missing or incompatible.");
            hash.AppendData(Encoding.ASCII.GetBytes(script.Key));
            hash.AppendData(new byte[]{0});
            hash.AppendData(SHA256.HashData(code));
            hash.AppendData(SHA256.HashData(text));
        }
        return hash.GetHashAndReset();
    }
}
