package cn.cms.printer.ui.screens

import androidx.compose.animation.AnimatedVisibility
import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.ExperimentalLayoutApi
import androidx.compose.foundation.layout.FlowRow
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.layout.widthIn
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.LazyRow
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.text.KeyboardActions
import androidx.compose.foundation.text.KeyboardOptions
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.outlined.Article
import androidx.compose.material.icons.automirrored.outlined.BluetoothSearching
import androidx.compose.material.icons.filled.Star
import androidx.compose.material.icons.outlined.Bluetooth
import androidx.compose.material.icons.outlined.Close
import androidx.compose.material.icons.outlined.DeleteOutline
import androidx.compose.material.icons.outlined.History
import androidx.compose.material.icons.outlined.KeyboardArrowDown
import androidx.compose.material.icons.outlined.KeyboardArrowUp
import androidx.compose.material.icons.outlined.LinkOff
import androidx.compose.material.icons.outlined.Search
import androidx.compose.material.icons.outlined.StarBorder
import androidx.compose.material.icons.outlined.Stop
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.LinearProgressIndicator
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.OutlinedTextField
import androidx.compose.material3.OutlinedTextFieldDefaults
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.focus.onFocusChanged
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.geometry.Offset
import androidx.compose.ui.geometry.Size
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalFocusManager
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.semantics.Role
import androidx.compose.ui.semantics.contentDescription
import androidx.compose.ui.semantics.semantics
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.ImeAction
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import cn.cms.printer.BlePrinter
import cn.cms.printer.R
import cn.cms.printer.ui.components.PaperStepSelector
import cn.cms.printer.ui.theme.MonoFontFamily
import cn.cms.printer.ui.theme.WorkshopColors
import cn.cms.printer.viewmodel.FavoriteDevice
import cn.cms.printer.viewmodel.WorkshopUiState

/** 设备连接页：支持地址+信号显示、最近搜索记录、按地址收藏筛选及收藏/曾连接优先排序。 */
@Composable
fun ConnectScreen(
    state: WorkshopUiState,
    onStartScan: () -> Unit,
    onStopScan: () -> Unit,
    onDisconnect: () -> Unit,
    onOpenLog: () -> Unit,
    onQueryChange: (String) -> Unit,
    onCommitSearch: (String) -> Unit,
    onSelectRecentSearch: (String) -> Unit,
    onClearRecentSearches: () -> Unit,
    onToggleShowFavoritesOnly: () -> Unit,
    onToggleFavorite: (address: String, name: String) -> Unit,
    onConnectDevice: (BlePrinter.ScanDevice) -> Unit,
    onConnectFavorite: (FavoriteDevice) -> Unit,
    onSelectPaperRows: (Int) -> Unit,
    onFeedForward: () -> Unit,
    onFeedReverse: () -> Unit,
    modifier: Modifier = Modifier
) {
    val visibleDevices = state.filteredDevices
    val offlineFavorites = state.offlineFavoriteDevices
    val hasAnyVisible = visibleDevices.isNotEmpty() || offlineFavorites.isNotEmpty()

    Box(
        modifier = modifier.fillMaxSize(),
        contentAlignment = Alignment.TopCenter
    ) {
        LazyColumn(
            modifier = Modifier
                .fillMaxSize()
                .widthIn(max = 640.dp),
            contentPadding = PaddingValues(horizontal = 16.dp, vertical = 14.dp),
            verticalArrangement = Arrangement.spacedBy(12.dp)
        ) {
            item(key = "hero_card") {
                ConnectionHeroCard(
                    state = state,
                    onStartScan = onStartScan,
                    onStopScan = onStopScan,
                    onDisconnect = onDisconnect,
                    onOpenLog = onOpenLog
                )
            }

            item(key = "device_search_header") {
                DeviceFilterHeader(
                    query = state.deviceQuery,
                    recentSearches = state.recentSearches,
                    showFavoritesOnly = state.showFavoritesOnly,
                    totalCount = if (state.showFavoritesOnly) state.favoriteDevices.size else state.allDevices.size,
                    visibleCount = visibleDevices.size + offlineFavorites.size,
                    onQueryChange = onQueryChange,
                    onCommitSearch = onCommitSearch,
                    onSelectRecentSearch = onSelectRecentSearch,
                    onClearRecentSearches = onClearRecentSearches,
                    onToggleShowFavoritesOnly = onToggleShowFavoritesOnly
                )
            }

            if (!hasAnyVisible) {
                item(key = "empty_devices") {
                    EmptyDevicesCard(
                        showFavoritesOnly = state.showFavoritesOnly,
                        hasAnyFavorites = state.favoriteDevices.isNotEmpty(),
                        hasAnyDevices = state.allDevices.isNotEmpty(),
                        isScanning = state.isScanning
                    )
                }
            } else {
                items(
                    items = visibleDevices,
                    key = { it.address }
                ) { device ->
                    val isCurrentConnected = state.isReady &&
                        state.connectedAddress.equals(device.address, ignoreCase = true)
                    DeviceRowCard(
                        device = device,
                        isConnected = isCurrentConnected,
                        isFavorite = state.isFavoriteAddress(device.address),
                        isPreviouslyConnected = state.isPreviouslyConnected(device.address),
                        enabled = !state.isBusy,
                        onToggleFavorite = { onToggleFavorite(device.address, device.name) },
                        onConnect = { onConnectDevice(device) }
                    )
                }

                items(
                    items = offlineFavorites,
                    key = { "fav_offline_${it.address}" }
                ) { favorite ->
                    val isCurrentConnected = state.isReady &&
                        state.connectedAddress.equals(favorite.address, ignoreCase = true)
                    OfflineFavoriteRowCard(
                        favorite = favorite,
                        isConnected = isCurrentConnected,
                        isPreviouslyConnected = state.isPreviouslyConnected(favorite.address),
                        enabled = !state.isBusy,
                        onRemoveFavorite = { onToggleFavorite(favorite.address, favorite.lastKnownName) },
                        onConnect = { onConnectFavorite(favorite) }
                    )
                }
            }

            item(key = "motor_control_card") {
                Spacer(Modifier.height(2.dp))
                MotorControlCard(
                    state = state,
                    onSelectRows = onSelectPaperRows,
                    onFeedForward = onFeedForward,
                    onFeedReverse = onFeedReverse
                )
            }

            item(key = "bottom_spacer") {
                Spacer(Modifier.height(8.dp))
            }
        }
    }
}

@Composable
private fun ConnectionHeroCard(
    state: WorkshopUiState,
    onStartScan: () -> Unit,
    onStopScan: () -> Unit,
    onDisconnect: () -> Unit,
    onOpenLog: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(18.dp),
        border = BorderStroke(
            1.dp,
            if (state.isReady) WorkshopColors.StatusEmeraldBorder else WorkshopColors.BorderHairline
        ),
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(
            modifier = Modifier.padding(16.dp),
            verticalArrangement = Arrangement.spacedBy(14.dp)
        ) {
            Row(
                modifier = Modifier.fillMaxWidth(),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(12.dp)
            ) {
                Box(
                    contentAlignment = Alignment.Center,
                    modifier = Modifier
                        .size(44.dp)
                        .background(
                            color = when {
                                state.isReady -> WorkshopColors.StatusEmeraldTint
                                state.isScanning || state.isLinked -> WorkshopColors.TechBlueTint
                                else -> WorkshopColors.SurfaceMuted
                            },
                            shape = RoundedCornerShape(12.dp)
                        )
                ) {
                    Icon(
                        imageVector = if (state.isScanning) {
                            Icons.AutoMirrored.Outlined.BluetoothSearching
                        } else {
                            Icons.Outlined.Bluetooth
                        },
                        contentDescription = null,
                        tint = when {
                            state.isReady -> WorkshopColors.StatusEmerald
                            state.isScanning || state.isLinked -> WorkshopColors.TechBlue
                            else -> WorkshopColors.InkSecondary
                        }
                    )
                }

                Column(modifier = Modifier.weight(1f)) {
                    Text(
                        text = if (state.isReady || state.isLinked) state.deviceName else "蓝牙打印机",
                        style = MaterialTheme.typography.titleMedium,
                        color = WorkshopColors.InkPrimary,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis
                    )
                    Text(
                        text = state.statusMessage,
                        style = MaterialTheme.typography.bodySmall,
                        color = WorkshopColors.InkSecondary,
                        modifier = Modifier.padding(top = 2.dp)
                    )
                }

                IconButton(
                    onClick = onOpenLog,
                    modifier = Modifier
                        .size(48.dp)
                        .testTag("connection_log_button")
                ) {
                    Icon(
                        imageVector = Icons.AutoMirrored.Outlined.Article,
                        contentDescription = stringResource(R.string.cd_connection_log),
                        tint = WorkshopColors.InkTertiary
                    )
                }
            }

            AnimatedVisibility(visible = state.isScanning) {
                LinearProgressIndicator(
                    progress = { state.scanProgress },
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(4.dp)
                        .clip(RoundedCornerShape(999.dp)),
                    color = WorkshopColors.TechBlue,
                    trackColor = WorkshopColors.TechBlueTint
                )
            }

            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                Button(
                    onClick = if (state.isScanning) onStopScan else onStartScan,
                    enabled = !state.isBusy,
                    shape = RoundedCornerShape(12.dp),
                    colors = ButtonDefaults.buttonColors(
                        containerColor = if (state.isScanning) WorkshopColors.InkPrimary else WorkshopColors.TechBlue
                    ),
                    modifier = Modifier
                        .weight(1.4f)
                        .height(48.dp)
                        .testTag("scan_button")
                ) {
                    Icon(
                        imageVector = if (state.isScanning) Icons.Outlined.Stop else Icons.Outlined.Search,
                        contentDescription = null,
                        modifier = Modifier.size(18.dp)
                    )
                    Spacer(Modifier.width(6.dp))
                    Text(
                        text = if (state.isScanning) "停止搜索" else "搜索打印机",
                        style = MaterialTheme.typography.labelLarge
                    )
                }

                OutlinedButton(
                    onClick = onDisconnect,
                    enabled = state.isReady || state.isLinked,
                    shape = RoundedCornerShape(12.dp),
                    border = BorderStroke(
                        1.dp,
                        if (state.isReady || state.isLinked) WorkshopColors.BorderStrong else WorkshopColors.BorderHairline
                    ),
                    modifier = Modifier
                        .weight(1f)
                        .height(48.dp)
                        .testTag("disconnect_button")
                ) {
                    Icon(
                        imageVector = Icons.Outlined.LinkOff,
                        contentDescription = null,
                        modifier = Modifier.size(17.dp)
                    )
                    Spacer(Modifier.width(4.dp))
                    Text("断开", style = MaterialTheme.typography.labelLarge)
                }
            }
        }
    }
}

@Composable
private fun DeviceFilterHeader(
    query: String,
    recentSearches: List<String>,
    showFavoritesOnly: Boolean,
    totalCount: Int,
    visibleCount: Int,
    onQueryChange: (String) -> Unit,
    onCommitSearch: (String) -> Unit,
    onSelectRecentSearch: (String) -> Unit,
    onClearRecentSearches: () -> Unit,
    onToggleShowFavoritesOnly: () -> Unit
) {
    val focusManager = LocalFocusManager.current
    var wasFocused by remember { mutableStateOf(false) }
    val favoriteFilterCd = stringResource(
        if (showFavoritesOnly) R.string.cd_show_all_devices else R.string.cd_show_favorites_only
    )

    Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
        Row(
            modifier = Modifier.fillMaxWidth(),
            horizontalArrangement = Arrangement.SpaceBetween,
            verticalAlignment = Alignment.CenterVertically
        ) {
            Text(
                text = if (showFavoritesOnly) "已收藏设备" else "附近设备",
                style = MaterialTheme.typography.titleSmall,
                color = WorkshopColors.InkPrimary
            )
            if (totalCount > 0) {
                Text(
                    text = if (visibleCount == totalCount) "共 $totalCount 台" else "$visibleCount / $totalCount 台",
                    style = MaterialTheme.typography.bodySmall,
                    color = WorkshopColors.InkSecondary
                )
            }
        }

        Row(
            modifier = Modifier.fillMaxWidth(),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(10.dp)
        ) {
            OutlinedTextField(
                value = query,
                onValueChange = onQueryChange,
                singleLine = true,
                keyboardOptions = KeyboardOptions(imeAction = ImeAction.Search),
                keyboardActions = KeyboardActions(
                    onSearch = {
                        onCommitSearch(query)
                        focusManager.clearFocus()
                    }
                ),
                placeholder = {
                    Text(
                        text = "搜索设备名称或地址",
                        style = MaterialTheme.typography.bodyMedium,
                        color = WorkshopColors.InkTertiary
                    )
                },
                leadingIcon = {
                    Icon(
                        imageVector = Icons.Outlined.Search,
                        contentDescription = null,
                        tint = WorkshopColors.InkTertiary,
                        modifier = Modifier.size(20.dp)
                    )
                },
                trailingIcon = {
                    if (query.isNotEmpty()) {
                        IconButton(onClick = { onQueryChange("") }) {
                            Icon(
                                imageVector = Icons.Outlined.Close,
                                contentDescription = stringResource(R.string.cd_clear_search),
                                tint = WorkshopColors.InkSecondary,
                                modifier = Modifier.size(18.dp)
                            )
                        }
                    }
                },
                shape = RoundedCornerShape(14.dp),
                colors = OutlinedTextFieldDefaults.colors(
                    focusedContainerColor = WorkshopColors.SurfacePure,
                    unfocusedContainerColor = WorkshopColors.SurfacePure,
                    focusedBorderColor = WorkshopColors.TechBlue,
                    unfocusedBorderColor = WorkshopColors.BorderHairline
                ),
                modifier = Modifier
                    .weight(1f)
                    .onFocusChanged { focusState ->
                        if (wasFocused && !focusState.isFocused && query.isNotBlank()) {
                            onCommitSearch(query)
                        }
                        wasFocused = focusState.isFocused
                    }
                    .testTag("device_search_input")
            )

            // 仅用星标符号与位置引导：紧贴搜索框右侧，切换是否仅显示已收藏设备
            Surface(
                onClick = onToggleShowFavoritesOnly,
                color = if (showFavoritesOnly) WorkshopColors.StatusAmberTint else WorkshopColors.SurfacePure,
                shape = RoundedCornerShape(14.dp),
                border = BorderStroke(
                    width = if (showFavoritesOnly) 1.5.dp else 1.dp,
                    color = if (showFavoritesOnly) WorkshopColors.StatusAmber else WorkshopColors.BorderHairline
                ),
                modifier = Modifier
                    .size(56.dp)
                    .semantics { contentDescription = favoriteFilterCd }
                    .testTag("toggle_favorites_filter_button")
            ) {
                Box(contentAlignment = Alignment.Center) {
                    Icon(
                        imageVector = if (showFavoritesOnly) Icons.Filled.Star else Icons.Outlined.StarBorder,
                        contentDescription = null,
                        tint = if (showFavoritesOnly) WorkshopColors.StatusAmber else WorkshopColors.InkSecondary,
                        modifier = Modifier.size(24.dp)
                    )
                }
            }
        }

        AnimatedVisibility(visible = recentSearches.isNotEmpty()) {
            Row(
                modifier = Modifier.fillMaxWidth(),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                LazyRow(
                    modifier = Modifier.weight(1f),
                    horizontalArrangement = Arrangement.spacedBy(8.dp)
                ) {
                    items(items = recentSearches, key = { it }) { term ->
                        val isSelected = query.trim().equals(term, ignoreCase = true)
                        Surface(
                            onClick = {
                                onSelectRecentSearch(term)
                                focusManager.clearFocus()
                            },
                            color = if (isSelected) WorkshopColors.TechBlueTint else WorkshopColors.SurfacePure,
                            shape = RoundedCornerShape(999.dp),
                            border = BorderStroke(
                                1.dp,
                                if (isSelected) WorkshopColors.TechBlueBorder else WorkshopColors.BorderHairline
                            ),
                            modifier = Modifier.testTag("recent_search_chip")
                        ) {
                            Row(
                                modifier = Modifier.padding(horizontal = 10.dp, vertical = 7.dp),
                                verticalAlignment = Alignment.CenterVertically,
                                horizontalArrangement = Arrangement.spacedBy(4.dp)
                            ) {
                                Icon(
                                    imageVector = Icons.Outlined.History,
                                    contentDescription = null,
                                    tint = if (isSelected) WorkshopColors.TechBlue else WorkshopColors.InkTertiary,
                                    modifier = Modifier.size(14.dp)
                                )
                                Text(
                                    text = term,
                                    style = MaterialTheme.typography.bodySmall.copy(
                                        fontWeight = if (isSelected) FontWeight.SemiBold else FontWeight.Normal
                                    ),
                                    color = if (isSelected) WorkshopColors.TechBlueDark else WorkshopColors.InkSecondary,
                                    maxLines = 1,
                                    overflow = TextOverflow.Ellipsis
                                )
                            }
                        }
                    }
                }

                val clearHistoryCd = stringResource(R.string.cd_clear_search_history)
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(2.dp),
                    modifier = Modifier
                        .clip(RoundedCornerShape(10.dp))
                        .clickable(
                            role = Role.Button,
                            onClickLabel = clearHistoryCd,
                            onClick = onClearRecentSearches
                        )
                        .padding(horizontal = 8.dp, vertical = 8.dp)
                        .testTag("clear_search_history_button")
                ) {
                    Icon(
                        imageVector = Icons.Outlined.DeleteOutline,
                        contentDescription = clearHistoryCd,
                        tint = WorkshopColors.InkTertiary,
                        modifier = Modifier.size(16.dp)
                    )
                    Text(
                        text = "清空",
                        style = MaterialTheme.typography.labelMedium,
                        color = WorkshopColors.InkSecondary
                    )
                }
            }
        }
    }
}

@OptIn(ExperimentalLayoutApi::class)
@Composable
private fun DeviceRowCard(
    device: BlePrinter.ScanDevice,
    isConnected: Boolean,
    isFavorite: Boolean,
    isPreviouslyConnected: Boolean,
    enabled: Boolean,
    onToggleFavorite: () -> Unit,
    onConnect: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(14.dp),
        border = BorderStroke(
            width = if (isConnected) 1.5.dp else 1.dp,
            color = if (isConnected) WorkshopColors.StatusEmerald else WorkshopColors.BorderHairline
        ),
        modifier = Modifier
            .fillMaxWidth()
            .testTag("device_item_card")
    ) {
        Row(
            modifier = Modifier
                .fillMaxWidth()
                .padding(start = 12.dp, end = 12.dp, top = 11.dp, bottom = 11.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(10.dp)
        ) {
            SignalBars(rssi = device.rssi)

            Column(modifier = Modifier.weight(1f)) {
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(6.dp)
                ) {
                    Text(
                        text = device.name,
                        style = MaterialTheme.typography.titleSmall.copy(fontSize = 15.sp),
                        color = WorkshopColors.InkPrimary,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        modifier = Modifier.weight(1f, fill = false)
                    )
                    if (isPreviouslyConnected && !isConnected) {
                        Surface(
                            color = WorkshopColors.TechBlueTint,
                            shape = RoundedCornerShape(6.dp)
                        ) {
                            Text(
                                text = "曾连接",
                                style = MaterialTheme.typography.labelSmall.copy(
                                    fontFamily = MaterialTheme.typography.labelMedium.fontFamily,
                                    fontSize = 10.sp
                                ),
                                color = WorkshopColors.TechBlueDark,
                                modifier = Modifier.padding(horizontal = 5.dp, vertical = 2.dp)
                            )
                        }
                    }
                }

                FlowRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    verticalArrangement = Arrangement.spacedBy(2.dp),
                    modifier = Modifier.padding(top = 3.dp)
                ) {
                    Text(
                        text = device.address,
                        style = MaterialTheme.typography.labelSmall.copy(
                            fontFamily = MonoFontFamily,
                            fontSize = 11.5.sp
                        ),
                        color = WorkshopColors.InkSecondary,
                        maxLines = 1
                    )
                    Text(
                        text = "${device.rssi} dBm",
                        style = MaterialTheme.typography.labelSmall.copy(
                            fontFamily = MonoFontFamily,
                            fontSize = 11.5.sp,
                            fontWeight = FontWeight.SemiBold
                        ),
                        color = signalColor(device.rssi),
                        maxLines = 1
                    )
                }
            }

            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(2.dp)
            ) {
                IconButton(
                    onClick = onToggleFavorite,
                    modifier = Modifier
                        .size(44.dp)
                        .testTag("favorite_device_button")
                ) {
                    Icon(
                        imageVector = if (isFavorite) Icons.Filled.Star else Icons.Outlined.StarBorder,
                        contentDescription = stringResource(
                            if (isFavorite) R.string.cd_remove_favorite else R.string.cd_add_favorite
                        ),
                        tint = if (isFavorite) WorkshopColors.StatusAmber else WorkshopColors.InkTertiary,
                        modifier = Modifier.size(22.dp)
                    )
                }

                if (isConnected) {
                    Surface(
                        color = WorkshopColors.StatusEmeraldTint,
                        border = BorderStroke(1.dp, WorkshopColors.StatusEmeraldBorder),
                        shape = RoundedCornerShape(10.dp)
                    ) {
                        Text(
                            text = "已连接",
                            style = MaterialTheme.typography.labelMedium.copy(fontWeight = FontWeight.SemiBold),
                            color = WorkshopColors.StatusEmerald,
                            modifier = Modifier.padding(horizontal = 11.dp, vertical = 8.dp)
                        )
                    }
                } else {
                    Button(
                        onClick = onConnect,
                        enabled = enabled,
                        shape = RoundedCornerShape(10.dp),
                        contentPadding = PaddingValues(horizontal = 14.dp, vertical = 0.dp),
                        colors = ButtonDefaults.buttonColors(
                            containerColor = WorkshopColors.TechBlueTint,
                            contentColor = WorkshopColors.TechBlueDark
                        ),
                        modifier = Modifier
                            .height(40.dp)
                            .testTag("connect_device_button")
                    ) {
                        Text("连接", style = MaterialTheme.typography.labelLarge)
                    }
                }
            }
        }
    }
}

@OptIn(ExperimentalLayoutApi::class)
@Composable
private fun OfflineFavoriteRowCard(
    favorite: FavoriteDevice,
    isConnected: Boolean,
    isPreviouslyConnected: Boolean,
    enabled: Boolean,
    onRemoveFavorite: () -> Unit,
    onConnect: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(14.dp),
        border = BorderStroke(
            width = if (isConnected) 1.5.dp else 1.dp,
            color = if (isConnected) WorkshopColors.StatusEmerald else WorkshopColors.BorderHairline
        ),
        modifier = Modifier
            .fillMaxWidth()
            .testTag("offline_favorite_card")
    ) {
        Row(
            modifier = Modifier
                .fillMaxWidth()
                .padding(start = 12.dp, end = 12.dp, top = 11.dp, bottom = 11.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(10.dp)
        ) {
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .size(38.dp)
                    .background(WorkshopColors.SurfaceSubtle, RoundedCornerShape(10.dp))
            ) {
                Icon(
                    imageVector = Icons.Outlined.Bluetooth,
                    contentDescription = null,
                    tint = WorkshopColors.InkTertiary,
                    modifier = Modifier.size(18.dp)
                )
            }

            Column(modifier = Modifier.weight(1f)) {
                Row(
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(6.dp)
                ) {
                    Text(
                        text = favorite.lastKnownName,
                        style = MaterialTheme.typography.titleSmall.copy(fontSize = 15.sp),
                        color = WorkshopColors.InkPrimary,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        modifier = Modifier.weight(1f, fill = false)
                    )
                    if (isPreviouslyConnected && !isConnected) {
                        Surface(
                            color = WorkshopColors.TechBlueTint,
                            shape = RoundedCornerShape(6.dp)
                        ) {
                            Text(
                                text = "曾连接",
                                style = MaterialTheme.typography.labelSmall.copy(
                                    fontFamily = MaterialTheme.typography.labelMedium.fontFamily,
                                    fontSize = 10.sp
                                ),
                                color = WorkshopColors.TechBlueDark,
                                modifier = Modifier.padding(horizontal = 5.dp, vertical = 2.dp)
                            )
                        }
                    }
                }

                FlowRow(
                    horizontalArrangement = Arrangement.spacedBy(8.dp),
                    verticalArrangement = Arrangement.spacedBy(2.dp),
                    modifier = Modifier.padding(top = 3.dp)
                ) {
                    Text(
                        text = favorite.address,
                        style = MaterialTheme.typography.labelSmall.copy(
                            fontFamily = MonoFontFamily,
                            fontSize = 11.5.sp
                        ),
                        color = WorkshopColors.InkSecondary,
                        maxLines = 1
                    )
                    Text(
                        text = "未扫描到",
                        style = MaterialTheme.typography.bodySmall.copy(fontSize = 11.sp),
                        color = WorkshopColors.InkTertiary,
                        maxLines = 1
                    )
                }
            }

            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(2.dp)
            ) {
                IconButton(
                    onClick = onRemoveFavorite,
                    modifier = Modifier
                        .size(44.dp)
                        .testTag("favorite_device_button")
                ) {
                    Icon(
                        imageVector = Icons.Filled.Star,
                        contentDescription = stringResource(R.string.cd_remove_favorite),
                        tint = WorkshopColors.StatusAmber,
                        modifier = Modifier.size(22.dp)
                    )
                }

                if (isConnected) {
                    Surface(
                        color = WorkshopColors.StatusEmeraldTint,
                        border = BorderStroke(1.dp, WorkshopColors.StatusEmeraldBorder),
                        shape = RoundedCornerShape(10.dp)
                    ) {
                        Text(
                            text = "已连接",
                            style = MaterialTheme.typography.labelMedium.copy(fontWeight = FontWeight.SemiBold),
                            color = WorkshopColors.StatusEmerald,
                            modifier = Modifier.padding(horizontal = 11.dp, vertical = 8.dp)
                        )
                    }
                } else {
                    Button(
                        onClick = onConnect,
                        enabled = enabled,
                        shape = RoundedCornerShape(10.dp),
                        contentPadding = PaddingValues(horizontal = 14.dp, vertical = 0.dp),
                        colors = ButtonDefaults.buttonColors(
                            containerColor = WorkshopColors.TechBlueTint,
                            contentColor = WorkshopColors.TechBlueDark
                        ),
                        modifier = Modifier
                            .height(40.dp)
                            .testTag("connect_favorite_button")
                    ) {
                        Text("连接", style = MaterialTheme.typography.labelLarge)
                    }
                }
            }
        }
    }
}

@Composable
private fun SignalBars(rssi: Int) {
    val activeBars = when {
        rssi >= -60 -> 4
        rssi >= -72 -> 3
        rssi >= -85 -> 2
        else -> 1
    }
    val activeColor = signalColor(rssi)
    val mutedColor = WorkshopColors.BorderHairline

    Box(
        contentAlignment = Alignment.Center,
        modifier = Modifier
            .size(38.dp)
            .background(WorkshopColors.SurfaceSubtle, RoundedCornerShape(10.dp))
    ) {
        Canvas(modifier = Modifier.size(width = 18.dp, height = 16.dp)) {
            val barWidth = size.width / 7f
            val gap = barWidth
            for (i in 0 until 4) {
                val barHeight = size.height * ((i + 1) / 4f)
                val x = i * (barWidth + gap)
                val y = size.height - barHeight
                drawRoundRect(
                    color = if (i < activeBars) activeColor else mutedColor,
                    topLeft = Offset(x, y),
                    size = Size(barWidth, barHeight),
                    cornerRadius = CornerRadius(barWidth / 2f, barWidth / 2f)
                )
            }
        }
    }
}

private fun signalColor(rssi: Int): Color = when {
    rssi >= -68 -> WorkshopColors.StatusEmerald
    rssi >= -82 -> WorkshopColors.TechBlue
    else -> WorkshopColors.StatusAmber
}

@Composable
private fun EmptyDevicesCard(
    showFavoritesOnly: Boolean,
    hasAnyFavorites: Boolean,
    hasAnyDevices: Boolean,
    isScanning: Boolean
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(16.dp),
        border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(
            modifier = Modifier
                .fillMaxWidth()
                .padding(horizontal = 24.dp, vertical = 28.dp),
            horizontalAlignment = Alignment.CenterHorizontally,
            verticalArrangement = Arrangement.spacedBy(6.dp)
        ) {
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .size(46.dp)
                    .background(
                        if (showFavoritesOnly) WorkshopColors.StatusAmberTint else WorkshopColors.SurfaceMuted,
                        CircleShape
                    )
            ) {
                Icon(
                    imageVector = if (showFavoritesOnly) {
                        Icons.Outlined.StarBorder
                    } else {
                        Icons.AutoMirrored.Outlined.BluetoothSearching
                    },
                    contentDescription = null,
                    tint = if (showFavoritesOnly) WorkshopColors.StatusAmber else WorkshopColors.InkSecondary
                )
            }
            Text(
                text = when {
                    showFavoritesOnly && !hasAnyFavorites -> "暂无收藏设备"
                    showFavoritesOnly -> "未找到匹配的收藏设备"
                    isScanning -> "正在搜索附近打印机…"
                    hasAnyDevices -> "未找到匹配的设备"
                    else -> "暂无发现的设备"
                },
                style = MaterialTheme.typography.titleSmall,
                color = WorkshopColors.InkPrimary
            )
            Text(
                text = when {
                    showFavoritesOnly && !hasAnyFavorites -> "点击设备右侧星标即可按地址收藏常用打印机"
                    showFavoritesOnly -> "可更换关键词或清空搜索条件"
                    isScanning -> "请确保打印机已开机"
                    hasAnyDevices -> "可更换关键词或清空搜索"
                    else -> "请开启打印机电源后点击「搜索打印机」"
                },
                style = MaterialTheme.typography.bodySmall,
                color = WorkshopColors.InkSecondary
            )
        }
    }
}

@Composable
private fun MotorControlCard(
    state: WorkshopUiState,
    onSelectRows: (Int) -> Unit,
    onFeedForward: () -> Unit,
    onFeedReverse: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(18.dp),
        border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(
            modifier = Modifier.padding(16.dp),
            verticalArrangement = Arrangement.spacedBy(12.dp)
        ) {
            Text(
                text = "走纸与退纸",
                style = MaterialTheme.typography.titleSmall,
                color = WorkshopColors.InkPrimary
            )

            PaperStepSelector(
                selectedRows = state.paperRows,
                onSelectRows = onSelectRows
            )

            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                OutlinedButton(
                    onClick = onFeedReverse,
                    enabled = state.isReady && !state.isBusy,
                    shape = RoundedCornerShape(12.dp),
                    modifier = Modifier
                        .weight(1f)
                        .height(48.dp)
                        .testTag("connect_reverse_feed_button")
                ) {
                    Icon(Icons.Outlined.KeyboardArrowUp, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(4.dp))
                    Text("退纸", style = MaterialTheme.typography.labelLarge)
                }

                Button(
                    onClick = onFeedForward,
                    enabled = state.isReady && !state.isBusy,
                    shape = RoundedCornerShape(12.dp),
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.InkPrimary),
                    modifier = Modifier
                        .weight(1f)
                        .height(48.dp)
                        .testTag("connect_forward_feed_button")
                ) {
                    Icon(Icons.Outlined.KeyboardArrowDown, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(4.dp))
                    Text("走纸", style = MaterialTheme.typography.labelLarge)
                }
            }
        }
    }
}
