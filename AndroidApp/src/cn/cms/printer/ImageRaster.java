package cn.cms.printer;

import android.graphics.*;

/** 灰度、深色曲线、Floyd-Steinberg误差扩散，预览像素与发送点阵完全相同。 */
public final class ImageRaster {
    public final byte[] bytes;
    public final Bitmap preview;
    public final int height, blackPercent;
    private ImageRaster(byte[] b, Bitmap p, int h, int percent) { bytes = b; preview = p; height = h; blackPercent = percent; }
    public static ImageRaster convert(Bitmap input, int darkness, boolean dither) {
        int height = input.getHeight();
        if (input.getWidth() != 384 || height < 1 || height > 4096) throw new IllegalArgumentException("图片须为384点宽且不超过4096行");
        int[] pixels = new int[384 * height]; input.getPixels(pixels, 0, 384, 0, 0, 384, height);
        byte[] out = new byte[48 * height];
        float[] current = new float[386], next = new float[386]; int black = 0;
        double gamma = Math.pow(2, (darkness - 50) / 50.0);
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < 384; x++) {
                int i = y * 384 + x, c = pixels[i];
                double alpha = Color.alpha(c) / 255.0;
                double gray = (0.2126 * Color.red(c) + 0.7152 * Color.green(c) + 0.0722 * Color.blue(c)) * alpha + 255 * (1 - alpha);
                double value = 255 * Math.pow(gray / 255, gamma) + (dither ? current[x + 1] : 0);
                int result = value < 128 ? 0 : 255;
                if (result == 0) { out[y * 48 + x / 8] |= (byte)(0x80 >> (x % 8)); black++; }
                pixels[i] = result == 0 ? Color.BLACK : Color.WHITE;
                if (dither) {
                    float error = (float)(value - result);
                    current[x + 2] += error * 7 / 16;
                    next[x] += error * 3 / 16; next[x + 1] += error * 5 / 16; next[x + 2] += error / 16;
                }
            }
            float[] swap = current; current = next; next = swap; java.util.Arrays.fill(next, 0);
        }
        return new ImageRaster(out, Bitmap.createBitmap(pixels, 384, height, Bitmap.Config.ARGB_8888), height, Math.round(100f * black / pixels.length));
    }
}
