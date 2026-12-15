using System;
using System.IO;
using System.Linq;
using System.Buffers.Binary;

static class GlobalProgressChecks
{
    public static void Run()
    {
        int checks = 0;
        void Check(bool condition) { checks++; if (!condition) throw new Exception("Global progress check " + checks + " failed"); }
        void Reject(Action action)
        {
            try { action(); } catch (Exception e) when (e is InvalidDataException or ArgumentOutOfRangeException) { checks++; return; }
            throw new Exception("Invalid global state accepted");
        }
        string root = Path.Combine(Path.GetTempPath(), "wa2-progress-" + Guid.NewGuid().ToString("N"));
        Directory.CreateDirectory(root);
        try
        {
            string path = Path.Combine(root, "sys.sav");
            byte[] legacy = new byte[Wa2GlobalProgress.Size]; legacy[0x80001] = 9; legacy[0x240000] = 123;
            File.WriteAllBytes(path, legacy);
            var store = new Wa2GlobalProgress(path);
            Check(!store.Dirty && !store.Recovered && File.ReadAllBytes(path).SequenceEqual(legacy));
            Check(store.ReadByte(0x80001) == 9);
            store.WriteByte(0, 0x80); store.WriteInt(0x268480 + 210 * 4, 1);
            Check(store.Dirty && File.ReadAllBytes(path).SequenceEqual(legacy));
            store.Flush(); Check(!store.Dirty);
            Check(ReaderSaveStore.Payload(File.ReadAllBytes(path))[0x240000] == 123);
            Check(File.ReadAllBytes(path + ".previous").SequenceEqual(legacy));
            var loaded = new Wa2GlobalProgress(path);
            Check(loaded.ReadByte(0) == 0x80 && loaded.ReadInt(0x268480 + 210 * 4) == 1);
            loaded.WriteByte(0, 0x80); loaded.WriteInt(0x268480 + 210 * 4, 1);
            Check(!loaded.Dirty); // Re-reading a line does not schedule disk work.
            byte[] current = File.ReadAllBytes(path);
            File.WriteAllBytes(path + ".pending", new byte[33]);
            Check(new Wa2GlobalProgress(path).ReadByte(0) == 0x80);
            var corrupt = (byte[])current.Clone(); corrupt[100] ^= 1; File.WriteAllBytes(path, corrupt);
            var recovered = new Wa2GlobalProgress(path);
            Check(recovered.Recovered && recovered.ReadByte(0) == 0 && recovered.ReadByte(0x80001) == 9);
            recovered.WriteByte(1, 0x40); recovered.Flush();
            Check(File.ReadAllBytes(path + ".previous").SequenceEqual(legacy));
            Check(new Wa2GlobalProgress(path).ReadByte(1) == 0x40);
            Reject(() => loaded.ReadByte(-1)); Reject(() => loaded.WriteInt(Wa2GlobalProgress.Size - 3, 1));
            File.WriteAllBytes(path, new byte[1]); File.WriteAllBytes(path + ".previous", new byte[2]);
            Reject(() => new Wa2GlobalProgress(path));
            Check(File.ReadAllBytes(path).Length == 1 && File.ReadAllBytes(path + ".previous").Length == 2);
            string fresh = Path.Combine(root, "fresh.sav");
            Check(!new Wa2GlobalProgress(fresh).Dirty && ReaderSaveStore.IsValid(fresh, Wa2GlobalProgress.Validate));

            int gallery = Wa2GlobalProgress.CgOffset;
            int Flag(int id) => Wa2GlobalProgress.FlagOffset + 4 * id;
            var progress = new Wa2GlobalProgress(fresh);
            var transfer = new Wa2ProgressTransfer(new[] { 100100, 100200 }, new[] { 4 }, new[] { 300 });
            progress.WriteByte(2, 0x40); // Existing read history.
            progress.WriteByte(gallery + 100100, 1);
            progress.WriteInt(Flag(1), 1);
            progress.WriteInt(Flag(900), 73); // Unrelated, non-boolean data.
            progress.Flush();
            string incomingPath = Path.Combine(root, "Windows.sav"), exportedPath = Path.Combine(root, "PC-export.sav");
            var windows = new byte[Wa2ProgressTransfer.WindowsSize];
            windows[3] = 0xff;
            windows[gallery + 100200] = 1;
            foreach (int f in new[] { 21, 104, 300, 900 }) BinaryPrimitives.WriteInt32LittleEndian(windows.AsSpan(Flag(f)), 1);
            File.WriteAllBytes(incomingPath, windows);
            byte[] incoming = transfer.ReadWindowsFile(incomingPath);
            var originalProgress = File.ReadAllBytes(fresh);
            Check(transfer.Review(progress, incoming) == new Wa2ProgressTransfer.Changes(3, 1));
            Check(File.ReadAllBytes(fresh).SequenceEqual(originalProgress));
            Check(transfer.Merge(progress, incoming) == new Wa2ProgressTransfer.Changes(3, 1));
            Check(progress.ReadByte(gallery + 100100) == 1 && progress.ReadInt(Flag(1)) == 1);
            Check(progress.ReadByte(gallery + 100200) == 1 && progress.ReadInt(Flag(21)) == 1);
            Check(progress.ReadByte(2) == 0x40 && progress.ReadByte(3) == 0 && progress.ReadInt(Flag(900)) == 73);
            Check(File.ReadAllBytes(fresh + ".previous").SequenceEqual(originalProgress));
            Check(!transfer.Merge(progress, incoming).Any);
            Check(File.ReadAllBytes(incomingPath).SequenceEqual(windows));
            transfer.Export(progress, exportedPath);
            var export = transfer.ReadWindowsFile(exportedPath);
            Check(export.Length == Wa2ProgressTransfer.WindowsSize && export[gallery + 100200] == 1);
            Check(export[2] == 0 && BinaryPrimitives.ReadInt32LittleEndian(export.AsSpan(Flag(900))) == 0);
            transfer.Reset(progress);
            progress = new Wa2GlobalProgress(fresh);
            Check(progress.ReadByte(gallery + 100100) == 0 && progress.ReadInt(Flag(21)) == 0 && progress.ReadInt(Flag(104)) == 0);
            Check(progress.ReadByte(2) == 0x40 && progress.ReadInt(Flag(900)) == 73);
            Check(transfer.Review(progress, export) == new Wa2ProgressTransfer.Changes(4, 2));
            Directory.CreateDirectory(fresh + ".pending");
            try { transfer.Merge(progress, export); throw new Exception("Simulated write failure did not fail"); }
            catch (Exception e) when (e is IOException or UnauthorizedAccessException) { }
            Check(progress.ReadByte(gallery + 100100) == 0 && new Wa2GlobalProgress(fresh).ReadInt(Flag(21)) == 0);
            Directory.Delete(fresh + ".pending");
            windows[gallery + 100200] = 2;
            File.WriteAllBytes(incomingPath, windows);
            Reject(() => transfer.ReadWindowsFile(incomingPath));
            File.WriteAllBytes(incomingPath, new byte[348112]);
            Reject(() => transfer.ReadWindowsFile(incomingPath));

            string resetRoot=Path.Combine(root,"app");
            string[] appData=["saves/en/sys.sav","saves/ja/SYSTEM.ini","saves/en/quick.sav",
                "saves/special/en-mao/sav00.sav","saves/chapter-progress/progress.bin",
                "saves/en/recovery/autosave.sav","launcher.cfg","translation.cfg.pending","android-mobile.cfg.previous"];
            const string archive="Wa2Res/en.pak";
            foreach(string relative in appData.Append(archive))
            {
                string file=Path.Combine(resetRoot,relative);
                Directory.CreateDirectory(Path.GetDirectoryName(file)!);
                File.WriteAllText(file,relative);
            }
            Wa2FactoryReset.ClearShared(resetRoot);
            Check(appData.All(file=>File.Exists(Path.Combine(resetRoot,file))));
            Wa2FactoryReset.Begin(resetRoot);
            Wa2FactoryReset.ClearShared(resetRoot);
            Wa2FactoryReset.ClearShared(resetRoot);
            Check(Wa2FactoryReset.Pending(resetRoot) && appData.All(file=>!File.Exists(Path.Combine(resetRoot,file))));
            Check(File.ReadAllText(Path.Combine(resetRoot,archive))==archive);
            Wa2FactoryReset.Finish(resetRoot);
            Check(!Wa2FactoryReset.Pending(resetRoot));

            // Plain settings retain their external text format under the same
            // publication/backup algorithm used by sealed binary state.
            string settings = Path.Combine(root, "SYSTEM.ini");
            byte[] first = "[DEFAULT]\nall_vol=195\n"u8.ToArray(), second = "[DEFAULT]\nall_vol=100\n"u8.ToArray();
            void Validate(byte[] bytes) { if (bytes.Length < 10) throw new InvalidDataException(); }
            ReaderSaveStore.Write(settings, first, Validate, seal: false);
            ReaderSaveStore.Write(settings, second, Validate, seal: false);
            Check(File.ReadAllBytes(settings).SequenceEqual(second) && File.ReadAllBytes(settings + ".previous").SequenceEqual(first));
            File.WriteAllBytes(settings + ".pending", first);
            try { ReaderSaveStore.Commit(settings + ".pending", settings, Validate, (_, _) => throw new IOException("Simulated interruption"), seal: false); }
            catch (IOException) { }
            Check(File.ReadAllBytes(settings).SequenceEqual(second));
            var ring = new ReaderRecoveryStore(Path.Combine(root, "recovery"), Validate);
            for (int n = 0; n < 5; n++) ring.Publish(path => ReaderSaveStore.Write(path, first, Validate));
            Check(Directory.GetFiles(Path.Combine(root, "recovery"), "*.sav").Length == 3);
            string latest = ring.Latest;
            try { ring.Publish(path => { File.WriteAllBytes(path + ".pending", second); throw new IOException("Interrupted"); }); } catch (IOException) { }
            Check(ring.Latest == latest);
            File.SetLastWriteTimeUtc(latest, new DateTime(2001, 1, 1)); Check(ring.Latest == latest);
            File.WriteAllBytes(latest, new byte[1]); Check(ring.Latest != null && ring.Latest != latest);
        }
        finally { Directory.Delete(root, true); }
        Console.WriteLine($"{checks} global progress and plain-settings durability cases passed.");
    }
}
