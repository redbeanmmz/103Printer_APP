package cn.cms.printer;

import android.graphics.*;
import java.util.*;

public final class ImageRasterTest {
    private static void check(boolean b) { if (!b) throw new AssertionError(); }
    private static int black(byte[] bytes) { int n = 0; for (byte b : bytes) n += Integer.bitCount(b & 255); return n; }
    public static void main(String[] args) {
        int[] input = new int[384 * 40];
        Arrays.fill(input, Color.WHITE); input[0] = Color.BLACK; input[383] = Color.BLACK; input[384] = 0; // 透明黑必须变白
        Bitmap b = Bitmap.createBitmap(input, 384, 40, Bitmap.Config.ARGB_8888);
        ImageRaster r = ImageRaster.convert(b, 50, true);
        check((r.bytes[0] & 255) == 128 && (r.bytes[47] & 255) == 1 && r.bytes[48] == 0 && black(r.bytes) == 2);
        int[] preview = new int[input.length]; r.preview.getPixels(preview, 0, 384, 0, 0, 384, 40);
        for (int i = 0; i < preview.length; i++) check((preview[i] == Color.BLACK) == ((r.bytes[i / 8] & (128 >> (i % 8))) != 0));
        for (int y = 0; y < 40; y++) for (int x = 0; x < 384; x++) {
            int g = Math.round(255f * x / 383); input[y * 384 + x] = 0xff000000 | (g << 16) | (g << 8) | g;
        }
        b = Bitmap.createBitmap(input, 384, 40, Bitmap.Config.ARGB_8888);
        for (boolean dither : new boolean[]{true, false}) {
            int light = black(ImageRaster.convert(b, 20, dither).bytes);
            int neutral = black(ImageRaster.convert(b, 50, dither).bytes);
            int dark = black(ImageRaster.convert(b, 80, dither).bytes);
            check(light < neutral && neutral < dark);
            check(Arrays.equals(ImageRaster.convert(b, 50, dither).bytes, ImageRaster.convert(b, 50, dither).bytes));
        }
        Arrays.fill(input, Color.BLACK); b = Bitmap.createBitmap(input, 384, 40, Bitmap.Config.ARGB_8888);
        check(black(ImageRaster.convert(b, 0, true).bytes) == input.length);
        Arrays.fill(input, Color.WHITE); b = Bitmap.createBitmap(input, 384, 40, Bitmap.Config.ARGB_8888);
        check(black(ImageRaster.convert(b, 100, true).bytes) == 0);
        System.out.println("Image raster tests passed: MSB order, transparent compositing, preview = sent bitmap, neutral mapping, darkness direction, black/white endpoints");
    }
}
