$ErrorActionPreference = 'Stop'
$properties = Join-Path $PSScriptRoot '../../../version.properties'
$version = (ConvertFrom-StringData (Get-Content -LiteralPath $properties -Raw)).version
$package = Get-Item -LiteralPath "dist/THkkd-v$version-Web.zip"
$root = Join-Path $env:RUNNER_TEMP 'THkkd Web'
Expand-Archive -LiteralPath $package.FullName -DestinationPath $root -Force
$env:THKKD_NO_BROWSER = '1'
$process = Start-Process -FilePath $env:ComSpec -ArgumentList '/d', '/c', '启动游戏.cmd' -WorkingDirectory $root -WindowStyle Hidden -PassThru
try {
    $origin = 'http://127.0.0.1:38760'
    $deadline = [DateTime]::UtcNow.AddSeconds(15)
    do {
        if ($process.HasExited) { throw "Launcher exited with code $($process.ExitCode)" }
        try {
            $page = Invoke-WebRequest "$origin/" -NoProxy -TimeoutSec 3
            break
        } catch {
            if ([DateTime]::UtcNow -ge $deadline) { throw }
            Start-Sleep -Milliseconds 200
        }
    } while ($true)
    if ($page.Content -notmatch 'shell\.mjs') { throw 'Unexpected index.html' }
    $types = @{
        'index.html' = 'text/html'
        'shell.mjs' = 'text/javascript'
        'user-data.mjs' = 'text/javascript'
        'import-worker.mjs' = 'text/javascript'
        'training.bin' = 'application/octet-stream'
        'video-worker.mjs' = 'text/javascript'
        'video.wasm' = 'application/wasm'
        'importer.wasm' = 'application/wasm'
        'thkkd.wasm' = 'application/wasm'
    }
    foreach ($name in $types.Keys) {
        $response = Invoke-WebRequest "$origin/$name" -NoProxy -TimeoutSec 10
        $type = ($response.Headers['Content-Type'][0] -split ';')[0]
        if ($type -ne $types[$name]) { throw "Unexpected MIME type for $name ($type)" }
        if ($response.RawContentLength -ne (Get-Item -LiteralPath "$root/web/$name").Length) {
            throw "Incomplete response for $name"
        }
        Write-Host "$name $type $($response.RawContentLength)"
    }
} finally {
    if (!$process.HasExited) {
        $process.Kill($true)
        $process.WaitForExit()
    }
}
