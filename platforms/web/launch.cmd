@echo off
setlocal DisableDelayedExpansion
chcp 65001 >nul
set "THKKD_WEB=%~dp0web"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -NonInteractive -Command ^
  "$ErrorActionPreference = 'Stop';" ^
  "$root = $env:THKKD_WEB;" ^
  "$url = [uri]'http://127.0.0.1:38760/';" ^
  "$types = @{" ^
  "  '.html' = 'text/html; charset=utf-8'; '.css' = 'text/css';" ^
  "  '.js' = 'text/javascript'; '.mjs' = 'text/javascript';" ^
  "  '.wasm' = 'application/wasm'; '.bin' = 'application/octet-stream'; '.woff2' = 'font/woff2'; '.txt' = 'text/plain; charset=utf-8'" ^
  "};" ^
  "if (!(Test-Path -LiteralPath (Join-Path $root 'index.html') -PathType Leaf)) {" ^
  "  Write-Host '请完整解压 Web 压缩包后再启动游戏。'; exit 1" ^
  "};" ^
  "$files = @{};" ^
  "foreach ($file in Get-ChildItem -LiteralPath $root -Recurse -File) {" ^
  "  if ($types.ContainsKey($file.Extension)) {" ^
  "    $files[$file.FullName.Substring($root.Length).Replace('\','/')] = $file" ^
  "  }" ^
  "};" ^
  "$files['/'] = $files['/index.html'];" ^
  "$server = [Net.HttpListener]::new();" ^
  "$server.Prefixes.Add($url.AbsoluteUri);" ^
  "$server.IgnoreWriteExceptions = $true;" ^
  "try {" ^
  "  $server.Start();" ^
  "  Write-Host '東方海恵堂' $url.AbsoluteUri;" ^
  "  Write-Host '关闭此窗口即可停止本地服务。';" ^
  "  if (!$env:THKKD_NO_BROWSER) { Start-Process $url.AbsoluteUri -ErrorAction Continue };" ^
  "  while ($server.IsListening) {" ^
  "    $context = $server.GetContext();" ^
  "    $request = $context.Request; $response = $context.Response;" ^
  "    try {" ^
  "      $file = $files[$request.Url.AbsolutePath];" ^
  "      if ($request.Headers['Host'] -ne $url.Authority) { $response.StatusCode = 400; continue };" ^
  "      if ($request.HttpMethod -notin 'GET','HEAD') { $response.StatusCode = 405; continue };" ^
  "      if (!$file) { $response.StatusCode = 404; continue };" ^
  "      $response.ContentType = $types[$file.Extension];" ^
  "      $response.Headers['Cache-Control'] = 'no-cache';" ^
  "      $response.Headers['X-Content-Type-Options'] = 'nosniff';" ^
  "      $response.ContentLength64 = $file.Length;" ^
  "      if ($request.HttpMethod -eq 'GET') {" ^
  "        $stream = $file.OpenRead();" ^
  "        try { $stream.CopyTo($response.OutputStream) } finally { $stream.Dispose() }" ^
  "      }" ^
  "    } catch [IO.IOException], [Net.HttpListenerException] {" ^
  "      $response.Abort()" ^
  "    } finally { $response.Close() }" ^
  "  }" ^
  "} catch [Net.HttpListenerException] {" ^
  "  Write-Host '无法启动本地服务。' $_.Exception.Message; exit 1" ^
  "} finally { $server.Close() }"
if errorlevel 1 (
  if not defined THKKD_NO_BROWSER pause
  exit /b 1
)
