package cn.cms.printer.ui.components

import android.content.ClipData
import android.content.ClipboardManager
import androidx.compose.animation.AnimatedVisibility
import androidx.compose.animation.core.RepeatMode
import androidx.compose.animation.core.animateFloat
import androidx.compose.animation.core.infiniteRepeatable
import androidx.compose.animation.core.rememberInfiniteTransition
import androidx.compose.animation.core.tween
import androidx.compose.animation.expandVertically
import androidx.compose.animation.fadeIn
import androidx.compose.animation.fadeOut
import androidx.compose.animation.shrinkVertically
import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.statusBarsPadding
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.outlined.Article
import androidx.compose.material.icons.outlined.BluetoothConnected
import androidx.compose.material.icons.outlined.CheckCircle
import androidx.compose.material.icons.outlined.ContentCopy
import androidx.compose.material.icons.outlined.ErrorOutline
import androidx.compose.material.icons.outlined.Info
import androidx.compose.material.icons.outlined.KeyboardArrowDown
import androidx.compose.material.icons.outlined.KeyboardArrowUp
import androidx.compose.material.icons.outlined.LinkOff
import androidx.compose.material.icons.outlined.SwapVert
import androidx.compose.material.icons.outlined.WarningAmber
import androidx.compose.material3.AlertDialog
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.LinearProgressIndicator
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.ModalBottomSheet
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.material3.rememberModalBottomSheetState
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.alpha
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.platform.LocalContext
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import cn.cms.printer.R
import cn.cms.printer.ui.theme.MonoFontFamily
import cn.cms.printer.ui.theme.WorkshopColors
import cn.cms.printer.viewmodel.JobOutcomeType
import cn.cms.printer.viewmodel.JobResultDialog
import cn.cms.printer.viewmodel.WorkshopUiState

private val PAPER_STEP_OPTIONS = listOf(
    8 to "1mm",
    24 to "3mm",
    48 to "6mm",
    96 to "12mm",
    192 to "24mm"
)

/** 顶部常驻栏：简洁标题 + 连接状态胶囊 + 快捷走纸入口。 */
@Composable
fun WorkshopTopBar(
    state: WorkshopUiState,
    onStatusPillClick: () -> Unit,
    onQuickFeedClick: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shadowElevation = 0.dp,
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(modifier = Modifier.statusBarsPadding()) {
            Row(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(horizontal = 16.dp, vertical = 10.dp),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                Text(
                    text = stringResource(R.string.app_name),
                    style = MaterialTheme.typography.titleMedium.copy(
                        fontWeight = FontWeight.Bold,
                        fontSize = 17.sp
                    ),
                    color = WorkshopColors.InkPrimary,
                    maxLines = 1,
                    overflow = TextOverflow.Ellipsis,
                    modifier = Modifier.weight(1f)
                )

                ConnectionStatusPill(
                    state = state,
                    onClick = onStatusPillClick
                )

                Surface(
                    shape = CircleShape,
                    color = if (state.isReady) WorkshopColors.TechBlueTint else WorkshopColors.SurfaceSubtle,
                    border = BorderStroke(
                        1.dp,
                        if (state.isReady) WorkshopColors.TechBlueBorder else WorkshopColors.BorderHairline
                    )
                ) {
                    IconButton(
                        onClick = onQuickFeedClick,
                        modifier = Modifier
                            .size(48.dp)
                            .testTag("quick_feed_button")
                    ) {
                        Icon(
                            imageVector = Icons.Outlined.SwapVert,
                            contentDescription = stringResource(R.string.cd_quick_feed),
                            tint = if (state.isReady) WorkshopColors.TechBlue else WorkshopColors.InkSecondary,
                            modifier = Modifier.size(20.dp)
                        )
                    }
                }
            }
            HorizontalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)
        }
    }
}

@Composable
private fun ConnectionStatusPill(
    state: WorkshopUiState,
    onClick: () -> Unit
) {
    val transition = rememberInfiniteTransition(label = "status_pulse")
    val pulseAlpha by transition.animateFloat(
        initialValue = 1f,
        targetValue = 0.25f,
        animationSpec = infiniteRepeatable(
            animation = tween(700),
            repeatMode = RepeatMode.Reverse
        ),
        label = "pulse_alpha"
    )

    val isConnecting = !state.isReady && state.isLinked
    val dotColor = when {
        state.isReady -> WorkshopColors.StatusEmerald
        isConnecting || state.isScanning -> WorkshopColors.TechBlue
        else -> WorkshopColors.InkTertiary
    }
    val bgColor = when {
        state.isReady -> WorkshopColors.StatusEmeraldTint
        isConnecting || state.isScanning -> WorkshopColors.TechBlueTint
        else -> WorkshopColors.SurfaceSubtle
    }
    val borderColor = when {
        state.isReady -> WorkshopColors.StatusEmeraldBorder
        isConnecting || state.isScanning -> WorkshopColors.TechBlueBorder
        else -> WorkshopColors.BorderHairline
    }
    val textColor = when {
        state.isReady -> WorkshopColors.StatusEmerald
        isConnecting || state.isScanning -> WorkshopColors.TechBlueDark
        else -> WorkshopColors.InkSecondary
    }

    val label = when {
        state.isReady -> state.deviceName
        isConnecting -> "连接中"
        state.isScanning -> "搜索中"
        else -> "未连接"
    }

    Surface(
        shape = RoundedCornerShape(999.dp),
        color = bgColor,
        border = BorderStroke(1.dp, borderColor),
        modifier = Modifier
            .heightIn(min = 40.dp)
            .clip(RoundedCornerShape(999.dp))
            .clickable(onClick = onClick)
            .testTag("connection_status_pill")
    ) {
        Row(
            modifier = Modifier.padding(horizontal = 12.dp, vertical = 8.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(6.dp)
        ) {
            Box(
                modifier = Modifier
                    .size(8.dp)
                    .alpha(if (isConnecting || state.isScanning) pulseAlpha else 1f)
                    .background(dotColor, CircleShape)
            )
            Text(
                text = label,
                style = MaterialTheme.typography.labelMedium.copy(fontWeight = FontWeight.SemiBold),
                color = textColor,
                maxLines = 1,
                overflow = TextOverflow.Ellipsis
            )
        }
    }
}

/** 全局打印/走纸进度悬浮条。 */
@Composable
fun GlobalProgressBanner(
    state: WorkshopUiState,
    onCancel: () -> Unit
) {
    AnimatedVisibility(
        visible = state.activeTaskName != null,
        enter = expandVertically() + fadeIn(),
        exit = shrinkVertically() + fadeOut()
    ) {
        val total = state.progressTotal.coerceAtLeast(1)
        val fraction = (state.progressDone.toFloat() / total.toFloat()).coerceIn(0f, 1f)
        val percent = (fraction * 100f).toInt().coerceIn(0, 100)

        Surface(
            color = WorkshopColors.InkPrimary,
            modifier = Modifier.fillMaxWidth()
        ) {
            Column(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(horizontal = 16.dp, vertical = 12.dp),
                verticalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                Row(
                    modifier = Modifier.fillMaxWidth(),
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    Column(modifier = Modifier.weight(1f)) {
                        Text(
                            text = if (state.isCancelling) {
                                "正在取消…"
                            } else {
                                "正在${state.activeTaskName ?: "执行"} · $percent%"
                            },
                            style = MaterialTheme.typography.titleSmall,
                            color = Color.White
                        )
                        Text(
                            text = "请保持应用在前台",
                            style = MaterialTheme.typography.bodySmall,
                            color = WorkshopColors.InkTertiary,
                            modifier = Modifier.padding(top = 2.dp)
                        )
                    }

                    TextButton(
                        onClick = onCancel,
                        enabled = !state.isCancelling,
                        colors = ButtonDefaults.textButtonColors(contentColor = Color(0xFFFCA5A5)),
                        modifier = Modifier.testTag("cancel_print_button")
                    ) {
                        Text("取消", fontWeight = FontWeight.SemiBold)
                    }
                }

                LinearProgressIndicator(
                    progress = { fraction },
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(5.dp)
                        .clip(RoundedCornerShape(999.dp)),
                    color = WorkshopColors.TechBlue,
                    trackColor = Color.White.copy(alpha = 0.16f)
                )
            }
        }
    }
}

/** 全局快捷走纸与退纸半屏抽屉。 */
@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun QuickPaperFeedSheet(
    state: WorkshopUiState,
    onDismiss: () -> Unit,
    onSelectRows: (Int) -> Unit,
    onFeedForward: () -> Unit,
    onFeedReverse: () -> Unit,
    onGoConnect: () -> Unit
) {
    val sheetState = rememberModalBottomSheetState(skipPartiallyExpanded = true)
    ModalBottomSheet(
        onDismissRequest = onDismiss,
        sheetState = sheetState,
        containerColor = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(topStart = 24.dp, topEnd = 24.dp)
    ) {
        Column(
            modifier = Modifier
                .fillMaxWidth()
                .navigationBarsPadding()
                .padding(horizontal = 20.dp)
                .padding(bottom = 24.dp),
            verticalArrangement = Arrangement.spacedBy(16.dp)
        ) {
            Text(
                text = "走纸控制",
                style = MaterialTheme.typography.titleLarge,
                color = WorkshopColors.InkPrimary
            )

            PaperStepSelector(
                selectedRows = state.paperRows,
                onSelectRows = onSelectRows
            )

            if (!state.isReady) {
                Surface(
                    color = WorkshopColors.StatusAmberTint,
                    border = BorderStroke(1.dp, WorkshopColors.StatusAmberBorder),
                    shape = RoundedCornerShape(12.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Row(
                        modifier = Modifier
                            .fillMaxWidth()
                            .padding(horizontal = 14.dp, vertical = 10.dp),
                        verticalAlignment = Alignment.CenterVertically,
                        horizontalArrangement = Arrangement.SpaceBetween
                    ) {
                        Text(
                            text = "尚未连接打印机",
                            style = MaterialTheme.typography.bodySmall,
                            color = WorkshopColors.StatusAmber
                        )
                        TextButton(
                            onClick = onGoConnect,
                            contentPadding = PaddingValues(horizontal = 8.dp, vertical = 4.dp)
                        ) {
                            Text("去连接", fontWeight = FontWeight.SemiBold)
                        }
                    }
                }
            }

            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.spacedBy(12.dp)
            ) {
                OutlinedButton(
                    onClick = onFeedReverse,
                    enabled = state.isReady && !state.isBusy,
                    shape = RoundedCornerShape(14.dp),
                    border = BorderStroke(
                        1.dp,
                        if (state.isReady && !state.isBusy) WorkshopColors.BorderStrong else WorkshopColors.BorderHairline
                    ),
                    modifier = Modifier
                        .weight(1f)
                        .height(52.dp)
                        .testTag("sheet_reverse_feed_button")
                ) {
                    Icon(
                        imageVector = Icons.Outlined.KeyboardArrowUp,
                        contentDescription = null,
                        modifier = Modifier.size(20.dp)
                    )
                    Spacer(Modifier.width(6.dp))
                    Text("退纸", style = MaterialTheme.typography.labelLarge)
                }

                Button(
                    onClick = onFeedForward,
                    enabled = state.isReady && !state.isBusy,
                    shape = RoundedCornerShape(14.dp),
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue),
                    modifier = Modifier
                        .weight(1f)
                        .height(52.dp)
                        .testTag("sheet_forward_feed_button")
                ) {
                    Icon(
                        imageVector = Icons.Outlined.KeyboardArrowDown,
                        contentDescription = null,
                        modifier = Modifier.size(20.dp)
                    )
                    Spacer(Modifier.width(6.dp))
                    Text("走纸", style = MaterialTheme.typography.labelLarge)
                }
            }
        }
    }
}

@Composable
fun PaperStepSelector(
    selectedRows: Int,
    onSelectRows: (Int) -> Unit,
    modifier: Modifier = Modifier
) {
    Row(
        modifier = modifier
            .fillMaxWidth()
            .background(WorkshopColors.SurfaceMuted, RoundedCornerShape(12.dp))
            .padding(4.dp),
        horizontalArrangement = Arrangement.spacedBy(4.dp)
    ) {
        PAPER_STEP_OPTIONS.forEach { (rows, label) ->
            val selected = rows == selectedRows
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .weight(1f)
                    .height(42.dp)
                    .clip(RoundedCornerShape(9.dp))
                    .background(if (selected) WorkshopColors.SurfacePure else Color.Transparent)
                    .border(
                        width = if (selected) 1.dp else 0.dp,
                        color = if (selected) WorkshopColors.BorderHairline else Color.Transparent,
                        shape = RoundedCornerShape(9.dp)
                    )
                    .clickable { onSelectRows(rows) }
                    .testTag("paper_step_$rows")
            ) {
                Text(
                    text = label,
                    style = MaterialTheme.typography.labelMedium.copy(
                        fontWeight = if (selected) FontWeight.Bold else FontWeight.Medium
                    ),
                    color = if (selected) WorkshopColors.TechBlue else WorkshopColors.InkSecondary
                )
            }
        }
    }
}

/** 顶部连接状态胶囊点击后弹出的连接详情抽屉。 */
@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun ConnectionDetailSheet(
    state: WorkshopUiState,
    onDismiss: () -> Unit,
    onOpenLog: () -> Unit,
    onDisconnect: () -> Unit,
    onGoConnectTab: () -> Unit
) {
    val sheetState = rememberModalBottomSheetState(skipPartiallyExpanded = true)
    ModalBottomSheet(
        onDismissRequest = onDismiss,
        sheetState = sheetState,
        containerColor = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(topStart = 24.dp, topEnd = 24.dp)
    ) {
        Column(
            modifier = Modifier
                .fillMaxWidth()
                .navigationBarsPadding()
                .padding(horizontal = 20.dp)
                .padding(bottom = 24.dp),
            verticalArrangement = Arrangement.spacedBy(16.dp)
        ) {
            Row(
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(12.dp)
            ) {
                Box(
                    contentAlignment = Alignment.Center,
                    modifier = Modifier
                        .size(44.dp)
                        .background(
                            if (state.isReady) WorkshopColors.StatusEmeraldTint else WorkshopColors.SurfaceMuted,
                            RoundedCornerShape(12.dp)
                        )
                ) {
                    Icon(
                        imageVector = Icons.Outlined.BluetoothConnected,
                        contentDescription = null,
                        tint = if (state.isReady) WorkshopColors.StatusEmerald else WorkshopColors.InkSecondary
                    )
                }
                Column(modifier = Modifier.weight(1f)) {
                    Text(
                        text = if (state.isReady || state.isLinked) state.deviceName else "未连接打印机",
                        style = MaterialTheme.typography.titleMedium,
                        color = WorkshopColors.InkPrimary
                    )
                    Text(
                        text = if (state.isReady) "打印机已就绪" else state.statusMessage,
                        style = MaterialTheme.typography.bodySmall,
                        color = WorkshopColors.InkSecondary
                    )
                }
            }

            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                OutlinedButton(
                    onClick = onOpenLog,
                    shape = RoundedCornerShape(12.dp),
                    modifier = Modifier
                        .weight(1f)
                        .height(48.dp)
                        .testTag("detail_open_log_button")
                ) {
                    Icon(Icons.Outlined.Article, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(6.dp))
                    Text("诊断日志")
                }

                if (state.isReady || state.isLinked) {
                    Button(
                        onClick = onDisconnect,
                        shape = RoundedCornerShape(12.dp),
                        colors = ButtonDefaults.buttonColors(
                            containerColor = WorkshopColors.StatusCrimsonTint,
                            contentColor = WorkshopColors.StatusCrimson
                        ),
                        modifier = Modifier
                            .weight(1f)
                            .height(48.dp)
                            .testTag("detail_disconnect_button")
                    ) {
                        Icon(Icons.Outlined.LinkOff, contentDescription = null, modifier = Modifier.size(18.dp))
                        Spacer(Modifier.width(6.dp))
                        Text("断开连接")
                    }
                } else {
                    Button(
                        onClick = onGoConnectTab,
                        shape = RoundedCornerShape(12.dp),
                        colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue),
                        modifier = Modifier
                            .weight(1f)
                            .height(48.dp)
                            .testTag("detail_go_connect_button")
                    ) {
                        Text("连接打印机")
                    }
                }
            }
        }
    }
}

/** 诊断日志弹窗（仅在主动点击日志按钮时展示）。 */
@Composable
fun ConnectionLogDialog(
    log: String,
    onDismiss: () -> Unit,
    onCopied: () -> Unit
) {
    val context = LocalContext.current
    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = WorkshopColors.SurfacePure,
        title = {
            Text(
                text = "连接日志",
                style = MaterialTheme.typography.titleMedium
            )
        },
        text = {
            Surface(
                color = WorkshopColors.SurfaceSubtle,
                border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
                shape = RoundedCornerShape(12.dp),
                modifier = Modifier
                    .fillMaxWidth()
                    .heightIn(min = 100.dp, max = 360.dp)
            ) {
                Text(
                    text = log.ifBlank { "暂无连接记录" },
                    style = MaterialTheme.typography.labelSmall.copy(
                        fontFamily = MonoFontFamily,
                        fontSize = 11.sp,
                        lineHeight = 17.sp
                    ),
                    color = WorkshopColors.InkPrimary,
                    modifier = Modifier
                        .verticalScroll(rememberScrollState())
                        .padding(12.dp)
                )
            }
        },
        dismissButton = {
            TextButton(
                onClick = {
                    val cm = context.getSystemService(ClipboardManager::class.java)
                    cm?.setPrimaryClip(ClipData.newPlainText("CMS 打印机连接日志", log))
                    onCopied()
                },
                enabled = log.isNotBlank(),
                modifier = Modifier.testTag("copy_log_button")
            ) {
                Icon(Icons.Outlined.ContentCopy, contentDescription = null, modifier = Modifier.size(16.dp))
                Spacer(Modifier.width(4.dp))
                Text("复制")
            }
        },
        confirmButton = {
            Button(
                onClick = onDismiss,
                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
            ) {
                Text("关闭")
            }
        }
    )
}

/** 任务完成 / 取消 / 拒绝 / 异常的结果弹窗。 */
@Composable
fun JobResultAlertDialog(
    result: JobResultDialog,
    onDismiss: () -> Unit
) {
    val (icon, tint, bg) = when (result.type) {
        JobOutcomeType.SUCCESS -> Triple(
            Icons.Outlined.CheckCircle,
            WorkshopColors.StatusEmerald,
            WorkshopColors.StatusEmeraldTint
        )
        JobOutcomeType.CANCELLED -> Triple(
            Icons.Outlined.Info,
            WorkshopColors.TechBlue,
            WorkshopColors.TechBlueTint
        )
        JobOutcomeType.MCU_ERROR -> Triple(
            Icons.Outlined.ErrorOutline,
            WorkshopColors.StatusCrimson,
            WorkshopColors.StatusCrimsonTint
        )
        JobOutcomeType.LINK_UNCERTAIN -> Triple(
            Icons.Outlined.WarningAmber,
            WorkshopColors.StatusAmber,
            WorkshopColors.StatusAmberTint
        )
    }

    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = WorkshopColors.SurfacePure,
        icon = {
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .size(48.dp)
                    .background(bg, CircleShape)
            ) {
                Icon(icon, contentDescription = null, tint = tint, modifier = Modifier.size(26.dp))
            }
        },
        title = {
            Text(text = result.title, style = MaterialTheme.typography.titleMedium)
        },
        text = {
            Text(
                text = result.message,
                style = MaterialTheme.typography.bodyMedium,
                color = WorkshopColors.InkSecondary
            )
        },
        confirmButton = {
            Button(
                onClick = onDismiss,
                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.InkPrimary)
            ) {
                Text("知道了")
            }
        }
    )
}

@Composable
fun AuthenticationPromptDialog(
    deviceName: String,
    onPair: () -> Unit,
    onDismiss: () -> Unit
) {
    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = WorkshopColors.SurfacePure,
        title = { Text("需要蓝牙配对", style = MaterialTheme.typography.titleMedium) },
        text = {
            Text(
                text = "请在系统弹窗中与「$deviceName」完成配对，完成后再点连接。",
                style = MaterialTheme.typography.bodyMedium,
                color = WorkshopColors.InkSecondary
            )
        },
        dismissButton = {
            TextButton(onClick = onDismiss) { Text("取消") }
        },
        confirmButton = {
            Button(
                onClick = onPair,
                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
            ) {
                Text("去配对")
            }
        }
    )
}
