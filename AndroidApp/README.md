# CMS打印机工坊 Android App

面向 CMS32W41x BLE 透传 + CMS32F103 + 384 点热敏机芯。支持 Android 8.0（API 26）及以上，目标 API 35，已适配 vivo X100 Pro / Android 15。

> **当前主线版本：`2.2.0`（`versionCode = 220`）**
> - **技术栈升级**：界面与状态层全面重构为 **Kotlin + Jetpack Compose（Material 3）+ MVVM（`ViewModel` + `StateFlow`）**；底层 BLE 通信、v1 停等帧协议、GBK 折行与 1 bpp 点阵算法继续复用经验证的 Java 核心模块（**未修改任何 MCU 或 BLE 固件代码**）。
> - **与旧版并存**：采用独立包名 `com.aistudio.cmsprinter.neo2026` 与独立签名密钥 `app/standalone-release.jks`，可与旧版 `1.0.x`（`cn.cms.printer`）同机共存。
> - **最新安装包**：[`AndroidApp/apk/CMSPrinterWorkshop-2.2.0-standalone.apk`](apk/CMSPrinterWorkshop-2.2.0-standalone.apk)（后续 `2.3.0+` 保持同包名与同签名即可直接覆盖升级）。

## 2.x 新版核心特性（2.0.0 → 2.2.0）

- **现代化三页工作台（Compose Material 3）**：底部三栏切换「设备连接 / 小票编辑 / 图片打印」，顶部状态胶囊常驻展示连接状态并提供一键快捷走纸/退纸抽屉；面向日常使用精简了界面上的底层技术术语，详细诊断信息收敛在「连接日志」中按需查看和复制。
- **BLE 连接自愈与缓存刷新**：在 `BlePrinter.java` 中新增 `BluetoothGatt.refresh()` GATT 缓存清理、250 ms 建链稳定等待、450 ms 服务发现重试及已发现 UUID 诊断日志，有效缓解手机系统缓存陈旧引发的“未找到 FEF0/FEF1/FEF2 通道”问题。
- **设备管理与 MAC 优先级排序（2.2.0）**：
  - 搜索结果展示设备名称、等宽 **MAC 地址** 与实时 **`dBm` 信号强度**。
  - **搜索历史**：自动记录最近搜索关键词并以历史标签条展示，支持点击回填与一键清空。
  - **MAC 收藏与离线直连**：按 MAC 地址（而非易变设备名）收藏打印机；搜索栏右侧提供纯星标图标切换“仅看收藏”，未扫描到的收藏设备支持直接按 MAC 地址发起定向连接。
  - **智能置顶排序**：扫描结果严格按 MAC 地址优先级排序——**已收藏置顶 → 曾经连接过的设备次之（带“曾连接”标识）→ 其余设备按发现顺序排列**。
- **小票编辑与软键盘体验优化**：支持自由整票编辑、单行对齐/加粗/字号切换、实时热敏预览画布、GBK 不支持字符预警与本地模板管理（内置「工坊收银小票」与「CMS32F103 方案展示小票」）；配合 `adjustResize` + `imePadding` 修复编辑长文本时软键盘遮挡当前输入区的问题。
- **同点阵实时图片预览**：零权限调用系统照片选择器，预览画布与实际下发的 384 点宽 1 bpp 点阵完全一致，支持深浅度调节与 Floyd-Steinberg 抖动 / 阈值二值化切换。

## 代码导读与目录索引（给开发者与 AI Agent）

本工程通过仓库根目录的 Gradle 配置将 `AndroidApp/` 映射为 Android 应用模块（源码都在 `AndroidApp/` 内，Gradle 构建配置在仓库根目录与 `app/`、`gradle/` 下）。

### 1. 分层架构概览

```text
Compose UI 层 (AndroidApp/kotlin/.../ui/)
   │  展示状态、采集用户操作、系统权限与选图回调
   ▼
状态与持久化层 (WorkshopViewModel + SharedPreferences "workshop")
   │  管理扫描列表/筛选/收藏排序、小票文档模型、图片点阵生成、任务进度与日志
   ▼
BLE 通信与协议编解码层 (AndroidApp/src/cn/cms/printer/*.java)
   │  BlePrinter (GATT/缓存刷新/MTU/分片) · PrintProtocol (v1 帧/CRC/ACK)
   │  Receipt (GBK 折行/ESC-POS) · ImageRaster (缩放/灰度/抖动/1bpp 点阵)
   ▼
BLE 透传与主控链路 (未改动)
   CMS32W41x (FEF0/FEF1/FEF2, 动态 MTU) ──921600 8N1──▶ CMS32F103 (thermal_printer.c)
```

### 2. 核心源码与文档索引

| 目录 / 文件 | 职责说明 | 阅读优先级 |
| :--- | :--- | :--- |
| `AndroidApp/APP_PROTOCOL.md` | **线协议权威规范**：v1 请求/应答帧格式、CRC-16、停等重传、状态码与 8 点行分块规则 | 必读 |
| `AndroidApp/ANDROID_APP_DEVELOPMENT.md` | 原始产品需求与 BLE 连接状态机、模板 JSON 及测试验收基线 | 必读 |
| `AndroidApp/kotlin/cn/cms/printer/MainActivity.kt` | 应用入口 Activity：Edge-to-Edge、Compose 导航框架、Android 8–15 蓝牙权限与系统照片选择器桥接 | 核心 |
| `AndroidApp/kotlin/cn/cms/printer/viewmodel/WorkshopViewModel.kt` | **核心状态机**：管理 BLE 生命周期回调、MAC 收藏/曾连接/搜索历史持久化与排序、小票/图片/走纸打印任务调度 | 核心 |
| `AndroidApp/kotlin/cn/cms/printer/model/ReceiptDocument.kt` | 面向 Compose 编辑器的小票文档数据模型、内置模板定义以及与 `Receipt.java` 的互转逻辑 | 核心 |
| `AndroidApp/kotlin/cn/cms/printer/ui/screens/ConnectScreen.kt` | 设备连接页：8 秒扫描、搜索框 + 历史标签 + 纯图标收藏筛选、MAC/RSSI 卡片、离线收藏直连、连接日志弹窗 | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/screens/ReceiptScreen.kt` | 小票编辑页：编辑区软键盘避让、段落样式工具栏、GBK 非法字符提示与模板操作入口 | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/screens/ImageScreen.kt` | 图片打印页：零权限选图、1 bpp 同点阵预览、深色滑块、抖动开关与打印进度 | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/components/TopBarAndSheets.kt` | 全局顶部状态胶囊、快捷走纸/退纸面板、进度/错误提示横幅 | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/components/ReceiptPreviewCanvas.kt` | 384 点宽热敏纸模拟预览画布（对齐/加粗/倍率视觉还原） | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/components/ReceiptDialogs.kt` | 模板保存/加载、快速插入等弹窗组件 | UI |
| `AndroidApp/kotlin/cn/cms/printer/ui/theme/Theme.kt` | Material 3 色彩、排版与圆角主题定义 | UI |
| `AndroidApp/src/cn/cms/printer/BlePrinter.java` | **BLE GATT 引擎**：8 秒扫描、按 MAC 定向直连（`connectByAddress`）、GATT 缓存刷新重试、MTU 动态协商、串行写片与诊断日志 | 核心 |
| `AndroidApp/src/cn/cms/printer/PrintProtocol.java` | **v1 帧协议核心**（保持与主机测试完全一致）：`1E 42`/`1E 62` 编解码、CRC-16/CCITT-FALSE、会话与停等 ACK 解析 | 慎改 |
| `AndroidApp/src/cn/cms/printer/Receipt.java` | **文本与模板编码核心**（保持与主机测试完全一致）：GBK 校验、384 点宽折行、ESC/POS 样式帧生成、模板 JSON 序列化 | 慎改 |
| `AndroidApp/src/cn/cms/printer/ImageRaster.java` | **图片点阵算法核心**（保持与主机测试完全一致）：方向/白底合成、缩放至 384 点、深色曲线、Floyd-Steinberg 抖动、1 bpp 打包 | 慎改 |
| `AndroidApp/AndroidManifest.xml` & `res/values/` | BLE 权限声明（含 `neverForLocation`）、`adjustResize` 配置、字符串与无障碍语义资源 | 基础 |
| `app/build.gradle.kts` & `gradle/libs.versions.toml` | Gradle 模块定义、源码路径映射（指向 `../AndroidApp`）、依赖版本、独立包名与签名任务 `exportStandaloneApk` | 构建 |
| `app/standalone-release.jks` | 2.2.0+ 独立共存版发布签名密钥（后续覆盖升级必须保留） | 构建 |

### 3. 本地持久化数据索引（`SharedPreferences` 文件：`workshop`）

| Key | 类型 | 用途说明 |
| :--- | :--- | :--- |
| `draft` | JSON String | 小票编辑区自动保存的当前草稿（与 1.0.x 格式兼容） |
| `templates` | JSON String | 用户自定义的本地小票模板集合 |
| `darkness` / `dither` | Int / Boolean | 图片打印深浅度（默认 50）与抖动开关 |
| `recent_device_searches` | JSON Array | 连接页最近搜索关键词历史记录 |
| `favorite_devices` | JSON Array | 按归一化大写 MAC 地址索引的收藏设备列表（含最近已知设备名） |
| `connected_history_devices` | JSON Array | 曾经成功就绪（`ready = true`）连接过的设备 MAC 地址历史，用于列表次级置顶 |

### 4. 二次开发与联调边界提醒

- **协议核心兼容**：`PrintProtocol.java`、`Receipt.java`、`ImageRaster.java` 同时被仓库的主机回归脚本 `Tests/run-uart-app-tests.ps1` 直接编译并与 MCU C 代码互操作测试，修改协议字段或点阵位序前必须同步核对 `APP_PROTOCOL.md` 与 MCU `App/uart_app_protocol.inc`。
- **固件兼容性**：2.x 新版 App 完全兼容现有主控固件（`CMS32F103` `1.0.1`）与蓝牙透传固件（`CMS32W41x` `1.0.2`），无需改动硬件或固件即可直接联调。

## 安装与首次打印

1. 主控 CMS32F103 继续使用现有固件（如 `dist/USB_Printer-AppProtocol-1.0.1.hex`）；已经烧录并正常使用的主控无需更新。
2. CMS32W41x 继续使用动态 MTU 透传固件（如 `dist/CMS32W41x-BLE-MTU-1.0.2.hex`）。
3. 将最新 APK `AndroidApp/apk/CMSPrinterWorkshop-2.2.0-standalone.apk` 发送到手机安装（独立包名 `com.aistudio.cmsprinter.neo2026`，可与旧版 `cn.cms.printer` 共存）。如果系统要求，给当前文件管理器开放安装未知应用权限。
4. 打开“CMS打印机工坊”，允许“附近设备”权限，点击搜索设备（每轮 8 秒自动停止，也可手动停止）；可按名称筛选、收藏常用设备，点击打印机即可连接。App 固定识别 CMS32W41x 官方 `serial` 示例的 `FEF0 / FEF1 / FEF2` 通道。
5. BLE 透传通常可直接连接，不强制系统配对；收到认证或加密错误时，App 提供“配对”入口。完成系统弹窗后再点“连接”。
6. 确认有纸，在「小票编辑」中先打印内置模板；再到「图片打印」选择一张小图测试。打印时保持 App 在前台，App 会保持屏幕常亮。

模块与 MCU 的串口是 **921600、8N1、3.3 V**：模块 TX → MCU PA10，模块 RX ← MCU PA9，并且共地。921600 是模块到 MCU 的 UART 参数，App 不会通过 BLE 修改模块的串口设置。

## 使用方式

### 直接连接与动态分片（1.0.4）

- 搜到设备即可直连，同一设备连续点击会保留进行中的连接。设备列表只显示本轮收到可连接广播的设备。临时建链失败后，最多扫描 8 秒，重新收到同一地址的可连接广播才重试一次。首次建链等待 15 秒，重试最多等待 35 秒。发现 FEF0 服务后先订阅 FEF1，订阅成功即可接受打印任务，再按需请求 MTU 247。
- 实际写入分片长度为 `min(协商MTU - 3, 248)`。例如MTU 247时每片244字节，一个420字节的8点行图块传输帧从21次写入减少到2次；MTU 23时仍用20字节。Android 15的实际请求值可能由系统调整，始终采用回调报告的MTU，不假设请求值就是结果。
- 首次发送至多等待 MTU 回调窗口 1.5 秒，超时沿用当前分片，迟到的有效协商结果用于后续写入。连接页的“查看连接日志”可复制各阶段耗时、系统返回码和错误原因。
- 连接成功后的状态文字显示“MTU … · 每片 … 字节”，便于实机确认实际协商结果。
- 蓝牙固件将通知MTU及载荷计算改为16位，通知和FEF2写入均受248字节属性缓冲区约束；SDK的GATT属性注册已使用数组大小作为可变长度属性的最大值。保留现有协议栈和连接参数，不改Keil配置。
- 仍使用带响应的GATT写入，逐片等待写入回调；整帧发送完毕后等待原有MCU ACK，再发下一块。8点行图块、416字节正文上限、CRC、重试去重和末尾走纸协议均不变。
- 1.0.4 仅更新 Android App，连接体验待实机确认。

### 设备搜索与打印机控制（1.0.1）

- 搜索广播按地址去重，每400ms批量更新；设备列表只创建并复用可见行，避免每次广播重建整张列表。
- 扫描在独立计时线程中于8秒结束；离开连接页或App退到后台也停止扫描。输入部分设备名称实时筛选，英文字母不区分大小写。
- “连接设备”页增加“打印机控制”，步进量可选8/24/48/96/192点行，分别执行走纸、退纸。控制使用同一套会话、分块和MCU确认，不追加普通打印的末尾24点行。
- 退纸需要安装本次配套固件。反向动作不加热，仍保留有纸检查和每相位的停止/超时保护；退纸途中缺纸时就地停止，不进入前向100行纸尾排出。
- 原内置“工坊收银小票”保持原样，另增“CMS32F103 方案展示小票”。从“票据编辑 → 我的模板”选择，用户保存的模板和编辑草稿不覆盖。
- 本次按用户要求直接编译打包交付，没有执行测试、验证或审查。下方旧版测试记录仅对应1.0.0。

### 票据编辑

- 内置收银模板，可修改店名、订单信息、商品、金额等文字。
- 用段落下拉框选中要修改的段落，直接编辑文字；可在段落中输入多行。
- 每段可选择加粗、居左/居中/居右、标准/双宽/双高/双宽高。也可新增、删除、上移段落。
- “保存模板”按名称保存到手机本地；“我的模板”可重新加载。编辑草稿会自动保存，加载另一模板前请先保存需要保留的内容。
- 文本按 GBK 编码发送，MCU 查外部 Flash 字库；emoji、Tab 等不支持的字符会明确拒绝。普通字号每行最多 32 个 ASCII 或 16 个中文，双宽时减半，混排按点宽折行。
- 样式以段落为单位，不支持同一段中局部选字设不同样式；票据中不插图片或条码。预览按机芯点宽排版，字形受手机字体与外部 Flash 字库的差异影响。

### 图片打印

- 使用系统文件/相册选择器选图，不申请相册全盘访问权限。
- 等比缩放到 384 点宽；极长图会继续等比缩小，限制在 4096 点行以内，两侧补白，不裁切内容。解码会处理手机照片方向和透明像素白底合成。
- “深色程度”默认 50，保留原始灰度；向右加深中间色，向左变浅。纯黑和纯白保持端点。
- 照片建议开启 Floyd-Steinberg 抖动；文字截图、图标和线稿可关闭，使用阈值二值化。
- 预览来自最终发送的 1 bpp 点阵：每行 48 字节，MSB 在左，1 为黑点。调整过程中不允许打印过时预览。

### 分块、确认和异常

- 小票每个物理文本行一帧；图片每 8 点行一帧，末块可少于 8 行。
- 一帧按实际协商MTU和模块248字节上限拆分，每次等待GATT写入回调；完整帧发送后等待MCU确认，才开始下一帧。
- ACK 不是模块回显：它带会话号、序号、CRC 和 MCU 执行状态。正常 DATA 确认表示这一帧的机芯调用已成功返回。
- 确认丢失以相同序号重发，MCU 回放上一次确认，不重复出纸。超时共发送最多 3 次；不自动从头重印整张票。
- 缺纸、过温、测温、字库和机芯错误会停止当前任务并显示原因。通信失败时本块可能已打印，请查看纸面后决定是否重印。
- “取消打印”在当前小块完成并确认后发 ABORT；已经打印的内容无法撤回。异常断线后 MCU 最多 30 秒释放任务。

完整线协议见 [APP_PROTOCOL.md](APP_PROTOCOL.md)。

## 蓝牙通道依据

读取用户提供的 `CMS32W41x_DevKit_V2.0.9-20260813.rar` 中：

`Software/samples/ble/serial/src/ble_serial_service.c`

| 用途 | UUID |
| --- | --- |
| 服务 | `0000fef0-0000-1000-8000-00805f9b34fb` |
| MCU → 手机通知 | `0000fef1-0000-1000-8000-00805f9b34fb` |
| 手机 → MCU写入 | `0000fef2-0000-1000-8000-00805f9b34fb` |
| 未使用的 AT 通道 | `FEF3` |

本地实际CMS32W41x工程已去掉SDK原始示例的追加换行、BLE原文回显及UART本地回显，并关闭透传串口日志；该透传修复已由用户完成小票/图片实测。1.0.2在此基础上增加MTU长度适配，仍只转发原始二进制字节。

## 从源码构建

### 方式一：2.x Kotlin / Jetpack Compose 主线（Gradle，当前推荐）

- **工具链版本**：AGP `9.1.1` · Kotlin `2.2.10` · Gradle `9.3.1` · Compose BOM `2024.09.00` · `compileSdk 36` · `targetSdk 35` · `minSdk 26` · JDK 17+。
- **参与构建的文件**：根目录 `settings.gradle.kts`、`build.gradle.kts`、`gradle.properties`、`gradle/libs.versions.toml`、`app/build.gradle.kts`、`app/standalone-release.jks` 以及整个 `AndroidApp/` 目录（不包含本地缓存目录 `.gradle/`）。
- **在仓库根目录构建并导出独立签名 APK**：

```bash
gradle :app:exportStandaloneApk
```

输出路径为 `AndroidApp/apk/CMSPrinterWorkshop-2.2.0-standalone.apk`（非 debuggable，使用 `app/standalone-release.jks` 的 APK v2/v3 签名）。也可以直接用 Android Studio 打开仓库根目录同步并运行。

> **升级签名提示**：请保留 `app/standalone-release.jks`（alias `cms_standalone_v2`）与 `applicationId = "com.aistudio.cmsprinter.neo2026"`，后续提升 `versionCode` / `versionName` 打包即可直接覆盖升级 `2.2.0`。

### 方式二：旧版 1.0.x 纯 Java 脚本构建（历史归档）

> 以下 PowerShell 脚本（`AndroidApp/setup-sdk.ps1`、`AndroidApp/build.ps1`）仅适用于未引入 Kotlin/Compose 依赖的旧版 `1.0.x` 原生 Java 工程，不再用于构建当前 `2.x` Compose 版本。

原历史环境：Windows、PowerShell 7、JDK 17，在仓库根目录执行：

```powershell
pwsh -NoLogo -NoProfile -File AndroidApp/setup-sdk.ps1
pwsh -NoLogo -NoProfile -File AndroidApp/build.ps1
```

## 当前验证状态

- **2.2.0 独立版 APK**：`gradle :app:exportStandaloneApk`（含 `lintVitalRelease`、`validateSigningRelease`）构建通过；`aapt2 dump badging` 与 `apksigner verify` 校验通过（`com.aistudio.cmsprinter.neo2026`，`versionCode=220`，`minSdk=26`，`targetSdk=35`）。
- Java 测试覆盖 GBK、折行、确认包拆分/噪声/CRC、图块大小与长度。
- 图片算法测试覆盖黑白位序、透明底、预览与发送点阵一致、深色调节方向、纯黑纯白端点。
- Java 生产编码器生成的完整收银模板和 384×216 图片任务，已直接送入 C 生产解析器的主机测试，分别成功完成全部 17 / 31 帧。
- MCU Keil `USB_Printer` Target 构建通过；保留原有工具链 `--target` 警告。设备、Pack、Flash、调试配置未变。
- 2026-11-13：修复实际CMS32W41x工程中的追加换行、UART本地回显、BLE原文回显与串口日志输出后，用户已确认小票和图片通过真实BLE打印正常。蓝牙Target `CMS32W41x_ble_serial` 编译0错误0警告；这条实机记录不扩大为所有异常、仲裁和边界用例均已验证。

回归命令：

```powershell
pwsh -NoLogo -NoProfile -File Tests/run-uart-app-tests.ps1
```

真机建议顺序：内置模板 → 中文混排/加粗对齐/倍率 → 小图片与深色调节 → 大图片 → 缺纸恢复 → 主动断开重连 → USB/按键互斥。

Android 接口依据：[蓝牙权限](https://developer.android.com/develop/connectivity/bluetooth/bt-permissions)、[BluetoothGatt](https://developer.android.com/reference/android/bluetooth/BluetoothGatt)。
