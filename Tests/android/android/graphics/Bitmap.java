package android.graphics;
/** 主机测试只实现ImageRaster使用的ARGB像素读写接口。 */
public final class Bitmap {
    public enum Config { ARGB_8888 }
    private final int[] pixels;
    private final int width, height;
    private Bitmap(int[] p, int w, int h) { pixels = p.clone(); width = w; height = h; }
    public static Bitmap createBitmap(int[] p, int w, int h, Config c) { return new Bitmap(p, w, h); }
    public int getWidth() { return width; }
    public int getHeight() { return height; }
    public void getPixels(int[] dst, int offset, int stride, int x, int y, int w, int h) {
        for (int row = 0; row < h; row++) System.arraycopy(pixels, (y + row) * width + x, dst, offset + row * stride, w);
    }
}
