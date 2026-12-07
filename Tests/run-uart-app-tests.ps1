param([string]$Gcc = 'D:/software/msys64/ucrt64/bin/gcc.exe')
$ErrorActionPreference = 'Stop'
$root = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
Set-Location $root
$out = Join-Path $root '.tools/test'
New-Item -ItemType Directory -Force "$out/java" | Out-Null
$android = Join-Path $root '.tools/android/sdk/android-35/android.jar'
& javac --release 8 -encoding UTF-8 -classpath $android -d "$out/java" AndroidApp/src/cn/cms/printer/Receipt.java AndroidApp/src/cn/cms/printer/PrintProtocol.java Tests/android/ProtocolTest.java
if ($LASTEXITCODE -ne 0) { throw 'Java测试编译失败' }
& java -ea -cp "$out/java;$android" cn.cms.printer.ProtocolTest $out
if ($LASTEXITCODE -ne 0) { throw 'Java协议测试失败' }
& javac --release 8 -encoding UTF-8 -d "$out/java" Tests/android/android/graphics/Color.java Tests/android/android/graphics/Bitmap.java AndroidApp/src/cn/cms/printer/ImageRaster.java Tests/android/ImageRasterTest.java
if ($LASTEXITCODE -ne 0) { throw '图片算法测试编译失败' }
& java -ea -cp "$out/java" cn.cms.printer.ImageRasterTest
if ($LASTEXITCODE -ne 0) { throw '图片算法测试失败' }
& $Gcc -std=c11 -Wall -Wextra -Werror -ITests/uart_app_stubs -IApp Tests/uart_app_protocol_test.c -o "$out/uart-app-test.exe"
if ($LASTEXITCODE -ne 0) { throw 'MCU主机测试编译失败' }
& "$out/uart-app-test.exe" "$out/app-image.wire" "$out/app-text.wire"
if ($LASTEXITCODE -ne 0) { throw 'MCU主机测试失败' }
