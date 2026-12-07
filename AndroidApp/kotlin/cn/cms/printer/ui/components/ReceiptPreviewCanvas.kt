package cn.cms.printer.ui.components

import android.graphics.Paint
import android.graphics.Typeface
import androidx.compose.foundation.Canvas
import androidx.compose.foundation.layout.BoxWithConstraints
import androidx.compose.foundation.layout.Column
import androidx.compose.foundation.layout.fillMaxWidth
import androidx.compose.foundation.layout.height
import androidx.compose.foundation.layout.padding
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Surface
import androidx.compose.material3.Text
import androidx.compose.runtime.Composable
import androidx.compose.runtime.remember
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.graphics.Path
import androidx.compose.ui.graphics.drawscope.Stroke
import androidx.compose.ui.graphics.drawscope.drawIntoCanvas
import androidx.compose.ui.graphics.nativeCanvas
import androidx.compose.ui.graphics.toArgb
import androidx.compose.ui.platform.LocalDensity
import androidx.compose.ui.unit.dp
import cn.cms.printer.Receipt
import cn.cms.printer.ui.theme.WorkshopColors

private data class WrappedThermalRow(
    val block: Receipt.Block,
    val text: String
)

private data class ReceiptLayoutMetrics(
    val rows: List<WrappedThermalRow>,
    val paperHeightDots: Int,
    val hasGbkError: Boolean
)

/** 热敏纸仿真预览画布（精简纯净版，无冗余技术参数条）。 */
@Composable
fun ReceiptPreviewCanvas(
    receipt: Receipt,
    modifier: Modifier = Modifier
) {
    val metrics = remember(receipt) { computeLayout(receipt) }
    val paperFill = WorkshopColors.ThermalPaper
    val paperEdge = WorkshopColors.ThermalPaperEdge
    val inkColor = WorkshopColors.ThermalInk.toArgb()

    val paint = remember {
        Paint(Paint.ANTI_ALIAS_FLAG).apply {
            typeface = Typeface.MONOSPACE
            textSize = 24f
            color = inkColor
        }
    }

    Column(modifier = modifier.fillMaxWidth()) {
        if (metrics.hasGbkError) {
            Surface(
                color = WorkshopColors.StatusAmberTint,
                shape = RoundedCornerShape(12.dp),
                modifier = Modifier.fillMaxWidth()
            ) {
                Text(
                    text = "小票包含无法打印的特殊字符，请切回编辑页点击「一键清理」。",
                    style = MaterialTheme.typography.bodySmall,
                    color = WorkshopColors.StatusAmber,
                    modifier = Modifier.padding(14.dp)
                )
            }
        } else {
            BoxWithConstraints(modifier = Modifier.fillMaxWidth()) {
                val widthPx = with(LocalDensity.current) { maxWidth.toPx() }
                val totalDotsY = metrics.paperHeightDots + 40f
                val heightDp = with(LocalDensity.current) {
                    (widthPx * totalDotsY / 420f).coerceAtLeast(160f).toDp()
                }

                Canvas(
                    modifier = Modifier
                        .fillMaxWidth()
                        .height(heightDp)
                ) {
                    val scale = size.width / 420f
                    val paperTop = 10f
                    val paperBottom = (metrics.paperHeightDots + 24f)
                    val left = 8f
                    val right = 412f

                    val paperPath = buildSerratedPaperPath(
                        left = left * scale,
                        top = paperTop * scale,
                        right = right * scale,
                        bottom = paperBottom * scale,
                        toothWidth = 10f * scale,
                        toothHeight = 5f * scale
                    )
                    val shadowPath = buildSerratedPaperPath(
                        left = left * scale,
                        top = (paperTop + 4f) * scale,
                        right = right * scale,
                        bottom = (paperBottom + 5f) * scale,
                        toothWidth = 10f * scale,
                        toothHeight = 5f * scale
                    )
                    drawPath(shadowPath, color = Color(0x160F172A))
                    drawPath(paperPath, color = paperFill)
                    drawPath(
                        paperPath,
                        color = paperEdge,
                        style = Stroke(width = 1.dp.toPx())
                    )

                    drawIntoCanvas { canvas ->
                        val nc = canvas.nativeCanvas
                        nc.save()
                        nc.scale(scale, scale)

                        var y = paperTop + 26f
                        for (row in metrics.rows) {
                            val b = row.block
                            try {
                                val dots = Receipt.gbk(row.text).size * 12 * b.width
                                val xStart = 18f + when (b.align) {
                                    1 -> (384 - dots) / 2f
                                    2 -> (384 - dots).toFloat()
                                    else -> 0f
                                }
                                paint.color = inkColor
                                paint.textSize = 24f
                                paint.isFakeBoldText = b.bold

                                var x = xStart
                                var i = 0
                                while (i < row.text.length) {
                                    val cp = row.text.codePointAt(i)
                                    val s = String(Character.toChars(cp))
                                    val target = Receipt.gbk(s).size * 12f * b.width
                                    val actual = paint.measureText(s).coerceAtLeast(1f)
                                    nc.save()
                                    nc.translate(x, y)
                                    nc.scale(target / actual, b.height.toFloat())
                                    nc.drawText(s, 0f, 22f, paint)
                                    nc.restore()
                                    x += target
                                    i += Character.charCount(cp)
                                }
                            } catch (_: Exception) {
                            }
                            y += 24 * b.height + 6
                        }
                        paint.isFakeBoldText = false
                        nc.restore()
                    }
                }
            }
        }
    }
}

private fun buildSerratedPaperPath(
    left: Float,
    top: Float,
    right: Float,
    bottom: Float,
    toothWidth: Float,
    toothHeight: Float
): Path {
    return Path().apply {
        moveTo(left, top + toothHeight)
        var x = left
        while (x < right) {
            val mid = (x + toothWidth / 2f).coerceAtMost(right)
            val next = (x + toothWidth).coerceAtMost(right)
            lineTo(mid, top)
            lineTo(next, top + toothHeight)
            x = next
        }
        lineTo(right, bottom - toothHeight)
        x = right
        while (x > left) {
            val mid = (x - toothWidth / 2f).coerceAtLeast(left)
            val next = (x - toothWidth).coerceAtLeast(left)
            lineTo(mid, bottom)
            lineTo(next, bottom - toothHeight)
            x = next
        }
        close()
    }
}

private fun computeLayout(receipt: Receipt): ReceiptLayoutMetrics {
    val rows = ArrayList<WrappedThermalRow>()
    var height = 40
    return try {
        for (block in receipt.blocks) {
            for (line in Receipt.wrap(block.text, block.width)) {
                rows.add(WrappedThermalRow(block, line))
                height += 24 * block.height + 6
            }
        }
        ReceiptLayoutMetrics(rows, height.coerceAtLeast(100), false)
    } catch (_: Exception) {
        ReceiptLayoutMetrics(emptyList(), 100, true)
    }
}
