package cn.cms.printer.ui.theme

import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.MaterialTheme
import androidx.compose.material3.Shapes
import androidx.compose.material3.Typography
import androidx.compose.material3.lightColorScheme
import androidx.compose.runtime.Composable
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.TextStyle
import androidx.compose.ui.text.font.Font
import androidx.compose.ui.text.font.FontFamily
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp
import cn.cms.printer.R

/** 现代极简风配色令牌：清爽浅灰白底 + 高对比墨黑 + 精密科技蓝。 */
object WorkshopColors {
    val CanvasBg = Color(0xFFF4F6F9)
    val SurfacePure = Color(0xFFFFFFFF)
    val SurfaceSubtle = Color(0xFFF8FAFC)
    val SurfaceMuted = Color(0xFFEEF2F6)
    val BorderHairline = Color(0xFFE2E8F0)
    val BorderStrong = Color(0xFFCBD5E1)

    val InkPrimary = Color(0xFF0F172A)
    val InkSecondary = Color(0xFF475569)
    val InkTertiary = Color(0xFF94A3B8)

    val TechBlue = Color(0xFF2563EB)
    val TechBlueDark = Color(0xFF1D4ED8)
    val TechBlueTint = Color(0xFFEFF6FF)
    val TechBlueBorder = Color(0xFFBFDBFE)

    val ThermalPaper = Color(0xFFFDFDFB)
    val ThermalPaperEdge = Color(0xFFE2E5EC)
    val ThermalInk = Color(0xFF181C20)

    val StatusEmerald = Color(0xFF059669)
    val StatusEmeraldTint = Color(0xFFECFDF5)
    val StatusEmeraldBorder = Color(0xFFA7F3D0)

    val StatusAmber = Color(0xFFD97706)
    val StatusAmberTint = Color(0xFFFFFBEB)
    val StatusAmberBorder = Color(0xFFFDE68A)

    val StatusCrimson = Color(0xFFDC2626)
    val StatusCrimsonTint = Color(0xFFFEF2F2)
    val StatusCrimsonBorder = Color(0xFFFECACA)
}

val InterFontFamily = FontFamily(
    Font(R.font.inter, FontWeight.Normal)
)

val MonoFontFamily = FontFamily(
    Font(R.font.jetbrains_mono, FontWeight.Normal)
)

private val WorkshopLightColorScheme = lightColorScheme(
    primary = WorkshopColors.TechBlue,
    onPrimary = Color.White,
    primaryContainer = WorkshopColors.TechBlueTint,
    onPrimaryContainer = WorkshopColors.TechBlueDark,
    secondary = WorkshopColors.InkPrimary,
    onSecondary = Color.White,
    secondaryContainer = WorkshopColors.SurfaceMuted,
    onSecondaryContainer = WorkshopColors.InkPrimary,
    tertiary = WorkshopColors.StatusEmerald,
    onTertiary = Color.White,
    tertiaryContainer = WorkshopColors.StatusEmeraldTint,
    onTertiaryContainer = WorkshopColors.StatusEmerald,
    background = WorkshopColors.CanvasBg,
    onBackground = WorkshopColors.InkPrimary,
    surface = WorkshopColors.SurfacePure,
    onSurface = WorkshopColors.InkPrimary,
    surfaceVariant = WorkshopColors.SurfaceSubtle,
    onSurfaceVariant = WorkshopColors.InkSecondary,
    outline = WorkshopColors.BorderStrong,
    outlineVariant = WorkshopColors.BorderHairline,
    error = WorkshopColors.StatusCrimson,
    onError = Color.White,
    errorContainer = WorkshopColors.StatusCrimsonTint,
    onErrorContainer = WorkshopColors.StatusCrimson
)

val WorkshopTypography = Typography(
    headlineSmall = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Bold,
        fontSize = 22.sp,
        lineHeight = 28.sp,
        letterSpacing = (-0.4).sp
    ),
    titleLarge = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Bold,
        fontSize = 18.sp,
        lineHeight = 24.sp,
        letterSpacing = (-0.2).sp
    ),
    titleMedium = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.SemiBold,
        fontSize = 15.sp,
        lineHeight = 20.sp
    ),
    titleSmall = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.SemiBold,
        fontSize = 13.sp,
        lineHeight = 18.sp
    ),
    bodyLarge = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Normal,
        fontSize = 15.sp,
        lineHeight = 22.sp
    ),
    bodyMedium = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Normal,
        fontSize = 13.sp,
        lineHeight = 19.sp
    ),
    bodySmall = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Normal,
        fontSize = 12.sp,
        lineHeight = 16.sp
    ),
    labelLarge = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.SemiBold,
        fontSize = 14.sp,
        lineHeight = 18.sp
    ),
    labelMedium = TextStyle(
        fontFamily = InterFontFamily,
        fontWeight = FontWeight.Medium,
        fontSize = 12.sp,
        lineHeight = 16.sp
    ),
    labelSmall = TextStyle(
        fontFamily = MonoFontFamily,
        fontWeight = FontWeight.Medium,
        fontSize = 11.sp,
        lineHeight = 14.sp
    )
)

val WorkshopShapes = Shapes(
    extraSmall = RoundedCornerShape(6.dp),
    small = RoundedCornerShape(10.dp),
    medium = RoundedCornerShape(14.dp),
    large = RoundedCornerShape(18.dp),
    extraLarge = RoundedCornerShape(24.dp)
)

@Composable
fun WorkshopTheme(content: @Composable () -> Unit) {
    MaterialTheme(
        colorScheme = WorkshopLightColorScheme,
        typography = WorkshopTypography,
        shapes = WorkshopShapes,
        content = content
    )
}
