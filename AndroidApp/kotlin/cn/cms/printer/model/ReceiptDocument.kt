package cn.cms.printer.model

import androidx.compose.ui.text.AnnotatedString
import androidx.compose.ui.text.ParagraphStyle
import androidx.compose.ui.text.SpanStyle
import androidx.compose.ui.text.TextRange
import androidx.compose.ui.text.buildAnnotatedString
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.input.OffsetMapping
import androidx.compose.ui.text.input.TextFieldValue
import androidx.compose.ui.text.input.TransformedText
import androidx.compose.ui.text.input.VisualTransformation
import androidx.compose.ui.text.style.TextAlign
import androidx.compose.ui.text.style.TextGeometricTransform
import androidx.compose.ui.unit.sp
import cn.cms.printer.Receipt
import java.nio.charset.CharacterCodingException
import java.text.SimpleDateFormat
import java.util.Date
import java.util.Locale

/** 单行ESC/POS样式；与既有 Receipt.Block 字段一一对应。 */
data class LineStyle(
    val align: Int = 0,   // 0=居左, 1=居中, 2=居右
    val bold: Boolean = false,
    val width: Int = 1,   // 1 或 2
    val height: Int = 1   // 1 或 2
) {
    fun toTextAlign(): TextAlign = when (align) {
        1 -> TextAlign.Center
        2 -> TextAlign.End
        else -> TextAlign.Start
    }

    fun scaleIndex(): Int = (width - 1) + 2 * (height - 1)

    fun maxBytesPerLine(): Int = 32 / width
}

/**
 * 备忘录式整页流式票据文档模型。
 * 前端以整张连续文本 + 平行逐行样式编辑，保存、预览与打印时无损归并回既有 Receipt.Block。
 */
data class ReceiptDocument(
    val name: String,
    val value: TextFieldValue,
    val lineStyles: List<LineStyle>
) {
    val activeLineRange: IntRange
        get() {
            val text = value.text
            val startIdx = lineIndexAt(text, value.selection.min.coerceIn(0, text.length))
            val endIdx = lineIndexAt(text, value.selection.max.coerceIn(0, text.length))
            val maxLine = (lineStyles.size - 1).coerceAtLeast(0)
            return startIdx.coerceIn(0, maxLine)..endIdx.coerceIn(0, maxLine)
        }

    val activeStyle: LineStyle
        get() = lineStyles.getOrElse(activeLineRange.first) { LineStyle() }

    /** 返回当前光标所在行的 (已占GBK字节数, 单行容量上限字节数)。 */
    fun currentLineByteInfo(): Pair<Int, Int> {
        val lines = value.text.split('\n')
        val lineIdx = activeLineRange.first.coerceIn(0, (lines.size - 1).coerceAtLeast(0))
        val line = lines.getOrElse(lineIdx) { "" }
        val style = lineStyles.getOrElse(lineIdx) { LineStyle() }
        return gbkDisplayBytes(line) to style.maxBytesPerLine()
    }

    /** 处理任意输入、回车、退格与多行粘贴，保持未改行样式不丢失。 */
    fun applyTextChange(incoming: TextFieldValue): ReceiptDocument {
        val normalized = if (incoming.text.indexOf('\r') >= 0) {
            val clean = incoming.text.replace("\r\n", "\n").replace('\r', '\n')
            incoming.copy(
                text = clean,
                selection = TextRange(
                    incoming.selection.start.coerceIn(0, clean.length),
                    incoming.selection.end.coerceIn(0, clean.length)
                )
            )
        } else incoming

        val oldText = value.text
        val newText = normalized.text
        if (oldText == newText) {
            return copy(value = normalized)
        }

        val oldLines = oldText.split('\n')
        val newLines = newText.split('\n')
        val normalizedOldStyles = normalizeStyles(lineStyles, oldLines.size)

        if (oldLines.size == newLines.size) {
            return copy(value = normalized, lineStyles = normalizedOldStyles)
        }

        val minLen = minOf(oldText.length, newText.length)
        var prefixLen = 0
        while (prefixLen < minLen && oldText[prefixLen] == newText[prefixLen]) {
            prefixLen++
        }
        var suffixLen = 0
        val maxSuffix = minLen - prefixLen
        while (suffixLen < maxSuffix &&
            oldText[oldText.length - 1 - suffixLen] == newText[newText.length - 1 - suffixLen]
        ) {
            suffixLen++
        }

        val oldStartLine = lineIndexAt(oldText, prefixLen)
        val oldEndLine = lineIndexAt(oldText, oldText.length - suffixLen)
        val newEndLine = lineIndexAt(newText, newText.length - suffixLen)

        val resultStyles = ArrayList<LineStyle>(newLines.size)
        for (i in 0 until oldStartLine.coerceAtMost(normalizedOldStyles.size)) {
            resultStyles.add(normalizedOldStyles[i])
        }

        val baseStyle = normalizedOldStyles.getOrElse(oldStartLine) { LineStyle() }
        val insertedCount = (newEndLine - oldStartLine + 1).coerceAtLeast(1)
        for (k in 0 until insertedCount) {
            val targetIdx = oldStartLine + k
            if (k == 0) {
                resultStyles.add(baseStyle)
            } else {
                val lineText = newLines.getOrElse(targetIdx) { "" }
                val resetAfterHeading = lineText.isEmpty() && (baseStyle.width > 1 || baseStyle.height > 1)
                resultStyles.add(if (resetAfterHeading) LineStyle() else baseStyle)
            }
        }

        val tailStart = (oldEndLine + 1).coerceAtLeast(0)
        for (i in tailStart until normalizedOldStyles.size) {
            resultStyles.add(normalizedOldStyles[i])
        }

        return copy(
            value = normalized,
            lineStyles = normalizeStyles(resultStyles, newLines.size)
        )
    }

    fun updateActiveLines(transform: (LineStyle) -> LineStyle): ReceiptDocument {
        val range = activeLineRange
        val linesCount = value.text.count { it == '\n' } + 1
        val updated = normalizeStyles(lineStyles, linesCount).toMutableList()
        for (i in range) {
            if (i in updated.indices) {
                updated[i] = transform(updated[i])
            }
        }
        return copy(lineStyles = updated)
    }

    /** 在当前行之后（若当前行为空则直接填入当前行）插入一行内容与指定样式。 */
    fun insertSmartLine(content: String, style: LineStyle = LineStyle()): ReceiptDocument {
        val lines = value.text.split('\n').toMutableList()
        val styles = normalizeStyles(lineStyles, lines.size).toMutableList()
        val curLine = activeLineRange.last.coerceIn(0, lines.lastIndex)

        val insertAt = if (lines[curLine].isEmpty()) {
            lines[curLine] = content
            styles[curLine] = style
            curLine
        } else {
            val next = curLine + 1
            lines.add(next, content)
            styles.add(next, style)
            next
        }

        val newText = lines.joinToString("\n")
        var cursorPos = 0
        for (i in 0 until insertAt) {
            cursorPos += lines[i].length + 1
        }
        cursorPos += lines[insertAt].length
        return copy(
            value = TextFieldValue(newText, TextRange(cursorPos)),
            lineStyles = styles
        )
    }

    /** 清理文档中所有 GBK 字库不支持的字符（如 emoji、Tab）。 */
    fun sanitizeUnsupportedChars(): ReceiptDocument {
        val clean = sanitizeGbk(value.text)
        if (clean == value.text) return this
        val pos = value.selection.start.coerceIn(0, clean.length)
        return applyTextChange(TextFieldValue(clean, TextRange(pos)))
    }

    /** 无损归并为既有后端 Receipt（相邻同样式行自动合并为一个 Receipt.Block）。 */
    fun toReceipt(): Receipt {
        val receipt = Receipt()
        receipt.name = name
        val lines = value.text.split('\n')
        val styles = normalizeStyles(lineStyles, lines.size)
        var currentBlock: Receipt.Block? = null
        var currentStyle: LineStyle? = null
        val buffer = StringBuilder()

        for (i in lines.indices) {
            val s = styles[i]
            if (currentBlock != null && currentStyle == s) {
                buffer.append('\n').append(lines[i])
            } else {
                if (currentBlock != null) {
                    currentBlock.text = buffer.toString()
                    receipt.blocks.add(currentBlock)
                }
                buffer.setLength(0)
                buffer.append(lines[i])
                currentStyle = s
                currentBlock = Receipt.Block(lines[i]).apply {
                    align = s.align
                    bold = s.bold
                    width = s.width
                    height = s.height
                }
            }
        }
        if (currentBlock != null) {
            currentBlock.text = buffer.toString()
            receipt.blocks.add(currentBlock)
        }
        return receipt
    }

    companion object {
        fun fromReceipt(receipt: Receipt): ReceiptDocument {
            val lines = ArrayList<String>()
            val styles = ArrayList<LineStyle>()
            for (b in receipt.blocks) {
                val style = LineStyle(
                    align = b.align.coerceIn(0, 2),
                    bold = b.bold,
                    width = if (b.width == 2) 2 else 1,
                    height = if (b.height == 2) 2 else 1
                )
                val split = b.text.replace("\r\n", "\n").replace('\r', '\n').split('\n')
                for (line in split) {
                    lines.add(line)
                    styles.add(style)
                }
            }
            if (lines.isEmpty()) {
                lines.add("")
                styles.add(LineStyle())
            }
            val fullText = lines.joinToString("\n")
            return ReceiptDocument(
                name = receipt.name.ifBlank { "我的小票" },
                value = TextFieldValue(fullText, TextRange(0)),
                lineStyles = styles
            )
        }

        private fun normalizeStyles(styles: List<LineStyle>, targetSize: Int): List<LineStyle> {
            val count = targetSize.coerceAtLeast(1)
            if (styles.size == count) return styles
            return List(count) { idx -> styles.getOrElse(idx) { LineStyle() } }
        }

        private fun lineIndexAt(text: String, offset: Int): Int {
            val limit = offset.coerceIn(0, text.length)
            var line = 0
            for (i in 0 until limit) {
                if (text[i] == '\n') line++
            }
            return line
        }

        fun dividerForWidth(widthScale: Int): String =
            "-".repeat(if (widthScale == 2) 16 else 32)

        fun currentTimestamp(): String =
            SimpleDateFormat("yyyy-MM-dd HH:mm", Locale.getDefault()).format(Date())

        /** 计算字符串的 GBK 占位字节数（单字符无法编码时按 2 估算，用于实时标尺显示）。 */
        fun gbkDisplayBytes(text: String): Int {
            var total = 0
            var i = 0
            while (i < text.length) {
                val cp = text.codePointAt(i)
                val s = String(Character.toChars(cp))
                total += try {
                    Receipt.gbk(s).size
                } catch (_: CharacterCodingException) {
                    2
                }
                i += Character.charCount(cp)
            }
            return total
        }

        /** 按 32 字节标准宽度自动对齐「品名 · 数量 · 金额」三列。 */
        fun formatItemRow(itemName: String, qty: String, price: String): String {
            val nameClean = itemName.trim()
            val qtyClean = qty.trim()
            val priceClean = price.trim()
            val nameCol = 16
            val qtyCol = 6
            val priceCol = 10

            val sb = StringBuilder()
            sb.append(padRightGbk(nameClean, nameCol))
            sb.append(padLeftGbk(qtyClean, qtyCol))
            sb.append(padLeftGbk(priceClean, priceCol))
            return sb.toString()
        }

        /** 按 32 或 16 字节自动左右两端对齐（例如：实付金额        ¥52.00）。 */
        fun formatKeyValueRow(left: String, right: String, widthScale: Int = 1): String {
            val totalWidth = if (widthScale == 2) 16 else 32
            val l = left.trim()
            val r = right.trim()
            val gap = (totalWidth - gbkDisplayBytes(l) - gbkDisplayBytes(r)).coerceAtLeast(1)
            return l + " ".repeat(gap) + r
        }

        private fun padRightGbk(text: String, targetBytes: Int): String {
            val used = gbkDisplayBytes(text)
            val pad = (targetBytes - used).coerceAtLeast(1)
            return text + " ".repeat(pad)
        }

        private fun padLeftGbk(text: String, targetBytes: Int): String {
            val used = gbkDisplayBytes(text)
            val pad = (targetBytes - used).coerceAtLeast(1)
            return " ".repeat(pad) + text
        }

        /** 扫描文档中所有 GBK 外部字库不支持的字符，返回去重列表。 */
        fun inspectGbkIssues(text: String): List<String> {
            val issues = LinkedHashSet<String>()
            var i = 0
            while (i < text.length) {
                val cp = text.codePointAt(i)
                if (cp != '\n'.code && cp != '\r'.code) {
                    val s = String(Character.toChars(cp))
                    try {
                        Receipt.gbk(s)
                    } catch (_: CharacterCodingException) {
                        issues.add(
                            when (cp) {
                                '\t'.code -> "Tab"
                                else -> s
                            }
                        )
                    }
                }
                i += Character.charCount(cp)
            }
            return issues.toList()
        }

        fun sanitizeGbk(text: String): String {
            val sb = StringBuilder(text.length)
            var i = 0
            while (i < text.length) {
                val cp = text.codePointAt(i)
                if (cp == '\n'.code || cp == '\r'.code) {
                    sb.append('\n')
                } else if (cp == '\t'.code) {
                    sb.append("  ")
                } else {
                    val s = String(Character.toChars(cp))
                    val valid = try {
                        Receipt.gbk(s)
                        true
                    } catch (_: CharacterCodingException) {
                        false
                    }
                    if (valid) sb.append(s)
                }
                i += Character.charCount(cp)
            }
            return sb.toString()
        }
    }
}

/**
 * 实时富文本视觉变换器：保持字符偏移量 1:1 恒等映射（零光标错位），
 * 同时为每一行渲染真实对齐、加粗及 1×/2× 宽高视觉效果。
 */
class ReceiptCanvasVisualTransformation(
    private val lineStyles: List<LineStyle>
) : VisualTransformation {
    override fun filter(text: AnnotatedString): TransformedText {
        val raw = text.text
        val styled = buildAnnotatedString {
            append(raw)
            val lines = raw.split('\n')
            var offset = 0
            lines.forEachIndexed { idx, line ->
                val isLast = idx == lines.lastIndex
                val segEnd = offset + line.length + if (isLast) 0 else 1
                val style = lineStyles.getOrElse(idx) { LineStyle() }

                if (segEnd > offset) {
                    addStyle(
                        ParagraphStyle(
                            textAlign = style.toTextAlign(),
                            lineHeight = if (style.height == 2) 32.sp else 21.sp
                        ),
                        start = offset,
                        end = segEnd
                    )
                }
                if (line.isNotEmpty()) {
                    val scaleX = when {
                        style.width == 2 && style.height == 1 -> 1.55f
                        style.width == 1 && style.height == 2 -> 0.72f
                        style.width == 2 && style.height == 2 -> 1.12f
                        else -> 1.0f
                    }
                    addStyle(
                        SpanStyle(
                            fontWeight = if (style.bold) FontWeight.Bold else FontWeight.Normal,
                            fontSize = if (style.height == 2) 22.sp else 14.sp,
                            textGeometricTransform = if (scaleX == 1.0f) {
                                null
                            } else {
                                TextGeometricTransform(scaleX = scaleX)
                            }
                        ),
                        start = offset,
                        end = offset + line.length
                    )
                }
                offset = segEnd
            }
        }
        return TransformedText(styled, OffsetMapping.Identity)
    }
}
