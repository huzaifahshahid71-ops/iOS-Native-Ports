// SPDX-License-Identifier: Apache-2.0
using System;
using System.IO;
using System.Linq;

static class SupplementalReadChecks
{
    public static void Run()
    {
        int checks=0;
        void Check(bool condition){checks++;if(!condition)throw new Exception("Supplemental read check "+checks+" failed");}
        void Reject(Action action){try{action();}catch(Exception ex) when(ex is InvalidDataException or ArgumentOutOfRangeException){checks++;return;}throw new Exception("Invalid read history accepted");}
        string root=Path.Combine(Path.GetTempPath(),"wa2-extra-read-"+Guid.NewGuid().ToString("N"));Directory.CreateDirectory(root);
        try
        {
            string path=Path.Combine(root,"shared.sav");
            var history=new Wa2SupplementalReadProgress(path);
            Check(!history.Dirty && !history.Read(1,7) && !File.Exists(path));
            history.Mark(1,7);Check(history.Dirty && history.Read(1,7));
            Check(!history.Read(1,8) && !history.Read(2,7));
            history.Mark(2,90000);history.Flush();Check(!history.Dirty);
            byte[] first=File.ReadAllBytes(path);
            history.Mark(1,7);history.Flush();Check(!history.Dirty && File.ReadAllBytes(path).SequenceEqual(first));
            var loaded=new Wa2SupplementalReadProgress(path);
            Check(loaded.Read(1,7) && loaded.Read(2,90000) && !loaded.Read(1,8));
            var other=new Wa2SupplementalReadProgress(Path.Combine(root,"other-patch.sav"));
            Check(!other.Read(1,7));other.Mark(1,8);other.Flush();Check(!loaded.Read(1,8));
            loaded.Mark(1,8);loaded.Flush();Check(File.ReadAllBytes(path+".previous").SequenceEqual(first));
            File.WriteAllBytes(path+".pending",new byte[]{1,2});Check(new Wa2SupplementalReadProgress(path).Read(1,8));
            byte[] corrupt=File.ReadAllBytes(path);corrupt[13]^=1;File.WriteAllBytes(path,corrupt);
            var recovered=new Wa2SupplementalReadProgress(path);Check(recovered.Recovered && recovered.Read(1,7) && !recovered.Read(1,8));
            recovered.Mark(1,9);recovered.Flush();Check(File.ReadAllBytes(path+".previous").SequenceEqual(first));
            byte[] payload=ReaderSaveStore.Payload(first);
            Reject(()=>Wa2SupplementalReadProgress.Validate(payload[..^1]));
            var future=(byte[])payload.Clone();future[4]=2;Reject(()=>Wa2SupplementalReadProgress.Validate(future));
            var badCount=(byte[])payload.Clone();badCount[11]=0x7f;Reject(()=>Wa2SupplementalReadProgress.Validate(badCount));
            var badAddress=(byte[])payload.Clone();badAddress[15]=0x7f;Reject(()=>Wa2SupplementalReadProgress.Validate(badAddress));
            Reject(()=>loaded.Mark(-1,1));Reject(()=>loaded.Mark(1,0));Reject(()=>loaded.Mark(1024,1));Reject(()=>loaded.Mark(1,100000));
            File.WriteAllBytes(path,new byte[]{1});File.WriteAllBytes(path+".previous",new byte[]{2});
            Reject(()=>new Wa2SupplementalReadProgress(path));Check(File.ReadAllBytes(path)[0]==1 && File.ReadAllBytes(path+".previous")[0]==2);
        }
        finally{Directory.Delete(root,true);}
        Console.WriteLine($"{checks} supplemental read-history and recovery cases passed.");
    }
}
