// SPDX-License-Identifier: Apache-2.0
using Godot;
using Microsoft.Win32.SafeHandles;
using System;
using System.IO;
using System.Net;
using System.Net.Sockets;
using System.Threading;
using System.Threading.Tasks;
using GDict=Godot.Collections.Dictionary;

public partial class Wa2PhoneUi
{
    private Task<string> _gameInstall;
    private CancellationTokenSource _gameInstallCancel;
    private bool _gameArchivePicking,_previousKeepAwake;
    private string _installAddress="";
    private Wa2GameInstall.Plan _installPlan;
    private long _installBytes;
    private bool _installChecking;
    private string _lastInstallStatus="";
    private bool VolatileInstallChecking=>Volatile.Read(ref _installChecking);
    private bool GameInstallBusy=>_gameInstall!=null || _gameArchivePicking;

    private bool ActOnGameInstall(string command)
    {
        if(command.StartsWith("game_archive_fd:",StringComparison.Ordinal) && int.TryParse(command[16..],out int descriptor))
        {
            ReceiveGameArchive(descriptor);return true;
        }
        if(command=="game_archive_cancel")
        {
            FinishGameArchivePicker("");return true;
        }
        if(command.StartsWith("game_archive_error:",StringComparison.Ordinal))
        {
            FinishGameArchivePicker(command[19..]);return true;
        }
        if(command=="game_install_menu")
        {
            if(Wa2EngineMain.Engine!=null)return true;
            var rows=new Godot.Collections.Array();
            rows.Add(Row("Import Game ZIP","game_install_zip"));
            rows.Add(Row("Install from PC","game_install_wifi"));
            Present("Install game files",rows);
            return true;
        }
        if(command=="game_install_cancel"){_gameInstallCancel?.Cancel();return true;}
        if(command=="game_install_copy_address")
        {
            if(_installAddress.Length>0)DisplayServer.ClipboardSet(_installAddress);
            return true;
        }
        if(command is not ("game_install_zip" or "game_install_wifi"))return false;
        if(Wa2EngineMain.Engine!=null || GameInstallBusy || _androidImportTarget!=null ||
           Wa2FactoryReset.Pending(_launcher.FactoryResetRoot))return true;
        if(OS.GetName()=="iOS" && _voiceOver){Resume();Dismiss();}
        if(command=="game_install_zip")
        {
            _gameArchivePicking=true;
            try { PlatformRequest(new GDict {["platformAction"]="native_import_game_archive"}); }
            catch { _gameArchivePicking=false; throw; }
            UpdateGameInstall();
            return true;
        }
        Wa2WifiInstall wifi;
        try
        {
            wifi=new Wa2WifiInstall(Wa2WifiInstall.LocalAddress());
        }
        catch(IOException error)
        {
            _lastInstallStatus=InstallText(error.Message,"同じ Wi-Fi に接続してから、もう一度お試しください。");
            UpdateGameInstall();
            return true;
        }
        catch(Exception error) when(error is SocketException or HttpListenerException or NotSupportedException or UnauthorizedAccessException)
        {
            GD.PushWarning("Could not start local game transfer: "+error.Message);
            _lastInstallStatus=InstallText(
                "Could not start Wi-Fi transfer. Try again or choose Import Game ZIP.",
                "Wi-Fi 転送を開始できませんでした。もう一度試すか、ゲーム ZIP を取り込んでください。");
            UpdateGameInstall();
            return true;
        }
        _installAddress=wifi.Address;
        BeginGameInstall((root,stage,token)=>{
            return wifi.Run(stage,plan=>Volatile.Write(ref _installPlan,plan),bytes=>Interlocked.Exchange(ref _installBytes,bytes),
                    plan=>PublishGameInstall(stage,root,plan,token),token);
        },wifi);
        return true;
    }

    private void ReceiveGameArchive(int descriptor)
    {
        var handle=new SafeFileHandle(new IntPtr(descriptor),ownsHandle:true);
        if(!_gameArchivePicking){handle.Dispose();return;}
        _gameArchivePicking=false;
        BeginGameInstall((root,stage,token)=>{
            using(var stream=new FileStream(handle,System.IO.FileAccess.Read))
            {
                var plan=Wa2GameInstall.ReadZip(stream,stage,plan=>Volatile.Write(ref _installPlan,plan),
                    count=>Interlocked.Add(ref _installBytes,count),token);
                PublishGameInstall(stage,root,plan,token);
                return plan.Edition;
            }
        },handle);
    }

    private void PublishGameInstall(string stage,string root,Wa2GameInstall.Plan plan,CancellationToken token)
    {
        Volatile.Write(ref _installChecking,true);
        Wa2GameInstall.Publish(stage,Path.Combine(root,plan.Edition),token);
    }

    private void BeginGameInstall(Func<string,string,CancellationToken,string> transfer,IDisposable source)
    {
        string root=_launcher.PhoneInstallRoot;
        string stage=Path.Combine(root,"game-install.importing");
        _installPlan=null;
        _installBytes=0;
        _installChecking=false;
        if(OS.GetName()=="iOS")
        {
            _previousKeepAwake=DisplayServer.ScreenIsKeptOn();
            DisplayServer.ScreenSetKeepOn(true);
        }
        _gameInstallCancel=new CancellationTokenSource();
        var token=_gameInstallCancel.Token;
        _gameInstall=Task.Run(()=>{
            using var input=source;
            try
            {
                Directory.CreateDirectory(root);
                Wa2GameInstall.Cleanup(stage);
                Directory.CreateDirectory(stage);
                return transfer(root,stage,token);
            }
            finally
            {
                try { Wa2GameInstall.Cleanup(stage); }
                catch(Exception error) when(error is IOException or UnauthorizedAccessException)
                { GD.PushWarning("Could not remove incomplete game install: "+error.Message); }
            }
        });
        UpdateGameInstall();
    }

    private void FinishGameArchivePicker(string message)
    {
        if(!_gameArchivePicking)return;
        _gameArchivePicking=false;
        _lastInstallStatus=message;
        UpdateGameInstall();
    }

    private string InstallText(string en,string ja)=>_launcher.PhoneLanguage=="ja"?ja:en;

    private void UpdateGameInstall()
    {
        if(_launcher==null)return;
        if(_gameInstall is {IsCompleted:true} complete)
        {
            bool fromPC=_installAddress.Length>0;
            _gameInstall=null;
            if(OS.GetName()=="iOS")DisplayServer.ScreenSetKeepOn(_previousKeepAwake);
            _installAddress="";
            _gameInstallCancel.Dispose();
            _gameInstallCancel=null;
            if(complete.IsCompletedSuccessfully)
            {
                _launcher.UsePhoneInstallEdition(complete.Result);
                _lastInstallStatus=fromPC
                    ? InstallText("Transfer complete. Select Play.","転送が完了しました。「プレイ」を選んでください。")
                    : InstallText("Import complete. You can delete the downloaded ZIP.","取り込みが完了しました。ダウンロードした ZIP は削除できます。");
            }
            else
                _lastInstallStatus=complete.IsCanceled || complete.Exception?.GetBaseException() is OperationCanceledException
                    ? InstallText("Transfer canceled.","転送をキャンセルしました。")
                    : complete.Exception?.GetBaseException().Message??InstallText("Game import failed.","ゲームの取り込みに失敗しました。");
        }
        string detail=_lastInstallStatus;
        var plan=Volatile.Read(ref _installPlan);
        if(_gameArchivePicking)detail=InstallText("Choose the downloaded game ZIP.","ダウンロードしたゲームの ZIP を選んでください。");
        else if(_gameInstall!=null)
        {
            if(Volatile.Read(ref _installChecking))detail=InstallText("Checking the installed files…","ゲームファイルを確認中…");
            else if(_gameInstallCancel.IsCancellationRequested)detail=InstallText("Canceling…","キャンセル中…");
            else if(plan!=null)
            {
                string name=Wa2MenuText.Display(plan.DisplayName,_launcher.PhoneLanguage=="ja");
                detail=$"{name} · {Interlocked.Read(ref _installBytes)/1e9:F2} / {plan.Bytes/1e9:F2} GB";
            }
            else if(_installAddress.Length>0)detail=InstallText(
                "On your computer, open this address in a browser connected to the same Wi-Fi. Keep this screen open.",
                "同じ Wi-Fi に接続したパソコンのブラウザーで、このアドレスを開いてください。この画面は開いたままにしてください。");
            else detail=InstallText("Checking the ZIP…","ZIP を確認中…");
        }
        _launcher.SetGameInstallStatus(detail,_installAddress,GameInstallBusy,
            _gameInstall!=null && !_gameInstallCancel.IsCancellationRequested && !Volatile.Read(ref _installChecking));
    }
}
