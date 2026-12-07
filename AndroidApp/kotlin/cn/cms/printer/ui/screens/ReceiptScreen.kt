package cn.cms.printer.ui.screens

import androidx.compose.animation.AnimatedVisibility
import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.horizontalScroll
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.WindowInsets
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.ime
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.layout.widthIn
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.text.BasicTextField
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.automirrored.outlined.FormatAlignLeft
import androidx.compose.material.icons.automirrored.outlined.FormatAlignRight
import androidx.compose.material.icons.outlined.AccessTime
import androidx.compose.material.icons.outlined.BookmarkBorder
import androidx.compose.material.icons.outlined.FolderOpen
import androidx.compose.material.icons.outlined.FormatAlignCenter
import androidx.compose.material.icons.outlined.FormatBold
import androidx.compose.material.icons.outlined.HorizontalRule
import androidx.compose.material.icons.outlined.Print
import androidx.compose.material.icons.outlined.ShoppingBag
import androidx.compose.material.icons.outlined.ViewColumn
import androidx.compose.material.icons.outlined.WarningAmber
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.runtime.Composable
import androidx.compose.runtime.LaunchedEffect
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableFloatStateOf
import androidx.compose.runtime.mutableIntStateOf
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.SolidColor
import androidx.compose.ui.graphics.vector.ImageVector
import androidx.compose.ui.layout.onGloballyPositioned
import androidx.compose.ui.layout.onSizeChanged
import androidx.compose.ui.layout.positionInParent
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.TextLayoutResult
import androidx.compose.ui.text.TextStyle
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.TextFieldValue
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import cn.cms.printer.R
import cn.cms.printer.model.LineStyle
import cn.cms.printer.model.ReceiptCanvasVisualTransformation
import cn.cms.printer.ui.components.ItemRowInsertDialog
import cn.cms.printer.ui.components.KeyValueInsertDialog
import cn.cms.printer.ui.components.ReceiptPreviewCanvas
import cn.cms.printer.ui.theme.MonoFontFamily
import cn.cms.printer.ui.theme.WorkshopColors
import cn.cms.printer.viewmodel.ReceiptMode
import cn.cms.printer.viewmodel.WorkshopUiState
import kotlin.math.roundToInt

/**
 * 整页流式票据工作区：
 * - 精简纯净纸面编辑，无冗余技术标尺
 * - 光标自动滚动跟随，弹出键盘时始终保持当前编辑行清晰可见不被遮挡
 */
@Composable
fun ReceiptScreen(
    state: WorkshopUiState,
    onModeChange: (ReceiptMode) -> Unit,
    onValueChange: (TextFieldValue) -> Unit,
    onToggleBold: () -> Unit,
    onSelectAlign: (Int) -> Unit,
    onSelectScale: (Int, Int) -> Unit,
    onInsertDivider: () -> Unit,
    onInsertTimestamp: () -> Unit,
    onInsertItemRow: (String, String, String) -> Unit,
    onInsertKeyValue: (String, String) -> Unit,
    onSanitizeGbk: () -> Unit,
    onOpenTemplates: () -> Unit,
    onOpenSaveDialog: () -> Unit,
    onPrintReceipt: () -> Unit,
    modifier: Modifier = Modifier
) {
    var showItemRowDialog by remember { mutableStateOf(false) }
    var showKeyValueDialog by remember { mutableStateOf(false) }

    val doc = state.receiptDoc
    val activeStyle = doc.activeStyle
    val previewReceipt = remember(doc.name, doc.value.text, doc.lineStyles) {
        doc.toReceipt()
    }

    val scrollState = rememberScrollState()
    var viewportHeightPx by remember { mutableIntStateOf(0) }
    var editorTopOffsetPx by remember { mutableFloatStateOf(0f) }
    var textLayoutResult by remember { mutableStateOf<TextLayoutResult?>(null) }

    val density = LocalDensity.current
    val imeBottomPx = WindowInsets.ime.getBottom(density)
    val topBreathPx = with(density) { 24.dp.toPx() }
    val bottomBreathPx = with(density) { 44.dp.toPx() }

    // 键盘弹起、视口缩放或光标移动时，自动滚动将当前编辑行保持在工具栏与键盘上方可见区域内
    LaunchedEffect(
        state.receiptMode,
        doc.value.selection,
        doc.value.text,
        viewportHeightPx,
        imeBottomPx,
        textLayoutResult
    ) {
        if (state.receiptMode != ReceiptMode.EDIT) return@LaunchedEffect
        val layout = textLayoutResult ?: return@LaunchedEffect
        if (viewportHeightPx <= 0) return@LaunchedEffect

        val cursorIdx = doc.value.selection.end.coerceIn(0, layout.layoutInput.text.length)
        val cursorRect = layout.getCursorRect(cursorIdx)
        val cursorTopInScroll = editorTopOffsetPx + cursorRect.top
        val cursorBottomInScroll = editorTopOffsetPx + cursorRect.bottom

        val visibleTop = scrollState.value.toFloat()
        val visibleBottom = visibleTop + viewportHeightPx

        when {
            cursorBottomInScroll + bottomBreathPx > visibleBottom -> {
                val target = (cursorBottomInScroll + bottomBreathPx - viewportHeightPx)
                    .roundToInt()
                    .coerceIn(0, scrollState.maxValue)
                scrollState.animateScrollTo(target)
            }
            cursorTopInScroll - topBreathPx < visibleTop -> {
                val target = (cursorTopInScroll - topBreathPx)
                    .roundToInt()
                    .coerceIn(0, scrollState.maxValue)
                scrollState.animateScrollTo(target)
            }
        }
    }

    Column(
        modifier = modifier.fillMaxSize(),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        ReceiptSubHeader(
            templateName = doc.name,
            mode = state.receiptMode,
            onModeChange = onModeChange,
            onOpenTemplates = onOpenTemplates,
            onOpenSaveDialog = onOpenSaveDialog
        )

        AnimatedVisibility(visible = state.gbkIssues.isNotEmpty()) {
            Surface(
                color = WorkshopColors.StatusAmberTint,
                border = BorderStroke(1.dp, WorkshopColors.StatusAmberBorder),
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(horizontal = 16.dp, vertical = 6.dp),
                shape = RoundedCornerShape(12.dp)
            ) {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(horizontal = 12.dp, vertical = 8.dp),
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(8.dp)
                ) {
                    Icon(
                        imageVector = Icons.Outlined.WarningAmber,
                        contentDescription = null,
                        tint = WorkshopColors.StatusAmber,
                        modifier = Modifier.size(18.dp)
                    )
                    Text(
                        text = "包含无法打印的字符：${state.gbkIssues.take(6).joinToString(" ")}",
                        style = MaterialTheme.typography.bodySmall,
                        color = WorkshopColors.StatusAmber,
                        maxLines = 1,
                        overflow = TextOverflow.Ellipsis,
                        modifier = Modifier.weight(1f)
                    )
                    TextButton(
                        onClick = onSanitizeGbk,
                        contentPadding = PaddingValues(horizontal = 10.dp, vertical = 4.dp),
                        modifier = Modifier.testTag("sanitize_gbk_button")
                    ) {
                        Text(
                            text = "一键清理",
                            color = WorkshopColors.StatusAmber,
                            fontWeight = FontWeight.Bold
                        )
                    }
                }
            }
        }

        // 中央主画布（独立监测高度与滚动，确保光标不被键盘遮挡）
        Box(
            modifier = Modifier
                .weight(1f)
                .fillMaxWidth()
                .onSizeChanged { viewportHeightPx = it.height }
                .verticalScroll(scrollState),
            contentAlignment = Alignment.TopCenter
        ) {
            Column(
                modifier = Modifier
                    .fillMaxWidth()
                    .widthIn(max = 520.dp)
                    .padding(horizontal = 16.dp, vertical = 12.dp),
                verticalArrangement = Arrangement.spacedBy(10.dp)
            ) {
                if (state.receiptMode == ReceiptMode.EDIT) {
                    ThermalPaperEditorCard(
                        value = doc.value,
                        lineStyles = doc.lineStyles,
                        onValueChange = onValueChange,
                        onTextLayout = { textLayoutResult = it },
                        onEditorTopPositioned = { topPx -> editorTopOffsetPx = topPx }
                    )
                    // 底部留白确保最后几行也能轻松滚到键盘与工具栏上方
                    Spacer(Modifier.height(96.dp))
                } else {
                    ReceiptPreviewCanvas(receipt = previewReceipt)
                    Spacer(Modifier.height(16.dp))
                }
            }
        }

        ReceiptBottomDock(
            mode = state.receiptMode,
            isBold = activeStyle.bold,
            align = activeStyle.align,
            widthScale = activeStyle.width,
            heightScale = activeStyle.height,
            hasGbkIssues = state.gbkIssues.isNotEmpty(),
            isBusy = state.isBusy,
            onToggleBold = onToggleBold,
            onSelectAlign = onSelectAlign,
            onSelectScale = onSelectScale,
            onInsertDivider = onInsertDivider,
            onInsertTimestamp = onInsertTimestamp,
            onOpenItemDialog = { showItemRowDialog = true },
            onOpenKeyValueDialog = { showKeyValueDialog = true },
            onPrint = onPrintReceipt
        )
    }

    if (showItemRowDialog) {
        ItemRowInsertDialog(
            onDismiss = { showItemRowDialog = false },
            onInsert = { n, q, p ->
                showItemRowDialog = false
                onInsertItemRow(n, q, p)
            }
        )
    }

    if (showKeyValueDialog) {
        KeyValueInsertDialog(
            onDismiss = { showKeyValueDialog = false },
            onInsert = { l, r ->
                showKeyValueDialog = false
                onInsertKeyValue(l, r)
            }
        )
    }
}

@Composable
private fun ReceiptSubHeader(
    templateName: String,
    mode: ReceiptMode,
    onModeChange: (ReceiptMode) -> Unit,
    onOpenTemplates: () -> Unit,
    onOpenSaveDialog: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        modifier = Modifier.fillMaxWidth()
    ) {
        Column {
            Row(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(horizontal = 14.dp, vertical = 8.dp),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                Surface(
                    color = WorkshopColors.SurfaceSubtle,
                    border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
                    shape = RoundedCornerShape(10.dp),
                    modifier = Modifier
                        .weight(1f)
                        .heightIn(min = 40.dp)
                        .clip(RoundedCornerShape(10.dp))
                        .clickable(onClick = onOpenTemplates)
                        .testTag("open_templates_button")
                ) {
                    Row(
                        modifier = Modifier.padding(horizontal = 10.dp, vertical = 8.dp),
                        verticalAlignment = Alignment.CenterVertically,
                        horizontalArrangement = Arrangement.spacedBy(6.dp)
                    ) {
                        Icon(
                            imageVector = Icons.Outlined.FolderOpen,
                            contentDescription = stringResource(R.string.cd_templates),
                            tint = WorkshopColors.TechBlue,
                            modifier = Modifier.size(16.dp)
                        )
                        Text(
                            text = templateName,
                            style = MaterialTheme.typography.labelLarge,
                            color = WorkshopColors.InkPrimary,
                            maxLines = 1,
                            overflow = TextOverflow.Ellipsis
                        )
                    }
                }

                IconButton(
                    onClick = onOpenSaveDialog,
                    modifier = Modifier
                        .size(42.dp)
                        .testTag("save_template_button")
                ) {
                    Icon(
                        imageVector = Icons.Outlined.BookmarkBorder,
                        contentDescription = stringResource(R.string.cd_save_template),
                        tint = WorkshopColors.InkSecondary,
                        modifier = Modifier.size(20.dp)
                    )
                }

                Row(
                    modifier = Modifier
                        .background(WorkshopColors.SurfaceMuted, RoundedCornerShape(10.dp))
                        .padding(3.dp)
                        .testTag("receipt_mode_toggle")
                ) {
                    ModePill(
                        label = "编辑",
                        selected = mode == ReceiptMode.EDIT,
                        onClick = { onModeChange(ReceiptMode.EDIT) }
                    )
                    ModePill(
                        label = "预览",
                        selected = mode == ReceiptMode.PREVIEW,
                        onClick = { onModeChange(ReceiptMode.PREVIEW) }
                    )
                }
            }
            HorizontalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)
        }
    }
}

@Composable
private fun ModePill(
    label: String,
    selected: Boolean,
    onClick: () -> Unit
) {
    Box(
        contentAlignment = Alignment.Center,
        modifier = Modifier
            .clip(RoundedCornerShape(8.dp))
            .background(if (selected) WorkshopColors.SurfacePure else Color.Transparent)
            .clickable(onClick = onClick)
            .padding(horizontal = 12.dp, vertical = 7.dp)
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

/** 极简纯净热敏纸编辑画布。 */
@Composable
private fun ThermalPaperEditorCard(
    value: TextFieldValue,
    lineStyles: List<LineStyle>,
    onValueChange: (TextFieldValue) -> Unit,
    onTextLayout: (TextLayoutResult) -> Unit,
    onEditorTopPositioned: (Float) -> Unit
) {
    val visualTransformation = remember(lineStyles) {
        ReceiptCanvasVisualTransformation(lineStyles)
    }
    val density = LocalDensity.current
    val cardTopPaddingPx = with(density) { 12.dp.toPx() }
    val innerTopPaddingPx = with(density) { 16.dp.toPx() }

    Surface(
        color = WorkshopColors.ThermalPaper,
        shape = RoundedCornerShape(16.dp),
        border = BorderStroke(1.dp, WorkshopColors.ThermalPaperEdge),
        shadowElevation = 2.dp,
        modifier = Modifier
            .fillMaxWidth()
            .onGloballyPositioned { coords ->
                onEditorTopPositioned(coords.positionInParent().y + cardTopPaddingPx + innerTopPaddingPx)
            }
    ) {
        Box(
            modifier = Modifier
                .fillMaxWidth()
                .padding(horizontal = 16.dp, vertical = 16.dp)
        ) {
            if (value.text.isEmpty()) {
                Text(
                    text = "在此直接输入小票内容，回车换行，使用下方工具栏调整样式…",
                    style = MaterialTheme.typography.bodyMedium,
                    color = WorkshopColors.InkTertiary
                )
            }
            BasicTextField(
                value = value,
                onValueChange = onValueChange,
                onTextLayout = onTextLayout,
                textStyle = TextStyle(
                    fontFamily = MonoFontFamily,
                    fontSize = 14.sp,
                    lineHeight = 21.sp,
                    color = WorkshopColors.ThermalInk
                ),
                cursorBrush = SolidColor(WorkshopColors.TechBlue),
                visualTransformation = visualTransformation,
                modifier = Modifier
                    .fillMaxWidth()
                    .heightIn(min = 240.dp)
                    .testTag("receipt_canvas_editor")
            )
        }
    }
}

@Composable
private fun ReceiptBottomDock(
    mode: ReceiptMode,
    isBold: Boolean,
    align: Int,
    widthScale: Int,
    heightScale: Int,
    hasGbkIssues: Boolean,
    isBusy: Boolean,
    onToggleBold: () -> Unit,
    onSelectAlign: (Int) -> Unit,
    onSelectScale: (Int, Int) -> Unit,
    onInsertDivider: () -> Unit,
    onInsertTimestamp: () -> Unit,
    onOpenItemDialog: () -> Unit,
    onOpenKeyValueDialog: () -> Unit,
    onPrint: () -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shadowElevation = 6.dp,
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(modifier = Modifier.fillMaxWidth()) {
            HorizontalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)

            if (mode == ReceiptMode.EDIT) {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .horizontalScroll(rememberScrollState())
                        .padding(horizontal = 12.dp, vertical = 7.dp),
                    verticalAlignment = Alignment.CenterVertically,
                    horizontalArrangement = Arrangement.spacedBy(6.dp)
                ) {
                    StyleIconToggle(
                        icon = Icons.Outlined.FormatBold,
                        contentDescription = stringResource(R.string.cd_bold),
                        selected = isBold,
                        onClick = onToggleBold,
                        tag = "style_bold_toggle"
                    )

                    VerticalBarDivider()

                    StyleIconToggle(
                        icon = Icons.AutoMirrored.Outlined.FormatAlignLeft,
                        contentDescription = stringResource(R.string.cd_align_left),
                        selected = align == 0,
                        onClick = { onSelectAlign(0) },
                        tag = "style_align_left"
                    )
                    StyleIconToggle(
                        icon = Icons.Outlined.FormatAlignCenter,
                        contentDescription = stringResource(R.string.cd_align_center),
                        selected = align == 1,
                        onClick = { onSelectAlign(1) },
                        tag = "style_align_center"
                    )
                    StyleIconToggle(
                        icon = Icons.AutoMirrored.Outlined.FormatAlignRight,
                        contentDescription = stringResource(R.string.cd_align_right),
                        selected = align == 2,
                        onClick = { onSelectAlign(2) },
                        tag = "style_align_right"
                    )

                    VerticalBarDivider()

                    ScaleChip("1×", widthScale == 1 && heightScale == 1) { onSelectScale(1, 1) }
                    ScaleChip("加宽", widthScale == 2 && heightScale == 1) { onSelectScale(2, 1) }
                    ScaleChip("加高", widthScale == 1 && heightScale == 2) { onSelectScale(1, 2) }
                    ScaleChip("2×", widthScale == 2 && heightScale == 2) { onSelectScale(2, 2) }
                }

                HorizontalDivider(thickness = 1.dp, color = WorkshopColors.SurfaceMuted)
            }

            Row(
                modifier = Modifier
                    .fillMaxWidth()
                    .padding(horizontal = 12.dp, vertical = 8.dp),
                verticalAlignment = Alignment.CenterVertically,
                horizontalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                if (mode == ReceiptMode.EDIT) {
                    Row(
                        modifier = Modifier
                            .weight(1f)
                            .horizontalScroll(rememberScrollState()),
                        horizontalArrangement = Arrangement.spacedBy(6.dp)
                    ) {
                        QuickInsertChip(
                            icon = Icons.Outlined.HorizontalRule,
                            label = "分割线",
                            onClick = onInsertDivider,
                            tag = "insert_divider_chip"
                        )
                        QuickInsertChip(
                            icon = Icons.Outlined.ShoppingBag,
                            label = "商品行",
                            onClick = onOpenItemDialog,
                            tag = "insert_item_chip"
                        )
                        QuickInsertChip(
                            icon = Icons.Outlined.ViewColumn,
                            label = "双列",
                            onClick = onOpenKeyValueDialog,
                            tag = "insert_kv_chip"
                        )
                        QuickInsertChip(
                            icon = Icons.Outlined.AccessTime,
                            label = "时间",
                            onClick = onInsertTimestamp,
                            tag = "insert_time_chip"
                        )
                    }
                }

                Button(
                    onClick = onPrint,
                    enabled = !isBusy && !hasGbkIssues,
                    shape = RoundedCornerShape(12.dp),
                    contentPadding = PaddingValues(horizontal = 18.dp, vertical = 0.dp),
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue),
                    modifier = Modifier
                        .then(if (mode == ReceiptMode.PREVIEW) Modifier.fillMaxWidth() else Modifier)
                        .height(44.dp)
                        .testTag("print_receipt_button")
                ) {
                    Icon(Icons.Outlined.Print, contentDescription = null, modifier = Modifier.size(18.dp))
                    Spacer(Modifier.width(6.dp))
                    Text("打印小票", style = MaterialTheme.typography.labelLarge)
                }
            }
        }
    }
}

@Composable
private fun VerticalBarDivider() {
    Box(
        modifier = Modifier
            .width(1.dp)
            .height(20.dp)
            .background(WorkshopColors.BorderHairline)
    )
}

@Composable
private fun StyleIconToggle(
    icon: ImageVector,
    contentDescription: String,
    selected: Boolean,
    onClick: () -> Unit,
    tag: String
) {
    Box(
        contentAlignment = Alignment.Center,
        modifier = Modifier
            .size(36.dp)
            .clip(RoundedCornerShape(9.dp))
            .background(if (selected) WorkshopColors.TechBlueTint else WorkshopColors.SurfaceSubtle)
            .border(
                width = 1.dp,
                color = if (selected) WorkshopColors.TechBlueBorder else WorkshopColors.BorderHairline,
                shape = RoundedCornerShape(9.dp)
            )
            .clickable(onClick = onClick)
            .testTag(tag)
    ) {
        Icon(
            imageVector = icon,
            contentDescription = contentDescription,
            tint = if (selected) WorkshopColors.TechBlue else WorkshopColors.InkPrimary,
            modifier = Modifier.size(18.dp)
        )
    }
}

@Composable
private fun ScaleChip(
    label: String,
    selected: Boolean,
    onClick: () -> Unit
) {
    Box(
        contentAlignment = Alignment.Center,
        modifier = Modifier
            .height(36.dp)
            .clip(RoundedCornerShape(9.dp))
            .background(if (selected) WorkshopColors.TechBlueTint else WorkshopColors.SurfaceSubtle)
            .border(
                width = 1.dp,
                color = if (selected) WorkshopColors.TechBlueBorder else WorkshopColors.BorderHairline,
                shape = RoundedCornerShape(9.dp)
            )
            .clickable(onClick = onClick)
            .padding(horizontal = 10.dp)
    ) {
        Text(
            text = label,
            style = MaterialTheme.typography.labelMedium.copy(
                fontWeight = if (selected) FontWeight.Bold else FontWeight.Medium
            ),
            color = if (selected) WorkshopColors.TechBlue else WorkshopColors.InkPrimary
        )
    }
}

@Composable
private fun QuickInsertChip(
    icon: ImageVector,
    label: String,
    onClick: () -> Unit,
    tag: String
) {
    Surface(
        color = WorkshopColors.SurfaceSubtle,
        border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
        shape = RoundedCornerShape(10.dp),
        modifier = Modifier
            .height(36.dp)
            .clip(RoundedCornerShape(10.dp))
            .clickable(onClick = onClick)
            .testTag(tag)
    ) {
        Row(
            modifier = Modifier.padding(horizontal = 10.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(4.dp)
        ) {
            Icon(
                imageVector = icon,
                contentDescription = null,
                tint = WorkshopColors.InkSecondary,
                modifier = Modifier.size(15.dp)
            )
            Text(
                text = label,
                style = MaterialTheme.typography.labelMedium,
                color = WorkshopColors.InkPrimary
            )
        }
    }
}
