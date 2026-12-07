package android.graphics;
/** 仅供主机验证实际ImageRaster算法的最小像素替身，不会打入APK。 */
public final class Color {
    public static final int BLACK = 0xff000000, WHITE = 0xffffffff;
    public static int alpha(int c) { return c >>> 24; }
    public static int red(int c) { return (c >>> 16) & 255; }
    public static int green(int c) { return (c >>> 8) & 255; }
    public static int blue(int c) { return c & 255; }
}
