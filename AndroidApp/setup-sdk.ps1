$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
$cache = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../.tools/android'))
New-Item -ItemType Directory -Force $cache | Out-Null
$repository = Join-Path $cache 'repository2.xml'
Invoke-WebRequest 'https://dl.google.com/android/repository/repository2-1.xml' -OutFile $repository
[xml]$index = Get-Content -LiteralPath $repository -Encoding utf8 -Raw
$packages = @(
    @{ Path = 'platforms;android-35'; Archive = 'platform-35_r02.zip' },
    @{ Path = 'build-tools;35.0.0'; Archive = 'build-tools_r35_windows.zip' },
    @{ Path = 'platform-tools'; Archive = '' }
)
foreach ($package in $packages) {
    $candidates = $index.SelectNodes("//*[local-name()='remotePackage' and @path='$($package.Path)']/*[local-name()='archives']/*[local-name()='archive']")
    $archive = $candidates | Where-Object {
        (!$_.'host-os' -or $_.'host-os' -eq 'windows') -and (!$package.Archive -or $_.complete.url -eq $package.Archive)
    } | Select-Object -First 1
    if (!$archive) { throw "官方SDK索引未找到 $($package.Path)" }
    $url = $archive.complete.url
    $zip = Join-Path $cache $url
    $checksum = [string]$archive.complete.checksum
    if (!(Test-Path -LiteralPath $zip) -or (Get-FileHash -LiteralPath $zip -Algorithm SHA1).Hash -ne $checksum) {
        Invoke-WebRequest ("https://dl.google.com/android/repository/" + $url) -OutFile $zip
    }
    if ((Get-FileHash -LiteralPath $zip -Algorithm SHA1).Hash -ne $checksum) { throw "SDK校验失败：$url" }
    Expand-Archive -LiteralPath $zip -DestinationPath (Join-Path $cache 'sdk') -Force
}
Write-Host '官方SDK已准备好。构建：pwsh -NoLogo -NoProfile -File AndroidApp/build.ps1'
