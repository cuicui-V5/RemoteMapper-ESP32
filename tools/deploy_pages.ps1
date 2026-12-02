# Deploy updated binaries and web flasher to gh-pages branch
$rootDir = Split-Path -Parent $PSScriptRoot
$flasherDir = Join-Path $rootDir "RemoteMapper-Flasher"
$webFlasherDir = Join-Path $rootDir "web-flasher"
$ghPagesTempDir = Join-Path $env:TEMP ("remotemapper-ghpages-" + [System.Guid]::NewGuid().ToString().Substring(0,8))

$gitHash = "unknown"
$gitMsg = "Deploy Web Serial Flasher"
$gitDate = (Get-Date -Format "yyyy-MM-dd HH:mm:ss")
try {
    $gitHash = (& git -C $rootDir rev-parse --short HEAD).Trim()
    $gitMsg = ((& git -C $rootDir log -1 --pretty=%B) -join "`n").Trim()
    $gitDate = (& git -C $rootDir log -1 --pretty=%cd --date=format:"%Y-%m-%d %H:%M:%S").Trim()
} catch {}

$firmwareVer = $gitHash
$buildVerFile = Join-Path $flasherDir "bin\build_version.txt"
if (Test-Path -LiteralPath $buildVerFile) {
    $bv = (Get-Content -LiteralPath $buildVerFile -Raw).Trim()
    if ($bv) { $firmwareVer = $bv }
}

try {
    $pyExe = "python"
    $venvPy = Join-Path $rootDir ".venv\Scripts\python.exe"
    if (Test-Path -LiteralPath $venvPy) { $pyExe = $venvPy }
    & $pyExe (Join-Path $rootDir "tools\sync_web_ui.py")

    New-Item -ItemType Directory -Path $ghPagesTempDir -Force | Out-Null
    Copy-Item "$webFlasherDir\index.html" "$ghPagesTempDir\" -Force
    if (Test-Path -LiteralPath "$webFlasherDir\flash.html") { Copy-Item "$webFlasherDir\flash.html" "$ghPagesTempDir\" -Force }
    if (Test-Path -LiteralPath "$webFlasherDir\config.html") { Copy-Item "$webFlasherDir\config.html" "$ghPagesTempDir\" -Force }
    if (Test-Path -LiteralPath "$webFlasherDir\i18n.js") { Copy-Item "$webFlasherDir\i18n.js" "$ghPagesTempDir\" -Force }
    Copy-Item "$webFlasherDir\esptool-bundle.js" "$ghPagesTempDir\" -Force
    if (Test-Path -LiteralPath "$webFlasherDir\robots.txt") { Copy-Item "$webFlasherDir\robots.txt" "$ghPagesTempDir\" -Force }
    if (Test-Path -LiteralPath "$webFlasherDir\sitemap.xml") { Copy-Item "$webFlasherDir\sitemap.xml" "$ghPagesTempDir\" -Force }

    $firmwareDestDir = Join-Path $ghPagesTempDir "firmware"
    New-Item -ItemType Directory -Path $firmwareDestDir -Force | Out-Null

    $versionJsonStr = ([ordered]@{
        version = $firmwareVer
        commit = $firmwareVer
        commit_date = $gitDate
        commit_message = $gitMsg
        flash_url = "https://cuicui-v5.github.io/RemoteMapper-ESP32/flash.html"
    }) | ConvertTo-Json -Depth 4
    Set-Content -Path (Join-Path $ghPagesTempDir "version.json") -Value $versionJsonStr -Encoding UTF8
    Set-Content -Path (Join-Path $firmwareDestDir "version.json") -Value $versionJsonStr -Encoding UTF8

    $models = @("N16R8", "N8R8", "N8R2", "N4R2")
    foreach ($m in $models) {
        $fFull = Join-Path $flasherDir "bin\RemoteMapper_ESP32S3_${m}_full.bin"
        $fApp = Join-Path $flasherDir "bin\RemoteMapper_ESP32S3_${m}_app.bin"
        if (Test-Path -LiteralPath $fFull) { Copy-Item $fFull "$firmwareDestDir\" -Force }
        if (Test-Path -LiteralPath $fApp) { Copy-Item $fApp "$firmwareDestDir\" -Force }
    }

    New-Item -ItemType File -Path (Join-Path $ghPagesTempDir ".nojekyll") -Force | Out-Null
    $remoteOrigin = (& git -C $rootDir remote get-url origin).Trim()

    Push-Location $ghPagesTempDir
    & git init -q
    & git config user.name "github-actions[bot]"
    & git config user.email "github-actions[bot]@users.noreply.github.com"
    & git checkout -b gh-pages -q
    & git add .
    & git commit -m "Deploy Web Serial Flasher with firmware ($gitHash)" -q
    & git remote add origin $remoteOrigin
    & git push origin gh-pages --force
    Pop-Location
    Write-Host "[SUCCESS] gh-pages deployed successfully! ($gitHash)" -ForegroundColor Green
} finally {
    if (Test-Path -LiteralPath $ghPagesTempDir) {
        Remove-Item -Recurse -Force -LiteralPath $ghPagesTempDir -ErrorAction SilentlyContinue
    }
}
