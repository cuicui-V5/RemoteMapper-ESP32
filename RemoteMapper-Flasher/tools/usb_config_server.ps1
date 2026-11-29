[Console]::OutputEncoding = [System.Text.Encoding]::UTF8
$OutputEncoding = [System.Text.Encoding]::UTF8

$toolsDir = $PSScriptRoot
$flasherDir = Split-Path -Parent $toolsDir
$rootDir = Split-Path -Parent $flasherDir

$candidates = @(
    (Join-Path $flasherDir "config.html"),
    (Join-Path $rootDir "web-flasher\config.html")
)

$configHtmlPath = $null
foreach ($c in $candidates) {
    if (Test-Path -LiteralPath $c) {
        $configHtmlPath = $c
        break
    }
}

if (-not $configHtmlPath) {
    Write-Host "[ERROR] 未找到 config.html！请确认离线包完整或运行 python tools/sync_web_ui.py。" -ForegroundColor Red
    exit 1
}

$listener = $null
$port = 18765
for ($p = 18765; $p -le 18775; $p++) {
    $l = New-Object System.Net.HttpListener
    $l.Prefixes.Add("http://127.0.0.1:$p/")
    try {
        $l.Start()
        $listener = $l
        $port = $p
        break
    } catch {
        $l.Close()
    }
}

if (-not $listener) {
    Write-Host "[ERROR] 无法绑定本地端口 (18765-18775)，请关闭占用程序后重试。" -ForegroundColor Red
    exit 1
}

$url = "http://127.0.0.1:$port/config.html"
Write-Host "======================================================================" -ForegroundColor Cyan
Write-Host "       RemoteMapper-ESP32 本地 USB 有线配置控制台服务已启动" -ForegroundColor Green
Write-Host "======================================================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "  本地访问地址: $url" -ForegroundColor Yellow
Write-Host "  使用说明:" -ForegroundColor Gray
Write-Host "    1. 请使用 Chrome / Edge 浏览器打开上方地址（已尝试自动打开）" -ForegroundColor Gray
Write-Host "    2. 将 ESP32-S3 正常插在电脑 USB 口上（无需按 BOOT/RST）" -ForegroundColor Gray
Write-Host "    3. 在网页顶部点击「🔌 连接 USB 设备」选择串口即可配置" -ForegroundColor Gray
Write-Host "    4. 配置完成后直接关闭本窗口即可。" -ForegroundColor Gray
Write-Host ""

Start-Process $url

$htmlBytes = [System.IO.File]::ReadAllBytes($configHtmlPath)
try {
    while ($listener.IsListening) {
        $ctx = $listener.GetContext()
        $reqPath = $ctx.Request.Url.AbsolutePath
        $res = $ctx.Response
        if ($reqPath -eq "/" -or $reqPath -eq "/config.html") {
            $res.ContentType = "text/html; charset=utf-8"
            $res.ContentLength64 = $htmlBytes.Length
            $res.OutputStream.Write($htmlBytes, 0, $htmlBytes.Length)
        } else {
            $res.StatusCode = 404
        }
        $res.Close()
    }
} finally {
    $listener.Stop()
    $listener.Close()
}
