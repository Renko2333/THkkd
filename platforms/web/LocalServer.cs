using System;
using System.IO;
using System.Collections.Generic;
using System.Diagnostics;
using System.Net;
using System.Net.Sockets;
using System.Text;
using System.Threading;

static class LocalServer {
    const string Origin = "127.0.0.1:38760";
    static readonly Dictionary<string, string> Files = new Dictionary<string, string>();
    static readonly Dictionary<string, string> Mime = new Dictionary<string, string> {
        {".html","text/html; charset=utf-8"}, {".js","text/javascript"}, {".mjs","text/javascript"},
        {".css","text/css"}, {".woff2","font/woff2"}, {".wasm","application/wasm"}, {".txt","text/plain"}
    };

    static void Serve(object state) {
        using (var client = (TcpClient)state) {
            client.ReceiveTimeout = 3000;
            client.SendTimeout = 30000;
            try {
                using (var stream = client.GetStream()) {
                    var buffer = new byte[8192];
                    int used = 0;
                    string request = "";
                    while (request.IndexOf("\r\n\r\n", StringComparison.Ordinal) < 0) {
                        int n = stream.Read(buffer, used, buffer.Length - used);
                        if (n == 0) return;
                        used += n;
                        request = Encoding.ASCII.GetString(buffer, 0, used);
                    }
                    string[] fields = request.Split('\n')[0].Split(' ');
                    string file = null;
                    if (fields.Length == 3 && fields[0] == "GET" &&
                        request.IndexOf("\r\nHost: " + Origin + "\r\n", StringComparison.OrdinalIgnoreCase) >= 0)
                        Files.TryGetValue(fields[1].Split('?')[0], out file);
                    string header = file == null ? "404 Not Found\r\nContent-Length: 0" :
                        "200 OK\r\nContent-Type: " + Mime[Path.GetExtension(file)] +
                        "\r\nContent-Length: " + new FileInfo(file).Length;
                    byte[] bytes = Encoding.ASCII.GetBytes("HTTP/1.1 " + header +
                        "\r\nCache-Control: no-cache\r\nX-Content-Type-Options: nosniff\r\nConnection: close\r\n\r\n");
                    stream.Write(bytes, 0, bytes.Length);
                    if (file != null) using (var input = File.OpenRead(file)) input.CopyTo(stream);
                }
            } catch (IOException) {} catch (SocketException) {}
        }
    }

    static int Main() {
        var path = Path.Combine(AppDomain.CurrentDomain.BaseDirectory, "web");
        foreach (string file in Directory.GetFiles(path, "*", SearchOption.AllDirectories)) {
            if (Mime.ContainsKey(Path.GetExtension(file))) Files.Add(file.Substring(path.Length).Replace('\\','/'), file);
        }
        Files.Add("/", Files["/index.html"]);
        var server = new TcpListener(IPAddress.Loopback, 38760);
        server.ExclusiveAddressUse = true;
        try { server.Start(); }
        catch (SocketException) {
            Console.WriteLine("端口 38760 正在使用。请关闭已有的本地服务后重试。");
            Console.ReadLine();
            return 1;
        }
        Console.WriteLine("東方海恵堂  http://" + Origin + "/\n关闭此窗口即可停止本地服务。");
        Process.Start(new ProcessStartInfo("http://" + Origin + "/") { UseShellExecute = true });
        while (true) ThreadPool.QueueUserWorkItem(Serve, server.AcceptTcpClient());
    }
}
