// SPDX-License-Identifier: Apache-2.0
using System;
using System.Collections.Generic;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using System.Reflection;
using System.Security.Cryptography;
using System.Text;
using System.Text.Json;
using System.Threading;

internal sealed class Wa2WifiInstall : IDisposable
{
    private const int ChunkSize=16*1024*1024, ManifestLimit=4*1024*1024;
    private readonly HttpListener _listener=new();
    private readonly string _address;
    private readonly Dictionary<int,long> _received=new();
    private Dictionary<int,Wa2GameInstall.Item> _files;
    private Wa2GameInstall.Plan _plan;
    private string _installedEdition;
    private long _bytes;

    internal string Address=>_address;

    internal static IPAddress LocalAddress()
    {
        foreach(var network in NetworkInterface.GetAllNetworkInterfaces()
            .Where(item=>item.OperationalStatus==OperationalStatus.Up)
            .OrderByDescending(item=>item.NetworkInterfaceType==NetworkInterfaceType.Wireless80211 || item.Name is "en0" or "wlan0"))
        foreach(var item in network.GetIPProperties().UnicastAddresses)
        {
            byte[] address=item.Address.GetAddressBytes();
            if(address.Length==4 && (address[0]==10 || address[0]==192 && address[1]==168 ||
                                      address[0]==172 && address[1] is >=16 and <=31))
                return item.Address;
        }
        throw new IOException("Connect your phone to Wi-Fi, then try again.");
    }

    internal Wa2WifiInstall(IPAddress address)
    {
        string key=Convert.ToHexString(RandomNumberGenerator.GetBytes(12)).ToLowerInvariant();
        int port;
        var probe=new TcpListener(address,0);
        probe.Start();
        try { port=((IPEndPoint)probe.LocalEndpoint).Port; }
        finally { probe.Stop(); }
        _address=$"http://{address}:{port}/{key}/";
        _listener.Prefixes.Add(_address);
        try { _listener.Start(); }
        catch { _listener.Close(); throw; }
    }

    internal string Run(string stage,Action<Wa2GameInstall.Plan> ready,Action<long> progress,
        Action<Wa2GameInstall.Plan> finish,CancellationToken token)
    {
        using var session=CancellationTokenSource.CreateLinkedTokenSource(token);
        session.CancelAfter(TimeSpan.FromMinutes(10));
        using var registration=session.Token.Register(_listener.Close);
        while(_installedEdition==null)
        {
            HttpListenerContext request;
            try { request=_listener.GetContext(); }
            catch(Exception ex) when(session.IsCancellationRequested && ex is HttpListenerException or ObjectDisposedException)
            {
                token.ThrowIfCancellationRequested();
                throw new IOException("The Wi-Fi transfer timed out. Start a new transfer and try again.");
            }
            using var response=request.Response;
            try
            {
                string url=request.Request.Url.AbsolutePath;
                if(!url.StartsWith(new Uri(_address).AbsolutePath,StringComparison.Ordinal))
                {
                    Reply(response,404,"Transfer link expired.");
                    continue;
                }
                if(request.Request.Headers["Origin"] is { } origin && origin!=new Uri(_address).GetLeftPart(UriPartial.Authority))
                {
                    Reply(response,403,"Open the transfer address directly in your browser.");
                    continue;
                }
                string route=url[new Uri(_address).AbsolutePath.Length..];
                if(route=="" && request.Request.HttpMethod=="GET")
                {
                    using var source=Assembly.GetExecutingAssembly().GetManifestResourceStream("WA2.InstallPage");
                    using var reader=new StreamReader(source);
                    Reply(response,200,reader.ReadToEnd(),"text/html; charset=utf-8");
                    continue;
                }
                if(request.Request.HttpMethod!="POST"){Reply(response,405,"Method not allowed.");continue;}
                session.CancelAfter(TimeSpan.FromMinutes(10));
                if(route=="manifest")
                {
                    if(_plan!=null)throw new InvalidDataException("A transfer is already in progress. Cancel it on the phone to start again.");
                    var plan=ReadManifest(request.Request);
                    Wa2GameInstall.CheckSpace(Path.GetDirectoryName(stage),plan.Bytes);
                    ready(plan);
                    _plan=plan;
                    _files=plan.Files.ToDictionary(file=>file.Index);
                    Reply(response,200,plan.DisplayName+"\n"+string.Join(',',_files.Keys));
                }
                else if(route=="cancel" && _plan!=null && request.Request.ContentLength64<=0)
                {
                    Reply(response,200,"Transfer canceled.");
                    throw new OperationCanceledException();
                }
                else if(route=="file" && _plan!=null)
                {
                    ReceiveChunk(request.Request,stage,progress,session.Token);
                    Reply(response,200,"OK");
                }
                else if(route=="finish" && _plan!=null && request.Request.ContentLength64<=0)
                {
                    if(_files.Any(pair=>!_received.TryGetValue(pair.Key,out long received) || received!=pair.Value.Size))
                        throw new InvalidDataException("Some game files are still missing. Finish sending them and try again.");
                    session.Token.ThrowIfCancellationRequested();
                    try { finish(_plan); }
                    catch(Exception error)
                    {
                        Reply(response,422,error.Message);
                        throw new InstallRejectedException(error);
                    }
                    _installedEdition=_plan.Edition;
                    Reply(response,200,"Installed. You can close this page and press Play on your phone.");
                }
                else Reply(response,404,"Start a file transfer first.");
            }
            catch(InstallRejectedException error) { throw new InvalidDataException(error.InnerException.Message,error.InnerException); }
            catch(Exception error) when(error is IOException or InvalidDataException or HttpListenerException or JsonException or FormatException)
            {
                token.ThrowIfCancellationRequested();
                if(session.IsCancellationRequested)throw new IOException("The Wi-Fi transfer timed out.");
                try { Reply(response,400,error.Message); }
                catch(Exception closed) when(closed is IOException or HttpListenerException or ObjectDisposedException or InvalidOperationException) { }
            }
        }
        return _installedEdition;
    }

    private sealed class InstallRejectedException(Exception inner):Exception(inner.Message,inner);

    private static Wa2GameInstall.Plan ReadManifest(HttpListenerRequest request)
    {
        if(request.ContentLength64<2 || request.ContentLength64>ManifestLimit)
            throw new InvalidDataException("The folder listing is too large.");
        byte[] body=new byte[(int)request.ContentLength64];
        request.InputStream.ReadExactly(body);
        using var json=JsonDocument.Parse(body);
        var files=json.RootElement;
        if(files.ValueKind!=JsonValueKind.Array || files.GetArrayLength()>Wa2GameInstall.FileLimit)
            throw new InvalidDataException("Choose a folder containing one game installation.");
        var entries=new List<Wa2GameInstall.Item>();
        foreach(var entry in files.EnumerateArray())
        {
            if(entry.ValueKind!=JsonValueKind.Array || entry.GetArrayLength()!=2 ||
               entry[0].ValueKind!=JsonValueKind.String || entry[1].ValueKind!=JsonValueKind.Number ||
               !entry[1].TryGetInt64(out long size))
                throw new InvalidDataException("A file in the folder listing is invalid.");
            entries.Add(new Wa2GameInstall.Item(entries.Count,entry[0].GetString(),size));
        }
        return Wa2GameInstall.Inspect(entries);
    }

    private void ReceiveChunk(HttpListenerRequest request,string stage,Action<long> progress,CancellationToken token)
    {
        if(!int.TryParse(request.QueryString["index"],out int index) || !_files.TryGetValue(index,out var file) ||
           !long.TryParse(request.QueryString["offset"],NumberStyles.None,CultureInfo.InvariantCulture,out long offset))
            throw new InvalidDataException("The browser sent an invalid file.");
        long size=request.ContentLength64;
        long received=_received.GetValueOrDefault(index);
        if(size<0 || size>ChunkSize || size>file.Size-offset || offset!=received)
            throw new InvalidDataException("The browser and phone disagree about the file position.");
        long sent=0;
        Wa2GameInstall.Copy(request.InputStream,stage,file with {Size=size},count=>{sent+=count;progress(_bytes+sent);},token,offset);
        _received[index]=received+size;
        _bytes+=size;
    }

    private static void Reply(HttpListenerResponse response,int status,string message,string type="text/plain; charset=utf-8")
    {
        byte[] bytes=Encoding.UTF8.GetBytes(message);
        response.StatusCode=status;
        response.ContentType=type;
        response.Headers["Cache-Control"]="no-store";
        response.Headers["Referrer-Policy"]="no-referrer";
        response.Headers["X-Content-Type-Options"]="nosniff";
        response.KeepAlive=false;
        response.ContentLength64=bytes.Length;
        response.OutputStream.Write(bytes);
    }

    public void Dispose()=>_listener.Close();
}
