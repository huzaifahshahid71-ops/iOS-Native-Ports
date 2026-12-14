// SPDX-License-Identifier: Apache-2.0
using System.IO;

internal static class Wa2FactoryReset
{
    private const string Marker=".wa2-reset-pending";
    internal const string ControllerSettingsFile="controller.cfg";
    private static readonly string[] Settings=["launcher.cfg","translation.cfg","android-mobile.cfg",ControllerSettingsFile];

    internal static bool Pending(string root) => File.Exists(Path.Combine(root,Marker));

    internal static void Begin(string root)
    {
        if(Pending(root))return;
        using var marker=new FileStream(Path.Combine(root,Marker),FileMode.CreateNew);
        marker.WriteByte(1);
        marker.Flush(true);
    }

    // The marker stays until native preferences have also been cleared.
    // A process killed between deletions resumes before mounting a game.
    internal static void ClearShared(string root)
    {
        if(!Pending(root))return;
        string saves=Path.Combine(root,"saves");
        if(Directory.Exists(saves))Directory.Delete(saves,true);
        foreach(string file in Settings)
            foreach(string suffix in new[]{"",".pending",".previous"})
                File.Delete(Path.Combine(root,file+suffix));
    }

    internal static void Finish(string root) => File.Delete(Path.Combine(root,Marker));
}
