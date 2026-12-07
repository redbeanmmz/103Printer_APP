package cn.cms.printer

import android.Manifest
import android.bluetooth.BluetoothAdapter
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.net.Uri
import android.os.Build
import android.os.Bundle
import android.provider.Settings
import android.view.WindowManager
import android.widget.Toast
import androidx.activity.ComponentActivity
import androidx.activity.SystemBarStyle
import androidx.activity.compose.BackHandler
import androidx.activity.compose.rememberLauncherForActivityResult
import androidx.activity.compose.setContent
import androidx.activity.enableEdgeToEdge
import androidx.activity.result.PickVisualMediaRequest
import androidx.activity.result.contract.ActivityResultContracts
import androidx.activity.viewModels
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.BoxWithConstraints
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.WindowInsets
import androidx.compose.foundation.layout.fillMaxHeight
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.ime
import androidx.compose.foundation.layout.imePadding
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.filled.ReceiptLong
import androidx.compose.material.icons.automirrored.outlined.ReceiptLong
import androidx.compose.material.icons.filled.Bluetooth
import androidx.compose.material.icons.filled.Image
import androidx.compose.material.icons.outlined.Bluetooth
import androidx.compose.material.icons.outlined.Image
import androidx.compose.material3.AlertDialog
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.NavigationBar
import androidx.compose.material3.NavigationBarItem
import androidx.compose.material3.NavigationBarItemDefaults
import androidx.compose.material3.NavigationRail
import androidx.compose.material3.NavigationRailItem
import androidx.compose.material3.NavigationRailItemDefaults
import androidx.compose.material3.Scaffold
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.material3.VerticalDivider
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Modifier
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.unit.dp
import androidx.core.content.ContextCompat
import androidx.lifecycle.compose.collectAsStateWithLifecycle
import cn.cms.printer.ui.components.AuthenticationPromptDialog
import cn.cms.printer.ui.components.ConnectionDetailSheet
import cn.cms.printer.ui.components.ConnectionLogDialog
import cn.cms.printer.ui.components.GlobalProgressBanner
import cn.cms.printer.ui.components.JobResultAlertDialog
import cn.cms.printer.ui.components.QuickPaperFeedSheet
import cn.cms.printer.ui.components.SaveTemplateDialog
import cn.cms.printer.ui.components.TemplateLibrarySheet
import cn.cms.printer.ui.components.WorkshopTopBar
import cn.cms.printer.ui.screens.ConnectScreen
import cn.cms.printer.ui.screens.ImageScreen
import cn.cms.printer.ui.screens.ReceiptScreen
import cn.cms.printer.ui.theme.WorkshopColors
import cn.cms.printer.ui.theme.WorkshopTheme
import cn.cms.printer.viewmodel.AppTab
import cn.cms.printer.viewmodel.FavoriteDevice
import cn.cms.printer.viewmodel.WorkshopUiState
import cn.cms.printer.viewmodel.WorkshopViewModel

/** CMS打印机工坊主入口：采用 Jetpack Compose + Material 3 现代极简架构，后端协议与蓝牙逻辑保持原样不变。 */
class MainActivity : ComponentActivity() {
    private val viewModel: WorkshopViewModel by viewModels()

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        enableEdgeToEdge(
            statusBarStyle = SystemBarStyle.light(Color.TRANSPARENT, Color.TRANSPARENT),
            navigationBarStyle = SystemBarStyle.light(Color.TRANSPARENT, Color.TRANSPARENT)
        )

        setContent {
            WorkshopTheme {
                val state by viewModel.uiState.collectAsStateWithLifecycle()
                var showPermissionDeniedDialog by remember { mutableStateOf(false) }

                // 打印或走纸任务执行期间保持屏幕常亮
                LaunchedEffect(state.isBusy) {
                    if (state.isBusy) {
                        window.addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
                    } else {
                        window.clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON)
                    }
                }

                // 轻量提示吐司
                LaunchedEffect(state.toastMessage) {
                    val msg = state.toastMessage ?: return@LaunchedEffect
                    Toast.makeText(this@MainActivity, msg, Toast.LENGTH_LONG).show()
                    viewModel.consumeToast()
                }

                var pendingFavoriteConnect by remember { mutableStateOf<FavoriteDevice?>(null) }

                // 开启蓝牙回调
                val enableBtLauncher = rememberLauncherForActivityResult(
                    contract = ActivityResultContracts.StartActivityForResult()
                ) { result ->
                    val fav = pendingFavoriteConnect
                    pendingFavoriteConnect = null
                    if (result.resultCode == RESULT_OK) {
                        if (fav != null) {
                            viewModel.connectFavoriteAddress(fav)
                        } else {
                            viewModel.startScan()
                        }
                    }
                }

                fun checkAdapterAndExecute(favorite: FavoriteDevice? = null) {
                    val adapter = viewModel.adapter()
                    if (adapter == null) {
                        viewModel.showToast("当前设备不支持蓝牙")
                        return
                    }
                    if (!adapter.isEnabled) {
                        pendingFavoriteConnect = favorite
                        enableBtLauncher.launch(Intent(BluetoothAdapter.ACTION_REQUEST_ENABLE))
                        return
                    }
                    if (favorite != null) {
                        viewModel.connectFavoriteAddress(favorite)
                    } else {
                        viewModel.startScan()
                    }
                }

                // 运行时蓝牙权限申请
                val permissionLauncher = rememberLauncherForActivityResult(
                    contract = ActivityResultContracts.RequestMultiplePermissions()
                ) { grants ->
                    val allGranted = grants.isNotEmpty() && grants.values.all { it }
                    val fav = pendingFavoriteConnect
                    pendingFavoriteConnect = null
                    if (allGranted) {
                        checkAdapterAndExecute(fav)
                    } else {
                        showPermissionDeniedDialog = true
                    }
                }

                fun requestBluetoothWithPermissions(favorite: FavoriteDevice? = null) {
                    val required = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.S) {
                        arrayOf(
                            Manifest.permission.BLUETOOTH_SCAN,
                            Manifest.permission.BLUETOOTH_CONNECT
                        )
                    } else {
                        arrayOf(Manifest.permission.ACCESS_FINE_LOCATION)
                    }
                    val missing = required.filter {
                        ContextCompat.checkSelfPermission(this@MainActivity, it) != PackageManager.PERMISSION_GRANTED
                    }
                    if (missing.isEmpty()) {
                        checkAdapterAndExecute(favorite)
                    } else {
                        pendingFavoriteConnect = favorite
                        permissionLauncher.launch(missing.toTypedArray())
                    }
                }

                // 零权限 Android 官方 Photo Picker
                val photoPickerLauncher = rememberLauncherForActivityResult(
                    contract = ActivityResultContracts.PickVisualMedia()
                ) { uri: Uri? ->
                    if (uri != null) {
                        try {
                            contentResolver.takePersistableUriPermission(
                                uri,
                                Intent.FLAG_GRANT_READ_URI_PERMISSION
                            )
                        } catch (_: Exception) {
                        }
                        viewModel.loadImage(uri, persist = true)
                    }
                }

                // 在非首页标签按返回键先切回连接页，符合习惯
                BackHandler(enabled = state.currentTab != AppTab.CONNECT) {
                    viewModel.selectTab(AppTab.CONNECT)
                }

                WorkshopRootScaffold(
                    state = state,
                    viewModel = viewModel,
                    onRequestScan = { requestBluetoothWithPermissions(null) },
                    onConnectFavorite = { requestBluetoothWithPermissions(it) },
                    onPickImage = {
                        photoPickerLauncher.launch(
                            PickVisualMediaRequest(ActivityResultContracts.PickVisualMedia.ImageOnly)
                        )
                    }
                )

                if (showPermissionDeniedDialog) {
                    AlertDialog(
                        onDismissRequest = { showPermissionDeniedDialog = false },
                        containerColor = WorkshopColors.SurfacePure,
                        title = { Text("需要附近设备权限") },
                        text = {
                            Text("搜索和连接蓝牙打印机需要附近设备权限；图片选择使用系统照片选择器，不需要相册全盘访问权限。")
                        },
                        dismissButton = {
                            TextButton(onClick = { showPermissionDeniedDialog = false }) {
                                Text("稍后")
                            }
                        },
                        confirmButton = {
                            Button(
                                onClick = {
                                    showPermissionDeniedDialog = false
                                    startActivity(
                                        Intent(
                                            Settings.ACTION_APPLICATION_DETAILS_SETTINGS,
                                            Uri.parse("package:$packageName")
                                        )
                                    )
                                },
                                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
                            ) {
                                Text("前往应用设置")
                            }
                        }
                    )
                }
            }
        }
    }

    override fun onPause() {
        viewModel.onActivityPause()
        super.onPause()
    }
}

@Composable
private fun WorkshopRootScaffold(
    state: WorkshopUiState,
    viewModel: WorkshopViewModel,
    onRequestScan: () -> Unit,
    onConnectFavorite: (FavoriteDevice) -> Unit,
    onPickImage: () -> Unit
) {
    val isImeVisible = WindowInsets.ime.getBottom(LocalDensity.current) > 0

    BoxWithConstraints(modifier = Modifier.fillMaxSize()) {
        val useNavRail = maxWidth >= 600.dp

        Scaffold(
            containerColor = WorkshopColors.CanvasBg,
            contentWindowInsets = WindowInsets(0, 0, 0, 0),
            topBar = {
                Column {
                    WorkshopTopBar(
                        state = state,
                        onStatusPillClick = {
                            if (state.isReady || state.isLinked) {
                                viewModel.setShowConnectionDetailSheet(true)
                            } else {
                                viewModel.selectTab(AppTab.CONNECT)
                            }
                        },
                        onQuickFeedClick = { viewModel.setShowQuickFeedSheet(true) }
                    )
                    GlobalProgressBanner(
                        state = state,
                        onCancel = { viewModel.cancelActiveJob() }
                    )
                }
            },
            bottomBar = {
                if (!useNavRail && !isImeVisible) {
                    WorkshopBottomNavBar(
                        currentTab = state.currentTab,
                        onSelectTab = viewModel::selectTab
                    )
                }
            }
        ) { innerPadding ->
            Row(
                modifier = Modifier
                    .fillMaxSize()
                    .padding(innerPadding)
                    .imePadding()
            ) {
                if (useNavRail) {
                    WorkshopNavigationRail(
                        currentTab = state.currentTab,
                        onSelectTab = viewModel::selectTab
                    )
                    VerticalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)
                }

                Box(modifier = Modifier.weight(1f).fillMaxHeight()) {
                    when (state.currentTab) {
                        AppTab.CONNECT -> ConnectScreen(
                            state = state,
                            onStartScan = onRequestScan,
                            onStopScan = { viewModel.stopScan(manual = true) },
                            onDisconnect = viewModel::disconnectDevice,
                            onOpenLog = { viewModel.setShowConnectionLogDialog(true) },
                            onQueryChange = viewModel::updateDeviceQuery,
                            onCommitSearch = viewModel::commitSearchQuery,
                            onSelectRecentSearch = viewModel::selectRecentSearch,
                            onClearRecentSearches = viewModel::clearRecentSearches,
                            onToggleShowFavoritesOnly = viewModel::toggleShowFavoritesOnly,
                            onToggleFavorite = viewModel::toggleFavoriteDevice,
                            onConnectDevice = viewModel::connectDevice,
                            onConnectFavorite = onConnectFavorite,
                            onSelectPaperRows = viewModel::selectPaperRows,
                            onFeedForward = { viewModel.controlPaper(reverse = false) },
                            onFeedReverse = { viewModel.controlPaper(reverse = true) }
                        )

                        AppTab.RECEIPT -> ReceiptScreen(
                            state = state,
                            onModeChange = viewModel::setReceiptMode,
                            onValueChange = viewModel::onReceiptValueChange,
                            onToggleBold = viewModel::toggleBold,
                            onSelectAlign = viewModel::setAlignment,
                            onSelectScale = viewModel::setScale,
                            onInsertDivider = viewModel::insertDivider,
                            onInsertTimestamp = viewModel::insertTimestamp,
                            onInsertItemRow = viewModel::insertItemRow,
                            onInsertKeyValue = viewModel::insertKeyValueRow,
                            onSanitizeGbk = viewModel::sanitizeReceiptGbk,
                            onOpenTemplates = { viewModel.setShowTemplatesSheet(true) },
                            onOpenSaveDialog = { viewModel.setShowSaveTemplateDialog(true) },
                            onPrintReceipt = viewModel::printReceipt
                        )

                        AppTab.IMAGE -> ImageScreen(
                            state = state,
                            onPickImage = onPickImage,
                            onDarknessChange = viewModel::updateDarkness,
                            onDarknessCommit = viewModel::commitImagePrefs,
                            onDitherChange = viewModel::updateDither,
                            onPrintImage = viewModel::printImage
                        )
                    }
                }
            }
        }
    }

    // 全局弹窗与半屏抽屉
    if (state.showQuickFeedSheet) {
        QuickPaperFeedSheet(
            state = state,
            onDismiss = { viewModel.setShowQuickFeedSheet(false) },
            onSelectRows = viewModel::selectPaperRows,
            onFeedForward = { viewModel.controlPaper(reverse = false) },
            onFeedReverse = { viewModel.controlPaper(reverse = true) },
            onGoConnect = {
                viewModel.setShowQuickFeedSheet(false)
                viewModel.selectTab(AppTab.CONNECT)
            }
        )
    }

    if (state.showConnectionDetailSheet) {
        ConnectionDetailSheet(
            state = state,
            onDismiss = { viewModel.setShowConnectionDetailSheet(false) },
            onOpenLog = {
                viewModel.setShowConnectionDetailSheet(false)
                viewModel.setShowConnectionLogDialog(true)
            },
            onDisconnect = viewModel::disconnectDevice,
            onGoConnectTab = {
                viewModel.setShowConnectionDetailSheet(false)
                viewModel.selectTab(AppTab.CONNECT)
            }
        )
    }

    if (state.showConnectionLogDialog) {
        ConnectionLogDialog(
            log = state.connectionLog,
            onDismiss = { viewModel.setShowConnectionLogDialog(false) },
            onCopied = { viewModel.showToast("已复制连接日志到剪贴板") }
        )
    }

    if (state.showTemplatesSheet) {
        TemplateLibrarySheet(
            savedNames = state.savedTemplateNames,
            onDismiss = { viewModel.setShowTemplatesSheet(false) },
            onLoadSample = viewModel::loadBuiltInSample,
            onLoadCmsDemo = viewModel::loadBuiltInCmsDemo,
            onLoadUserTemplate = viewModel::loadUserTemplate,
            onDeleteUserTemplate = viewModel::deleteUserTemplate
        )
    }

    if (state.showSaveTemplateDialog) {
        SaveTemplateDialog(
            initialName = state.receiptDoc.name,
            templateExists = viewModel::templateExists,
            onDismiss = { viewModel.setShowSaveTemplateDialog(false) },
            onConfirmSave = { viewModel.saveTemplate(it) }
        )
    }

    state.authPromptDevice?.let { device ->
        AuthenticationPromptDialog(
            deviceName = BlePrinter.safeName(device),
            onPair = viewModel::confirmPairDevice,
            onDismiss = viewModel::dismissAuthPrompt
        )
    }

    state.jobResult?.let { result ->
        JobResultAlertDialog(
            result = result,
            onDismiss = viewModel::dismissJobResult
        )
    }
}

@Composable
private fun WorkshopBottomNavBar(
    currentTab: AppTab,
    onSelectTab: (AppTab) -> Unit
) {
    Column {
        HorizontalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)
        NavigationBar(
            containerColor = WorkshopColors.SurfacePure,
            tonalElevation = 0.dp,
            modifier = Modifier.navigationBarsPadding()
        ) {
            val itemColors = NavigationBarItemDefaults.colors(
                selectedIconColor = WorkshopColors.TechBlue,
                selectedTextColor = WorkshopColors.TechBlue,
                indicatorColor = WorkshopColors.TechBlueTint,
                unselectedIconColor = WorkshopColors.InkSecondary,
                unselectedTextColor = WorkshopColors.InkSecondary
            )

            NavigationBarItem(
                selected = currentTab == AppTab.CONNECT,
                onClick = { onSelectTab(AppTab.CONNECT) },
                icon = {
                    Icon(
                        imageVector = if (currentTab == AppTab.CONNECT) Icons.Filled.Bluetooth else Icons.Outlined.Bluetooth,
                        contentDescription = stringResource(R.string.tab_connect)
                    )
                },
                label = { Text(stringResource(R.string.tab_connect)) },
                colors = itemColors,
                modifier = Modifier.testTag("nav_tab_connect")
            )
            NavigationBarItem(
                selected = currentTab == AppTab.RECEIPT,
                onClick = { onSelectTab(AppTab.RECEIPT) },
                icon = {
                    Icon(
                        imageVector = if (currentTab == AppTab.RECEIPT) {
                            Icons.AutoMirrored.Filled.ReceiptLong
                        } else {
                            Icons.AutoMirrored.Outlined.ReceiptLong
                        },
                        contentDescription = stringResource(R.string.tab_receipt)
                    )
                },
                label = { Text(stringResource(R.string.tab_receipt)) },
                colors = itemColors,
                modifier = Modifier.testTag("nav_tab_receipt")
            )
            NavigationBarItem(
                selected = currentTab == AppTab.IMAGE,
                onClick = { onSelectTab(AppTab.IMAGE) },
                icon = {
                    Icon(
                        imageVector = if (currentTab == AppTab.IMAGE) Icons.Filled.Image else Icons.Outlined.Image,
                        contentDescription = stringResource(R.string.tab_image)
                    )
                },
                label = { Text(stringResource(R.string.tab_image)) },
                colors = itemColors,
                modifier = Modifier.testTag("nav_tab_image")
            )
        }
    }
}

@Composable
private fun WorkshopNavigationRail(
    currentTab: AppTab,
    onSelectTab: (AppTab) -> Unit
) {
    val itemColors = NavigationRailItemDefaults.colors(
        selectedIconColor = WorkshopColors.TechBlue,
        selectedTextColor = WorkshopColors.TechBlue,
        indicatorColor = WorkshopColors.TechBlueTint,
        unselectedIconColor = WorkshopColors.InkSecondary,
        unselectedTextColor = WorkshopColors.InkSecondary
    )
    NavigationRail(
        containerColor = WorkshopColors.SurfacePure,
        modifier = Modifier.fillMaxHeight()
    ) {
        NavigationRailItem(
            selected = currentTab == AppTab.CONNECT,
            onClick = { onSelectTab(AppTab.CONNECT) },
            icon = {
                Icon(
                    imageVector = if (currentTab == AppTab.CONNECT) Icons.Filled.Bluetooth else Icons.Outlined.Bluetooth,
                    contentDescription = stringResource(R.string.tab_connect)
                )
            },
            label = { Text(stringResource(R.string.tab_connect)) },
            colors = itemColors
        )
        NavigationRailItem(
            selected = currentTab == AppTab.RECEIPT,
            onClick = { onSelectTab(AppTab.RECEIPT) },
            icon = {
                Icon(
                    imageVector = if (currentTab == AppTab.RECEIPT) {
                        Icons.AutoMirrored.Filled.ReceiptLong
                    } else {
                        Icons.AutoMirrored.Outlined.ReceiptLong
                    },
                    contentDescription = stringResource(R.string.tab_receipt)
                )
            },
            label = { Text(stringResource(R.string.tab_receipt)) },
            colors = itemColors
        )
        NavigationRailItem(
            selected = currentTab == AppTab.IMAGE,
            onClick = { onSelectTab(AppTab.IMAGE) },
            icon = {
                Icon(
                    imageVector = if (currentTab == AppTab.IMAGE) Icons.Filled.Image else Icons.Outlined.Image,
                    contentDescription = stringResource(R.string.tab_image)
                )
            },
            label = { Text(stringResource(R.string.tab_image)) },
            colors = itemColors
        )
    }
}
