using System;
using System.IO;
using System.Text;
using System.Linq;
using System.Collections.Generic;

static class SaveStorageChecks
{
    public static void Run()
    {
        int checks = 0;
        void Check(bool value) { checks++; if (!value) throw new Exception("Save storage check " + checks + " failed"); }
        void Reject(Action action)
        {
            try { action(); } catch (Exception ex) when (ex is IOException or InvalidDataException) { checks++; return; }
            throw new Exception("Damaged save was accepted");
        }
        // A full legacy payload, including nonempty variable-length collections.
        var offsets = new List<int>();
        byte[] Fixture(int marker, bool references = false)
        {
            using var stream = new MemoryStream(); using var w = new BinaryWriter(stream);
            void Zero(int bytes) => w.Write(new byte[bytes]);
            void Count(int count) { offsets.Add((int)stream.Position); w.Write(count); }
            void Text(string text) { byte[] bytes = Encoding.UTF8.GetBytes(text); Count(bytes.Length); w.Write(bytes); }
            void Origins() { Count(1); Text("1001"); w.Write(24); Count(0); }
            void Name() => w.Write(Encoding.ASCII.GetBytes("1001\0\0\0\0"));
            void Tail()
            {
                Count(1); w.Write(0); w.Write(2); Zero(520);
                Count(2); w.Write(5); w.Write(4); w.Write(0); w.Write(0); w.Write(1.25f);
                w.Write(3); w.Write(-1); w.Write(0); w.Write(2); w.Write(0f);
            }
            foreach (int n in new[] { 2026, 11, 5, 27, 10, 30, marker, 0 }) w.Write(n);
            Zero(0x1b000); Name(); Zero(16 + 1024 + 16); w.Write(32);
            Zero(29 * 4 + 26 * 8); Tail();
            Count(1); Zero(12); Count(1); Zero(76);
            Zero(12 + 32 + 16 + 24 + 12 + 4 + 16 + 8); w.Write((byte)1);
            Count(1); w.Write(2); w.Write(5); w.Write(100); w.Write((byte)1); w.Write((byte)0);
            Count(2);
            for (int i = 0; i < 2; i++) { Name(); w.Write(64 + i); Zero(26 * 8); Tail(); }
            w.Write((byte)0); Count(1); w.Write(8); Zero(32); w.Write(0); Zero(20 + 8 + 4);
            w.Write(1); Zero(16); w.Write(30); Zero(8);
            w.Write(Encoding.ASCII.GetBytes("W2BL")); w.Write(references ? 2 : 1);
            if (references) { Text(new string('a', 64)); Text("Full saved passage"); Text("Speaker"); Origins(); }
            Count(1);
            foreach (string text in new[] { "Speaker", "English dialogue — intact." })
            { byte[] bytes = Encoding.UTF8.GetBytes(text); Count(bytes.Length); w.Write(bytes); }
            w.Write(0); Count(1); Zero(16);
            if (references) Origins();
            return stream.ToArray();
        }
        byte[] first = Fixture(1); int[] countOffsets = offsets.ToArray(); offsets.Clear();
        byte[] second = Fixture(2);
        var scripts = Wa2SaveFormat.Inspect(first);
        Check(scripts.Count == 3 && scripts[0].Name == "1001" && scripts[2].Position == 65);
        foreach (int offset in countOffsets)
        {
            byte[] damaged = (byte[])first.Clone(); BitConverter.GetBytes(uint.MaxValue).CopyTo(damaged, offset);
            Reject(() => Wa2SaveFormat.Validate(damaged));
        }
        foreach (int length in new[] { 0, 31, 32, 0x1b000, 0x1b020, 0x1b438, first.Length - 1, first.Length - 15 })
            Reject(() => Wa2SaveFormat.Validate(first[..length]));
        Reject(() => Wa2SaveFormat.Validate(first.Concat(new byte[] { 1 }).ToArray()));
        var badDate = (byte[])first.Clone(); BitConverter.GetBytes(99).CopyTo(badDate, 4);
        Reject(() => Wa2SaveFormat.Validate(badDate));
        offsets.Clear(); byte[] referenced = Fixture(3, true);
        Check(Wa2SaveFormat.Inspect(referenced).Count == 3);
        foreach (int offset in offsets)
        {
            byte[] damaged = (byte[])referenced.Clone(); BitConverter.GetBytes(uint.MaxValue).CopyTo(damaged, offset);
            Reject(() => Wa2SaveFormat.Validate(damaged));
        }
        Reject(() => Wa2SaveFormat.Validate(referenced[..^1]));
        Reject(() => Wa2SaveFormat.Validate(referenced.Concat(new byte[] { 1 }).ToArray()));

        string directory = Path.Combine(Path.GetTempPath(), "wa2-save-test-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(directory);
        try
        {
            string target = Path.Combine(directory, "sav00.sav"), pending = target + ".pending";
            File.WriteAllBytes(target, first); // Legacy stays byte-identical until a new save.
            Check(ReaderSaveStore.Resolve(target, Wa2SaveFormat.Validate) == target);
            string originalFingerprint=ReaderSaveLabels.Fingerprint(target);
            ReaderSaveLabels.Set(target,target,originalFingerprint,new(" Winter evening 雪 ",true));
            Check(ReaderSaveLabels.Read(target,target)==new ReaderSaveLabel("Winter evening 雪",true));
            Check(File.ReadAllBytes(target).SequenceEqual(first));
            File.WriteAllBytes(pending, second);
            ReaderSaveStore.Commit(pending, target, Wa2SaveFormat.Validate);
            Check(ReaderSaveLabels.Read(target,target)==default);
            Check(ReaderSaveLabels.Read(target,target+".previous")==new ReaderSaveLabel("Winter evening 雪",true));
            Reject(()=>ReaderSaveLabels.Set(target,target,originalFingerprint,new("Stale editor",false)));
            string newFingerprint=ReaderSaveLabels.Fingerprint(target);
            ReaderSaveLabels.Set(target,target,newFingerprint,new("New passage",false));
            Check(ReaderSaveLabels.Read(target,target)==new ReaderSaveLabel("New passage",false));
            Check(ReaderSaveLabels.Read(target,target+".previous")==new ReaderSaveLabel("Winter evening 雪",true));
            Reject(()=>ReaderSaveLabels.Set(target,target,newFingerprint,new("Two\nlines",false)));
            ReaderSaveLabels.Set(target,target,newFingerprint,default);
            Check(ReaderSaveLabels.Read(target,target)==default);
            Check(ReaderSaveLabels.Read(target,target+".previous")==new ReaderSaveLabel("Winter evening 雪",true));
            Check(File.ReadAllBytes(target + ".previous").SequenceEqual(first));
            Check(ReaderSaveStore.Payload(File.ReadAllBytes(target)).SequenceEqual(second));
            Check(!File.Exists(pending));
            byte[] sealedData = File.ReadAllBytes(target);
            byte[] corrupt = (byte[])sealedData.Clone(); corrupt[32] ^= 1;
            Reject(() => ReaderSaveStore.Payload(corrupt));
            File.WriteAllBytes(target, corrupt);
            Check(ReaderSaveStore.Resolve(target, Wa2SaveFormat.Validate) == target + ".previous");
            File.WriteAllBytes(pending, second);
            ReaderSaveStore.Commit(pending, target, Wa2SaveFormat.Validate);
            Check(File.ReadAllBytes(target + ".previous").SequenceEqual(first)); // Corrupt primary did not replace backup.
            var future = (byte[])sealedData.Clone(); future[^44] = 2;
            Reject(() => ReaderSaveStore.Payload(future));
            var badSize = (byte[])sealedData.Clone(); badSize[^40] ^= 1;
            Reject(() => ReaderSaveStore.Payload(badSize));
            File.WriteAllBytes(pending, new byte[] { 1, 2 });
            Reject(() => ReaderSaveStore.Commit(pending, target, Wa2SaveFormat.Validate));
            Check(File.ReadAllBytes(target).SequenceEqual(sealedData));
            File.WriteAllBytes(pending, first);
            Reject(() => ReaderSaveStore.Commit(pending, target, Wa2SaveFormat.Validate,
                (_, _) => throw new IOException("Simulated interruption before publish")));
            Check(File.ReadAllBytes(target).SequenceEqual(sealedData));
            Check(ReaderSaveStore.Resolve(target, Wa2SaveFormat.Validate) == target);
            File.WriteAllBytes(target, new byte[] { 1 }); File.WriteAllBytes(target + ".previous", new byte[] { 2 });
            Check(ReaderSaveStore.Resolve(target, Wa2SaveFormat.Validate) == null); // Never load an interrupted pending file.
            using (var oversized = File.Create(target)) oversized.SetLength(ReaderSaveStore.MaxBytes + 1L);
            Check(!ReaderSaveStore.IsValid(target, Wa2SaveFormat.Validate));

            string source=Path.Combine(directory,"transfer-source.sav"), export=Path.Combine(directory,"slot.sav");
            string empty=Path.Combine(directory,"transfer-destination.sav");
            File.WriteAllBytes(source,first);
            byte[] Resource(string name)=>name.EndsWith(".bnr")?new byte[96]:new byte[]{1,2,3};
            Wa2SaveTransfer.Export(source,export,"en",Resource);
            Check(File.ReadAllBytes(source).SequenceEqual(first));
            var draft=Wa2SaveTransfer.Review(export,"en",Resource);
            Check(draft.Payload.SequenceEqual(first) && draft.SavedAt==new DateTime(2026,11,27,10,30,1));
            string legacyExport=Path.Combine(directory,"slot.wa2save");
            File.Copy(export,legacyExport);
            Check(Wa2SaveTransfer.Review(legacyExport,"en",Resource).Payload.SequenceEqual(first));
            Reject(()=>Wa2SaveTransfer.Review(export,"special/en",Resource));
            Reject(()=>Wa2SaveTransfer.Review(export,"en",name=>name.EndsWith(".bnr")?new byte[96]:new byte[]{9}));
            Reject(()=>Wa2SaveTransfer.Review(export,"en",name=>new byte[1]));
            Reject(()=>Wa2SaveTransfer.Review(source,"en",Resource));
            var package=File.ReadAllBytes(export);
            package[^1]^=1;File.WriteAllBytes(export,package);
            Reject(()=>Wa2SaveTransfer.Review(export,"en",Resource));
            Check(Wa2SaveTransfer.Fingerprint(empty)=="");
            Wa2SaveTransfer.Place(empty,draft,"");
            Check(ReaderSaveStore.Payload(File.ReadAllBytes(empty)).SequenceEqual(first));
            Reject(()=>Wa2SaveTransfer.Place(empty,draft,""));
            string confirmed=Wa2SaveTransfer.Fingerprint(empty);
            File.WriteAllBytes(empty,second);
            Reject(()=>Wa2SaveTransfer.Place(empty,draft,confirmed));
            Check(File.ReadAllBytes(empty).SequenceEqual(second));
            File.WriteAllBytes(empty+".pending",new byte[]{3});
            Wa2SaveTransfer.Place(empty,draft,Wa2SaveTransfer.Fingerprint(empty));
            Check(ReaderSaveStore.Payload(File.ReadAllBytes(empty)).SequenceEqual(first) &&
                File.ReadAllBytes(empty+".previous").SequenceEqual(second));
            Check(File.ReadAllBytes(empty+".pending").SequenceEqual(new byte[]{3}));
            Check(!Directory.EnumerateFiles(directory,"*.pending-*").Any());
        }
        finally { Directory.Delete(directory, true); }
        Console.WriteLine($"{checks} save validation, migration, recovery and interrupted-write cases passed.");
    }
}
