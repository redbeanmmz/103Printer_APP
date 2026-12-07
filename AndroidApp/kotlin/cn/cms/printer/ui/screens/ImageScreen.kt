package cn.cms.printer.ui.screens

import androidx.compose.foundation.BorderStroke
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.Image
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.Arrangement
import androidx.compose.foundation.layout.Box
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.PaddingValues
import androidx.compose.foundation.layout.Row
import androidx.compose.foundation.layout.Spacer
import androidx.compose.foundation.layout.aspectRatio
import androidx.compose.foundation.layout.fillMaxSize
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.heightIn
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.layout.size
import androidx.compose.foundation.layout.width
import androidx.compose.foundation.layout.widthIn
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material.icons.Icons
import androidx.compose.material.icons.outlined.AddPhotoAlternate
import androidx.compose.material.icons.outlined.Close
import androidx.compose.material.icons.outlined.PhotoLibrary
import androidx.compose.material.icons.outlined.Print
import androidx.compose.material.icons.outlined.RestartAlt
import androidx.compose.material.icons.outlined.ZoomIn
import androidx.compose.material3.Button
import androidx.compose.material3.ButtonDefaults
import androidx.compose.material3.CircularProgressIndicator
import androidx.compose.material3.HorizontalDivider
import androidx.compose.material3.Icon
import androidx.compose.material3.IconButton
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.OutlinedButton
import androidx.compose.material3.Slider
import androidx.compose.material3.SliderDefaults
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.material3.TextButton
import androidx.compose.runtime.Composable
import androidx.compose.runtime.getValue
import androidx.compose.runtime.mutableStateOf
import androidx.compose.runtime.remember
import androidx.compose.runtime.setValue
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.draw.clip
import androidx.compose.ui.geometry.CornerRadius
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.FilterQuality
import androidx.compose.ui.graphics.PathEffect
import androidx.compose.ui.graphics.asImageBitmap
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.layout.ContentScale
import androidx.compose.ui.platform.testTag
import androidx.compose.ui.res.stringResource
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.window.Dialog
import androidx.compose.ui.window.DialogProperties
import cn.cms.printer.ImageRaster
import cn.cms.printer.R
import cn.cms.printer.ui.theme.WorkshopColors
import cn.cms.printer.viewmodel.WorkshopUiState
import kotlin.math.roundToInt

/** 图片打印页：精简清爽，预览置顶 + 打印浓度调节 + 照片/文字模式切换。 */
@Composable
fun ImageScreen(
    state: WorkshopUiState,
    onPickImage: () -> Unit,
    onDarknessChange: (Int) -> Unit,
    onDarknessCommit: () -> Unit,
    onDitherChange: (Boolean) -> Unit,
    onPrintImage: () -> Unit,
    modifier: Modifier = Modifier
) {
    var showZoomDialog by remember { mutableStateOf(false) }

    Column(
        modifier = modifier.fillMaxSize(),
        horizontalAlignment = Alignment.CenterHorizontally
    ) {
        Column(
            modifier = Modifier
                .weight(1f)
                .fillMaxWidth()
                .widthIn(max = 580.dp)
                .verticalScroll(rememberScrollState())
                .padding(horizontal = 16.dp, vertical = 14.dp),
            verticalArrangement = Arrangement.spacedBy(14.dp)
        ) {
            RasterPreviewHeroCard(
                raster = state.raster,
                preparing = state.preparingImage,
                onPickImage = onPickImage,
                onZoom = { if (state.raster != null) showZoomDialog = true }
            )

            RasterTuningCard(
                darkness = state.darkness,
                dither = state.dither,
                onDarknessChange = onDarknessChange,
                onDarknessCommit = onDarknessCommit,
                onDitherChange = onDitherChange
            )
        }

        Surface(
            color = WorkshopColors.SurfacePure,
            shadowElevation = 6.dp,
            modifier = Modifier.fillMaxWidth()
        ) {
            Column {
                HorizontalDivider(thickness = 1.dp, color = WorkshopColors.BorderHairline)
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(horizontal = 16.dp, vertical = 10.dp),
                    horizontalArrangement = Arrangement.spacedBy(10.dp)
                ) {
                    OutlinedButton(
                        onClick = onPickImage,
                        shape = RoundedCornerShape(12.dp),
                        border = BorderStroke(1.dp, WorkshopColors.BorderStrong),
                        modifier = Modifier
                            .weight(1f)
                            .height(48.dp)
                            .testTag("pick_image_button")
                    ) {
                        Icon(
                            imageVector = Icons.Outlined.PhotoLibrary,
                            contentDescription = null,
                            modifier = Modifier.size(18.dp)
                        )
                        Spacer(Modifier.width(6.dp))
                        Text(
                            text = if (state.hasSourceImage) "更换图片" else "选择图片",
                            style = MaterialTheme.typography.labelLarge
                        )
                    }

                    Button(
                        onClick = onPrintImage,
                        enabled = state.raster != null && !state.preparingImage && !state.isBusy,
                        shape = RoundedCornerShape(12.dp),
                        colors = ButtonDefaults.buttonColors(containerColor = WorkshopColors.TechBlue),
                        modifier = Modifier
                            .weight(1.35f)
                            .height(48.dp)
                            .testTag("print_image_button")
                    ) {
                        Icon(
                            imageVector = Icons.Outlined.Print,
                            contentDescription = null,
                            modifier = Modifier.size(18.dp)
                        )
                        Spacer(Modifier.width(6.dp))
                        Text(
                            text = if (state.preparingImage) "生成中…" else "打印图片",
                            style = MaterialTheme.typography.labelLarge
                        )
                    }
                }
            }
        }
    }

    val currentRaster = state.raster
    if (showZoomDialog && currentRaster != null) {
        ZoomRasterDialog(
            raster = currentRaster,
            onDismiss = { showZoomDialog = false }
        )
    }
}

@Composable
private fun RasterPreviewHeroCard(
    raster: ImageRaster?,
    preparing: Boolean,
    onPickImage: () -> Unit,
    onZoom: () -> Unit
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
            Row(
                modifier = Modifier.fillMaxWidth(),
                horizontalArrangement = Arrangement.SpaceBetween,
                verticalAlignment = Alignment.CenterVertically
            ) {
                Text(
                    text = "打印效果预览",
                    style = MaterialTheme.typography.titleSmall,
                    color = WorkshopColors.InkPrimary
                )
                if (raster != null) {
                    IconButton(
                        onClick = onZoom,
                        modifier = Modifier.size(40.dp)
                    ) {
                        Icon(
                            imageVector = Icons.Outlined.ZoomIn,
                            contentDescription = stringResource(R.string.cd_zoom_preview),
                            tint = WorkshopColors.InkSecondary
                        )
                    }
                }
            }

            if (raster == null && !preparing) {
                Box(
                    contentAlignment = Alignment.Center,
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(210.dp)
                        .clip(RoundedCornerShape(14.dp))
                        .background(WorkshopColors.SurfaceSubtle)
                        .clickable(onClick = onPickImage)
                        .testTag("pick_image_empty")
                ) {
                    Canvas(modifier = Modifier.fillMaxSize()) {
                        drawRoundRect(
                            color = WorkshopColors.BorderStrong,
                            cornerRadius = CornerRadius(14.dp.toPx(), 14.dp.toPx()),
                            style = Stroke(
                                width = 1.5.dp.toPx(),
                                pathEffect = PathEffect.dashPathEffect(floatArrayOf(14f, 10f), 0f)
                            )
                        )
                    }
                    Column(
                        horizontalAlignment = Alignment.CenterHorizontally,
                        verticalArrangement = Arrangement.spacedBy(8.dp),
                        modifier = Modifier.padding(20.dp)
                    ) {
                        Box(
                            contentAlignment = Alignment.Center,
                            modifier = Modifier
                                .size(52.dp)
                                .background(WorkshopColors.TechBlueTint, CircleShape)
                        ) {
                            Icon(
                                imageVector = Icons.Outlined.AddPhotoAlternate,
                                contentDescription = null,
                                tint = WorkshopColors.TechBlue,
                                modifier = Modifier.size(26.dp)
                            )
                        }
                        Text(
                            text = "点击选择图片",
                            style = MaterialTheme.typography.titleSmall,
                            color = WorkshopColors.InkPrimary
                        )
                        Text(
                            text = "从相册选取要打印的照片或截图",
                            style = MaterialTheme.typography.bodySmall,
                            color = WorkshopColors.InkSecondary
                        )
                    }
                }
            } else {
                Box(
                    contentAlignment = Alignment.Center,
                    modifier = Modifier
                        .fillMaxWidth()
                        .heightIn(min = 180.dp, max = 380.dp)
                        .clip(RoundedCornerShape(12.dp))
                        .background(WorkshopColors.SurfaceMuted)
                        .border(1.dp, WorkshopColors.BorderHairline, RoundedCornerShape(12.dp))
                        .clickable(enabled = raster != null, onClick = onZoom)
                        .padding(12.dp)
                ) {
                    if (raster != null) {
                        val imageBitmap = remember(raster.preview) { raster.preview.asImageBitmap() }
                        val aspect = (384f / raster.height.coerceAtLeast(1)).coerceIn(0.25f, 3.5f)
                        Surface(
                            color = Color.White,
                            shadowElevation = 2.dp,
                            shape = RoundedCornerShape(6.dp),
                            border = BorderStroke(1.dp, WorkshopColors.ThermalPaperEdge)
                        ) {
                            Image(
                                bitmap = imageBitmap,
                                contentDescription = stringResource(R.string.cd_raster_preview),
                                filterQuality = FilterQuality.None,
                                contentScale = ContentScale.Fit,
                                modifier = Modifier
                                    .fillMaxWidth()
                                    .aspectRatio(aspect, matchHeightConstraintsFirst = true)
                            )
                        }
                    }

                    if (preparing) {
                        Surface(
                            color = WorkshopColors.SurfacePure.copy(alpha = 0.92f),
                            shape = RoundedCornerShape(12.dp),
                            border = BorderStroke(1.dp, WorkshopColors.BorderHairline)
                        ) {
                            Row(
                                modifier = Modifier.padding(horizontal = 16.dp, vertical = 10.dp),
                                verticalAlignment = Alignment.CenterVertically,
                                horizontalArrangement = Arrangement.spacedBy(10.dp)
                            ) {
                                CircularProgressIndicator(
                                    modifier = Modifier.size(18.dp),
                                    strokeWidth = 2.dp,
                                    color = WorkshopColors.TechBlue
                                )
                                Text(
                                    text = "正在生成预览…",
                                    style = MaterialTheme.typography.labelMedium,
                                    color = WorkshopColors.InkPrimary
                                )
                            }
                        }
                    }
                }
            }
        }
    }
}

@Composable
private fun RasterTuningCard(
    darkness: Int,
    dither: Boolean,
    onDarknessChange: (Int) -> Unit,
    onDarknessCommit: () -> Unit,
    onDitherChange: (Boolean) -> Unit
) {
    Surface(
        color = WorkshopColors.SurfacePure,
        shape = RoundedCornerShape(18.dp),
        border = BorderStroke(1.dp, WorkshopColors.BorderHairline),
        modifier = Modifier.fillMaxWidth()
    ) {
        Column(
            modifier = Modifier.padding(16.dp),
            verticalArrangement = Arrangement.spacedBy(14.dp)
        ) {
            Column(verticalArrangement = Arrangement.spacedBy(4.dp)) {
                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween,
                    verticalAlignment = Alignment.CenterVertically
                ) {
                    Row(
                        verticalAlignment = Alignment.CenterVertically,
                        horizontalArrangement = Arrangement.spacedBy(8.dp)
                    ) {
                        Text(
                            text = "打印浓度",
                            style = MaterialTheme.typography.titleSmall,
                            color = WorkshopColors.InkPrimary
                        )
                        Surface(
                            color = WorkshopColors.TechBlueTint,
                            shape = RoundedCornerShape(6.dp)
                        ) {
                            Text(
                                text = when {
                                    darkness == 50 -> "标准"
                                    darkness > 50 -> "偏深"
                                    else -> "偏浅"
                                },
                                style = MaterialTheme.typography.labelMedium,
                                color = WorkshopColors.TechBlueDark,
                                modifier = Modifier.padding(horizontal = 8.dp, vertical = 2.dp)
                            )
                        }
                    }

                    if (darkness != 50) {
                        TextButton(
                            onClick = {
                                onDarknessChange(50)
                                onDarknessCommit()
                            },
                            contentPadding = PaddingValues(horizontal = 8.dp, vertical = 2.dp),
                            modifier = Modifier.testTag("reset_darkness_button")
                        ) {
                            Icon(
                                imageVector = Icons.Outlined.RestartAlt,
                                contentDescription = null,
                                modifier = Modifier.size(15.dp)
                            )
                            Spacer(Modifier.width(2.dp))
                            Text("恢复默认", style = MaterialTheme.typography.labelMedium)
                        }
                    }
                }

                Slider(
                    value = darkness.toFloat(),
                    onValueChange = { onDarknessChange(it.roundToInt()) },
                    onValueChangeFinished = onDarknessCommit,
                    valueRange = 0f..100f,
                    colors = SliderDefaults.colors(
                        thumbColor = WorkshopColors.TechBlue,
                        activeTrackColor = WorkshopColors.TechBlue,
                        inactiveTrackColor = WorkshopColors.SurfaceMuted
                    ),
                    modifier = Modifier
                        .fillMaxWidth()
                        .testTag("darkness_slider")
                )

                Row(
                    modifier = Modifier.fillMaxWidth(),
                    horizontalArrangement = Arrangement.SpaceBetween
                ) {
                    Text("浅", style = MaterialTheme.typography.bodySmall, color = WorkshopColors.InkTertiary)
                    Text("深", style = MaterialTheme.typography.bodySmall, color = WorkshopColors.InkTertiary)
                }
            }

            HorizontalDivider(thickness = 1.dp, color = WorkshopColors.SurfaceMuted)

            Column(verticalArrangement = Arrangement.spacedBy(8.dp)) {
                Text(
                    text = "打印模式",
                    style = MaterialTheme.typography.titleSmall,
                    color = WorkshopColors.InkPrimary
                )

                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .background(WorkshopColors.SurfaceMuted, RoundedCornerShape(12.dp))
                        .padding(4.dp),
                    horizontalArrangement = Arrangement.spacedBy(4.dp)
                ) {
                    AlgorithmSegment(
                        title = "照片模式",
                        subtitle = "适合人像与风景",
                        selected = dither,
                        onClick = { onDitherChange(true) },
                        modifier = Modifier
                            .weight(1f)
                            .testTag("mode_dither_button")
                    )
                    AlgorithmSegment(
                        title = "文字模式",
                        subtitle = "适合文字与线条",
                        selected = !dither,
                        onClick = { onDitherChange(false) },
                        modifier = Modifier
                            .weight(1f)
                            .testTag("mode_threshold_button")
                    )
                }
            }
        }
    }
}

@Composable
private fun AlgorithmSegment(
    title: String,
    subtitle: String,
    selected: Boolean,
    onClick: () -> Unit,
    modifier: Modifier = Modifier
) {
    Column(
        horizontalAlignment = Alignment.CenterHorizontally,
        modifier = modifier
            .clip(RoundedCornerShape(9.dp))
            .background(if (selected) WorkshopColors.SurfacePure else Color.Transparent)
            .border(
                width = if (selected) 1.dp else 0.dp,
                color = if (selected) WorkshopColors.TechBlueBorder else Color.Transparent,
                shape = RoundedCornerShape(9.dp)
            )
            .clickable(onClick = onClick)
            .padding(vertical = 10.dp, horizontal = 8.dp)
    ) {
        Text(
            text = title,
            style = MaterialTheme.typography.labelLarge.copy(
                fontWeight = if (selected) FontWeight.Bold else FontWeight.Medium
            ),
            color = if (selected) WorkshopColors.TechBlue else WorkshopColors.InkPrimary
        )
        Text(
            text = subtitle,
            style = MaterialTheme.typography.bodySmall,
            color = WorkshopColors.InkSecondary
        )
    }
}

@Composable
private fun ZoomRasterDialog(
    raster: ImageRaster,
    onDismiss: () -> Unit
) {
    val imageBitmap = remember(raster.preview) { raster.preview.asImageBitmap() }
    Dialog(
        onDismissRequest = onDismiss,
        properties = DialogProperties(usePlatformDefaultWidth = false)
    ) {
        Surface(
            color = WorkshopColors.InkPrimary.copy(alpha = 0.94f),
            modifier = Modifier.fillMaxSize()
        ) {
            Column(modifier = Modifier.fillMaxSize()) {
                Row(
                    modifier = Modifier
                        .fillMaxWidth()
                        .padding(horizontal = 16.dp, vertical = 14.dp),
                    horizontalArrangement = Arrangement.SpaceBetween,
                    verticalAlignment = Alignment.CenterVertically
                ) {
                    Text(
                        text = "大图预览",
                        style = MaterialTheme.typography.titleSmall,
                        color = Color.White
                    )
                    IconButton(onClick = onDismiss) {
                        Icon(
                            imageVector = Icons.Outlined.Close,
                            contentDescription = "关闭全屏预览",
                            tint = Color.White
                        )
                    }
                }
                Box(
                    modifier = Modifier
                        .weight(1f)
                        .fillMaxWidth()
                        .verticalScroll(rememberScrollState())
                        .padding(16.dp),
                    contentAlignment = Alignment.TopCenter
                ) {
                    Surface(
                        color = Color.White,
                        shape = RoundedCornerShape(6.dp),
                        modifier = Modifier.widthIn(max = 460.dp)
                    ) {
                        Image(
                            bitmap = imageBitmap,
                            contentDescription = stringResource(R.string.cd_raster_preview),
                            filterQuality = FilterQuality.None,
                            contentScale = ContentScale.FillWidth,
                            modifier = Modifier.fillMaxWidth()
                        )
                    }
                }
            }
        }
    }
}
