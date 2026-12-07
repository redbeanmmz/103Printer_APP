package cn.cms.printer;

import java.io.*;
import java.util.*;

/** App和MCU共同使用的停等协议；BLE写成功仅表示传输成功，必须等待MCU应答。 */
public final class PrintProtocol {
    public static final int MAX_PAYLOAD = 416;
    public static int crc(byte[] a, int start, int length) {
        int c = 0xffff;
        for (int i = start; i < start + length; i++) {
            c ^= (a[i] & 255) << 8;
            for (int b = 0; b < 8; b++) c = ((c & 0x8000) != 0 ? (c << 1) ^ 0x1021 : c << 1) & 0xffff;
        }
        return c;
    }
    public static int u16(byte[] a, int i) { return (a[i] & 255) | ((a[i + 1] & 255) << 8); }
    public static long u32(byte[] a, int i) { return (u16(a, i) | ((long)u16(a, i + 2) << 16)) & 0xffffffffL; }
    public static void put16(byte[] a, int i, int n) { a[i] = (byte)n; a[i + 1] = (byte)(n >>> 8); }
    public static byte[] frame(long session, int seq, int op, byte[] payload) {
        if (payload.length > MAX_PAYLOAD) throw new IllegalArgumentException("单帧超过416字节");
        byte[] a = new byte[14 + payload.length];
        a[0] = 0x1e; a[1] = 0x42; a[2] = 1; a[3] = (byte)op;
        for (int i = 0; i < 4; i++) a[4 + i] = (byte)(session >>> (8 * i));
        put16(a, 8, seq); put16(a, 10, payload.length);
        System.arraycopy(payload, 0, a, 12, payload.length);
        put16(a, a.length - 2, crc(a, 2, a.length - 4)); return a;
    }
    public static List<byte[]> text(Receipt receipt) throws IOException {
        List<byte[]> rows = new ArrayList<>(); rows.add(new byte[]{0x1b, 0x40});
        for (Receipt.Block b : receipt.blocks) {
            for (String line : Receipt.wrap(b.text, b.width)) {
                ByteArrayOutputStream o = new ByteArrayOutputStream();
                o.write(new byte[]{0x1b, 0x61, (byte)b.align, 0x1b, 0x45, (byte)(b.bold ? 1 : 0),
                    0x1d, 0x21, (byte)(((b.width - 1) << 4) | (b.height - 1))});
                if (line.isEmpty()) o.write(new byte[]{0x1b, 0x4a, (byte)(24 * b.height + 6)});
                else { o.write(Receipt.gbk(line)); o.write(0x0a); }
                rows.add(o.toByteArray());
            }
        }
        if (rows.size() > 10000) throw new IOException("票据超过10000行，请缩短内容");
        return rows;
    }
    public static List<byte[]> image(byte[] bitmap) {
        if (bitmap.length == 0 || bitmap.length % 48 != 0) throw new IllegalArgumentException("无效点阵");
        List<byte[]> rows = new ArrayList<>(); rows.add(new byte[]{0x1b, 0x40});
        for (int offset = 0; offset < bitmap.length; offset += 384) {
            int count = Math.min(384, bitmap.length - offset), height = count / 48;
            byte[] a = new byte[15 + count + 7];
            byte[] header = {0x1d, 0x28, 0x4c, 0, 0, 0x30, 0x70, 0x30, 1, 1, 0x31, (byte)0x80, 1, (byte)height, 0};
            put16(header, 3, 10 + count); System.arraycopy(header, 0, a, 0, 15);
            System.arraycopy(bitmap, offset, a, 15, count);
            byte[] print = {0x1d, 0x28, 0x4c, 2, 0, 0x30, 0x32};
            System.arraycopy(print, 0, a, 15 + count, print.length); rows.add(a);
        }
        return rows;
    }
    public static List<byte[]> paper(int rows, boolean reverse) {
        if (rows < 1 || rows > 255) throw new IllegalArgumentException("步进量应为1至255点行");
        List<byte[]> chunks = new ArrayList<>(); chunks.add(new byte[]{0x1b, 0x40});
        for (int remaining = rows; remaining > 0; remaining -= 8)
            chunks.add(new byte[]{0x1b, (byte)(reverse ? 0x6a : 0x4a), (byte)Math.min(8, remaining)});
        return chunks;
    }
    public static String error(int status, int detail) {
        if (status == 3) return "打印机正忙，请等待USB任务结束后重试";
        if (status == 4) return "字库读取失败（" + detail + "）";
        if (status == 5) {
            String[] e = {"正常", "机芯未初始化", "参数无效", "SPI故障", "机芯超时", "任务被复位中止", "测温异常", "打印头过温", "缺纸"};
            return detail < e.length ? e[detail] : "机芯错误 " + detail;
        }
        return "MCU拒绝请求（状态 " + status + "，详情 " + detail + "），请重新开始任务";
    }
    public static final class Ack {
        public final long session;
        public final int op, seq, status, detail, maxPayload;
        Ack(byte[] a) { session = u32(a, 4); op = a[3] & 127; seq = u16(a, 8); status = a[10] & 255; detail = a[11] & 255; maxPayload = u16(a, 12); }
    }
    public interface AckSink { void accept(Ack a); }
    /** BLE通知可拆开，也可合并多条确认；有噪声时逐字节重新寻找帧头。 */
    public static final class AckParser {
        private final byte[] buf = new byte[16]; private int count;
        public synchronized void reset() { count = 0; }
        public synchronized void feed(byte[] bytes, AckSink sink) {
            for (byte b : bytes) {
                buf[count++] = b;
                while (count > 0 && (buf[0] != 0x1e || (count > 1 && buf[1] != 0x62))) shift();
                if (count == 16) {
                    if (buf[2] == 1 && (buf[3] & 0x80) != 0 && crc(buf, 2, 12) == u16(buf, 14)) {
                        sink.accept(new Ack(buf)); count = 0;
                    } else { shift(); while (count > 0 && (buf[0] != 0x1e || (count > 1 && buf[1] != 0x62))) shift(); }
                }
            }
        }
        private void shift() { System.arraycopy(buf, 1, buf, 0, --count); }
    }
}
