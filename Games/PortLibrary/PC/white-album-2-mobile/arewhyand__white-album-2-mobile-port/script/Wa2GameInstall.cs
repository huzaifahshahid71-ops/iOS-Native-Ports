// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Threading;

internal static class Wa2GameInstall
{
    internal const int FileLimit=20_000;
    internal const long ByteLimit=48L*1024*1024*1024;
    private const long Margin=32L*1024*1024;
    private static readonly StringComparer Names=StringComparer.OrdinalIgnoreCase;
    private static readonly HashSet<string> Media=new(Names)
        {".txt",".yaml",".yml",".srt",".ass",".vtt",".pdf",".ogg",".wav",".mp3",".wmv",".wma",".mp4",
         ".png",".jpeg",".jpg",".webp",".tga",".json",".gz",".lrc",".csv",".lst",".map",".htm",".html",".css",".js",
         ".aac",".m4a",".opus",".flac"};

    internal record Item(int Index,string Path,long Size);
    internal record Plan(string Edition,Item[] Files,long Bytes)
    {
        internal string DisplayName=>Edition=="Wa2SC"?"Special Contents":"Main game";
    }

    private static string Normalize(string path)
    {
        string[] parts=path.Replace('\\','/').Split('/');
        if(path.Length>1024 || parts.Length>16 ||
            parts.Any(part=>part.Length==0 || part.Length>255 || part is "." or ".." ||
                part.EndsWith(' ') || part.EndsWith('.') || part.Any(c=>char.IsControl(c) || "<>:\"|?*".Contains(c))))
            throw new InvalidDataException("A game file has an unsupported path.");
        return string.Join('/',parts);
    }

    internal static Plan Inspect(IEnumerable<Item> source)
    {
        var files=source.Select(file=>file with {Path=Normalize(file.Path)}).ToArray();
        if(files.Length==0 || files.Length>FileLimit)throw new InvalidDataException("Choose a ZIP or folder containing a single installation.");
        var paths=new HashSet<string>(files.Select(file=>file.Path),Names);
        string[] roots=paths.Where(path=>Names.Equals(Path.GetFileName(path),"grp.pak"))
            .Select(path=>path[..^"grp.pak".Length])
            .Where(root=>!Names.Equals(Path.GetFileName(root.TrimEnd('/')),"IC") && paths.Contains(root+"bak.pak"))
            .ToArray();
        if(roots.Length!=1)throw new InvalidDataException("Choose files for one edition containing grp.pak and bak.pak.");
        string prefix=roots[0];
        var seen=new HashSet<string>(Names);
        var directories=new Dictionary<string,string>(Names);
        var selected=new List<Item>();
        long bytes=0;
        foreach(var file in files)
        {
            if(!file.Path.StartsWith(prefix,StringComparison.OrdinalIgnoreCase))continue;
            string relative=file.Path[prefix.Length..];
            if(!IsResource(relative))continue;
            if(!seen.Add(relative))throw new InvalidDataException("Game files contain duplicate names.");
            string[] parts=relative.Split('/');
            for(int depth=1;depth<parts.Length;depth++)
            {
                string directory=string.Join('/',parts.Take(depth));
                if(directories.TryGetValue(directory,out string existing) && directory!=existing)
                    throw new InvalidDataException("A game folder has inconsistent capitalization.");
                directories[directory]=directory;
            }
            if(file.Size<0 || file.Size>ByteLimit-bytes)throw new InvalidDataException("The selected game files are too large.");
            bytes+=file.Size;
            selected.Add(file with {Path=relative});
        }
        if(seen.Overlaps(directories.Keys))throw new InvalidDataException("A game file conflicts with a folder name.");
        bool main=seen.Any(path=>path.StartsWith("IC/",StringComparison.OrdinalIgnoreCase));
        return new Plan(main?"Wa2Res":"Wa2SC",selected.ToArray(),bytes);
    }

    private static bool IsResource(string path)
    {
        string[] parts=path.Split('/');
        if(parts.Any(part=>part.StartsWith('.') || Names.Equals(part,"__MACOSX") ||
                          Names.Equals(part,"sav") || Names.Equals(part,"saves") || Names.Equals(part,"recovery")))return false;
        string extension=Path.GetExtension(path);
        if(parts.Length==1)return Names.Equals(extension,".pak") || Names.Equals(path,"chapter-progress.json");
        string folder=parts[0].ToLowerInvariant();
        return folder switch
        {
            "ic"=>Names.Equals(extension,".pak"),
            "languages"=>Names.Equals(extension,".cfg"),
            "todokanai"=>Names.Equals(path,"todokanai/subtitles"),
            "translations"=>Names.Equals(Path.GetFileName(path),"subtitles") ||
                Names.Equals(extension,".pak") || Names.Equals(extension,".json"),
            "grp"=>Names.Equals(extension,".tga"),
            "subtitles" or "digital novel" or "audio drama"=>Media.Contains(extension),
            _=>false
        };
    }

    internal static void CheckSpace(string root,long bytes)
    {
        string disk=OperatingSystem.IsWindows()?Path.GetPathRoot(root):root;
        long available=new DriveInfo(disk).AvailableFreeSpace;
        if(available-Margin<bytes)
            throw new IOException($"Not enough free space. Needs {(bytes+Margin)/1e9:F2} GB. Available {available/1e9:F2} GB.");
    }

    internal static void Copy(Stream input,string stage,Item file,Action<int> progress,CancellationToken token,long offset=0)
    {
        string path=Path.Combine(stage,file.Path);
        Directory.CreateDirectory(Path.GetDirectoryName(path));
        using var output=new FileStream(path,offset==0?FileMode.Create:FileMode.Open,FileAccess.Write,FileShare.None);
        if(output.Length<offset)throw new IOException("An uploaded file is incomplete.");
        output.SetLength(offset);
        output.Position=offset;
        byte[] buffer=new byte[256*1024];
        long remaining=file.Size;
        while(remaining>0)
        {
            token.ThrowIfCancellationRequested();
            int count=input.Read(buffer,0,(int)Math.Min(buffer.Length,remaining));
            if(count==0)throw new InvalidDataException("A game file ended before its expected size.");
            output.Write(buffer,0,count);
            remaining-=count;
            progress(count);
        }
        output.Flush(flushToDisk:true);
    }

    internal static Plan ReadZip(Stream stream,string stage,Action<Plan> ready,Action<int> progress,CancellationToken token)
    {
        if(!stream.CanSeek)throw new IOException("Download the ZIP to your device and select the local copy.");
        using var archive=new ZipArchive(stream,ZipArchiveMode.Read,leaveOpen:true);
        if(archive.Entries.Count>FileLimit)throw new InvalidDataException("The ZIP contains too many entries.");
        var entries=archive.Entries.Select((entry,index)=>(entry,index))
            .Where(pair=>pair.entry.Name.Length>0 && !pair.entry.FullName.StartsWith("__MACOSX/")).ToArray();
        var plan=Inspect(entries.Select(pair=>new Item(pair.index,pair.entry.FullName,pair.entry.Length)));
        CheckSpace(Path.GetDirectoryName(stage),plan.Bytes);
        ready(plan);
        foreach(var file in plan.Files)
        {
            var entry=archive.Entries[file.Index];
            if((entry.ExternalAttributes>>16 & 0xF000)==0xA000)throw new InvalidDataException("A game ZIP cannot contain linked files.");
            using var input=entry.Open();
            Copy(input,stage,file,progress,token);
            if(input.ReadByte()!=-1)throw new InvalidDataException("A game file exceeded its expected size.");
        }
        return plan;
    }

    internal static void Restore(string target)
    {
        string backup=target+".previous";
        if(!Directory.Exists(target) && Directory.Exists(backup))Directory.Move(backup,target);
    }

    internal static void Publish(string stage,string target,CancellationToken token=default)
    {
        string backup=target+".previous";
        Restore(target);
        var candidate=new Wa2GameData(stage,"ja");
        if(candidate.IsSpecialContents!=(Path.GetFileName(target)=="Wa2SC"))
            throw new InvalidDataException("The files belong to a different edition.");
        candidate.CheckResources();
        if(Directory.Exists(target))
        {
            string oldPatch=Path.Combine(target,"en.pak"),newPatch=Path.Combine(stage,"en.pak");
            if(File.Exists(oldPatch) && !File.Exists(newPatch))File.Copy(oldPatch,newPatch);
            string translations=Path.Combine(target,"translations");
            if(Directory.Exists(translations))
                foreach(string path in Directory.EnumerateFiles(translations,"*",SearchOption.AllDirectories))
                {
                    string destination=Path.Combine(stage,"translations",Path.GetRelativePath(translations,path));
                    if(File.Exists(destination))continue;
                    Directory.CreateDirectory(Path.GetDirectoryName(destination));
                    File.Copy(path,destination);
                }
        }
        token.ThrowIfCancellationRequested();
        if(Directory.Exists(backup))Directory.Delete(backup,true);
        if(Directory.Exists(target))Directory.Move(target,backup);
        try { Directory.Move(stage,target); }
        catch { Restore(target); throw; }
        try { Cleanup(backup); }
        catch(UnauthorizedAccessException) { }
        catch(IOException) { }
    }

    internal static void Cleanup(string path)
    {
        if(Directory.Exists(path))Directory.Delete(path,true);
    }
}
