param(
    [string]$SdkRoot = (Join-Path $PSScriptRoot '../.tools/android/sdk'),
    [switch]$Install,
    [switch]$SkipValidation
)
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'
Set-Location $PSScriptRoot

# 不依赖Gradle或Android Studio；使用官方SDK工具构建无第三方运行时依赖的Java App。
$platform = Join-Path $SdkRoot 'android-35/android.jar'
$tools = Join-Path $SdkRoot 'android-15'
if (!(Test-Path -LiteralPath $platform) -or !(Test-Path -LiteralPath "$tools/aapt2.exe")) {
    throw '请先运行 pwsh -NoLogo -NoProfile -File AndroidApp/setup-sdk.ps1 下载官方Android SDK。'
}
function Run-Checked([string]$Program, [string[]]$Arguments) {
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program 执行失败，退出码 $LASTEXITCODE" }
}
$java = (Get-Command java).Source
$javac = (Get-Command javac).Source
$jar = (Get-Command jar).Source
$keytool = (Get-Command keytool).Source
$build = Join-Path $PSScriptRoot 'build'
New-Item -ItemType Directory -Force "$build/classes", "$build/dex", '../dist' | Out-Null
# 只清除本脚本输出目录中的旧编译文件，避免删除源码或签名密钥。
$expected = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot 'build'))
if ([IO.Path]::GetFullPath($build) -ne $expected) { throw '构建目录校验失败' }
Get-ChildItem -LiteralPath "$build/classes" -Force | Remove-Item -Recurse -Force
Get-ChildItem -LiteralPath "$build/dex" -Force | Remove-Item -Recurse -Force
Run-Checked "$tools/aapt2.exe" @('compile', '--dir', 'res', '-o', "$build/resources.zip")
Run-Checked "$tools/aapt2.exe" @('link', '-o', "$build/base.apk", '-I', $platform, '--manifest', 'AndroidManifest.xml',
    '--version-code', '104', '--version-name', '1.0.4', '--min-sdk-version', '26', '--target-sdk-version', '35', "$build/resources.zip")
$sources = @(Get-ChildItem src -Filter '*.java' -Recurse | ForEach-Object FullName)
Run-Checked $javac (@('--release', '8', '-encoding', 'UTF-8', '-classpath', $platform, '-d', "$build/classes") + $sources)
Run-Checked $jar @('cf', "$build/classes.jar", '-C', "$build/classes", '.')
Run-Checked $java @('-cp', "$tools/lib/d8.jar", 'com.android.tools.r8.D8', '--release', '--min-api', '26', '--lib', $platform,
    '--output', "$build/dex", "$build/classes.jar")
Copy-Item -LiteralPath "$build/base.apk" -Destination "$build/unsigned.apk" -Force
Run-Checked $jar @('uf', "$build/unsigned.apk", '-C', "$build/dex", 'classes.dex')
Run-Checked "$tools/zipalign.exe" @('-f', '-p', '4', "$build/unsigned.apk", "$build/aligned.apk")
$key = Join-Path $PSScriptRoot 'printer-local.keystore'
if (!(Test-Path -LiteralPath $key)) {
    Run-Checked $keytool @('-genkeypair', '-keystore', $key, '-storepass', 'cms-printer-local', '-keypass', 'cms-printer-local',
        '-alias', 'printer', '-keyalg', 'RSA', '-keysize', '3072', '-validity', '10000', '-dname', 'CN=CMS Printer Local, O=Local Development, C=CN')
}
$apk = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '../dist/CMSPrinterWorkshop-1.0.4.apk'))
Run-Checked $java @('-jar', "$tools/lib/apksigner.jar", 'sign', '--ks', $key, '--ks-key-alias', 'printer',
    '--ks-pass', 'pass:cms-printer-local', '--key-pass', 'pass:cms-printer-local', '--out', $apk, "$build/aligned.apk")
if (!$SkipValidation) {
    Run-Checked $java @('-jar', "$tools/lib/apksigner.jar", 'verify', '--verbose', '--print-certs', $apk)
    Run-Checked "$tools/aapt.exe" @('dump', 'badging', $apk)
    Get-FileHash -LiteralPath $apk -Algorithm SHA256 | Format-List
}
if ($Install) { Run-Checked "$SdkRoot/platform-tools/adb.exe" @('install', '-r', $apk) }
Write-Host "APK已生成：$apk"
