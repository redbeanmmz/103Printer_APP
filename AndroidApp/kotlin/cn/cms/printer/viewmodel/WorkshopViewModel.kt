package cn.cms.printer.viewmodel

import android.app.Application
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothDevice
import android.content.Context
import android.graphics.Bitmap
import android.graphics.BitmapFactory
import android.graphics.Canvas
import android.graphics.Color
import android.graphics.ImageDecoder
import android.net.Uri
import android.os.Build
import androidx.compose.ui.text.input.TextFieldValue
import androidx.lifecycle.AndroidViewModel
import androidx.lifecycle.viewModelScope
import cn.cms.printer.BlePrinter
import cn.cms.printer.ImageRaster
import cn.cms.printer.PrintProtocol
import cn.cms.printer.Receipt
import cn.cms.printer.model.LineStyle
import cn.cms.printer.model.ReceiptDocument
import kotlinx.coroutines.Dispatchers
import kotlinx.coroutines.Job
import kotlinx.coroutines.delay
import kotlinx.coroutines.flow.MutableStateFlow
import kotlinx.coroutines.flow.StateFlow
import kotlinx.coroutines.flow.asStateFlow
import kotlinx.coroutines.flow.update
import kotlinx.coroutines.isActive
import kotlinx.coroutines.launch
import kotlinx.coroutines.withContext
import org.json.JSONArray
import org.json.JSONObject
import java.io.IOException
import java.nio.charset.CharacterCodingException
import java.util.Locale

fun normalizeMacAddress(address: String): String = address.trim().uppercase(Locale.ROOT)

data class FavoriteDevice(
    val address: String,
    val lastKnownName: String,
    val addedAt: Long
)

enum class AppTab { CONNECT, RECEIPT, IMAGE }

enum class ReceiptMode { EDIT, PREVIEW }

enum class JobOutcomeType { SUCCESS, CANCELLED, MCU_ERROR, LINK_UNCERTAIN }

data class JobResultDialog(
    val title: String,
    val message: String,
    val type: JobOutcomeType
)

data class WorkshopUiState(
    val currentTab: AppTab = AppTab.CONNECT,
    // 蓝牙连接与扫描状态
    val isReady: Boolean = false,
    val isLinked: Boolean = false,
    val isScanning: Boolean = false,
    val scanElapsedMs: Long = 0L,
    val statusMessage: String = "搜索并连接你的打印机",
    val deviceName: String = "未连接打印机",
    val connectedAddress: String = "",
    val mtuValue: Int = 23,
    val chunkBytes: Int = 20,
    val deviceQuery: String = "",
    val recentSearches: List<String> = emptyList(),
    val favoriteDevices: Map<String, FavoriteDevice> = emptyMap(),
    val connectedHistory: Map<String, Long> = emptyMap(),
    val showFavoritesOnly: Boolean = false,
    val allDevices: List<BlePrinter.ScanDevice> = emptyList(),
    val connectionLog: String = "",
    // 打印机步进控制
    val paperRows: Int = 24,
    // 全局任务进度
    val activeTaskName: String? = null,
    val progressDone: Int = 0,
    val progressTotal: Int = 0,
    val isCancelling: Boolean = false,
    // 票据整页编辑状态
    val receiptDoc: ReceiptDocument = ReceiptDocument.fromReceipt(Receipt.sample()),
    val receiptMode: ReceiptMode = ReceiptMode.EDIT,
    val gbkIssues: List<String> = emptyList(),
    val savedTemplateNames: List<String> = emptyList(),
    // 图片点阵工作台状态
    val darkness: Int = 50,
    val dither: Boolean = true,
    val raster: ImageRaster? = null,
    val preparingImage: Boolean = false,
    val hasSourceImage: Boolean = false,
    // 弹窗与抽屉状态
    val showQuickFeedSheet: Boolean = false,
    val showConnectionDetailSheet: Boolean = false,
    val showConnectionLogDialog: Boolean = false,
    val showTemplatesSheet: Boolean = false,
    val showSaveTemplateDialog: Boolean = false,
    val authPromptDevice: BluetoothDevice? = null,
    val jobResult: JobResultDialog? = null,
    val toastMessage: String? = null
) {
    val isBusy: Boolean get() = activeTaskName != null

    fun isFavoriteAddress(address: String): Boolean =
        normalizeMacAddress(address) in favoriteDevices

    fun isPreviouslyConnected(address: String): Boolean =
        normalizeMacAddress(address) in connectedHistory

    /** 按地址识别收藏与曾连接记录：优先收藏设备，其次曾经连接过的设备，其余保持发现顺序。 */
    val filteredDevices: List<BlePrinter.ScanDevice>
        get() {
            val q = deviceQuery.trim().lowercase(Locale.ROOT)
            val matched = allDevices.withIndex().filter { (_, d) ->
                val matchesFavorite = !showFavoritesOnly || isFavoriteAddress(d.address)
                val matchesQuery = q.isEmpty() ||
                    d.name.lowercase(Locale.ROOT).contains(q) ||
                    d.address.lowercase(Locale.ROOT).contains(q)
                matchesFavorite && matchesQuery
            }
            return matched.sortedWith(
                compareBy<IndexedValue<BlePrinter.ScanDevice>> { (_, d) ->
                    val norm = normalizeMacAddress(d.address)
                    when {
                        norm in favoriteDevices -> 0
                        norm in connectedHistory -> 1
                        else -> 2
                    }
                }.thenByDescending { (_, d) ->
                    connectedHistory[normalizeMacAddress(d.address)] ?: 0L
                }.thenByDescending { (_, d) ->
                    favoriteDevices[normalizeMacAddress(d.address)]?.addedAt ?: 0L
                }.thenBy { it.index }
            ).map { it.value }
        }

    /** 仅看收藏模式下，展示当前未扫描到但已按地址收藏的设备，便于直接管理或按地址连接。 */
    val offlineFavoriteDevices: List<FavoriteDevice>
        get() {
            if (!showFavoritesOnly) return emptyList()
            val scannedAddresses = allDevices.mapTo(HashSet()) { normalizeMacAddress(it.address) }
            val q = deviceQuery.trim().lowercase(Locale.ROOT)
            return favoriteDevices.values
                .filter { fav ->
                    val norm = normalizeMacAddress(fav.address)
                    norm !in scannedAddresses && (
                        q.isEmpty() ||
                            fav.lastKnownName.lowercase(Locale.ROOT).contains(q) ||
                            norm.lowercase(Locale.ROOT).contains(q)
                        )
                }
                .sortedWith(
                    compareByDescending<FavoriteDevice> { connectedHistory[normalizeMacAddress(it.address)] ?: 0L }
                        .thenByDescending { it.addedAt }
                )
        }

    val scanProgress: Float
        get() = (scanElapsedMs / 8000f).coerceIn(0f, 1f)
}

/**
 * 前端状态协调器，直接桥接未改动的 BlePrinter / PrintProtocol / ImageRaster / Receipt 后端，
 * 并沿用原有 SharedPreferences("workshop") 键值保留全部用户草稿与模板。
 */
class WorkshopViewModel(application: Application) : AndroidViewModel(application), BlePrinter.Listener {
    private val appContext: Context = application.applicationContext
    private val prefs = appContext.getSharedPreferences("workshop", Context.MODE_PRIVATE)
    private val bluetooth = BlePrinter(appContext, this)

    private val discoveredMap = LinkedHashMap<String, BlePrinter.ScanDevice>()
    private var sourceBitmap: Bitmap? = null
    private var imageGeneration = 0
    private var currentTaskName = "打印"

    private var scanTimerJob: Job? = null
    private var rasterJob: Job? = null
    private var draftSaveJob: Job? = null

    private val _uiState = MutableStateFlow(loadInitialState())
    val uiState: StateFlow<WorkshopUiState> = _uiState.asStateFlow()

    init {
        val savedUri = prefs.getString("imageUri", "") ?: ""
        if (savedUri.isNotEmpty()) {
            loadImage(Uri.parse(savedUri), persist = false)
        }
    }

    private fun loadInitialState(): WorkshopUiState {
        val initialReceipt = try {
            Receipt.parse(prefs.getString("draft", "") ?: "")
        } catch (_: Exception) {
            Receipt.sample()
        }
        val doc = ReceiptDocument.fromReceipt(initialReceipt)
        return WorkshopUiState(
            recentSearches = readRecentSearches(),
            favoriteDevices = readFavoriteDevices(),
            connectedHistory = readConnectedHistory(),
            receiptDoc = doc,
            gbkIssues = ReceiptDocument.inspectGbkIssues(doc.value.text),
            savedTemplateNames = readSavedTemplateNames(),
            darkness = prefs.getInt("darkness", 50).coerceIn(0, 100),
            dither = prefs.getBoolean("dither", true)
        )
    }

    fun adapter(): BluetoothAdapter? = bluetooth.adapter()

    fun selectTab(tab: AppTab) {
        if (_uiState.value.currentTab == AppTab.CONNECT && tab != AppTab.CONNECT) {
            bluetooth.stopScan()
        }
        _uiState.update { it.copy(currentTab = tab) }
    }

    // --- 蓝牙扫描与连接 ---

    fun startScan() {
        if (bluetooth.busy()) {
            showToast("请先结束当前打印或走纸任务")
            return
        }
        bluetooth.stopScan()
        discoveredMap.clear()
        _uiState.update { it.copy(allDevices = emptyList(), scanElapsedMs = 0L) }
        bluetooth.scan()
    }

    fun stopScan(manual: Boolean = true) {
        bluetooth.stopScan()
        if (manual) {
            status("搜索已停止，可按名称筛选设备或重新搜索")
        }
    }

    fun updateDeviceQuery(query: String) {
        _uiState.update { it.copy(deviceQuery = query) }
    }

    fun commitSearchQuery(rawQuery: String) {
        val trimmed = rawQuery.trim()
        if (trimmed.isEmpty()) return
        val updated = buildList {
            add(trimmed)
            for (item in _uiState.value.recentSearches) {
                if (!item.equals(trimmed, ignoreCase = true) && size < MAX_RECENT_SEARCHES) {
                    add(item)
                }
            }
        }
        persistRecentSearches(updated)
        _uiState.update { it.copy(recentSearches = updated) }
    }

    fun selectRecentSearch(term: String) {
        updateDeviceQuery(term)
        commitSearchQuery(term)
    }

    fun clearRecentSearches() {
        persistRecentSearches(emptyList())
        _uiState.update { it.copy(recentSearches = emptyList()) }
    }

    fun toggleShowFavoritesOnly() {
        _uiState.update { it.copy(showFavoritesOnly = !it.showFavoritesOnly) }
    }

    /** 按 MAC 地址收藏/取消收藏设备，不依赖设备名。 */
    fun toggleFavoriteDevice(address: String, displayName: String) {
        val norm = normalizeMacAddress(address)
        if (norm.isEmpty()) return
        val updated = LinkedHashMap(_uiState.value.favoriteDevices)
        if (norm in updated) {
            updated.remove(norm)
        } else {
            updated[norm] = FavoriteDevice(
                address = norm,
                lastKnownName = displayName.ifBlank { "未命名BLE设备" },
                addedAt = System.currentTimeMillis()
            )
        }
        persistFavoriteDevices(updated)
        _uiState.update { it.copy(favoriteDevices = updated) }
    }

    fun connectDevice(device: BlePrinter.ScanDevice) {
        if (bluetooth.busy()) {
            showToast("请先结束当前操作")
            return
        }
        commitSearchQuery(_uiState.value.deviceQuery)
        _uiState.update {
            it.copy(
                deviceName = device.name,
                connectedAddress = device.address
            )
        }
        bluetooth.connect(device)
    }

    fun connectFavoriteAddress(favorite: FavoriteDevice) {
        if (bluetooth.busy()) {
            showToast("请先结束当前操作")
            return
        }
        commitSearchQuery(_uiState.value.deviceQuery)
        _uiState.update {
            it.copy(
                deviceName = favorite.lastKnownName,
                connectedAddress = favorite.address
            )
        }
        bluetooth.connectByAddress(favorite.address, favorite.lastKnownName)
    }

    fun disconnectDevice() {
        bluetooth.stopScan()
        bluetooth.disconnect()
        _uiState.update {
            it.copy(
                isReady = false,
                isLinked = false,
                mtuValue = 23,
                chunkBytes = 20,
                statusMessage = "已断开连接",
                showConnectionDetailSheet = false,
                connectionLog = bluetooth.connectionLog()
            )
        }
    }

    fun confirmPairDevice() {
        val device = _uiState.value.authPromptDevice ?: return
        _uiState.update { it.copy(authPromptDevice = null) }
        bluetooth.pair(device)
    }

    fun dismissAuthPrompt() {
        _uiState.update { it.copy(authPromptDevice = null) }
    }

    fun refreshConnectionLog(): String {
        val log = bluetooth.connectionLog()
        _uiState.update { it.copy(connectionLog = log) }
        return log
    }

    // --- 顶部胶囊、抽屉与弹窗控制 ---

    fun setShowQuickFeedSheet(show: Boolean) {
        _uiState.update { it.copy(showQuickFeedSheet = show) }
    }

    fun setShowConnectionDetailSheet(show: Boolean) {
        _uiState.update {
            it.copy(
                showConnectionDetailSheet = show,
                connectionLog = if (show) bluetooth.connectionLog() else it.connectionLog
            )
        }
    }

    fun setShowConnectionLogDialog(show: Boolean) {
        _uiState.update {
            it.copy(
                showConnectionLogDialog = show,
                connectionLog = if (show) bluetooth.connectionLog() else it.connectionLog
            )
        }
    }

    fun setShowTemplatesSheet(show: Boolean) {
        _uiState.update {
            it.copy(
                showTemplatesSheet = show,
                savedTemplateNames = if (show) readSavedTemplateNames() else it.savedTemplateNames
            )
        }
    }

    fun setShowSaveTemplateDialog(show: Boolean) {
        _uiState.update { it.copy(showSaveTemplateDialog = show) }
    }

    fun dismissJobResult() {
        _uiState.update { it.copy(jobResult = null) }
    }

    fun consumeToast() {
        _uiState.update { it.copy(toastMessage = null) }
    }

    fun showToast(msg: String) {
        _uiState.update { it.copy(toastMessage = msg) }
    }

    // --- 走纸 / 退纸控制 ---

    fun selectPaperRows(rows: Int) {
        _uiState.update { it.copy(paperRows = rows) }
    }

    fun controlPaper(reverse: Boolean) {
        if (!canStartJob()) return
        currentTaskName = if (reverse) "退纸" else "走纸"
        _uiState.update { it.copy(isCancelling = false) }
        bluetooth.controlPaper(_uiState.value.paperRows, reverse)
    }

    fun cancelActiveJob() {
        _uiState.update { it.copy(isCancelling = true) }
        bluetooth.cancel()
    }

    // --- 整页流式票据编辑与模板管理 ---

    fun setReceiptMode(mode: ReceiptMode) {
        _uiState.update { it.copy(receiptMode = mode) }
    }

    fun onReceiptValueChange(newValue: TextFieldValue) {
        _uiState.update { state ->
            val updated = state.receiptDoc.applyTextChange(newValue)
            state.copy(
                receiptDoc = updated,
                gbkIssues = ReceiptDocument.inspectGbkIssues(updated.value.text)
            )
        }
        scheduleDraftSave()
    }

    fun toggleBold() {
        val currentBold = _uiState.value.receiptDoc.activeStyle.bold
        updateActiveLineStyle { it.copy(bold = !currentBold) }
    }

    fun setAlignment(align: Int) {
        updateActiveLineStyle { it.copy(align = align.coerceIn(0, 2)) }
    }

    fun setScale(width: Int, height: Int) {
        updateActiveLineStyle { it.copy(width = width, height = height) }
    }

    private fun updateActiveLineStyle(transform: (LineStyle) -> LineStyle) {
        _uiState.update { state ->
            state.copy(receiptDoc = state.receiptDoc.updateActiveLines(transform))
        }
        scheduleDraftSave()
    }

    fun insertDivider() {
        val activeWidth = _uiState.value.receiptDoc.activeStyle.width
        val divider = ReceiptDocument.dividerForWidth(activeWidth)
        _uiState.update { state ->
            val updated = state.receiptDoc.insertSmartLine(divider, LineStyle(align = 0, width = activeWidth))
            state.copy(
                receiptDoc = updated,
                gbkIssues = ReceiptDocument.inspectGbkIssues(updated.value.text)
            )
        }
        scheduleDraftSave()
    }

    fun insertTimestamp() {
        val stamp = "时间：" + ReceiptDocument.currentTimestamp()
        _uiState.update { state ->
            val updated = state.receiptDoc.insertSmartLine(stamp, LineStyle())
            state.copy(
                receiptDoc = updated,
                gbkIssues = ReceiptDocument.inspectGbkIssues(updated.value.text)
            )
        }
        scheduleDraftSave()
    }

    fun insertItemRow(itemName: String, qty: String, price: String) {
        val row = ReceiptDocument.formatItemRow(itemName, qty, price)
        _uiState.update { state ->
            val updated = state.receiptDoc.insertSmartLine(row, LineStyle())
            state.copy(
                receiptDoc = updated,
                gbkIssues = ReceiptDocument.inspectGbkIssues(updated.value.text)
            )
        }
        scheduleDraftSave()
    }

    fun insertKeyValueRow(left: String, right: String) {
        val row = ReceiptDocument.formatKeyValueRow(left, right, widthScale = 1)
        _uiState.update { state ->
            val updated = state.receiptDoc.insertSmartLine(row, LineStyle())
            state.copy(
                receiptDoc = updated,
                gbkIssues = ReceiptDocument.inspectGbkIssues(updated.value.text)
            )
        }
        scheduleDraftSave()
    }

    fun sanitizeReceiptGbk() {
        _uiState.update { state ->
            val cleaned = state.receiptDoc.sanitizeUnsupportedChars()
            state.copy(
                receiptDoc = cleaned,
                gbkIssues = ReceiptDocument.inspectGbkIssues(cleaned.value.text)
            )
        }
        scheduleDraftSave()
        showToast("已清理不支持的字符")
    }

    fun saveTemplate(templateName: String): Boolean {
        val trimmed = templateName.trim()
        if (trimmed.isEmpty()) {
            showToast("请输入模板名称")
            return false
        }
        return try {
            val receipt = _uiState.value.receiptDoc.toReceipt().apply { name = trimmed }
            val all = readTemplatesJson()
            all.put(trimmed, JSONObject(receipt.json()))
            prefs.edit().putString("templates", all.toString()).apply()
            _uiState.update { state ->
                state.copy(
                    receiptDoc = state.receiptDoc.copy(name = trimmed),
                    savedTemplateNames = readSavedTemplateNames(),
                    showSaveTemplateDialog = false
                )
            }
            saveDraftNow()
            showToast("模板「$trimmed」已保存在本地")
            true
        } catch (e: Exception) {
            showToast("保存失败：${e.message}")
            false
        }
    }

    fun templateExists(name: String): Boolean = readTemplatesJson().has(name.trim())

    fun loadBuiltInSample() {
        applyLoadedReceipt(Receipt.sample())
    }

    fun loadBuiltInCmsDemo() {
        applyLoadedReceipt(Receipt.cmsDemo())
    }

    fun loadUserTemplate(name: String) {
        try {
            val all = readTemplatesJson()
            val obj = all.getJSONObject(name)
            applyLoadedReceipt(Receipt.parse(obj.toString()))
        } catch (_: Exception) {
            showToast("模板读取失败")
        }
    }

    fun deleteUserTemplate(name: String) {
        val all = readTemplatesJson()
        if (all.has(name)) {
            all.remove(name)
            prefs.edit().putString("templates", all.toString()).apply()
            _uiState.update { it.copy(savedTemplateNames = readSavedTemplateNames()) }
            showToast("已删除模板「$name」")
        }
    }

    private fun applyLoadedReceipt(receipt: Receipt) {
        val doc = ReceiptDocument.fromReceipt(receipt)
        _uiState.update {
            it.copy(
                receiptDoc = doc,
                gbkIssues = ReceiptDocument.inspectGbkIssues(doc.value.text),
                showTemplatesSheet = false
            )
        }
        saveDraftNow()
    }

    fun printReceipt() {
        if (!canStartJob()) return
        currentTaskName = "打印票据"
        _uiState.update { it.copy(isCancelling = false) }
        try {
            val receipt = _uiState.value.receiptDoc.toReceipt()
            bluetooth.print(PrintProtocol.text(receipt))
        } catch (_: CharacterCodingException) {
            showToast("文本含 GBK 不支持的字符，请点击顶部「一键清理」后重试")
        } catch (e: Exception) {
            showToast("无法打印：${e.message}")
        }
    }

    // --- 图片点阵工作台 ---

    fun loadImage(uri: Uri, persist: Boolean = true) {
        if (persist) {
            prefs.edit().putString("imageUri", uri.toString()).apply()
        }
        val gen = ++imageGeneration
        rasterJob?.cancel()
        _uiState.update {
            it.copy(
                preparingImage = true,
                raster = null,
                hasSourceImage = true
            )
        }
        viewModelScope.launch(Dispatchers.IO) {
            try {
                val decoded = decodeScaledTo384(uri)
                withContext(Dispatchers.Main) {
                    if (gen != imageGeneration) {
                        decoded.recycle()
                        return@withContext
                    }
                    sourceBitmap?.recycle()
                    sourceBitmap = decoded
                    scheduleRasterInternal(delayMs = 0L)
                }
            } catch (e: Throwable) {
                withContext(Dispatchers.Main) {
                    if (gen == imageGeneration) {
                        _uiState.update {
                            it.copy(
                                preparingImage = false,
                                raster = null,
                                hasSourceImage = sourceBitmap != null
                            )
                        }
                        if (persist) {
                            showToast("读取图片失败，请重新选择：${e.message ?: "无法解码"}")
                        }
                    }
                }
            }
        }
    }

    private fun decodeScaledTo384(uri: Uri): Bitmap {
        val resolver = appContext.contentResolver
        val decoded: Bitmap = if (Build.VERSION.SDK_INT >= 28) {
            ImageDecoder.decodeBitmap(ImageDecoder.createSource(resolver, uri)) { decoder, info, _ ->
                val w = info.size.width.coerceAtLeast(1)
                val h = info.size.height.coerceAtLeast(1)
                val scale = minOf(384f / w, 4096f / h)
                decoder.setTargetSize(
                    (w * scale).toInt().coerceAtLeast(1),
                    (h * scale).toInt().coerceAtLeast(1)
                )
                decoder.allocator = ImageDecoder.ALLOCATOR_SOFTWARE
            }
        } else {
            val opts = BitmapFactory.Options().apply { inJustDecodeBounds = true }
            resolver.openInputStream(uri)?.use { BitmapFactory.decodeStream(it, null, opts) }
            opts.inSampleSize = maxOf(1, maxOf(opts.outWidth / 768, opts.outHeight / 4096))
            opts.inJustDecodeBounds = false
            resolver.openInputStream(uri)?.use { BitmapFactory.decodeStream(it, null, opts) }
                ?: throw IOException("无法打开图片")
        }

        val scale = minOf(384f / decoded.width, 4096f / decoded.height)
        val w = Math.round(decoded.width * scale).coerceAtLeast(1)
        val h = Math.round(decoded.height * scale).coerceAtLeast(1)
        val scaled = Bitmap.createScaledBitmap(decoded, w, h, true)
        val paper = Bitmap.createBitmap(384, h, Bitmap.Config.ARGB_8888)
        val canvas = Canvas(paper)
        canvas.drawColor(Color.WHITE)
        canvas.drawBitmap(scaled, (384 - w) / 2f, 0f, null)
        if (scaled !== decoded) scaled.recycle()
        decoded.recycle()
        return paper
    }

    fun updateDarkness(value: Int) {
        val clamped = value.coerceIn(0, 100)
        if (_uiState.value.darkness == clamped) return
        _uiState.update { it.copy(darkness = clamped) }
        scheduleRasterInternal(delayMs = 150L)
    }

    fun commitImagePrefs() {
        saveDraftNow()
    }

    fun updateDither(enabled: Boolean) {
        if (_uiState.value.dither == enabled) return
        _uiState.update { it.copy(dither = enabled) }
        saveDraftNow()
        scheduleRasterInternal(delayMs = 40L)
    }

    private fun scheduleRasterInternal(delayMs: Long) {
        val src = sourceBitmap ?: return
        val gen = ++imageGeneration
        val deep = _uiState.value.darkness
        val mode = _uiState.value.dither
        _uiState.update { it.copy(preparingImage = true) }
        rasterJob?.cancel()
        rasterJob = viewModelScope.launch {
            if (delayMs > 0) delay(delayMs)
            try {
                val result = withContext(Dispatchers.Default) {
                    ImageRaster.convert(src, deep, mode)
                }
                if (gen != imageGeneration) {
                    result.preview.recycle()
                    return@launch
                }
                val oldPreview = _uiState.value.raster?.preview
                _uiState.update {
                    it.copy(
                        raster = result,
                        preparingImage = false,
                        hasSourceImage = true
                    )
                }
                if (oldPreview != null && oldPreview !== result.preview) {
                    oldPreview.recycle()
                }
            } catch (_: Throwable) {
                if (gen == imageGeneration) {
                    _uiState.update { it.copy(preparingImage = false, raster = null) }
                    showToast("点阵转换失败，请选择更小的图片")
                }
            }
        }
    }

    fun printImage() {
        if (!canStartJob()) return
        val state = _uiState.value
        if (state.preparingImage) {
            showToast("图片正在转换，请等待点阵预览更新")
            return
        }
        val currentRaster = state.raster
        if (currentRaster == null) {
            showToast("请先选择一张图片")
            return
        }
        currentTaskName = "打印图片"
        _uiState.update { it.copy(isCancelling = false) }
        bluetooth.print(PrintProtocol.image(currentRaster.bytes))
    }

    private fun canStartJob(): Boolean {
        if (bluetooth.busy()) {
            showToast("已有任务执行中，请等待完成或取消")
            return false
        }
        if (!bluetooth.ready()) {
            showToast("请先连接打印机")
            _uiState.update { it.copy(showQuickFeedSheet = false, currentTab = AppTab.CONNECT) }
            return false
        }
        return true
    }

    // --- 持久化 ---

    private fun scheduleDraftSave() {
        draftSaveJob?.cancel()
        draftSaveJob = viewModelScope.launch {
            delay(250L)
            saveDraftNow()
        }
    }

    fun saveDraftNow() {
        try {
            val state = _uiState.value
            prefs.edit()
                .putString("draft", state.receiptDoc.toReceipt().json())
                .putInt("darkness", state.darkness)
                .putBoolean("dither", state.dither)
                .apply()
        } catch (_: Exception) {
        }
    }

    private fun readTemplatesJson(): JSONObject =
        try {
            JSONObject(prefs.getString("templates", "{}") ?: "{}")
        } catch (_: Exception) {
            JSONObject()
        }

    private fun readSavedTemplateNames(): List<String> {
        val obj = readTemplatesJson()
        val list = ArrayList<String>()
        val it = obj.keys()
        while (it.hasNext()) list.add(it.next())
        return list
    }

    private fun readRecentSearches(): List<String> {
        return try {
            val raw = prefs.getString(PREF_RECENT_SEARCHES, "[]") ?: "[]"
            val arr = JSONArray(raw)
            buildList {
                for (i in 0 until arr.length()) {
                    val term = arr.optString(i).trim()
                    if (term.isNotEmpty() && none { it.equals(term, ignoreCase = true) } && size < MAX_RECENT_SEARCHES) {
                        add(term)
                    }
                }
            }
        } catch (_: Exception) {
            emptyList()
        }
    }

    private fun persistRecentSearches(items: List<String>) {
        val arr = JSONArray()
        items.take(MAX_RECENT_SEARCHES).forEach { arr.put(it) }
        prefs.edit().putString(PREF_RECENT_SEARCHES, arr.toString()).apply()
    }

    private fun readFavoriteDevices(): Map<String, FavoriteDevice> {
        return try {
            val obj = JSONObject(prefs.getString(PREF_FAVORITE_DEVICES, "{}") ?: "{}")
            val result = LinkedHashMap<String, FavoriteDevice>()
            val keys = obj.keys()
            while (keys.hasNext()) {
                val rawKey = keys.next()
                val norm = normalizeMacAddress(rawKey)
                if (norm.isEmpty()) continue
                val entry = obj.optJSONObject(rawKey) ?: continue
                val name = entry.optString("name", "未命名BLE设备").ifBlank { "未命名BLE设备" }
                val addedAt = entry.optLong("addedAt", 0L)
                result[norm] = FavoriteDevice(norm, name, addedAt)
            }
            result
        } catch (_: Exception) {
            emptyMap()
        }
    }

    private fun persistFavoriteDevices(favorites: Map<String, FavoriteDevice>) {
        val obj = JSONObject()
        favorites.forEach { (addr, info) ->
            val norm = normalizeMacAddress(addr)
            if (norm.isNotEmpty()) {
                obj.put(
                    norm,
                    JSONObject()
                        .put("name", info.lastKnownName)
                        .put("addedAt", info.addedAt)
                )
            }
        }
        prefs.edit().putString(PREF_FAVORITE_DEVICES, obj.toString()).apply()
    }

    private fun readConnectedHistory(): Map<String, Long> {
        return try {
            val obj = JSONObject(prefs.getString(PREF_CONNECTED_HISTORY, "{}") ?: "{}")
            val result = LinkedHashMap<String, Long>()
            val keys = obj.keys()
            while (keys.hasNext()) {
                val rawKey = keys.next()
                val norm = normalizeMacAddress(rawKey)
                if (norm.isNotEmpty()) {
                    result[norm] = obj.optLong(rawKey, 1L)
                }
            }
            result
        } catch (_: Exception) {
            emptyMap()
        }
    }

    private fun recordConnectedAddress(address: String) {
        val norm = normalizeMacAddress(address)
        if (norm.isEmpty()) return
        val updated = LinkedHashMap(_uiState.value.connectedHistory)
        updated[norm] = System.currentTimeMillis()
        val obj = JSONObject()
        updated.forEach { (addr, ts) -> obj.put(addr, ts) }
        prefs.edit().putString(PREF_CONNECTED_HISTORY, obj.toString()).apply()
        _uiState.update { it.copy(connectedHistory = updated) }
    }

    fun onActivityPause() {
        bluetooth.stopScan()
        saveDraftNow()
    }

    companion object {
        private const val MAX_RECENT_SEARCHES = 8
        private const val PREF_RECENT_SEARCHES = "recent_device_searches"
        private const val PREF_FAVORITE_DEVICES = "favorite_devices"
        private const val PREF_CONNECTED_HISTORY = "connected_history_devices"
    }

    // --- BlePrinter.Listener 回调实现（运行在主线程或转发至 StateFlow） ---

    override fun status(message: String) {
        var mtu = _uiState.value.mtuValue
        var chunk = _uiState.value.chunkBytes
        val mtuMatch = Regex("MTU\\s+(\\d+)").find(message)
        if (mtuMatch != null) {
            mtu = mtuMatch.groupValues[1].toIntOrNull() ?: mtu
        }
        val chunkMatch = Regex("每片\\s+(\\d+)\\s*字节").find(message)
        if (chunkMatch != null) {
            chunk = chunkMatch.groupValues[1].toIntOrNull() ?: chunk
        }
        val friendlyStatus = when {
            message.startsWith("打印机已就绪") -> "已连接，可开始打印"
            message.startsWith("正在搜索附近的BLE设备") -> "正在搜索附近打印机…"
            message.startsWith("搜索已结束") -> "搜索完成，请选择要连接的打印机"
            else -> message
        }
        _uiState.update {
            it.copy(
                statusMessage = friendlyStatus,
                mtuValue = mtu,
                chunkBytes = chunk,
                connectionLog = bluetooth.connectionLog()
            )
        }
    }

    override fun found(devices: List<BlePrinter.ScanDevice>) {
        var updatedFavorites: LinkedHashMap<String, FavoriteDevice>? = null
        val currentFavorites = _uiState.value.favoriteDevices
        for (d in devices) {
            discoveredMap[d.address] = d
            val norm = normalizeMacAddress(d.address)
            val existingFav = currentFavorites[norm]
            if (existingFav != null && d.name.isNotBlank() && d.name != "未命名BLE设备" && d.name != existingFav.lastKnownName) {
                val map = updatedFavorites ?: LinkedHashMap(currentFavorites).also { updatedFavorites = it }
                map[norm] = existingFav.copy(lastKnownName = d.name)
            }
        }
        updatedFavorites?.let { persistFavoriteDevices(it) }
        _uiState.update {
            it.copy(
                allDevices = discoveredMap.values.toList(),
                favoriteDevices = updatedFavorites ?: it.favoriteDevices
            )
        }
    }

    override fun scanning(active: Boolean) {
        scanTimerJob?.cancel()
        if (active) {
            _uiState.update { it.copy(isScanning = true, scanElapsedMs = 0L) }
            scanTimerJob = viewModelScope.launch {
                val start = System.currentTimeMillis()
                while (isActive && _uiState.value.isScanning) {
                    val elapsed = (System.currentTimeMillis() - start).coerceAtMost(8000L)
                    _uiState.update { it.copy(scanElapsedMs = elapsed) }
                    if (elapsed >= 8000L) break
                    delay(80L)
                }
            }
        } else {
            _uiState.update { it.copy(isScanning = false, scanElapsedMs = 0L) }
        }
    }

    override fun connection(ready: Boolean) {
        val linked = bluetooth.linked()
        if (ready) {
            recordConnectedAddress(_uiState.value.connectedAddress)
        }
        _uiState.update {
            it.copy(
                isReady = ready,
                isLinked = linked,
                mtuValue = if (!linked) 23 else it.mtuValue,
                chunkBytes = if (!linked) 20 else it.chunkBytes,
                connectionLog = bluetooth.connectionLog()
            )
        }
    }

    override fun authenticationRequired(device: BluetoothDevice) {
        _uiState.update { it.copy(authPromptDevice = device) }
    }

    override fun progress(done: Int, total: Int) {
        _uiState.update {
            it.copy(
                activeTaskName = currentTaskName,
                progressDone = done,
                progressTotal = total
            )
        }
    }

    override fun finished(error: String?) {
        val resultDialog = when {
            error == null -> JobResultDialog(
                title = "${currentTaskName}完成",
                message = "操作已顺利完成。",
                type = JobOutcomeType.SUCCESS
            )
            error.startsWith("已取消") -> JobResultDialog(
                title = "已取消",
                message = "已停止继续打印，已经出纸的部分会保留。",
                type = JobOutcomeType.CANCELLED
            )
            error.contains("缺纸") || error.contains("过温") || error.contains("正忙") ||
                error.contains("测温") || error.contains("字库") || error.contains("拒绝") -> JobResultDialog(
                title = "打印机无法执行",
                message = error,
                type = JobOutcomeType.MCU_ERROR
            )
            else -> JobResultDialog(
                title = "${currentTaskName}中断",
                message = error,
                type = JobOutcomeType.LINK_UNCERTAIN
            )
        }
        _uiState.update {
            it.copy(
                activeTaskName = null,
                progressDone = 0,
                progressTotal = 0,
                isCancelling = false,
                statusMessage = error ?: "${currentTaskName}已完成",
                jobResult = resultDialog,
                connectionLog = bluetooth.connectionLog()
            )
        }
    }

    override fun onCleared() {
        saveDraftNow()
        scanTimerJob?.cancel()
        rasterJob?.cancel()
        imageGeneration++
        sourceBitmap?.recycle()
        sourceBitmap = null
        _uiState.value.raster?.preview?.recycle()
        bluetooth.close()
        super.onCleared()
    }
}
