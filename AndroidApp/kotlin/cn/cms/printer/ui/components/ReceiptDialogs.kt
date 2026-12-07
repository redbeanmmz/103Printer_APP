package cn.cms.printer.ui.components

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.navigationBarsPadding
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.outlined.DeleteOutline
import androidx.compose.material.icons.outlined.Description
import androidx.compose.material.icons.outlined.ReceiptLong
import androidx.compose.material3.AlertDialog
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.ExperimentalMaterial3Api
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.ModalBottomSheet
import androidx.compose.material3.OutlinedTextField
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.material3.rememberModalBottomSheetState
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import cn.cms.printer.model.ReceiptDocument
import cn.cms.printer.ui.theme.MonoFontFamily
import cn.cms.printer.ui.theme.WorkshopColors

/** 本地模板库抽屉：支持加载内置双模板、加载或删除用户自定义模板。 */
@OptIn(ExperimentalMaterial3Api::class)
@Composable
fun TemplateLibrarySheet(
    savedNames: List<String>,
    onDismiss: () -> Unit,
    onLoadSample: () -> Unit,
    onLoadCmsDemo: () -> Unit,
    onLoadUserTemplate: (String) -> Unit,
    onDeleteUserTemplate: (String) -> Unit
) {
    val sheetState = rememberModalBottomSheetState(skipPartiallyExpanded = true)
    var pendingLoadAction by remember { mutableStateOf<Pair<String, () -> Unit>?>(null) }
    var pendingDeleteName by remember { mutableStateOf<String?>(null) }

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
            verticalArrangement = Arrangement.spacedBy(12.dp)
        ) {
            Text(
                text = "模板库",
                style = MaterialTheme.typography.titleLarge,
                color = WorkshopColors.InkPrimary
            )
            Text(
                text = "加载模板会替换当前草稿，如需保留请先点击「保存」。",
                style = MaterialTheme.typography.bodySmall,
                color = WorkshopColors.InkSecondary
            )

            LazyColumn(
                modifier = Modifier
                    .fillMaxWidth()
                    .heightIn(max = 380.dp),
                verticalArrangement = Arrangement.spacedBy(8.dp)
            ) {
                item {
                    Text(
                        text = "内置模板",
                        style = MaterialTheme.typography.labelMedium,
                        color = WorkshopColors.InkTertiary,
                        modifier = Modifier.padding(top = 4.dp)
                    )
                }
                item {
                    TemplateRowItem(
                        title = "工坊收银小票",
                        badge = "内置",
                        isBuiltIn = true,
                        onClick = { pendingLoadAction = "工坊收银小票" to onLoadSample },
                        onDelete = null
                    )
                }
                item {
                    TemplateRowItem(
                        title = "CMS32F103 方案展示小票",
                        badge = "内置",
                        isBuiltIn = true,
                        onClick = { pendingLoadAction = "CMS32F103 方案展示小票" to onLoadCmsDemo },
                        onDelete = null
                    )
                }

                item {
                    Spacer(Modifier.height(4.dp))
                    Text(
                        text = "我的本地模板（${savedNames.size}）",
                        style = MaterialTheme.typography.labelMedium,
                        color = WorkshopColors.InkTertiary
                    )
                }

                if (savedNames.isEmpty()) {
                    item {
                        Surface(
                            color = WorkshopColors.SurfaceSubtle,
                            shape = RoundedCornerShape(12.dp),
                            modifier = Modifier.fillMaxWidth()
                        ) {
                            Text(
                                text = "尚无自定义模板。编辑好小票后点击右上角「保存」即可存入本机。",
                                style = MaterialTheme.typography.bodySmall,
                                color = WorkshopColors.InkSecondary,
                                modifier = Modifier.padding(14.dp)
                            )
                        }
                    }
                } else {
                    items(savedNames, key = { it }) { name ->
                        TemplateRowItem(
                            title = name,
                            badge = "自定义",
                            isBuiltIn = false,
                            onClick = { pendingLoadAction = name to { onLoadUserTemplate(name) } },
                            onDelete = { pendingDeleteName = name }
                        )
                    }
                }
            }
        }
    }

    pendingLoadAction?.let { (label, action) ->
        AlertDialog(
            onDismissRequest = { pendingLoadAction = null },
            containerColor = WorkshopColors.SurfacePure,
            title = { Text("加载模板", style = MaterialTheme.typography.titleMedium) },
            text = {
                Text(
                    text = "确定加载「$label」？未保存的当前草稿内容将被覆盖。",
                    style = MaterialTheme.typography.bodyMedium,
                    color = WorkshopColors.InkSecondary
                )
            },
            dismissButton = {
                TextButton(onClick = { pendingLoadAction = null }) { Text("取消") }
            },
            confirmButton = {
                Button(
                    onClick = {
                        pendingLoadAction = null
                        action()
                    },
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
                ) {
                    Text("确认加载")
                }
            }
        )
    }

    pendingDeleteName?.let { target ->
        AlertDialog(
            onDismissRequest = { pendingDeleteName = null },
            containerColor = WorkshopColors.SurfacePure,
            title = { Text("删除本地模板", style = MaterialTheme.typography.titleMedium) },
            text = {
                Text(
                    text = "确定删除模板「$target」？删除后无法恢复。",
                    style = MaterialTheme.typography.bodyMedium,
                    color = WorkshopColors.InkSecondary
                )
            },
            dismissButton = {
                TextButton(onClick = { pendingDeleteName = null }) { Text("取消") }
            },
            confirmButton = {
                Button(
                    onClick = {
                        pendingDeleteName = null
                        onDeleteUserTemplate(target)
                    },
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.StatusCrimson)
                ) {
                    Text("删除")
                }
            }
        )
    }
}

@Composable
private fun TemplateRowItem(
    title: String,
    badge: String,
    isBuiltIn: Boolean,
    onClick: () -> Unit,
    onDelete: (() -> Unit)?
) {
    Surface(
        color = WorkshopColors.SurfaceSubtle,
        shape = RoundedCornerShape(14.dp),
        border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
        modifier = Modifier
            .fillMaxWidth()
            .clip(RoundedCornerShape(14.dp))
            .clickable(onClick = onClick)
    ) {
        Row(
            modifier = Modifier
                .fillMaxWidth()
                .padding(horizontal = 14.dp, vertical = 12.dp),
            verticalAlignment = Alignment.CenterVertically,
            horizontalArrangement = Arrangement.spacedBy(10.dp)
        ) {
            Box(
                contentAlignment = Alignment.Center,
                modifier = Modifier
                    .size(36.dp)
                    .background(
                        if (isBuiltIn) WorkshopColors.TechBlueTint else WorkshopColors.SurfacePure,
                        RoundedCornerShape(10.dp)
                    )
            ) {
                Icon(
                    imageVector = if (isBuiltIn) Icons.Outlined.ReceiptLong else Icons.Outlined.Description,
                    contentDescription = null,
                    tint = if (isBuiltIn) WorkshopColors.TechBlue else WorkshopColors.InkSecondary,
                    modifier = Modifier.size(18.dp)
                )
            }

            Column(modifier = Modifier.weight(1f)) {
                Text(
                    text = title,
                    style = MaterialTheme.typography.titleSmall,
                    color = WorkshopColors.InkPrimary
                )
                Text(
                    text = badge,
                    style = MaterialTheme.typography.bodySmall,
                    color = WorkshopColors.InkTertiary
                )
            }

            if (onDelete != null) {
                IconButton(
                    onClick = onDelete,
                    modifier = Modifier.size(40.dp)
                ) {
                    Icon(
                        imageVector = Icons.Outlined.DeleteOutline,
                        contentDescription = "删除模板",
                        tint = WorkshopColors.InkTertiary,
                        modifier = Modifier.size(18.dp)
                    )
                }
            }
        }
    }
}

/** 保存自定义模板弹窗（自动检测同名覆盖）。 */
@Composable
fun SaveTemplateDialog(
    initialName: String,
    templateExists: (String) -> Boolean,
    onDismiss: () -> Unit,
    onConfirmSave: (String) -> Unit
) {
    var name by remember(initialName) { mutableStateOf(initialName) }
    var confirmOverwrite by remember { mutableStateOf(false) }

    if (confirmOverwrite) {
        AlertDialog(
            onDismissRequest = { confirmOverwrite = false },
            containerColor = WorkshopColors.SurfacePure,
            title = { Text("覆盖同名模板", style = MaterialTheme.typography.titleMedium) },
            text = {
                Text(
                    text = "本地已存在名为「${name.trim()}」的模板，是否覆盖？",
                    style = MaterialTheme.typography.bodyMedium,
                    color = WorkshopColors.InkSecondary
                )
            },
            dismissButton = {
                TextButton(onClick = { confirmOverwrite = false }) { Text("返回修改") }
            },
            confirmButton = {
                Button(
                    onClick = {
                        confirmOverwrite = false
                        onConfirmSave(name.trim())
                    },
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
                ) {
                    Text("确认覆盖")
                }
            }
        )
    } else {
        AlertDialog(
            onDismissRequest = onDismiss,
            containerColor = WorkshopColors.SurfacePure,
            title = { Text("保存为本地模板", style = MaterialTheme.typography.titleMedium) },
            text = {
                Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                    Text(
                        text = "保存后可随时在模板库中一键复用。",
                        style = MaterialTheme.typography.bodySmall,
                        color = WorkshopColors.InkSecondary
                    )
                    OutlinedTextField(
                        value = name,
                        onValueChange = { name = it },
                        singleLine = true,
                        label = { Text("模板名称") },
                        shape = RoundedCornerShape(12.dp),
                        modifier = Modifier
                            .fillMaxWidth()
                            .testTag("template_name_input")
                    )
                }
            },
            dismissButton = {
                TextButton(onClick = onDismiss) { Text("取消") }
            },
            confirmButton = {
                Button(
                    onClick = {
                        val trimmed = name.trim()
                        if (trimmed.isEmpty()) return@Button
                        if (templateExists(trimmed)) {
                            confirmOverwrite = true
                        } else {
                            onConfirmSave(trimmed)
                        }
                    },
                    enabled = name.isNotBlank(),
                    colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue),
                    modifier = Modifier.testTag("confirm_save_template_button")
                ) {
                    Text("保存")
                }
            }
        )
    }
}

/** 智能插入三列对齐商品行弹窗（自动按 32 字节 GBK 宽度补齐空格）。 */
@Composable
fun ItemRowInsertDialog(
    onDismiss: () -> Unit,
    onInsert: (String, String, String) -> Unit
) {
    var itemName by remember { mutableStateOf("冰美式咖啡") }
    var qty by remember { mutableStateOf("1") }
    var price by remember { mutableStateOf("18.00") }
    val preview = ReceiptDocument.formatItemRow(itemName, qty, price)

    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = WorkshopColors.SurfacePure,
        title = { Text("插入三列商品行", style = MaterialTheme.typography.titleMedium) },
        text = {
            Column(verticalArrangement = Arrangement.spacedBy(10.dp)) {
                OutlinedTextField(
                    value = itemName,
                    onValueChange = { itemName = it },
                    singleLine = true,
                    label = { Text("商品名称") },
                    shape = RoundedCornerShape(10.dp),
                    modifier = Modifier.fillMaxWidth()
                )
                Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                    OutlinedTextField(
                        value = qty,
                        onValueChange = { qty = it },
                        singleLine = true,
                        label = { Text("数量") },
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    )
                    OutlinedTextField(
                        value = price,
                        onValueChange = { price = it },
                        singleLine = true,
                        label = { Text("金额") },
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1.4f)
                    )
                }
                HorizontalDivider(color = WorkshopColors.BorderHairline)
                Text(
                    text = "效果预览",
                    style = MaterialTheme.typography.labelSmall,
                    color = WorkshopColors.InkTertiary
                )
                Surface(
                    color = WorkshopColors.ThermalPaper,
                    border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
                    shape = RoundedCornerShape(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Text(
                        text = preview,
                        style = MaterialTheme.typography.bodySmall.copy(
                            fontFamily = MonoFontFamily,
                            fontSize = 12.sp
                        ),
                        color = WorkshopColors.ThermalInk,
                        modifier = Modifier.padding(10.dp)
                    )
                }
            }
        },
        dismissButton = {
            TextButton(onClick = onDismiss) { Text("取消") }
        },
        confirmButton = {
            Button(
                onClick = { onInsert(itemName, qty, price) },
                enabled = itemName.isNotBlank() || price.isNotBlank(),
                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
            ) {
                Text("插入到纸面")
            }
        }
    )
}

/** 智能插入左右两端对齐双列行弹窗。 */
@Composable
fun KeyValueInsertDialog(
    onDismiss: () -> Unit,
    onInsert: (String, String) -> Unit
) {
    var left by remember { mutableStateOf("实付金额") }
    var right by remember { mutableStateOf("52.00 元") }
    val preview = ReceiptDocument.formatKeyValueRow(left, right)

    AlertDialog(
        onDismissRequest = onDismiss,
        containerColor = WorkshopColors.SurfacePure,
        title = { Text("插入左右对齐行", style = MaterialTheme.typography.titleMedium) },
        text = {
            Column(verticalArrangement = Arrangement.spacedBy(10.dp)) {
                Row(horizontalArrangement = Arrangement.spacedBy(8.dp)) {
                    OutlinedTextField(
                        value = left,
                        onValueChange = { left = it },
                        singleLine = true,
                        label = { Text("左侧标签") },
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    )
                    OutlinedTextField(
                        value = right,
                        onValueChange = { right = it },
                        singleLine = true,
                        label = { Text("右侧内容") },
                        shape = RoundedCornerShape(10.dp),
                        modifier = Modifier.weight(1f)
                    )
                }
                Text(
                    text = "效果预览",
                    style = MaterialTheme.typography.labelSmall,
                    color = WorkshopColors.InkTertiary
                )
                Surface(
                    color = WorkshopColors.ThermalPaper,
                    border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
                    shape = RoundedCornerShape(8.dp),
                    modifier = Modifier.fillMaxWidth()
                ) {
                    Text(
                        text = preview,
                        style = MaterialTheme.typography.bodySmall.copy(
                            fontFamily = MonoFontFamily,
                            fontSize = 12.sp
                        ),
                        color = WorkshopColors.ThermalInk,
                        modifier = Modifier.padding(10.dp)
                    )
                }
            }
        },
        dismissButton = {
            TextButton(onClick = onDismiss) { Text("取消") }
        },
        confirmButton = {
            Button(
                onClick = { onInsert(left, right) },
                enabled = left.isNotBlank() || right.isNotBlank(),
                colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue)
            ) {
                Text("插入到纸面")
            }
        }
    )
}
